
/* A friendly warning from bake.test
 * ----------------------------------------------------------------------------
 * This file is generated. To add/remove testcases modify the 'project.json' of
 * the test project. ANY CHANGE TO THIS FILE IS LOST AFTER (RE)BUILDING!
 * ----------------------------------------------------------------------------
 */

#include <core.h>

// Testsuite 'Id'
void Id_long_entity_from_str(void);
void Id_0_is_wildcard(void);
void Id_wildcard_is_wildcard(void);
void Id_any_is_wildcard(void);
void Id_entity_is_wildcard(void);
void Id_pair_is_wildcard(void);
void Id_pair_w_rel_wildcard_is_wildcard(void);
void Id_pair_w_obj_wildcard_is_wildcard(void);
void Id_pair_w_wildcard_wildcard_is_wildcard(void);
void Id_pair_w_rel_any_is_wildcard(void);
void Id_pair_w_obj_any_is_wildcard(void);
void Id_pair_w_any_any_is_wildcard(void);
void Id_pair_w_override_is_wildcard(void);
void Id_pair_w_toggle_is_wildcard(void);
void Id_tag_id_is_tag(void);
void Id_component_id_is_tag(void);
void Id_pair_id_is_tag(void);
void Id_pair_id_w_rel_component_is_tag(void);
void Id_pair_id_w_obj_component_is_tag(void);
void Id_pair_id_w_rel_component_obj_wildcard_is_tag(void);
void Id_pair_id_w_tag_property_w_obj_component_is_tag(void);
void Id_pair_id_w_tag_property_w_obj_wildcard_is_tag(void);
void Id_pair_w_rel_wildcard_is_tag(void);
void Id_pair_w_obj_wildcard_is_tag(void);
void Id_pair_w_rel_tag_obj_wildcard_is_tag(void);
void Id_pair_w_wildcard_wildcard_is_tag(void);
void Id_pair_w_rel_any_is_tag(void);
void Id_pair_w_obj_any_is_tag(void);
void Id_pair_w_rel_tag_obj_any_is_tag(void);
void Id_pair_w_any_any_is_tag(void);
void Id_id_w_override_is_tag(void);
void Id_id_w_toggle_is_tag(void);
void Id_pair_id_override_is_tag(void);
void Id_pair_id_toggle_is_tag(void);
void Id_make_pair(void);
void Id_make_pair_of_pair(void);
void Id_make_pair_of_pair_tgt(void);
void Id_0_entity(void);
void Id_entity_from_str(void);
void Id_unresolved_entity_from_str(void);
void Id_scoped_entity_from_str(void);
void Id_template_entity_from_str(void);
void Id_pair_from_str(void);
void Id_unresolved_pair_from_str(void);
void Id_wildcard_pair_from_str(void);
void Id_any_pair_from_str(void);
void Id_invalid_pair(void);
void Id_pair_from_str_too_many_args(void);
void Id_value_pair_is_wildcard(void);
void Id_value_pair_w_rel_wildcard_is_wildcard(void);
void Id_value_pair_w_obj_wildcard_is_wildcard(void);
void Id_value_pair_w_wildcard_wildcard_is_wildcard(void);
void Id_value_pair_w_rel_any_is_wildcard(void);
void Id_value_pair_w_obj_any_is_wildcard(void);
void Id_value_pair_w_any_any_is_wildcard(void);
void Id_value_pair_w_override_is_wildcard(void);
void Id_value_pair_w_toggle_is_wildcard(void);
void Id_value_pair_id_is_tag(void);
void Id_value_pair_id_w_rel_component_is_tag(void);
void Id_value_pair_id_w_obj_component_is_tag(void);
void Id_value_pair_id_w_rel_component_obj_wildcard_is_tag(void);
void Id_value_pair_id_w_obj_wildcard_is_tag(void);
void Id_value_pair_id_w_tag_property_w_obj_component_is_tag(void);
void Id_value_pair_id_w_tag_property_w_obj_wildcard_is_tag(void);
void Id_value_pair_w_rel_wildcard_is_tag(void);
void Id_value_pair_w_wildcard_wildcard_is_tag(void);
void Id_value_pair_w_rel_any_is_tag(void);
void Id_value_pair_w_obj_any_is_tag(void);
void Id_value_pair_w_rel_tag_obj_any_is_tag(void);
void Id_value_pair_w_any_any_is_tag(void);
void Id_value_pair_id_override_is_tag(void);
void Id_value_pair_id_toggle_is_tag(void);
void Id_value_pair_from_str(void);
void Id_value_wildcard_pair_from_str(void);
void Id_value_any_pair_from_str(void);
void Id_value_pair_match_pair(void);
void Id_value_wildcard_pair_match_pair(void);
void Id_pair_match_value_pair(void);
void Id_wildcard_pair_match_value_pair(void);
void Id_toggle_id_is_valid(void);
void Id_toggle_id_w_not_alive_entity_is_valid(void);
void Id_in_use_from_stage(void);
void Id_get_flags_from_stage(void);
void Id_pair_from_str_from_stage(void);
void Id_validate_set_value_checked_component(void);

// Testsuite 'Entity'
void Entity_init_id(void);
void Entity_init_id_exceed_32_bits(void);
void Entity_init_id_name(void);
void Entity_init_id_path(void);
void Entity_init_id_w_scope(void);
void Entity_init_id_name_w_scope(void);
void Entity_init_id_path_w_scope(void);
void Entity_init_id_fullpath_w_scope(void);
void Entity_init_id_fullpath_w_scope_existing(void);
void Entity_init_id_path_w_sep(void);
void Entity_find_id_name(void);
void Entity_find_w_existing_id_name(void);
void Entity_find_id_name_w_scope(void);
void Entity_find_id_path(void);
void Entity_find_id_path_w_scope(void);
void Entity_find_id_name_match(void);
void Entity_find_id_name_match_w_scope(void);
void Entity_find_id_path_match(void);
void Entity_find_id_path_match_w_scope(void);
void Entity_find_id_name_mismatch(void);
void Entity_find_id_name_mismatch_w_scope(void);
void Entity_find_id_path_mismatch(void);
void Entity_find_id_path_mismatch_w_scope(void);
void Entity_init_w_scope_name(void);
void Entity_init_w_core_name(void);
void Entity_is_valid(void);
void Entity_is_valid_w_24_bit_generation(void);
void Entity_is_valid_w_dead_zone_bits(void);
void Entity_is_recycled_valid(void);
void Entity_is_0_valid(void);
void Entity_is_junk_valid(void);
void Entity_is_not_alive_valid(void);
void Entity_is_nonzero_gen_valid(void);
void Entity_is_get_alive_alive(void);
void Entity_get_alive_after_delete(void);
void Entity_get_alive_after_delete_twice(void);
void Entity_init_w_name_deferred(void);
void Entity_init_w_name_twice_deferred(void);
void Entity_init_w_nested_name_twice_deferred(void);
void Entity_init_w_childof_name_twice_deferred(void);
void Entity_init_w_childof_nested_name_twice_deferred(void);
void Entity_init_w_name_staged(void);
void Entity_record_find_for_empty(void);
void Entity_record_find(void);
void Entity_record_find_from_stage(void);
void Entity_record_get_id(void);
void Entity_record_get_id_for_empty(void);
void Entity_make_alive_zero_gen(void);
void Entity_make_alive_nonzero_gen(void);
void Entity_make_alive_zero_gen_exists(void);
void Entity_make_alive_nonzero_gen_exists(void);
void Entity_make_alive_zero_gen_exists_alive(void);
void Entity_make_alive_nonzero_gen_exists_alive(void);
void Entity_make_alive_pair_nonzero_tgt(void);
void Entity_make_alive_pair_nonzero_existing_tgt(void);
void Entity_set_scope_w_entity_init_from_stage(void);
void Entity_entity_init_w_scope_twice(void);
void Entity_entity_init_w_childof_twice(void);
void Entity_entity_init_w_childof_nested_name_twice(void);
void Entity_entity_init_w_childof_and_scope(void);
void Entity_entity_init_w_childof_and_scope_and_scoped_name(void);
void Entity_entity_init_w_childof_and_no_name(void);
void Entity_deferred_entity_init_w_childof_and_scope(void);
void Entity_deferred_entity_init_w_childof_and_scope_and_scoped_name(void);
void Entity_deferred_entity_init_w_childof_and_no_name(void);
void Entity_entity_init_w_empty_string_name(void);
void Entity_entity_init_w_empty_string_symbol(void);
void Entity_set_name_w_0_twice(void);
void Entity_new_entity_twice(void);
void Entity_new_entity_scoped_twice(void);
void Entity_defer_component_init(void);
void Entity_defer_component_init_w_symbol(void);
void Entity_defer_entity_init_w_symbol(void);
void Entity_staged_set_name_n_stages(void);
void Entity_staged_set_symbol_n_stages(void);
void Entity_entity_init_w_add_childof_no_name(void);
void Entity_entity_w_short_notation(void);
void Entity_override_inherited_symbol(void);
void Entity_use_low_id_for_component(void);
void Entity_get_depth(void);
void Entity_get_depth_non_acyclic(void);
void Entity_get_depth_empty(void);
void Entity_get_depth_2_paths(void);
void Entity_entity_init_w_empty_sep(void);
void Entity_entity_init_w_empty_sep_from_scope(void);
void Entity_entity_init_w_empty_sep_w_prefix(void);
void Entity_set_name_w_same_ptr(void);
void Entity_set_name_w_overlapping_ptr(void);
void Entity_defer_set_name_w_overlapping_ptr(void);
void Entity_make_alive_from_stage(void);
void Entity_make_alive_after_deleted_1_entity(void);
void Entity_make_alive_after_deleted_2_entities(void);
void Entity_defer_entity_init_w_set_name_w_add_childof(void);
void Entity_entity_w_digit_name(void);
void Entity_entity_w_existing_digit_name(void);
void Entity_entity_from_digit(void);
void Entity_entity_from_existing_digit(void);
void Entity_entity_from_digit_path(void);
void Entity_entity_from_existing_digit_path(void);
void Entity_entity_from_digit_0_path(void);
void Entity_entity_from_conflicting_digit(void);
void Entity_set_version_on_nonempty_entity(void);
void Entity_set_version_while_deferred(void);
void Entity_set_version_on_not_alive(void);
void Entity_get_version_after_reuse(void);
void Entity_add_ids_w_on_add(void);
void Entity_add_ids_w_cmd_in_observer(void);
void Entity_entity_init_existing_no_sep(void);
void Entity_insert_1_comp(void);
void Entity_insert_2_comp(void);
void Entity_insert_1_comp_1_tag(void);
void Entity_entity_w_parent(void);
void Entity_entity_w_parent_w_name(void);
void Entity_entity_w_new_id_and_double_dot(void);
void Entity_entity_w_existing_id_and_double_dot(void);
void Entity_entity_w_empty_path_elem(void);
void Entity_new_from_path_w_empty_path_elem(void);
void Entity_entity_w_large_id_name(void);
void Entity_toggle_component(void);
void Entity_toggle_component_before_add(void);
void Entity_entity_init_w_name_of_deleted_id(void);
void Entity_entity_init_w_invalid_id_name(void);
void Entity_new_from_path_exceeds_max_depth(void);
void Entity_new_from_path_w_parent_exceeds_max_depth(void);
void Entity_set_version_named_entity_then_rename(void);
void Entity_set_version_on_component(void);

// Testsuite 'Each'
void Each_each_tag(void);
void Each_each_component(void);
void Each_each_pair(void);
void Each_each_pair_rel_wildcard(void);
void Each_each_pair_tgt_wildcard(void);
void Each_each_root_entities(void);
void Each_each_empty_root_entities(void);
void Each_each_sparse_component(void);
void Each_each_sparse_pair_rel_wildcard(void);
void Each_each_dont_fragment_tag(void);
void Each_each_dont_fragment_component(void);
void Each_each_dont_fragment_pair(void);
void Each_each_dont_fragment_pair_rel_wildcard(void);
void Each_each_dont_fragment_pair_rel_wildcard_w_empty_tgt(void);
void Each_each_dont_fragment_exclusive_pair_rel_wildcard(void);
void Each_each_dont_fragment_pair_tgt_wildcard(void);
void Each_each_dont_fragment_wildcard_wildcard(void);
void Each_each_dont_fragment_empty(void);
void Each_each_rel_wildcard_w_dont_fragment_component_tgt(void);
void Each_each_rel_wildcard_w_dont_fragment_component_tgt_mixed(void);
void Each_each_dont_fragment_rel_wildcard_w_component_tgt_mixed(void);
void Each_each_any_pair(void);

// Testsuite 'Iter'
void Iter_page_iter_0_0(void);
void Iter_page_iter_1_0(void);
void Iter_page_iter_0_1(void);
void Iter_page_iter_n_0(void);
void Iter_page_iter_0_n(void);
void Iter_page_iter_m_n(void);
void Iter_page_iter_skip_1_table(void);
void Iter_page_iter_skip_2_tables(void);
void Iter_page_iter_no_match(void);
void Iter_worker_iter_1(void);
void Iter_worker_iter_2(void);
void Iter_worker_iter_3(void);
void Iter_worker_iter_4(void);
void Iter_paged_iter_w_shared_comp(void);
void Iter_worker_iter_w_shared_comp(void);
void Iter_paged_iter_w_task_query(void);
void Iter_worker_iter_w_task_query(void);
void Iter_worker_iter_w_singleton(void);
void Iter_worker_iter_w_singleton_component(void);
void Iter_paged_iter_w_singleton(void);
void Iter_paged_iter_w_singleton_component(void);
void Iter_page_iter_w_offset_skip_1_archetype(void);
void Iter_page_iter_w_offset_skip_1_archetype_plus_one(void);
void Iter_page_iter_w_offset_skip_2_archetypes(void);
void Iter_page_iter_w_limit_skip_1_archetype(void);
void Iter_page_iter_w_limit_skip_1_archetype_minus_one(void);
void Iter_page_iter_w_limit_skip_2_archetypes(void);
void Iter_page_iter_w_offset_1_limit_max(void);
void Iter_page_iter_w_offset_1_limit_minus_1(void);
void Iter_page_iter_w_offset_2_type_limit_max(void);
void Iter_page_iter_w_offset_2_type_limit_minus_1(void);
void Iter_page_iter_w_limit_1_all_offsets(void);
void Iter_page_iter_w_offset_out_of_bounds(void);
void Iter_page_iter_w_limit_out_of_bounds(void);
void Iter_page_iter_comb_10_entities_1_type(void);
void Iter_page_iter_comb_10_entities_2_types(void);
void Iter_count(void);
void Iter_iter_restore_stack_iter(void);
void Iter_interleaved_iter(void);
void Iter_get_first(void);
void Iter_page_iter_w_only_tag(void);
void Iter_worker_iter_w_only_tag(void);
void Iter_page_iter_w_inout_none(void);
void Iter_worker_iter_w_inout_none(void);
void Iter_page_iter_w_ctx(void);
void Iter_page_iter_w_binding_ctx(void);
void Iter_worker_iter_w_ctx(void);
void Iter_worker_iter_w_binding_ctx(void);
void Iter_column_index_owned(void);
void Iter_column_index_shared(void);
void Iter_column_index_not(void);
void Iter_column_index_trivial_cache(void);
void Iter_column_index_shared_cached(void);
void Iter_column_index_optional_not_set(void);
void Iter_iter_trivial_cache_w_write_field(void);
void Iter_page_iter_w_fini(void);
void Iter_worker_iter_w_fini(void);
void Iter_rule_page_iter_w_fini(void);
void Iter_rule_worker_iter_w_fini(void);
void Iter_uncached_query_w_many_vars_no_leak(void);
void Iter_get_var_deleted_entity(void);
void Iter_field_column_dont_fragment(void);
void Iter_set_var_to_wildcard_dont_fragment(void);
void Iter_set_var_to_wildcard_matches_all_values(void);
void Iter_page_iter_w_limit_no_this(void);
void Iter_page_iter_w_offset_no_this(void);
void Iter_page_iter_0_0_w_empty_table(void);
void Iter_page_iter_w_offset_in_result_w_table_offset(void);

// Testsuite 'ComponentInheritance'
void ComponentInheritance_has_2_lvl(void);
void ComponentInheritance_has_3_lvl(void);
void ComponentInheritance_has_not_derived(void);
void ComponentInheritance_owns_2_lvl(void);
void ComponentInheritance_owns_3_lvl(void);
void ComponentInheritance_get_2_lvl(void);
void ComponentInheritance_get_3_lvl(void);
void ComponentInheritance_search_2_lvl(void);
void ComponentInheritance_search_3_lvl(void);
void ComponentInheritance_search_base_no_match(void);
void ComponentInheritance_search_base_w_base_only(void);
void ComponentInheritance_search_base_w_single_derived(void);
void ComponentInheritance_search_base_w_two_derived(void);
void ComponentInheritance_search_two_derived_for_base(void);
void ComponentInheritance_search_base_and_derived_for_base(void);
void ComponentInheritance_add_isa_after_use_not_allowed(void);
void ComponentInheritance_remove_isa_after_use_not_allowed(void);
void ComponentInheritance_remove_isa_middle_3_lvl_not_allowed(void);
void ComponentInheritance_base_and_derived_same_table(void);
void ComponentInheritance_diamond_allowed(void);
void ComponentInheritance_derived_w_multiple_isa_bases(void);
void ComponentInheritance_delete_with_base_deletes_derived(void);
void ComponentInheritance_delete_with_base_deletes_derived_3_lvl(void);
void ComponentInheritance_delete_with_middle_keeps_base(void);
void ComponentInheritance_remove_all_base_removes_derived(void);
void ComponentInheritance_get_mut_via_base(void);
void ComponentInheritance_get_sparse_via_base(void);
void ComponentInheritance_get_mut_sparse_via_base(void);
void ComponentInheritance_get_sparse_derived_via_non_sparse_base(void);
void ComponentInheritance_each_base_matches_derived(void);
void ComponentInheritance_count_base_counts_derived(void);
void ComponentInheritance_ensure_via_base(void);
void ComponentInheritance_id_in_use_base(void);
void ComponentInheritance_clone_derived(void);
void ComponentInheritance_low_id_base(void);
void ComponentInheritance_recycled_base(void);
void ComponentInheritance_wide_hierarchy(void);
void ComponentInheritance_change_isa_deferred(void);
void ComponentInheritance_cyclic_isa_not_allowed(void);
void ComponentInheritance_has_tag_base(void);
void ComponentInheritance_get_tag_base_asserts(void);
void ComponentInheritance_get_tag_base_w_data_derived(void);
void ComponentInheritance_delete_base_component_entity(void);
void ComponentInheritance_delete_derived_component_entity(void);
void ComponentInheritance_clear_with_derived(void);
void ComponentInheritance_add_base_to_derived(void);
void ComponentInheritance_multi_derived_has(void);
void ComponentInheritance_multi_derived_search_first(void);
void ComponentInheritance_multi_derived_count(void);
void ComponentInheritance_multi_derived_each_once(void);
void ComponentInheritance_multi_derived_get_returns_first(void);
void ComponentInheritance_multi_derived_remove_one_keeps_base(void);
void ComponentInheritance_multi_derived_remove_both_loses_base(void);
void ComponentInheritance_multi_derived_3_lvl_mixed(void);
void ComponentInheritance_multi_derived_delete_with(void);
void ComponentInheritance_multi_derived_remove_all(void);
void ComponentInheritance_multi_derived_clone(void);
void ComponentInheritance_multi_derived_three_bases(void);
void ComponentInheritance_multi_derived_component_diamond_plus_extra(void);
void ComponentInheritance_multi_derived_id_in_use(void);
void ComponentInheritance_multi_derived_deferred(void);
void ComponentInheritance_pair_rel_has(void);
void ComponentInheritance_pair_rel_3_lvl(void);
void ComponentInheritance_pair_rel_search(void);
void ComponentInheritance_pair_rel_unrelated(void);
void ComponentInheritance_pair_rel_target_not_inherited(void);
void ComponentInheritance_pair_rel_different_target(void);
void ComponentInheritance_pair_rel_add_isa_after_use_not_allowed(void);
void ComponentInheritance_pair_rel_remove_isa_after_use_not_allowed(void);
void ComponentInheritance_pair_rel_multi(void);
void ComponentInheritance_pair_rel_wildcard(void);
void ComponentInheritance_pair_rel_wildcard_unrelated(void);
void ComponentInheritance_depth_w_derived_pairs_non_contiguous(void);
void ComponentInheritance_field_at_sparse_derived(void);
void ComponentInheritance_field_at_sparse_derived_up(void);

// Testsuite 'Search'
void Search_search(void);
void Search_search_wildcard(void);
void Search_search_wildcard_w_offset(void);
void Search_search_relation_wildcard_w_offset(void);
void Search_search_pair_w_any_rel(void);
void Search_search_pair_w_any_obj(void);
void Search_search_follow_relation_lvl_0(void);
void Search_search_follow_relation_lvl_1(void);
void Search_search_follow_relation_lvl_2(void);
void Search_search_follow_relation_lvl_3(void);
void Search_search_first_lvl_1(void);
void Search_search_first_lvl_2(void);
void Search_search_first_lvl_3(void);
void Search_search_relation_wildcard(void);
void Search_search_relation_at_offset(void);
void Search_search_relation_inherit_from_parent(void);
void Search_search_relation_dont_inherit(void);
void Search_search_relation_dont_inherit_from_parent(void);
void Search_search_relation_exclusive(void);
void Search_search_relation_at_offset_component_from_base(void);

// Testsuite 'Event'
void Event_table_1_id_w_trigger(void);
void Event_table_2_ids_w_trigger(void);
void Event_table_1_id_w_observer(void);
void Event_table_2_ids_w_observer(void);
void Event_emit_event_for_empty_table(void);
void Event_emit_table_event(void);
void Event_emit_staged_from_world(void);
void Event_emit_staged_from_stage(void);
void Event_emit_staged_from_world_observer(void);
void Event_emit_staged_from_stage_observer(void);
void Event_emit_for_entity(void);
void Event_emit_for_unused_observed_id(void);
void Event_emit_custom_for_any(void);
void Event_emit_custom_implicit_any(void);
void Event_emit_custom_empty_type(void);
void Event_emit_w_param(void);
void Event_emit_w_param_multi_observer(void);
void Event_emit_w_const_param(void);
void Event_emit_nested(void);
void Event_emit_for_empty_entity(void);
void Event_enqueue_event_1_id(void);
void Event_enqueue_event_2_ids(void);
void Event_enqueue_event_for_id_removed_before_merge(void);
void Event_enqueue_event_for_deleted_id_before_merge(void);
void Event_enqueue_event_w_data(void);
void Event_enqueue_event_w_data_move(void);
void Event_enqueue_event_w_data_copy(void);
void Event_enqueue_event_w_const_data_no_copy(void);
void Event_enqueue_event_not_alive(void);
void Event_enqueue_event_not_alive_w_data_move(void);
void Event_enqueue_event_not_alive_w_data_copy(void);
void Event_enqueue_event_not_alive_after_delete_during_merge(void);
void Event_enqueue_event_not_alive_w_data_move_after_delete_during_merge(void);
void Event_enqueue_event_not_alive_w_data_copy_after_delete_during_merge(void);
void Event_enqueue_event_not_deferred(void);
void Event_enqueue_event_not_deferred_to_async(void);
void Event_enqueue_custom_implicit_any(void);
void Event_enqueue_custom_after_large_cmd(void);
void Event_enqueue_on_readonly_world(void);
void Event_enqueue_event_w_large_payload_no_leak(void);

// Testsuite 'New'
void New_setup(void);
void New_empty(void);
void New_component(void);
void New_tag(void);
void New_redefine_component(void);
void New_recycle_id_empty(void);
void New_recycle_id_w_entity(void);
void New_recycle_empty_staged_delete(void);
void New_recycle_staged_delete(void);
void New_new_component_id(void);
void New_new_hi_component_id(void);
void New_new_component_id_skip_used(void);
void New_new_component_id_skip_to_hi_id(void);
void New_new_w_entity_0(void);
void New_create_w_explicit_id_2_worlds(void);
void New_new_w_table(void);
void New_new_w_null_table(void);
void New_new_w_table_component(void);
void New_new_w_table_sparse_component(void);
void New_new_w_table_override(void);

// Testsuite 'New_w_Count'
void New_w_Count_empty(void);
void New_w_Count_component(void);
void New_w_Count_tag(void);
void New_w_Count_bulk_ids_w_1_exceed_32_bits(void);
void New_w_Count_bulk_ids_w_2_exceed_32_bits(void);
void New_w_Count_bulk_init_empty(void);
void New_w_Count_bulk_init_empty_w_entities(void);
void New_w_Count_bulk_init_1_tag(void);
void New_w_Count_bulk_init_1_tag_w_entities(void);
void New_w_Count_bulk_init_2_tags(void);
void New_w_Count_bulk_init_1_component(void);
void New_w_Count_bulk_init_2_components(void);
void New_w_Count_bulk_init_1_component_w_value(void);
void New_w_Count_bulk_init_2_components_w_value(void);
void New_w_Count_bulk_init_2_components_tag_w_value(void);
void New_w_Count_add_after_bulk(void);
void New_w_Count_add_after_bulk_w_component(void);
void New_w_Count_add_after_bulk_w_ctor(void);
void New_w_Count_recycle_1_of_2(void);
void New_w_Count_recycle_1_of_3(void);
void New_w_Count_recycle_2_of_3(void);
void New_w_Count_bulk_init_w_table(void);
void New_w_Count_bulk_init_w_alive_entity(void);
void New_w_Count_bulk_init_w_cmd_in_on_add_hook(void);
void New_w_Count_bulk_init_w_cmd_in_on_add_observer(void);
void New_w_Count_bulk_init_tag_w_data(void);
void New_w_Count_bulk_init_w_table_on_add_observer(void);
void New_w_Count_bulk_init_w_table_sparse(void);
void New_w_Count_bulk_init_w_table_from_table_find_w_with(void);
void New_w_Count_bulk_init_w_data_for_id_not_in_table(void);
void New_w_Count_bulk_new_dont_fragment_tag(void);
void New_w_Count_bulk_init_dont_fragment_component(void);
void New_w_Count_bulk_new_count_0(void);
void New_w_Count_bulk_init_sparse_create_entities_in_on_set_hook(void);
void New_w_Count_bulk_init_dont_fragment_remove_from_next_in_on_set_hook(void);
void New_w_Count_bulk_init_create_entities_in_on_set_hook_w_on_validate_hook(void);
void New_w_Count_bulk_init_w_2_targets_of_exclusive_dont_fragment(void);

// Testsuite 'Add'
void Add_component(void);
void Add_component_again(void);
void Add_2_components(void);
void Add_2_components_again(void);
void Add_2_components_overlap(void);
void Add_component_to_nonempty(void);
void Add_component_to_nonempty_again(void);
void Add_component_to_nonempty_overlap(void);
void Add_tag(void);
void Add_add_entity(void);
void Add_remove_entity(void);
void Add_add_0_entity(void);
void Add_remove_0_entity(void);
void Add_invalid_add_wildcard(void);
void Add_invalid_add_pair_w_wildcard(void);
void Add_invalid_add_pair_w_wildcard_rel(void);
void Add_invalid_add_pair_w_wildcard_obj(void);
void Add_invalid_add_any(void);
void Add_invalid_add_pair_w_any(void);
void Add_invalid_add_pair_w_any_rel(void);
void Add_invalid_add_pair_w_any_obj(void);
void Add_invalid_pair_w_0(void);
void Add_invalid_pair_w_0_rel(void);
void Add_invalid_pair_w_0_obj(void);
void Add_add_random_id(void);
void Add_table_of_added_not_alive_id(void);
void Add_table_of_added_not_alive_pair(void);
void Add_validate_add_on_delete_invalid_target_to_component_in_use(void);
void Add_validate_add_on_delete_target_invalid_target(void);
void Add_validate_add_on_instantiate_invalid_target(void);
void Add_validate_add_type_to_non_component(void);
void Add_validate_add_enum_to_tag_in_use(void);
void Add_validate_add_childof_exceeds_max_depth(void);
void Add_validate_set_member_w_type_not_alive(void);
void Add_validate_set_member_w_type_of_parent(void);
void Add_validate_set_member_w_type_that_contains_parent(void);
void Add_validate_set_type_kind_wo_kind_component(void);
void Add_validate_set_struct_w_member_of_own_type(void);
void Add_validate_set_struct_w_member_wo_type(void);
void Add_validate_set_struct_w_member_wo_name(void);
void Add_validate_set_struct_w_member_type_not_alive(void);
void Add_validate_set_enum_w_underlying_type_not_alive(void);
void Add_validate_add_parent_to_builtin_entity(void);
void Add_validate_add_singleton_to_other_entity(void);

// Testsuite 'Remove'
void Remove_zero(void);
void Remove_1_of_1(void);
void Remove_1_of_2(void);
void Remove_2_of_2(void);
void Remove_2_of_3(void);
void Remove_1_of_1_again(void);
void Remove_2_again(void);
void Remove_2_overlap(void);
void Remove_1_from_empty(void);
void Remove_not_added(void);
void Remove_remove_wildcard(void);
void Remove_remove_some_wildcard_pair(void);
void Remove_remove_all_tgt_wildcard_pair(void);
void Remove_remove_all_rel_wildcard_pair(void);
void Remove_remove_w_on_remove_removing_other(void);
void Remove_remove_w_on_remove_removing_other_w_stage(void);
void Remove_remove_all_dont_fragment_component(void);
void Remove_remove_all_dont_fragment_tag(void);
void Remove_remove_all_dont_fragment_pair(void);
void Remove_remove_all_dont_fragment_component_tgt(void);
void Remove_remove_rel_wildcard_w_dont_fragment_component_tgt(void);
void Remove_validate_remove_component_of_reflected_type(void);

// Testsuite 'GlobalComponentIds'
void GlobalComponentIds_declare(void);
void GlobalComponentIds_declare_w_entity(void);
void GlobalComponentIds_declare_2_world(void);
void GlobalComponentIds_declare_tag(void);
void GlobalComponentIds_declare_tag_w_entity(void);
void GlobalComponentIds_declare_entity(void);
void GlobalComponentIds_reuse_300_component_ids(void);

// Testsuite 'Sparse'
void Sparse_setup(void);
void Sparse_has(void);
void Sparse_has_pair(void);
void Sparse_has_pair_wildcard(void);
void Sparse_owns(void);
void Sparse_owns_pair(void);
void Sparse_owns_pair_wildcard(void);
void Sparse_get(void);
void Sparse_get_wildcard(void);
void Sparse_add_remove(void);
void Sparse_add_remove_tag(void);
void Sparse_add_remove_pair(void);
void Sparse_add_remove_pair_tag(void);
void Sparse_add_remove_twice_w_hooks(void);
void Sparse_add_remove_add(void);
void Sparse_add_remove_add_exclusive(void);
void Sparse_remove_after_add_non_sparse(void);
void Sparse_remove_after_add_non_sparse_pair(void);
void Sparse_remove_pair_wildcard_rel(void);
void Sparse_remove_pair_wildcard_tgt(void);
void Sparse_remove_pair_wildcard_tgt_exclusive(void);
void Sparse_remove_pair_wildcard_tgt_w_observer(void);
void Sparse_remove_pair_wildcard_tgt_exclusive_w_observer(void);
void Sparse_get_mut(void);
void Sparse_ensure(void);
void Sparse_ensure_twice_w_hooks(void);
void Sparse_emplace(void);
void Sparse_emplace_twice_w_hooks(void);
void Sparse_emplace_no_is_new(void);
void Sparse_set(void);
void Sparse_clone(void);
void Sparse_clone_w_value(void);
void Sparse_clone_pair(void);
void Sparse_clone_pair_w_value(void);
void Sparse_clone_tag(void);
void Sparse_clone_tag_w_value(void);
void Sparse_clone_tag_pair(void);
void Sparse_clone_tag_pair_w_value(void);
void Sparse_modified_no_on_set(void);
void Sparse_insert_1(void);
void Sparse_insert_2(void);
void Sparse_get_ref(void);
void Sparse_update_ref(void);
void Sparse_get_recycled(void);
void Sparse_get_mut_recycled(void);
void Sparse_ensure_recycled(void);
void Sparse_emplace_recycled(void);
void Sparse_set_recycled(void);
void Sparse_get_ref_recycled(void);
void Sparse_test_stable_ptr(void);
void Sparse_has_after_remove(void);
void Sparse_has_after_clear(void);
void Sparse_get_after_remove(void);
void Sparse_get_mut_after_remove(void);
void Sparse_has_tag_after_remove(void);
void Sparse_has_tag_after_clear(void);
void Sparse_has_tag_after_delete(void);
void Sparse_sparse_w_hole(void);
void Sparse_record_get(void);
void Sparse_has_inherited(void);
void Sparse_owns_inherited(void);
void Sparse_get_inherited(void);
void Sparse_get_mut_inherited(void);
void Sparse_ensure_inherited(void);
void Sparse_emplace_inherited(void);
void Sparse_override_component(void);
void Sparse_override_component_2_lvls(void);
void Sparse_override_tag(void);
void Sparse_override_pair(void);
void Sparse_has_override_after_delete(void);
void Sparse_has_override_after_clear(void);
void Sparse_dont_override_inherited(void);
void Sparse_delete_w_override_component(void);
void Sparse_delete_w_override_on_remove_isa(void);
void Sparse_auto_override_component(void);
void Sparse_auto_override_component_no_value(void);
void Sparse_manual_override_component(void);
void Sparse_bulk_init(void);
void Sparse_bulk_init_w_non_sparse(void);
void Sparse_ctor_after_emplace(void);
void Sparse_ctor_dtor_after_remove(void);
void Sparse_ctor_dtor_after_clear(void);
void Sparse_ctor_dtor_after_delete(void);
void Sparse_ctor_dtor_after_fini(void);
void Sparse_on_add_remove_after_remove(void);
void Sparse_on_add_remove_after_clear(void);
void Sparse_on_add_remove_after_delete(void);
void Sparse_on_add_remove_after_fini(void);
void Sparse_on_set_after_set(void);
void Sparse_on_set_after_modified(void);
void Sparse_on_set_at_offset(void);
void Sparse_on_set_after_clone(void);
void Sparse_on_set_after_bulk_init(void);
void Sparse_on_add_observer(void);
void Sparse_on_add_observer_tag(void);
void Sparse_on_set_observer_set(void);
void Sparse_on_set_observer_modified(void);
void Sparse_on_set_observer_insert(void);
void Sparse_on_set_observer_w_override(void);
void Sparse_on_set_observer_w_child_override(void);
void Sparse_on_set_observer_w_n_children_override(void);
void Sparse_on_set_observer_w_child_override_parent_hierarchy(void);
void Sparse_on_set_observer_w_n_children_override_parent_hierarchy(void);
void Sparse_on_set_observer_w_child_override_and_on_add_observer(void);
void Sparse_on_remove_observer_remove(void);
void Sparse_on_remove_observer_clear(void);
void Sparse_on_remove_observer_delete(void);
void Sparse_on_remove_observer_fini(void);
void Sparse_on_remove_observer_tag(void);
void Sparse_on_set_after_remove_override(void);
void Sparse_on_add_observer_2_terms(void);
void Sparse_on_set_observer_2_terms(void);
void Sparse_on_remove_observer_2_terms(void);
void Sparse_sparse_relationship(void);
void Sparse_sparse_relationship_second(void);
void Sparse_exclusive_pair(void);
void Sparse_exclusive_pair_w_data(void);
void Sparse_exclusive_pair_w_hooks(void);
void Sparse_exclusive_pair_w_observers(void);
void Sparse_target_1_pair(void);
void Sparse_target_2_pairs(void);
void Sparse_target_exclusive_pair(void);
void Sparse_target_exclusive_pair_after_change(void);
void Sparse_target_exclusive_pair_after_add_same(void);
void Sparse_target_from_base(void);
void Sparse_target_for_base(void);
void Sparse_target_for_self_sparse_component(void);
void Sparse_target_for_base_sparse_component(void);
void Sparse_exclusive_target_from_base(void);
void Sparse_defer_ensure(void);
void Sparse_defer_ensure_w_modified(void);
void Sparse_defer_emplace(void);
void Sparse_defer_emplace_w_modified(void);
void Sparse_defer_set(void);
void Sparse_defer_ensure_existing(void);
void Sparse_defer_ensure_existing_twice(void);
void Sparse_defer_ensure_w_modified_existing(void);
void Sparse_defer_emplace_existing(void);
void Sparse_defer_emplace_w_modified_existing(void);
void Sparse_defer_set_existing(void);
void Sparse_defer_batched_ensure(void);
void Sparse_defer_batched_ensure_w_modified(void);
void Sparse_defer_batched_emplace(void);
void Sparse_defer_batched_emplace_w_modified(void);
void Sparse_defer_batched_set(void);
void Sparse_defer_batched_set_w_fragmenting(void);
void Sparse_defer_batched_ensure_existing(void);
void Sparse_defer_batched_ensure_existing_twice(void);
void Sparse_defer_batched_ensure_w_modified_existing(void);
void Sparse_defer_batched_emplace_existing(void);
void Sparse_defer_batched_emplace_w_modified_existing(void);
void Sparse_defer_batched_set_existing(void);
void Sparse_defer_batched_set_remove(void);
void Sparse_defer_batched_set_remove_existing(void);
void Sparse_defer_batched_add(void);
void Sparse_defer_batched_add_pair(void);
void Sparse_defer_batched_add_exclusive_pair(void);
void Sparse_defer_batched_add_tag(void);
void Sparse_defer_batched_add_pair_tag(void);
void Sparse_defer_batched_add_exclusive_pair_tag(void);
void Sparse_defer_batched_remove(void);
void Sparse_defer_batched_remove_pair(void);
void Sparse_defer_batched_remove_exclusive_pair(void);
void Sparse_defer_batched_remove_tag(void);
void Sparse_defer_batched_remove_pair_tag(void);
void Sparse_defer_batched_remove_exclusive_pair_tag(void);
void Sparse_defer_change_exclusive(void);
void Sparse_defer_add_pair_2_commands(void);
void Sparse_defer_add_pair_exclusive_2_commands(void);
void Sparse_dont_fragment_trait_without_sparse_trait(void);
void Sparse_on_delete_sparse_remove(void);
void Sparse_on_delete_sparse_delete(void);
void Sparse_on_delete_sparse_panic(void);
void Sparse_on_delete_target_sparse_remove(void);
void Sparse_on_delete_target_sparse_delete(void);
void Sparse_component_delete_sparse_multiple_entities(void);
void Sparse_on_delete_target_sparse_panic(void);
void Sparse_delete_relationship(void);
void Sparse_delete_parent_of_relationship(void);
void Sparse_delete_exclusive_relationship(void);
void Sparse_delete_parent_of_exclusive_relationship(void);
void Sparse_add_before_recycle_non_sparse(void);
void Sparse_add_before_recycle_sparse(void);
void Sparse_add_pair_before_recycle_non_sparse_relationship(void);
void Sparse_add_pair_before_recycle_sparse_relationship(void);
void Sparse_add_pair_before_recycle_sparse_target(void);
void Sparse_remove_before_recycle_non_sparse(void);
void Sparse_remove_before_recycle_sparse(void);
void Sparse_remove_pair_before_recycle_non_sparse_relationship(void);
void Sparse_remove_pair_before_recycle_sparse_relationship(void);
void Sparse_remove_pair_before_recycle_sparse_target(void);
void Sparse_recycle_after_delete_table(void);
void Sparse_recycle_pair_after_delete_table(void);
void Sparse_add_sparse_pair_to_recycled(void);
void Sparse_entity_w_sparse_pair_to_child_delete_child(void);
void Sparse_entity_w_sparse_pair_to_child_delete_parent(void);
void Sparse_entity_w_sparse_pair_to_recycled_child_delete_child(void);
void Sparse_entity_w_sparse_pair_to_recycled_child_delete_parent(void);
void Sparse_entity_w_sparse_pair_to_child_delete_child_exclusive(void);
void Sparse_entity_w_sparse_pair_to_child_delete_parent_exclusive(void);
void Sparse_entity_w_sparse_pair_to_recycled_child_delete_child_exclusive(void);
void Sparse_entity_w_sparse_pair_to_recycled_child_delete_parent_exclusive(void);
void Sparse_fini_w_sparse_tgt_in_module(void);
void Sparse_add_not_alive_target(void);
void Sparse_deferred_delete_w_symmetric(void);
void Sparse_query_after_delete(void);
void Sparse_query_after_delete_symmetric(void);
void Sparse_instantiate_prefab_w_component_w_with_sparse(void);
void Sparse_children_for_sparse(void);
void Sparse_children_for_sparse_no_children(void);
void Sparse_children_for_sparse_after_delete_children(void);
void Sparse_on_remove_before_hook_before_dtor(void);
void Sparse_on_remove_before_hook_before_dtor_pair(void);
void Sparse_check_sparse_in_regular_observer(void);
void Sparse_check_sparse_target_in_regular_observer(void);
void Sparse_check_sparse_exclusive_target_in_regular_observer(void);
void Sparse_check_regular_in_sparse_observer(void);
void Sparse_check_regular_target_in_sparse_observer(void);
void Sparse_check_regular_exclusive_target_in_sparse_observer(void);
void Sparse_child_of_component_w_sparse(void);
void Sparse_child_of_component_w_sparse_exclusive(void);
void Sparse_create_entity_in_on_remove(void);
void Sparse_defer_add_two_sparse_w_observer(void);
void Sparse_defer_remove_two_sparse_w_observer(void);
void Sparse_defer_set_batch_two_sparse_w_observer(void);
void Sparse_defer_set_w_sparse_w_observer(void);
void Sparse_defer_ensure_modified_w_sparse_w_observer(void);
void Sparse_defer_remove_override(void);
void Sparse_defer_remove_add_override(void);
void Sparse_defer_remove_override_on_remove_value(void);
void Sparse_defer_remove_set(void);
void Sparse_fini_w_dont_fragment_pair_prefab_exclusive_delete_with(void);
void Sparse_remove_childof_pair_w_dont_fragment_component(void);
void Sparse_remove_zeroes_storage(void);
void Sparse_instantiate_prefab_w_tag_on_add_observer(void);
void Sparse_fini_w_dont_fragment_component_on_prefab_child(void);
void Sparse_fini_w_dont_fragment_inherit_component_on_prefab_child(void);
void Sparse_delete_instance_w_dont_fragment_component_on_prefab_child(void);
void Sparse_fini_w_dont_fragment_component_on_prefab_child_w_up_query(void);
void Sparse_fini_w_dont_fragment_component_w_isa_in_module(void);
void Sparse_fini_w_dont_fragment_inherit_component_w_isa_in_module(void);
void Sparse_fini_w_dont_fragment_component_w_isa_prefab_in_module(void);
void Sparse_add_dont_fragment_tag_w_with_deferred(void);
void Sparse_add_dont_fragment_tag_w_with_dont_fragment(void);
void Sparse_remove_before_add_remove(void);
void Sparse_remove_before_add_remove_other_entity(void);
void Sparse_dont_fragment_tag_w_with_dont_fragment_tag(void);
void Sparse_dont_fragment_tag_w_with_dont_fragment_tag_deferred(void);
void Sparse_dont_fragment_tag_w_with_dont_fragment_tag_chain(void);
void Sparse_dont_fragment_tag_w_with_added_after_use(void);
void Sparse_dont_fragment_pair_w_with_dont_fragment_pair(void);
void Sparse_dont_fragment_tag_w_with_fragmenting_tag(void);
void Sparse_dont_fragment_added_to_tag_w_with_fragmenting_tag(void);
void Sparse_dont_fragment_tag_w_cyclic_with(void);
void Sparse_dont_fragment_pair_w_cyclic_with(void);
void Sparse_dont_fragment_emplace_pair_get_target(void);
void Sparse_dont_fragment_emplace_exclusive_pair(void);
void Sparse_dont_fragment_exclusive_remove_stale_tgt(void);
void Sparse_field_at_no_data_field(void);
void Sparse_instantiate_parent_child_w_inherited(void);
void Sparse_add_remove_in_stage_w_hooks(void);
void Sparse_shrink_after_delete_high_id(void);
void Sparse_set_after_shrink_w_removed(void);

// Testsuite 'NonFragmentingChildOf'
void NonFragmentingChildOf_convert_storage_childof_observer(void);
void NonFragmentingChildOf_convert_storage_keeps_membership(void);
void NonFragmentingChildOf_defer_convert_storage_keeps_membership(void);
void NonFragmentingChildOf_convert_storage_reparents(void);
void NonFragmentingChildOf_defer_convert_storage_reparents(void);
void NonFragmentingChildOf_defer_add_childof_then_set_parent_to_prev_parent(void);
void NonFragmentingChildOf_remove_all_childof_preserves_prefabs(void);
void NonFragmentingChildOf_remove_all_target_preserves_prefabs(void);
void NonFragmentingChildOf_delete_with_childof_preserves_prefabs(void);
void NonFragmentingChildOf_delete_with_target_preserves_prefabs(void);
void NonFragmentingChildOf_remove_all_childof_mixed(void);
void NonFragmentingChildOf_remove_all_target_mixed(void);
void NonFragmentingChildOf_delete_parent_w_child_used_as_tag(void);
void NonFragmentingChildOf_remove_all_parent_w_childof_observer(void);
void NonFragmentingChildOf_child_count_after_delete_parent(void);
void NonFragmentingChildOf_set_parent_no_ordered_children(void);
void NonFragmentingChildOf_add_ordered_children_before_set_parent(void);
void NonFragmentingChildOf_add_ordered_children_after_set_parent(void);
void NonFragmentingChildOf_set_0_parent(void);
void NonFragmentingChildOf_set_parent(void);
void NonFragmentingChildOf_insert_parent(void);
void NonFragmentingChildOf_remove_parent(void);
void NonFragmentingChildOf_clear_child(void);
void NonFragmentingChildOf_delete_child(void);
void NonFragmentingChildOf_delete_named_child_recycle_id(void);
void NonFragmentingChildOf_reparent(void);
void NonFragmentingChildOf_set_parent_2_children(void);
void NonFragmentingChildOf_remove_parent_2_children(void);
void NonFragmentingChildOf_clear_2_children(void);
void NonFragmentingChildOf_delete_2_children(void);
void NonFragmentingChildOf_reparent_2_children(void);
void NonFragmentingChildOf_delete_parent(void);
void NonFragmentingChildOf_delete_parent_2_children(void);
void NonFragmentingChildOf_mixed_childof(void);
void NonFragmentingChildOf_convert_childof_to_parent_appends(void);
void NonFragmentingChildOf_convert_childof_to_parent_other_parent_and_back_appends(void);
void NonFragmentingChildOf_set_same_parent_twice_keeps_order(void);
void NonFragmentingChildOf_add_childof_to_parent_component_appends(void);
void NonFragmentingChildOf_deferred_set_same_parent_keeps_order(void);
void NonFragmentingChildOf_deferred_convert_childof_to_parent_appends(void);
void NonFragmentingChildOf_remove_parent_then_add_childof_appends_last(void);
void NonFragmentingChildOf_reparent_to_other_parent_appends_last(void);
void NonFragmentingChildOf_delete_parent_w_mixed_childof(void);
void NonFragmentingChildOf_delete_nested_parent(void);
void NonFragmentingChildOf_delete_nested_mixed_parent(void);
void NonFragmentingChildOf_remove_ordered_children_trait_w_children(void);
void NonFragmentingChildOf_remove_ordered_children_trait_w_deleted_child(void);
void NonFragmentingChildOf_remove_ordered_children_trait_w_deleted_children(void);
void NonFragmentingChildOf_remove_ordered_children_trait_w_deleted_children_reverse(void);
void NonFragmentingChildOf_clear_parent_w_ordered_children_trait(void);
void NonFragmentingChildOf_get_parent(void);
void NonFragmentingChildOf_get_parent_2(void);
void NonFragmentingChildOf_get_parent_3(void);
void NonFragmentingChildOf_get_parent_4(void);
void NonFragmentingChildOf_get_parent_5(void);
void NonFragmentingChildOf_get_parent_6(void);
void NonFragmentingChildOf_get_target(void);
void NonFragmentingChildOf_table_child_count(void);
void NonFragmentingChildOf_table_child_count_2(void);
void NonFragmentingChildOf_table_child_count_set_parent_after_tag(void);
void NonFragmentingChildOf_table_child_count_after_add(void);
void NonFragmentingChildOf_table_child_count_after_remove(void);
void NonFragmentingChildOf_table_child_count_after_remove_all(void);
void NonFragmentingChildOf_table_child_count_after_clear(void);
void NonFragmentingChildOf_table_child_count_after_delete(void);
void NonFragmentingChildOf_table_child_count_n_children(void);
void NonFragmentingChildOf_table_child_count_n_children_remove_parent(void);
void NonFragmentingChildOf_table_child_count_n_children_delete_children(void);
void NonFragmentingChildOf_table_child_count_n_children_remove_parent_reverse(void);
void NonFragmentingChildOf_table_child_count_n_children_delete_children_reverse(void);
void NonFragmentingChildOf_depth_after_parent_set(void);
void NonFragmentingChildOf_depth_after_nested_parent_set(void);
void NonFragmentingChildOf_depth_after_parent_replace(void);
void NonFragmentingChildOf_depth_after_parent_replace_different_depth(void);
void NonFragmentingChildOf_depth_after_parent_remove(void);
void NonFragmentingChildOf_depth_after_parent_set_parent(void);
void NonFragmentingChildOf_depth_after_parent_remove_parent(void);
void NonFragmentingChildOf_depth_after_parent_remove_other_sibling_parent(void);
void NonFragmentingChildOf_depth_after_parent_set_parent_sibling_traversable_no_children(void);
void NonFragmentingChildOf_depth_after_parent_reparent(void);
void NonFragmentingChildOf_depth_after_parent_reparent_different_depth(void);
void NonFragmentingChildOf_depth_after_parent_set_parent_nested(void);
void NonFragmentingChildOf_depth_after_parent_remove_parent_nested(void);
void NonFragmentingChildOf_depth_after_parent_reparent_nested(void);
void NonFragmentingChildOf_depth_after_parent_reparent_different_depth_nested(void);
void NonFragmentingChildOf_defer_delete_parent_and_base(void);
void NonFragmentingChildOf_defer_delete_parent_and_tag(void);
void NonFragmentingChildOf_target_for(void);
void NonFragmentingChildOf_target_for_twice(void);
void NonFragmentingChildOf_search(void);
void NonFragmentingChildOf_search_twice(void);
void NonFragmentingChildOf_target_for_2_lvls_parent(void);
void NonFragmentingChildOf_target_for_2_lvls_childof(void);
void NonFragmentingChildOf_target_for_3_lvls_childof_childof(void);
void NonFragmentingChildOf_target_for_3_lvls_childof_parent(void);
void NonFragmentingChildOf_target_for_3_lvls_parent_childof(void);
void NonFragmentingChildOf_target_for_3_lvls_parent_parent(void);
void NonFragmentingChildOf_target_for_2_lvls_parent_parent(void);
void NonFragmentingChildOf_target_for_self_parent(void);
void NonFragmentingChildOf_target_for_inherited(void);
void NonFragmentingChildOf_target_for_2_lvls_parent_inherited(void);
void NonFragmentingChildOf_target_for_2_lvls_childof_inherited(void);
void NonFragmentingChildOf_target_for_3_lvls_childof_childof_inherited(void);
void NonFragmentingChildOf_target_for_3_lvls_childof_parent_inherited(void);
void NonFragmentingChildOf_target_for_3_lvls_parent_childof_inherited(void);
void NonFragmentingChildOf_target_for_3_lvls_parent_parent_inherited(void);
void NonFragmentingChildOf_target_for_wildcard(void);
void NonFragmentingChildOf_target_for_wildcard_2_lvls_parent(void);
void NonFragmentingChildOf_target_for_wildcard_2_lvls_childof(void);
void NonFragmentingChildOf_target_for_wildcard_3_lvls_childof_childof(void);
void NonFragmentingChildOf_target_for_wildcard_3_lvls_childof_parent(void);
void NonFragmentingChildOf_target_for_wildcard_3_lvls_parent_childof(void);
void NonFragmentingChildOf_target_for_wildcard_3_lvls_parent_parent(void);
void NonFragmentingChildOf_parent_has_traversable_flag(void);
void NonFragmentingChildOf_get_2_ordered_children(void);
void NonFragmentingChildOf_get_2_ordered_children_mixed(void);
void NonFragmentingChildOf_get_2_ordered_children_mixed_2(void);
void NonFragmentingChildOf_3_levels_2_children(void);
void NonFragmentingChildOf_3_levels_2_children_cleanup_order_after_delete(void);
void NonFragmentingChildOf_3_levels_2_children_cleanup_order_after_fini(void);
void NonFragmentingChildOf_named_children_same_table_w_same_name(void);
void NonFragmentingChildOf_add_parent_to_entity_w_component(void);
void NonFragmentingChildOf_add_parent_to_prefab(void);
void NonFragmentingChildOf_add_parent_to_prefab_after_add_parent(void);
void NonFragmentingChildOf_reparent_to_prefab(void);
void NonFragmentingChildOf_lookup(void);
void NonFragmentingChildOf_lookup_2_lvls(void);
void NonFragmentingChildOf_lookup_from(void);
void NonFragmentingChildOf_lookup_from_2_lvls(void);
void NonFragmentingChildOf_lookup_after_reparent(void);
void NonFragmentingChildOf_lookup_after_reparent_second_child(void);
void NonFragmentingChildOf_lookup_after_remove_parent(void);
void NonFragmentingChildOf_lookup_after_clear(void);
void NonFragmentingChildOf_lookup_after_delete(void);
void NonFragmentingChildOf_set_name_after_create(void);
void NonFragmentingChildOf_deep_hierarchy(void);
void NonFragmentingChildOf_create_delete_mixed_tree(void);
void NonFragmentingChildOf_create_delete_tree_w_tgt_of_other_rel_1(void);
void NonFragmentingChildOf_create_delete_tree_w_tgt_of_other_rel_2(void);
void NonFragmentingChildOf_create_delete_tree_w_tgt_of_other_rel_3(void);
void NonFragmentingChildOf_create_delete_tree_w_tgt_of_other_rel_4(void);
void NonFragmentingChildOf_prefab_child_has_prefab_w_insert(void);
void NonFragmentingChildOf_prefab_child_has_prefab_w_new_child(void);
void NonFragmentingChildOf_prefab_child_has_prefab_w_set(void);
void NonFragmentingChildOf_prefab_child_nested_has_prefab_w_insert(void);
void NonFragmentingChildOf_prefab_child_nested_has_prefab_w_new_child(void);
void NonFragmentingChildOf_prefab_child_nested_has_prefab_w_set(void);
void NonFragmentingChildOf_prefab_variant_w_children(void);
void NonFragmentingChildOf_prefab_variant_w_nested_children(void);
void NonFragmentingChildOf_instantiate_tree_1_child(void);
void NonFragmentingChildOf_instantiate_tree_2_children(void);
void NonFragmentingChildOf_instantiate_tree_3_children(void);
void NonFragmentingChildOf_instantiate_tree_w_on_set_up_childof_observer_crash(void);
void NonFragmentingChildOf_instantiate_tree_w_on_add_childof_observer(void);
void NonFragmentingChildOf_instantiate_w_dont_inherit(void);
void NonFragmentingChildOf_instantiate_w_inherit(void);
void NonFragmentingChildOf_instantiate_w_inherit_on_set_hook(void);
void NonFragmentingChildOf_instantiate_w_override_on_set_hook(void);
void NonFragmentingChildOf_instantiate_w_auto_override(void);
void NonFragmentingChildOf_instantiate_w_isa(void);
void NonFragmentingChildOf_instantiate_tree_twice(void);
void NonFragmentingChildOf_instantiate_tree_twice_different_table(void);
void NonFragmentingChildOf_instantiate_tree_after_add_to_prefab_child(void);
void NonFragmentingChildOf_instantiate_tree_after_remove_from_prefab_child(void);
void NonFragmentingChildOf_instantiate_tree_after_add_to_nested_prefab_child(void);
void NonFragmentingChildOf_instantiate_tree_w_recycled_component_id(void);
void NonFragmentingChildOf_instantiate_childof_tree_w_recycled_dont_inherit_id(void);
void NonFragmentingChildOf_instantiate_tree_at_depth_1_w_parent(void);
void NonFragmentingChildOf_instantiate_tree_at_depth_2_w_parent(void);
void NonFragmentingChildOf_instantiate_tree_at_depth_n_w_parent(void);
void NonFragmentingChildOf_instantiate_tree_at_depth_1_w_childof(void);
void NonFragmentingChildOf_instantiate_tree_at_depth_2_w_childof(void);
void NonFragmentingChildOf_instantiate_tree_at_depth_n_w_childof(void);
void NonFragmentingChildOf_delete_parent_of_instantiated_tree_w_childof(void);
void NonFragmentingChildOf_reparent_instantiated_tree_w_parent(void);
void NonFragmentingChildOf_reparent_instantiated_tree_w_childof(void);
void NonFragmentingChildOf_instantiate_instance_after_remove_all_tag(void);
void NonFragmentingChildOf_instantiate_instance_after_delete_with_tag(void);
void NonFragmentingChildOf_instantiate_instance_after_shrink(void);
void NonFragmentingChildOf_instantiate_instance_after_delete_empty_tables(void);
void NonFragmentingChildOf_get_instance_child_from_prefab(void);
void NonFragmentingChildOf_get_instance_child_from_prefab_variant(void);
void NonFragmentingChildOf_named_prefab_hierarchy(void);
void NonFragmentingChildOf_named_prefab_variant_hierarchy(void);
void NonFragmentingChildOf_named_prefab_hierarchy_new_w_parent(void);
void NonFragmentingChildOf_named_prefab_variant_hierarchy_new_w_parent(void);
void NonFragmentingChildOf_delete_with_parent(void);
void NonFragmentingChildOf_delete_with_parent_nested(void);
void NonFragmentingChildOf_delete_with_parent_nested_2(void);
void NonFragmentingChildOf_delete_with_parent_nested_3(void);
void NonFragmentingChildOf_delete_with_target_empty_record_reparent(void);
void NonFragmentingChildOf_delete_with_parent_w_up_observer(void);
void NonFragmentingChildOf_delete_with_parent_nested_w_up_observer(void);
void NonFragmentingChildOf_fini_nested_w_up_observer_delete_targets(void);
void NonFragmentingChildOf_fini_stale_up_observer_after_delete_with(void);
void NonFragmentingChildOf_delete_with_parent_mixed_nested_w_up_observer(void);
void NonFragmentingChildOf_delete_with_observer_iterates_children(void);
void NonFragmentingChildOf_delete_with_observer_iterates_siblings(void);
void NonFragmentingChildOf_delete_tree_1(void);
void NonFragmentingChildOf_delete_tree_2(void);
void NonFragmentingChildOf_delete_tree_3(void);
void NonFragmentingChildOf_delete_tree_4(void);
void NonFragmentingChildOf_delete_tree_5(void);
void NonFragmentingChildOf_delete_tree_6(void);
void NonFragmentingChildOf_delete_tree_7(void);
void NonFragmentingChildOf_add_parent_to_childof_child(void);
void NonFragmentingChildOf_add_childof_to_parent_child(void);
void NonFragmentingChildOf_add_parent_to_childof_child_same_parent(void);
void NonFragmentingChildOf_add_childof_to_parent_child_same_parent(void);
void NonFragmentingChildOf_new_w_parent_w_same_name_twice(void);
void NonFragmentingChildOf_new_w_parent_named_after_delete(void);
void NonFragmentingChildOf_defer_new_w_parent(void);
void NonFragmentingChildOf_defer_new_w_parent_w_name(void);
void NonFragmentingChildOf_defer_new_w_parent_w_same_name_twice(void);
void NonFragmentingChildOf_new_w_parent_from_stage(void);
void NonFragmentingChildOf_new_w_parent_w_name_from_stage(void);
void NonFragmentingChildOf_new_w_parent_childof_on_add_observer(void);
void NonFragmentingChildOf_new_w_parent_childof_up_observer(void);
void NonFragmentingChildOf_new_w_parent_readonly_new_table(void);
void NonFragmentingChildOf_new_w_parent_w_name_readonly_new_table(void);
void NonFragmentingChildOf_delete_named_child_not_last_row(void);
void NonFragmentingChildOf_delete_parent_w_named_children(void);
void NonFragmentingChildOf_fini_w_named_children(void);
void NonFragmentingChildOf_delete_parents_w_named_children(void);
void NonFragmentingChildOf_prefab_instance_w_dont_fragment_tag(void);
void NonFragmentingChildOf_prefab_instance_w_dont_fragment_component(void);
void NonFragmentingChildOf_prefab_instance_w_inherit_dont_fragment_component(void);
void NonFragmentingChildOf_instantiate_recycled_prefab(void);
void NonFragmentingChildOf_defer_set_parent_batched(void);
void NonFragmentingChildOf_defer_new_w_parent_batched(void);
void NonFragmentingChildOf_defer_set_after_remove_instance(void);
void NonFragmentingChildOf_delete_parent_w_n_children_after_delete_1_child(void);
void NonFragmentingChildOf_prefab_1_child_offset_id(void);
void NonFragmentingChildOf_prefab_2_children_offset_id(void);
void NonFragmentingChildOf_prefab_3_children_offset_id(void);
void NonFragmentingChildOf_prefab_2_children_2_types_offset_id(void);
void NonFragmentingChildOf_prefab_3_children_3_types_offset_id(void);
void NonFragmentingChildOf_prefab_2_children_2_types_reverse_offset_id(void);
void NonFragmentingChildOf_prefab_3_children_3_types_reverse_offset_id(void);
void NonFragmentingChildOf_prefab_2_lvl_nested_children_offset_id(void);
void NonFragmentingChildOf_prefab_3_lvl_nested_children_offset_id(void);
void NonFragmentingChildOf_prefab_recycled_children_offset_id(void);
void NonFragmentingChildOf_prefab_recycled_instance_offset_id(void);
void NonFragmentingChildOf_prefab_children_recycled_offset_id(void);
void NonFragmentingChildOf_prefab_recycled_children_recycled_offset_id(void);
void NonFragmentingChildOf_prefab_recycled_children_recycled_offset_id_different_generation(void);
void NonFragmentingChildOf_prefab_1_child_offset_id_occupied(void);
void NonFragmentingChildOf_prefab_1_child_offset_id_recycled_occupied(void);
void NonFragmentingChildOf_prefab_child_offset_w_smaller_child_id(void);
void NonFragmentingChildOf_prefab_ordered_children_1_child_offset_id(void);
void NonFragmentingChildOf_prefab_ordered_children_2_children_offset_id(void);
void NonFragmentingChildOf_prefab_ordered_children_3_children_offset_id(void);
void NonFragmentingChildOf_prefab_ordered_children_2_children_2_types_offset_id(void);
void NonFragmentingChildOf_prefab_ordered_children_3_children_3_types_offset_id(void);
void NonFragmentingChildOf_prefab_ordered_children_2_children_2_types_reverse_offset_id(void);
void NonFragmentingChildOf_prefab_ordered_children_3_children_3_types_reverse_offset_id(void);
void NonFragmentingChildOf_prefab_ordered_children_2_lvl_nested_children_offset_id(void);
void NonFragmentingChildOf_prefab_ordered_children_3_lvl_nested_children_offset_id(void);
void NonFragmentingChildOf_prefab_ordered_children_recycled_children_offset_id(void);
void NonFragmentingChildOf_prefab_ordered_children_recycled_instance_offset_id(void);
void NonFragmentingChildOf_prefab_ordered_children_children_recycled_offset_id(void);
void NonFragmentingChildOf_prefab_ordered_children_recycled_children_recycled_offset_id(void);
void NonFragmentingChildOf_prefab_ordered_children_recycled_children_recycled_offset_id_different_generation(void);
void NonFragmentingChildOf_prefab_ordered_children_1_child_offset_id_occupied(void);
void NonFragmentingChildOf_prefab_ordered_children_1_child_offset_id_recycled_occupied(void);
void NonFragmentingChildOf_prefab_ordered_children_child_offset_w_smaller_child_id(void);
void NonFragmentingChildOf_prefab_children_w_gap_id(void);
void NonFragmentingChildOf_defer_set_parent_to_deleted(void);
void NonFragmentingChildOf_defer_set_parent_to_deleted_batched(void);
void NonFragmentingChildOf_defer_set_parent_to_deleted_w_on_remove(void);
void NonFragmentingChildOf_defer_set_parent_to_deleted_batched_w_on_remove(void);
void NonFragmentingChildOf_defer_set_existing_parent_to_deleted(void);
void NonFragmentingChildOf_defer_set_existing_parent_to_deleted_batched(void);
void NonFragmentingChildOf_defer_reparent_to_deleted_parent_two_stages(void);
void NonFragmentingChildOf_defer_reparent_to_deleted_parent_two_stages_batched(void);
void NonFragmentingChildOf_defer_reparent_named_child_to_deleted_parent_two_stages(void);
void NonFragmentingChildOf_defer_remove_set_parent_different_stages(void);
void NonFragmentingChildOf_defer_remove_set_parent_different_stages_batched(void);
void NonFragmentingChildOf_defer_remove_set_parent_different_stages_w_observer(void);
void NonFragmentingChildOf_defer_reparent_to_deleted_parent(void);
void NonFragmentingChildOf_defer_set_remove_set_parent_cycle(void);
void NonFragmentingChildOf_delete_mixed_tree_1(void);
void NonFragmentingChildOf_delete_mixed_tree_2(void);
void NonFragmentingChildOf_delete_mixed_tree_3(void);
void NonFragmentingChildOf_delete_mixed_tree_4(void);
void NonFragmentingChildOf_delete_mixed_tree_5(void);
void NonFragmentingChildOf_add_prefab_tag_after_hierarchy_creation(void);
void NonFragmentingChildOf_defer_add_prefab_tag_after_hierarchy_creation(void);
void NonFragmentingChildOf_add_prefab_tag_after_hierarchy_creation_2(void);
void NonFragmentingChildOf_defer_add_prefab_tag_after_hierarchy_creation_2(void);
void NonFragmentingChildOf_defer_set_parent_and_remove_tag(void);
void NonFragmentingChildOf_defer_set_parent_to_deleted_entity(void);
void NonFragmentingChildOf_defer_reparent_to_deleted_entity_w_sparse(void);
void NonFragmentingChildOf_set_parent_to_deleted_entity_w_ordered_child(void);
void NonFragmentingChildOf_delete_component_of_prefab_child(void);
void NonFragmentingChildOf_fini_delete_component_of_prefab_child(void);
void NonFragmentingChildOf_delete_pair_of_prefab_child(void);
void NonFragmentingChildOf_fini_delete_pair_of_prefab_child(void);
void NonFragmentingChildOf_fini_w_mixed_childof_different_parents(void);
void NonFragmentingChildOf_fini_w_ordered_child_w_up_traversable(void);
void NonFragmentingChildOf_defer_reparent_mixed_childof(void);
void NonFragmentingChildOf_prefab_parent_w_mixed_childof(void);
void NonFragmentingChildOf_instantiate_tree_after_add_child(void);
void NonFragmentingChildOf_set_parent_w_childof_observer_and_wildcard_event_observer(void);
void NonFragmentingChildOf_prefab_get_target_after_delete_instance_child(void);
void NonFragmentingChildOf_defer_remove_add_batched_w_sibling_in_table(void);
void NonFragmentingChildOf_instantiate_tree_after_rename_child(void);
void NonFragmentingChildOf_fini_w_instantiated_prefab_non_fragmenting_child(void);
void NonFragmentingChildOf_delete_instantiated_prefab_non_fragmenting_child(void);
void NonFragmentingChildOf_delete_instanced_prefab_non_fragmenting_child(void);
void NonFragmentingChildOf_delete_instanced_nested_prefab_non_fragmenting_child(void);
void NonFragmentingChildOf_delete_nested_prefab_after_delete_instance_and_shrink(void);
void NonFragmentingChildOf_convert_childof_to_parent(void);
void NonFragmentingChildOf_convert_childof_to_parent_3_children(void);
void NonFragmentingChildOf_convert_childof_to_parent_3_children_remove_childof_first(void);
void NonFragmentingChildOf_convert_childof_to_parent_3_children_w_ordered_children(void);
void NonFragmentingChildOf_convert_childof_to_parent_nested(void);
void NonFragmentingChildOf_convert_childof_to_parent_w_named_children(void);
void NonFragmentingChildOf_remove_childof_after_convert_sibling(void);
void NonFragmentingChildOf_up_not_observer_defer_remove_add_batched(void);
void NonFragmentingChildOf_multi_term_up_observer_visits_all_siblings(void);
void NonFragmentingChildOf_multi_term_up_observer_propagates_to_subtree(void);
void NonFragmentingChildOf_instantiate_prefab_child_w_nested_children(void);
void NonFragmentingChildOf_delete_root_of_instantiated_prefab_child_w_nested_children(void);
void NonFragmentingChildOf_delete_root_of_prefab_child_w_mixed_children_and_other_targets(void);
void NonFragmentingChildOf_delete_root_of_child_w_mixed_children_and_other_targets_cleanup_order(void);
void NonFragmentingChildOf_delete_target_of_children_w_different_parents_childof_observer(void);
void NonFragmentingChildOf_delete_parent_w_observer_deleting_sibling(void);
void NonFragmentingChildOf_delete_parent_w_observer_reparenting_sibling(void);
void NonFragmentingChildOf_delete_parent_used_as_target_w_observer_deleting_sibling(void);
void NonFragmentingChildOf_delete_parent_used_as_target_w_observer_reparenting_sibling(void);
void NonFragmentingChildOf_delete_mixed_hierarchy_w_on_remove_up_observer(void);
void NonFragmentingChildOf_delete_root_w_parent_table_cleared_before_children(void);
void NonFragmentingChildOf_delete_root_w_ordered_parent_table_cleared_before_children(void);
void NonFragmentingChildOf_instantiate_children_copy(void);
void NonFragmentingChildOf_instantiate_children_copy_w_inherited_component(void);
void NonFragmentingChildOf_instantiate_children_copy_w_sparse(void);
void NonFragmentingChildOf_instantiate_children_copy_w_isa(void);
void NonFragmentingChildOf_instantiate_children_copy_w_on_set(void);
void NonFragmentingChildOf_instantiate_children_copy_nested(void);
void NonFragmentingChildOf_instantiate_children_copy_nested_inherit(void);
void NonFragmentingChildOf_instantiate_children_copy_prefab_variant(void);
void NonFragmentingChildOf_instantiate_children_inherit(void);
void NonFragmentingChildOf_instantiate_children_dont_inherit(void);
void NonFragmentingChildOf_instantiate_children_dont_inherit_nested(void);
void NonFragmentingChildOf_delete_parent_after_remove_all_wildcard_target(void);
void NonFragmentingChildOf_on_remove_add_isa_to_deleted_parent(void);
void NonFragmentingChildOf_on_remove_add_isa_to_deleted_parent_w_stage(void);
void NonFragmentingChildOf_prefab_get_target_after_delete_instance_children(void);
void NonFragmentingChildOf_id_creates_cycle_parent(void);
void NonFragmentingChildOf_cached_childof_term_match_new_parent_table(void);
void NonFragmentingChildOf_cached_childof_term_delete_parent_table(void);
void NonFragmentingChildOf_delete_parent_w_childof_grandchild_cleanup_order(void);
void NonFragmentingChildOf_delete_parent_w_mixed_children_w_childof_grandchild_cleanup_order(void);
void NonFragmentingChildOf_validate_children_of_instantiated_prefab(void);
void NonFragmentingChildOf_validate_children_of_instantiated_prefab_child(void);
void NonFragmentingChildOf_validate_children_of_prefab_w_owner(void);
void NonFragmentingChildOf_prefab_get_target_after_delete_prefab_child_before_instantiate(void);
void NonFragmentingChildOf_delete_tree_w_on_delete_target_pairs_to_child(void);
void NonFragmentingChildOf_delete_with_pair_to_child_of_matched_entity(void);
void NonFragmentingChildOf_delete_after_new_w_parent_in_on_remove(void);
void NonFragmentingChildOf_bulk_init_w_parent_value(void);
void NonFragmentingChildOf_clone_child_w_value(void);
void NonFragmentingChildOf_clone_prefab_w_child_after_instantiate(void);
void NonFragmentingChildOf_prefab_get_target_w_childof_child_before_parent_child(void);
void NonFragmentingChildOf_fini_child_of_entity_w_parent_component_wo_value(void);

// Testsuite 'Hierarchies'
void Hierarchies_setup(void);
void Hierarchies_empty_scope(void);
void Hierarchies_get_parent(void);
void Hierarchies_get_parent_from_nested(void);
void Hierarchies_get_parent_from_nested_2(void);
void Hierarchies_get_target_negative_index(void);
void Hierarchies_get_object_from_0(void);
void Hierarchies_tree_iter_empty(void);
void Hierarchies_tree_iter_1_table(void);
void Hierarchies_tree_iter_2_tables(void);
void Hierarchies_tree_iter_parent_0(void);
void Hierarchies_tree_iter_parent_wildcard(void);
void Hierarchies_tree_iter_parent_any(void);
void Hierarchies_path_depth_0(void);
void Hierarchies_path_depth_1(void);
void Hierarchies_path_depth_2(void);
void Hierarchies_path_core(void);
void Hierarchies_path_core_w_prefix(void);
void Hierarchies_path_core_w_empty_prefix(void);
void Hierarchies_path_this_w_empty_prefix(void);
void Hierarchies_path_wildcard_w_empty_prefix(void);
void Hierarchies_path_any_w_empty_prefix(void);
void Hierarchies_path_w_buf(void);
void Hierarchies_rel_path_from_root(void);
void Hierarchies_rel_path_from_self(void);
void Hierarchies_rel_path_depth_1(void);
void Hierarchies_rel_path_depth_2(void);
void Hierarchies_rel_path_no_match(void);
void Hierarchies_path_custom_sep(void);
void Hierarchies_path_custom_prefix(void);
void Hierarchies_path_prefix_rel_match(void);
void Hierarchies_path_prefix_rel_no_match(void);
void Hierarchies_path_escaped_sep(void);
void Hierarchies_path_escaped_two_sep(void);
void Hierarchies_path_escaped_two_consecutive_sep(void);
void Hierarchies_path_escaped_sep_at_begin(void);
void Hierarchies_path_escaped_sep_at_end(void);
void Hierarchies_path_escaped_sep_w_parent(void);
void Hierarchies_path_only_escaped_sep(void);
void Hierarchies_path_only_escaped_sep_w_parent(void);
void Hierarchies_path_only_escaped_two_sep(void);
void Hierarchies_path_only_escaped_two_sep_w_parent(void);
void Hierarchies_fullpath_for_core(void);
void Hierarchies_path_w_number(void);
void Hierarchies_path_w_entity_id(void);
void Hierarchies_recreated_parent_w_named_children(void);
void Hierarchies_lookup_depth_0(void);
void Hierarchies_lookup_depth_1(void);
void Hierarchies_lookup_depth_2(void);
void Hierarchies_lookup_rel_0(void);
void Hierarchies_lookup_rel_1(void);
void Hierarchies_lookup_rel_2(void);
void Hierarchies_lookup_custom_sep(void);
void Hierarchies_lookup_custom_prefix(void);
void Hierarchies_lookup_custom_prefix_from_root(void);
void Hierarchies_lookup_self(void);
void Hierarchies_lookup_in_parent_from_scope(void);
void Hierarchies_lookup_in_root_from_scope(void);
void Hierarchies_lookup_number(void);
void Hierarchies_lookup_entity_id(void);
void Hierarchies_delete_children(void);
void Hierarchies_scope_set(void);
void Hierarchies_scope_set_again(void);
void Hierarchies_scope_set_w_lookup(void);
void Hierarchies_scope_component(void);
void Hierarchies_scope_component_no_macro(void);
void Hierarchies_new_from_path_depth_0(void);
void Hierarchies_new_from_path_depth_1(void);
void Hierarchies_new_from_path_depth_2(void);
void Hierarchies_new_from_path_existing_depth_0(void);
void Hierarchies_new_from_path_existing_depth_1(void);
void Hierarchies_new_from_path_existing_depth_2(void);
void Hierarchies_new_from_path_w_wildcard_id_parent(void);
void Hierarchies_new_from_path_w_any_id_parent(void);
void Hierarchies_add_path_w_any_id_parent(void);
void Hierarchies_add_path_depth_0(void);
void Hierarchies_add_path_depth_1(void);
void Hierarchies_add_path_depth_2(void);
void Hierarchies_add_path_existing_depth_0(void);
void Hierarchies_add_path_existing_depth_1(void);
void Hierarchies_add_path_existing_depth_2(void);
void Hierarchies_add_path_existing_intermediate(void);
void Hierarchies_add_path_existing_three_entities(void);
void Hierarchies_add_path_existing_renames_entity(void);
void Hierarchies_add_path_existing_in_different_scopes(void);
void Hierarchies_add_path_existing_returns_user_entity(void);
void Hierarchies_add_path_existing_via_entity_init(void);
void Hierarchies_add_path_from_scope(void);
void Hierarchies_add_path_from_scope_new_entity(void);
void Hierarchies_add_root_path_to_child(void);
void Hierarchies_add_parent_path_from_root_to_child(void);
void Hierarchies_delete_child(void);
void Hierarchies_delete_2_children(void);
void Hierarchies_delete_2_children_different_type(void);
void Hierarchies_delete_tree_2_levels(void);
void Hierarchies_delete_tree_3_levels(void);
void Hierarchies_delete_tree_empty_table(void);
void Hierarchies_delete_tree_recreate(void);
void Hierarchies_delete_tree_w_onremove(void);
void Hierarchies_delete_tree_w_dtor(void);
void Hierarchies_get_child_count(void);
void Hierarchies_get_child_count_2_tables(void);
void Hierarchies_get_child_count_no_children(void);
void Hierarchies_scope_iter_after_delete_tree(void);
void Hierarchies_add_child_after_delete_tree(void);
void Hierarchies_add_child_to_recycled_parent(void);
void Hierarchies_get_type_after_recycled_parent_add(void);
void Hierarchies_long_name_depth_0(void);
void Hierarchies_long_name_depth_1(void);
void Hierarchies_long_name_depth_2(void);
void Hierarchies_ensure_1_parent_after_adding_2(void);
void Hierarchies_ensure_child_alive_after_deleting_prev_parent(void);
void Hierarchies_lookup_after_root_to_parent_move(void);
void Hierarchies_lookup_after_parent_to_root_move(void);
void Hierarchies_lookup_after_parent_to_parent_move(void);
void Hierarchies_lookup_after_clear_from_root(void);
void Hierarchies_lookup_after_clear_from_parent(void);
void Hierarchies_lookup_after_delete_from_root(void);
void Hierarchies_lookup_after_delete_from_parent(void);
void Hierarchies_defer_batch_remove_name_w_add_childof(void);
void Hierarchies_defer_batch_remove_childof_w_add_name(void);
void Hierarchies_defer_batch_remove_add_childof_same_pair_named(void);
void Hierarchies_add_path_w_sep_null_path(void);
void Hierarchies_add_parent_wo_value_add_component(void);
void Hierarchies_get_parent_parent_wo_value(void);

// Testsuite 'OrderedChildren'
void OrderedChildren_iter_no_children(void);
void OrderedChildren_children_1_table(void);
void OrderedChildren_children_2_tables(void);
void OrderedChildren_children_1_table_delete(void);
void OrderedChildren_children_1_table_clear(void);
void OrderedChildren_children_1_table_remove_parent(void);
void OrderedChildren_children_1_table_remove_wildcard(void);
void OrderedChildren_children_1_table_reparent(void);
void OrderedChildren_children_1_table_reparent_ordered(void);
void OrderedChildren_children_2_tables_delete(void);
void OrderedChildren_children_2_tables_clear(void);
void OrderedChildren_children_2_tables_remove_parent(void);
void OrderedChildren_children_2_tables_remove_wildcard(void);
void OrderedChildren_children_2_tables_reparent(void);
void OrderedChildren_children_2_tables_reparent_ordered(void);
void OrderedChildren_delete_parent(void);
void OrderedChildren_delete_with_parent(void);
void OrderedChildren_delete_with_tag_all_children(void);
void OrderedChildren_delete_with_tag_some_children(void);
void OrderedChildren_add_remove_ordered_children_after_in_use(void);
void OrderedChildren_add_remove_ordered_children_no_children(void);
void OrderedChildren_add_child_after_late_ordered_children(void);
void OrderedChildren_change_order_no_children(void);
void OrderedChildren_change_order_mismatching_child_count(void);
void OrderedChildren_change_order_mismatching_child_id(void);
void OrderedChildren_change_order_double_child_id(void);
void OrderedChildren_change_order_null_children_nonzero_count(void);
void OrderedChildren_change_order_not_null_children_zero_count(void);
void OrderedChildren_change_order_on_parent_without_ordered_children(void);
void OrderedChildren_change_order(void);
void OrderedChildren_ordered_children_w_name(void);
void OrderedChildren_get_ordered_children_empty(void);
void OrderedChildren_get_ordered_children_invalid(void);
void OrderedChildren_get_ordered_children(void);
void OrderedChildren_get_ordered_children_from_stage(void);
void OrderedChildren_get_ordered_children_from_prefab_instance_no_children(void);
void OrderedChildren_get_ordered_children_from_prefab_instance_3_children(void);
void OrderedChildren_get_ordered_children_from_prefab_instance_3_children_different_table(void);
void OrderedChildren_get_ordered_children_from_prefab_instance_nested_children(void);
void OrderedChildren_prefab_w_nested_ordered_children(void);
void OrderedChildren_prefab_w_nested_ordered_children_2(void);
void OrderedChildren_prefab_get_target_after_reorder(void);
void OrderedChildren_prefab_get_target_reorder_before_instantiate(void);
void OrderedChildren_recreate_named_child(void);
void OrderedChildren_lookup_after_move_to_root(void);
void OrderedChildren_lookup_after_clear(void);
void OrderedChildren_bulk_create_ordered_children(void);
void OrderedChildren_get_ordered_children_from_prefab_instance_nested_children(void);
void OrderedChildren_ordered_children_parent_is_traversable(void);
void OrderedChildren_clone_child_get_ordered_children(void);
void OrderedChildren_clone_child_remove_parent(void);
void OrderedChildren_clone_child_delete_clone(void);
void OrderedChildren_clone_child_delete_parent(void);
void OrderedChildren_clone_child_fini(void);
void OrderedChildren_clone_child_w_parent_component_sibling_remove_parent(void);
void OrderedChildren_add_ordered_children_after_prefab_w_children(void);
void OrderedChildren_defer_reparent_then_remove_childof(void);
void OrderedChildren_defer_set_parent_after_remove_parent_order(void);
void OrderedChildren_defer_set_parent_after_add_childof_order(void);
void OrderedChildren_set_child_order_from_stage(void);
void OrderedChildren_new_w_table(void);

// Testsuite 'Has'
void Has_1_of_1(void);
void Has_1_of_2(void);
void Has_1_of_empty(void);
void Has_has_in_progress(void);
void Has_has_of_zero(void);
void Has_owns(void);
void Has_owns_wildcard(void);
void Has_owns_wildcard_pair(void);
void Has_has_entity(void);
void Has_has_entity_0(void);
void Has_has_entity_0_component(void);
void Has_has_entity_owned(void);
void Has_has_entity_owned_0(void);
void Has_has_entity_owned_0_component(void);
void Has_has_wildcard(void);
void Has_has_wildcard_pair(void);
void Has_has_childof_w_parent(void);
void Has_has_childof_wildcard_w_parent(void);
void Has_owns_childof_w_parent(void);
void Has_owns_childof_wildcard_w_parent(void);
void Has_has_rel_wildcard_w_dont_fragment_component_tgt(void);
void Has_shares_id(void);
void Has_shares_id_not_shared(void);
void Has_shares_pair(void);
void Has_shares_pair_not_shared(void);
void Has_shares(void);
void Has_shares_not_shared(void);

// Testsuite 'Count'
void Count_count_empty(void);
void Count_count_w_entity_0(void);
void Count_count_1_component(void);
void Count_count_disabled(void);
void Count_count_prefab(void);
void Count_count_sparse_pair_rel_wildcard(void);
void Count_count_dont_fragment_component(void);
void Count_count_dont_fragment_pair_rel_wildcard(void);
void Count_count_rel_wildcard_w_dont_fragment_component_tgt(void);
void Count_count_childof_w_parent_component(void);
void Count_count_childof_wildcard_w_parent_component(void);

// Testsuite 'Get_component'
void Get_component_setup(void);
void Get_component_get_inherited_tag_w_isa(void);
void Get_component_get_1_from_1(void);
void Get_component_get_1_from_2(void);
void Get_component_get_2_from_2(void);
void Get_component_get_2_from_3(void);
void Get_component_get_1_from_2_in_progress_from_main_stage(void);
void Get_component_get_1_from_2_add_in_progress(void);
void Get_component_get_both_from_2_add_in_progress(void);
void Get_component_get_both_from_2_add_remove_in_progress(void);
void Get_component_get_childof_component(void);
void Get_component_ensure_equal_get(void);
void Get_component_get_tag(void);
void Get_component_get_pair_tag(void);
void Get_component_get_wildcard(void);
void Get_component_get_sparse(void);
void Get_component_get_sparse_w_dont_fragment(void);
void Get_component_get_sparse_w_pair(void);
void Get_component_get_sparse_w_non_sparse(void);
void Get_component_get_sparse_w_inherit(void);
void Get_component_get_sparse_w_wildcard(void);

// Testsuite 'Reference'
void Reference_setup(void);
void Reference_get_ref(void);
void Reference_get_ref_after_add(void);
void Reference_get_ref_after_add_other(void);
void Reference_get_ref_after_remove(void);
void Reference_get_ref_after_remove_other(void);
void Reference_get_ref_after_remove_component(void);
void Reference_get_ref_after_delete(void);
void Reference_get_ref_after_delete_other(void);
void Reference_get_ref_after_delete_child(void);
void Reference_get_ref_after_clear(void);
void Reference_get_ref_after_clear_table(void);
void Reference_get_ref_after_clear_other(void);
void Reference_get_ref_after_realloc(void);
void Reference_get_ref_after_realloc_w_lifecycle(void);
void Reference_get_ref_staged(void);
void Reference_get_ref_after_new_in_stage(void);
void Reference_get_ref_monitored(void);
void Reference_get_ref_w_low_id_tag(void);
void Reference_get_ref_w_low_id_tag_after_add(void);
void Reference_get_nonexisting(void);
void Reference_aba_table(void);
void Reference_recycled_table(void);
void Reference_recycled_table_twice(void);
void Reference_ref_after_shrink(void);
void Reference_ref_after_shrink_2(void);
void Reference_ref_after_shrink_w_freed_pages(void);
void Reference_ref_from_ptr(void);
void Reference_ref_from_ptr_after_add(void);
void Reference_ref_from_ptr_after_delete(void);
void Reference_ref_from_ptr_inherited(void);
void Reference_ref_from_ptr_invalid_ptr(void);
void Reference_ref_modified(void);
void Reference_ref_modified_w_on_set_hook(void);
void Reference_ref_modified_after_add(void);
void Reference_ref_modified_before_update(void);
void Reference_ref_modified_deferred(void);
void Reference_ref_modified_staged(void);
void Reference_ref_modified_change_detection(void);
void Reference_ref_modified_sparse(void);
void Reference_ref_modified_after_remove(void);
void Reference_get_ref_after_remove_all_from_kept_table(void);
void Reference_ref_get_const(void);
void Reference_ref_get_const_after_add(void);
void Reference_ref_get_const_does_not_update(void);
void Reference_ref_get_const_after_remove_component(void);
void Reference_ref_get_after_many_table_changes(void);
void Reference_get_ref_after_delete_in_other_range(void);
void Reference_get_ref_after_remove_dont_fragment_component(void);

// Testsuite 'Delete'
void Delete_setup(void);
void Delete_delete_1(void);
void Delete_delete_1_again(void);
void Delete_delete_recycled_tag_again(void);
void Delete_delete_empty(void);
void Delete_delete_nonexist(void);
void Delete_delete_1st_of_3(void);
void Delete_delete_2nd_of_3(void);
void Delete_delete_3rd_of_3(void);
void Delete_delete_2_of_3(void);
void Delete_delete_3_of_3(void);
void Delete_delete_w_on_remove(void);
void Delete_clear_1_component(void);
void Delete_clear_2_components(void);
void Delete_alive_after_delete(void);
void Delete_alive_after_clear(void);
void Delete_alive_after_staged_delete(void);
void Delete_alive_while_staged(void);
void Delete_alive_while_staged_w_delete(void);
void Delete_alive_while_staged_w_delete_recycled_id(void);
void Delete_alive_after_recycle(void);
void Delete_delete_recycled(void);
void Delete_get_alive_for_alive(void);
void Delete_get_alive_for_recycled(void);
void Delete_get_alive_for_not_alive(void);
void Delete_get_alive_w_generation_for_recycled_alive(void);
void Delete_get_alive_w_generation_for_recycled_not_alive(void);
void Delete_get_alive_for_0(void);
void Delete_get_alive_for_nonexistent(void);
void Delete_move_w_dtor_move(void);
void Delete_move_w_dtor_no_move(void);
void Delete_move_w_no_dtor_move(void);
void Delete_wrap_generation_count(void);
void Delete_no_wrap_generation_count_after_16_bits(void);
void Delete_delete_w_on_remove_removing_other(void);
void Delete_delete_w_on_remove_removing_other_w_stage(void);
void Delete_clear_w_on_remove_removing_other(void);
void Delete_clear_w_on_remove_removing_other_w_stage(void);
void Delete_delete_w_on_remove_hook_removing_other(void);
void Delete_delete_w_on_remove_hook_removing_other_w_stage(void);
void Delete_validate_delete_builtin(void);
void Delete_validate_delete_flecs_core(void);

// Testsuite 'OnDelete'
void OnDelete_flags(void);
void OnDelete_id_default(void);
void OnDelete_id_remove(void);
void OnDelete_id_delete(void);
void OnDelete_relation_default(void);
void OnDelete_relation_remove(void);
void OnDelete_relation_delete(void);
void OnDelete_object_default(void);
void OnDelete_object_remove(void);
void OnDelete_object_delete(void);
void OnDelete_id_throw(void);
void OnDelete_relation_throw(void);
void OnDelete_object_throw(void);
void OnDelete_object_mixed(void);
void OnDelete_id_remove_no_instances(void);
void OnDelete_id_delete_no_instances(void);
void OnDelete_id_throw_no_instances(void);
void OnDelete_cyclic_self(void);
void OnDelete_nonempty_cyclic_self(void);
void OnDelete_cyclic_id_default(void);
void OnDelete_cyclic_id_remove(void);
void OnDelete_cyclic_id_remove_both(void);
void OnDelete_cyclic_id_delete(void);
void OnDelete_cyclic_id_delete_both(void);
void OnDelete_cyclic_relation_remove(void);
void OnDelete_cyclic_relation_remove_both(void);
void OnDelete_cyclic_relation_delete(void);
void OnDelete_cyclic_relation_delete_both(void);
void OnDelete_cyclic_object_default(void);
void OnDelete_cyclic_object_remove(void);
void OnDelete_cyclic_object_delete(void);
void OnDelete_cyclic_overlapping_table(void);
void OnDelete_cyclic_overlapping_new_tables(void);
void OnDelete_cyclic_object_mixed(void);
void OnDelete_cyclic_storage_table(void);
void OnDelete_cyclic_storage_table_2(void);
void OnDelete_cyclic_set_empty(void);
void OnDelete_2_acyclic_relations_w_cycle(void);
void OnDelete_remove_2_comps(void);
void OnDelete_remove_2_comps_to_existing_table(void);
void OnDelete_delete_recursive(void);
void OnDelete_component_throw(void);
void OnDelete_remove_2_relations(void);
void OnDelete_remove_object_w_2_relations(void);
void OnDelete_remove_object_w_5_relations(void);
void OnDelete_remove_object_w_50_relations(void);
void OnDelete_remove_object_w_50_relations_3_tables(void);
void OnDelete_remove_object_w_3_relations_interleaved(void);
void OnDelete_remove_id_from_2_tables(void);
void OnDelete_remove_relation_from_2_tables(void);
void OnDelete_remove_object_from_2_tables(void);
void OnDelete_remove_id_and_relation(void);
void OnDelete_remove_id_and_relation_from_2_tables(void);
void OnDelete_stresstest_many_objects(void);
void OnDelete_stresstest_many_relations(void);
void OnDelete_stresstest_many_objects_on_delete(void);
void OnDelete_stresstest_many_relations_on_delete(void);
void OnDelete_empty_table_w_on_remove(void);
void OnDelete_delete_table_in_on_remove_during_fini(void);
void OnDelete_delete_other_in_on_remove_during_fini(void);
void OnDelete_remove_id_w_role(void);
void OnDelete_remove_rel_w_override_pair(void);
void OnDelete_remove_obj_w_override_pair(void);
void OnDelete_remove_rel_w_override_pair_after_on_delete_target(void);
void OnDelete_remove_rel_w_override_pair_2_ids(void);
void OnDelete_remove_obj_w_override_pair_2_ids(void);
void OnDelete_remove_obj_w_override_pair_3_ids(void);
void OnDelete_remove_mixed_w_override_pair_3_ids(void);
void OnDelete_merge_pair_component(void);
void OnDelete_delete_with_tag(void);
void OnDelete_delete_with_component(void);
void OnDelete_delete_with_pair(void);
void OnDelete_delete_with_object_wildcard(void);
void OnDelete_delete_with_relation_wildcard(void);
void OnDelete_delete_with_component_after_delete_cyclic_self(void);
void OnDelete_delete_with_component_after_delete_cyclic(void);
void OnDelete_delete_with_component_after_delete_cyclic_w_alive_moved(void);
void OnDelete_delete_all_with_entity(void);
void OnDelete_remove_childof_entity(void);
void OnDelete_remove_childof_wildcard(void);
void OnDelete_delete_child_of_delete_with(void);
void OnDelete_deep_clean_64(void);
void OnDelete_deep_clean_256(void);
void OnDelete_id_w_disabled(void);
void OnDelete_id_to_no_disabled(void);
void OnDelete_remove_on_delete_action(void);
void OnDelete_delete_with_w_relation(void);
void OnDelete_delete_self_in_on_remove(void);
void OnDelete_delete_nested_in_on_remove(void);
void OnDelete_add_deleted_in_on_remove(void);
void OnDelete_delete_tree_w_query(void);
void OnDelete_fini_cleanup_order(void);
void OnDelete_fini_cleanup_order_root_id_w_trait(void);
void OnDelete_fini_cleanup_order_entity_after_singleton(void);
void OnDelete_fini_cleanup_order_entity_after_component(void);
void OnDelete_fini_cleanup_order_empty_entity_after_component(void);
void OnDelete_on_delete_parent_w_in_use_id_w_remove(void);
void OnDelete_on_delete_parent_w_in_use_id_w_delete(void);
void OnDelete_create_after_delete_with(void);
void OnDelete_delete_with_inherited_tag(void);
void OnDelete_delete_with_inherited_tag_w_query(void);
void OnDelete_delete_with_inherited_tag_w_observer(void);
void OnDelete_delete_symmetric_relation(void);
void OnDelete_delete_observed_symmetric_relation(void);
void OnDelete_nested_delete_with(void);
void OnDelete_deferred_delete_with_after_create_named(void);
void OnDelete_deferred_delete_with_childof_after_create_named(void);
void OnDelete_match_marked_for_deletion(void);
void OnDelete_delete_w_low_rel_mixed_cleanup(void);
void OnDelete_delete_w_low_rel_mixed_cleanup_interleaved_ids(void);
void OnDelete_fini_query_w_singleton_in_scope_no_module(void);
void OnDelete_fini_query_w_singleton_in_module(void);
void OnDelete_fini_observer_w_relationship_in_scope(void);
void OnDelete_add_on_delete_from_prefab(void);
void OnDelete_add_on_delete_from_disabled(void);
void OnDelete_delete_on_delete_from_prefab(void);
void OnDelete_delete_on_delete_from_disabled(void);
void OnDelete_delete_all_w_component_cycle(void);
void OnDelete_remove_all_1(void);
void OnDelete_remove_all_2(void);
void OnDelete_remove_all_3(void);
void OnDelete_delete_with_1(void);
void OnDelete_delete_with_2(void);
void OnDelete_delete_with_3(void);
void OnDelete_empty_after_remove(void);
void OnDelete_remove_target_no_intermediate_table(void);
void OnDelete_remove_target_no_intermediate_table_3_pairs(void);
void OnDelete_delete_parent_w_isa_base_that_inherits_from_disabled_child(void);
void OnDelete_delete_with_w_on_remove_removing_other(void);
void OnDelete_delete_with_w_on_remove_removing_other_w_stage(void);
void OnDelete_remove_all_w_on_remove_removing_other(void);
void OnDelete_remove_all_w_on_remove_removing_other_w_stage(void);
void OnDelete_delete_parent_w_on_remove_removing_other_from_child(void);
void OnDelete_delete_parent_w_on_remove_removing_other_from_child_w_stage(void);
void OnDelete_delete_rel_w_dont_fragment_component_tgt(void);
void OnDelete_dont_fragment_delete_target_w_child(void);
void OnDelete_delete_builtin_childof(void);
void OnDelete_delete_builtin_any(void);
void OnDelete_delete_target_w_cached_up_query(void);
void OnDelete_delete_with_panic_component_and_user(void);
void OnDelete_delete_with_panic_target_and_user(void);
void OnDelete_delete_query_entity_w_self_as_term(void);
void OnDelete_delete_parent_of_query_entity_w_self_as_term(void);
void OnDelete_delete_recycled_parent_after_new_w_parent_in_on_remove(void);

// Testsuite 'Set'
void Set_set_type_kind_wo_kind_component_from_script(void);
void Set_set_empty(void);
void Set_set_nonempty(void);
void Set_set_non_empty_override(void);
void Set_set_again(void);
void Set_set_2(void);
void Set_add_set(void);
void Set_set_add(void);
void Set_set_add_other(void);
void Set_set_remove(void);
void Set_set_remove_other(void);
void Set_set_remove_twice(void);
void Set_set_and_new(void);
void Set_set_null(void);
void Set_ensure_new(void);
void Set_ensure_existing(void);
void Set_ensure_tag_new(void);
void Set_ensure_tag_existing(void);
void Set_ensure_tag_new_w_comp(void);
void Set_ensure_tag_existing_w_comp(void);
void Set_ensure_tag_new_w_pair(void);
void Set_ensure_tag_existing_w_pair(void);
void Set_get_mut_not_existing(void);
void Set_get_mut_existing(void);
void Set_get_mut_tag(void);
void Set_get_mut_pair(void);
void Set_get_mut_pair_second(void);
void Set_modified_w_on_set(void);
void Set_modified_no_component(void);
void Set_modified_tag(void);
void Set_modified_pair_tag(void);
void Set_ensure_w_add_in_on_add(void);
void Set_ensure_w_remove_in_on_add(void);
void Set_ensure_w_realloc_in_on_add(void);
void Set_emplace(void);
void Set_emplace_2(void);
void Set_emplace_existing(void);
void Set_emplace_w_move(void);
void Set_emplace_w_observer_w_add(void);
void Set_emplace_existing_w_check(void);
void Set_emplace_pair(void);
void Set_set_w_on_add_adding_other(void);
void Set_set_w_on_add_adding_other_w_stage(void);
void Set_set_id_w_wrong_size(void);
void Set_ensure_w_size_0(void);
void Set_ensure_w_size_0_deferred(void);

// Testsuite 'Lookup'
void Lookup_setup(void);
void Lookup_lookup(void);
void Lookup_lookup_component(void);
void Lookup_lookup_not_found(void);
void Lookup_lookup_child(void);
void Lookup_lookup_w_null_name(void);
void Lookup_lookup_after_name_reset(void);
void Lookup_get_name(void);
void Lookup_get_name_no_name(void);
void Lookup_get_name_from_empty(void);
void Lookup_lookup_by_id(void);
void Lookup_lookup_path_anonymous_parent(void);
void Lookup_lookup_path_0_parent(void);
void Lookup_lookup_path_0_parent_w_scope(void);
void Lookup_lookup_path_name_id(void);
void Lookup_lookup_path_name_id_not_in_parent(void);
void Lookup_lookup_path_name_name_id(void);
void Lookup_lookup_path_name_name_id_not_in_parent(void);
void Lookup_lookup_path_name_id_name(void);
void Lookup_lookup_path_name_id_name_not_in_parent(void);
void Lookup_lookup_path_id_name_name(void);
void Lookup_lookup_path_id_name_name_not_alive(void);
void Lookup_lookup_path_name_id_recycled(void);
void Lookup_lookup_path_name_name_id_recycled(void);
void Lookup_lookup_path_name_id_name_recycled(void);
void Lookup_lookup_path_id_name_name_recycled(void);
void Lookup_lookup_recycled_by_id(void);
void Lookup_lookup_symbol_by_id(void);
void Lookup_lookup_name_w_digit(void);
void Lookup_lookup_symbol_w_digit(void);
void Lookup_lookup_path_w_digit(void);
void Lookup_lookup_name_w_spaces(void);
void Lookup_lookup_path_w_spaces(void);
void Lookup_lookup_number(void);
void Lookup_lookup_number_path(void);
void Lookup_lookup_number_0(void);
void Lookup_set_name_of_existing(void);
void Lookup_change_name_of_existing(void);
void Lookup_lookup_alias(void);
void Lookup_lookup_scoped_alias(void);
void Lookup_define_duplicate_alias(void);
void Lookup_lookup_null(void);
void Lookup_lookup_symbol_null(void);
void Lookup_lookup_this(void);
void Lookup_lookup_wildcard(void);
void Lookup_lookup_any(void);
void Lookup_lookup_variable(void);
void Lookup_lookup_path_this(void);
void Lookup_lookup_path_wildcard(void);
void Lookup_lookup_path_this_from_scope(void);
void Lookup_lookup_path_wildcard_from_scope(void);
void Lookup_resolve_builtin_symbols(void);
void Lookup_lookup_from_scope_staged(void);
void Lookup_lookup_core(void);
void Lookup_lookup_core_from_stage(void);
void Lookup_lookup_custom_search_path(void);
void Lookup_lookup_custom_search_path_from_stage(void);
void Lookup_lookup_id_from_stage(void);
void Lookup_lookup_custom_search_path_n_elems(void);
void Lookup_set_same_name(void);
void Lookup_set_same_name_after_reparenting(void);
void Lookup_defer_set_name(void);
void Lookup_defer_set_same_name(void);
void Lookup_lookup_invalid_digit(void);
void Lookup_lookup_child_invalid_digit(void);
void Lookup_lookup_digit_from_wrong_scope(void);
void Lookup_lookup_core_entity_from_wrong_scope(void);
void Lookup_lookup_alias_w_number(void);
void Lookup_lookup_symbol_path(void);
void Lookup_lookup_name_escaped_sep(void);
void Lookup_lookup_path_escaped_sep(void);
void Lookup_lookup_name_63_chars(void);
void Lookup_lookup_name_64_chars(void);
void Lookup_lookup_name_65_chars(void);
void Lookup_lookup_path_63_chars(void);
void Lookup_lookup_path_64_chars(void);
void Lookup_lookup_path_65_chars(void);
void Lookup_lookup_malformed(void);
void Lookup_set_duplicate_name(void);
void Lookup_set_duplicate_name_in_scope(void);
void Lookup_set_duplicate_name_three_entities(void);
void Lookup_set_duplicate_name_then_delete_owner(void);
void Lookup_set_duplicate_name_then_rename_owner(void);
void Lookup_set_duplicate_name_then_rename_displaced(void);
void Lookup_set_duplicate_name_then_delete_displaced(void);
void Lookup_duplicate_names_different_scopes(void);
void Lookup_set_duplicate_name_via_explicit_id(void);
void Lookup_set_duplicate_name_then_reparent_owner(void);
void Lookup_set_duplicate_name_resets_to_self(void);
void Lookup_lookup_name_w_trailing_backslash(void);
void Lookup_lookup_id_w_trailing_name(void);
void Lookup_delete_entity_w_empty_name(void);

// Testsuite 'Singleton'
void Singleton_add_singleton(void);
void Singleton_remove_singleton(void);
void Singleton_set_get_singleton(void);
void Singleton_get_mut_singleton(void);
void Singleton_ensure_singleton(void);
void Singleton_emplace_singleton(void);
void Singleton_singleton_system(void);
void Singleton_trait_add_singleton_to_self(void);
void Singleton_trait_add_singleton_pair_to_self(void);
void Singleton_trait_add_singleton_to_other(void);
void Singleton_trait_add_singleton_pair_to_other(void);
void Singleton_add_trait_after_in_use(void);
void Singleton_add_trait_after_pair_in_use(void);
void Singleton_has(void);
void Singleton_has_component(void);
void Singleton_add_pair(void);
void Singleton_remove_pair(void);
void Singleton_add_pair_exclusive(void);
void Singleton_remove_pair_exclusive(void);
void Singleton_set_get_pair(void);
void Singleton_get_mut_pair(void);
void Singleton_ensure_pair(void);
void Singleton_emplace_pair(void);
void Singleton_modified_pair(void);

// Testsuite 'Clone'
void Clone_empty(void);
void Clone_empty_w_value(void);
void Clone_null(void);
void Clone_null_w_value(void);
void Clone_1_component(void);
void Clone_2_component(void);
void Clone_1_component_w_value(void);
void Clone_1_component_w_lifecycle(void);
void Clone_2_component_w_value(void);
void Clone_3_component(void);
void Clone_3_component_w_value(void);
void Clone_tag(void);
void Clone_tag_w_value(void);
void Clone_1_tag_1_component(void);
void Clone_1_tag_1_component_w_value(void);
void Clone_clone_w_name(void);
void Clone_clone_component(void);
void Clone_clone_component_w_value(void);
void Clone_clone_component_w_entity(void);
void Clone_clone_component_w_entity_w_value(void);
void Clone_clone_after_delete_deferred(void);
void Clone_clone_pair_component_w_value_w_name(void);
void Clone_clone_w_value_dtor_no_copy(void);
void Clone_clone_w_value_sparse_dtor_no_copy(void);
void Clone_clone_w_value_dont_fragment_dtor_no_copy(void);
void Clone_clone_dont_fragment_dtor_no_copy(void);
void Clone_clone_w_value_w_add_in_on_set_observer(void);
void Clone_clone_w_value_w_remove_in_on_set_observer(void);
void Clone_clone_w_value_w_delete_in_on_set_observer(void);
void Clone_clone_w_value_w_get_other_in_on_set_observer(void);

// Testsuite 'ComponentLifecycle'
void ComponentLifecycle_setup(void);
void ComponentLifecycle_ctor_on_add(void);
void ComponentLifecycle_ctor_on_new(void);
void ComponentLifecycle_dtor_on_remove(void);
void ComponentLifecycle_dtor_on_delete(void);
void ComponentLifecycle_copy_on_set(void);
void ComponentLifecycle_copy_on_override(void);
void ComponentLifecycle_copy_on_clone(void);
void ComponentLifecycle_no_copy_on_move(void);
void ComponentLifecycle_ctor_on_tag(void);
void ComponentLifecycle_dtor_on_tag(void);
void ComponentLifecycle_copy_on_tag(void);
void ComponentLifecycle_move_on_tag(void);
void ComponentLifecycle_merge_to_different_table(void);
void ComponentLifecycle_merge_to_new_table(void);
void ComponentLifecycle_delete_in_stage(void);
void ComponentLifecycle_ctor_on_add_pair(void);
void ComponentLifecycle_ctor_on_add_pair_tag(void);
void ComponentLifecycle_ctor_on_move_pair(void);
void ComponentLifecycle_move_on_realloc(void);
void ComponentLifecycle_move_on_bulk_new(void);
void ComponentLifecycle_on_add_on_bulk_new(void);
void ComponentLifecycle_move_on_delete(void);
void ComponentLifecycle_move_dtor_on_delete(void);
void ComponentLifecycle_copy_on_override_pair(void);
void ComponentLifecycle_copy_on_override_pair_tag(void);
void ComponentLifecycle_copy_on_set_pair(void);
void ComponentLifecycle_copy_on_set_pair_tag(void);
void ComponentLifecycle_allow_lifecycle_overwrite_equal_callbacks(void);
void ComponentLifecycle_set_lifecycle_after_trigger(void);
void ComponentLifecycle_valid_entity_in_dtor_after_delete(void);
void ComponentLifecycle_ctor_w_emplace(void);
void ComponentLifecycle_ctor_w_emplace_defer(void);
void ComponentLifecycle_ctor_w_emplace_defer_use_move_ctor(void);
void ComponentLifecycle_ctor_w_emplace_defer_twice(void);
void ComponentLifecycle_ctor_w_emplace_defer_existing(void);
void ComponentLifecycle_on_add_w_emplace(void);
void ComponentLifecycle_on_add_w_emplace_existing(void);
void ComponentLifecycle_on_add_w_emplace_defer(void);
void ComponentLifecycle_merge_async_stage_w_emplace(void);
void ComponentLifecycle_merge_async_stage_w_emplace_to_deferred_world(void);
void ComponentLifecycle_emplace_grow_w_existing_component(void);
void ComponentLifecycle_ctor_w_emplace_w_with(void);
void ComponentLifecycle_ctor_w_emplace_w_with_defer(void);
void ComponentLifecycle_emplace_2_components_defer(void);
void ComponentLifecycle_set_and_emplace_defer(void);
void ComponentLifecycle_emplace_2_components_w_with_defer(void);
void ComponentLifecycle_set_and_emplace_w_with_defer(void);
void ComponentLifecycle_ctor_w_emplace_w_with_sparse(void);
void ComponentLifecycle_ctor_w_emplace_w_with_chain(void);
void ComponentLifecycle_ctor_w_emplace_w_with_existing_component(void);
void ComponentLifecycle_ctor_w_emplace_exclusive_pair(void);
void ComponentLifecycle_dtor_on_fini(void);
void ComponentLifecycle_valid_type_in_dtor_on_fini(void);
void ComponentLifecycle_valid_other_type_of_entity_in_dtor_on_fini(void);
void ComponentLifecycle_delete_in_dtor_other_type_on_fini(void);
void ComponentLifecycle_delete_in_dtor_other_type_on_delete_parent(void);
void ComponentLifecycle_delete_in_dtor_other_type_on_delete(void);
void ComponentLifecycle_delete_self_in_dtor_on_delete(void);
void ComponentLifecycle_on_set_after_set(void);
void ComponentLifecycle_on_add_after_new(void);
void ComponentLifecycle_on_add_after_add(void);
void ComponentLifecycle_on_add_after_set(void);
void ComponentLifecycle_on_remove_after_remove(void);
void ComponentLifecycle_on_remove_after_clear(void);
void ComponentLifecycle_on_remove_after_delete(void);
void ComponentLifecycle_on_remove_after_remove_all(void);
void ComponentLifecycle_free_component_new_id_while_fini(void);
void ComponentLifecycle_dtor_component_new_id_while_fini(void);
void ComponentLifecycle_free_component_new_pair_id_while_fini(void);
void ComponentLifecycle_dtor_component_new_pair_id_while_fini(void);
void ComponentLifecycle_free_component_new_obj_pair_id_while_fini(void);
void ComponentLifecycle_dtor_component_new_obj_pair_id_while_fini(void);
void ComponentLifecycle_ctor_move_dtor_after_resize(void);
void ComponentLifecycle_ctx_free(void);
void ComponentLifecycle_binding_ctx_free(void);
void ComponentLifecycle_lifecycle_ctx_free(void);
void ComponentLifecycle_ctx_free_after_delete_component(void);
void ComponentLifecycle_binding_ctx_free_after_delete_component(void);
void ComponentLifecycle_lifecycle_ctx_free_after_delete_component(void);
void ComponentLifecycle_on_add_ctx(void);
void ComponentLifecycle_on_remove_ctx(void);
void ComponentLifecycle_on_set_ctx(void);
void ComponentLifecycle_on_add_w_existing_component(void);
void ComponentLifecycle_on_remove_w_existing_component(void);
void ComponentLifecycle_component_init_set_hooks(void);
void ComponentLifecycle_component_init_name_from_type_info(void);
void ComponentLifecycle_component_init_scoped_name_from_type_info(void);
void ComponentLifecycle_component_init_w_recycled_id(void);
void ComponentLifecycle_component_init_w_recycled_non_component_id(void);
void ComponentLifecycle_on_add_after_ctor_w_add(void);
void ComponentLifecycle_on_add_after_ctor_w_add_to(void);
void ComponentLifecycle_with_before_hooks(void);
void ComponentLifecycle_with_component_on_add(void);
void ComponentLifecycle_with_recycled_target(void);
void ComponentLifecycle_move_ctor_on_move(void);
void ComponentLifecycle_ptr_to_self(void);
void ComponentLifecycle_ctor_move_dtor_from_move_ctor(void);
void ComponentLifecycle_on_add_hook_check_offset(void);
void ComponentLifecycle_on_remove_hook_check_offset(void);
void ComponentLifecycle_on_set_hook_check_offset(void);
void ComponentLifecycle_on_set_hook_on_override(void);
void ComponentLifecycle_on_set_hook_on_auto_override(void);
void ComponentLifecycle_on_set_hook_on_override_pair(void);
void ComponentLifecycle_batched_set_new_component_w_lifecycle(void);
void ComponentLifecycle_batched_ensure_new_component_w_lifecycle(void);
void ComponentLifecycle_on_nested_prefab_copy_test_invokes_copy_count(void);
void ComponentLifecycle_no_move_no_move_ctor_with_move_dtor_with_ctor_move_dtor(void);
void ComponentLifecycle_new_w_table_ctor(void);
void ComponentLifecycle_new_w_table_on_add_hook(void);
void ComponentLifecycle_count_in_on_add(void);
void ComponentLifecycle_count_in_on_remove(void);
void ComponentLifecycle_illegal_ctor(void);
void ComponentLifecycle_illegal_dtor(void);
void ComponentLifecycle_illegal_move(void);
void ComponentLifecycle_illegal_copy(void);
void ComponentLifecycle_illegal_move_ctor(void);
void ComponentLifecycle_illegal_move_and_ctor(void);
void ComponentLifecycle_illegal_copy_ctor(void);
void ComponentLifecycle_illegal_copy_and_ctor(void);
void ComponentLifecycle_illegal_ctor_w_ctor(void);
void ComponentLifecycle_illegal_dtor_w_dtor(void);
void ComponentLifecycle_illegal_move_w_move(void);
void ComponentLifecycle_illegal_copy_w_copy(void);
void ComponentLifecycle_illegal_move_ctor_w_move_ctor(void);
void ComponentLifecycle_illegal_copy_ctor_w_copy_ctor(void);
void ComponentLifecycle_illegal_move_ctor_w_ctor_and_move(void);
void ComponentLifecycle_illegal_copy_ctor_w_ctor_and_copy(void);
void ComponentLifecycle_ctor_flags(void);
void ComponentLifecycle_dtor_flags(void);
void ComponentLifecycle_move_flags(void);
void ComponentLifecycle_copy_flags(void);
void ComponentLifecycle_ctor_move_dtor_flags(void);
void ComponentLifecycle_move_dtor_flags(void);
void ComponentLifecycle_cmp_flags(void);
void ComponentLifecycle_equals_flags(void);
void ComponentLifecycle_cmp_wo_cmp_hook(void);
void ComponentLifecycle_equals_wo_equals_hook(void);
void ComponentLifecycle_on_replace_w_get_mut(void);
void ComponentLifecycle_on_replace_w_ensure(void);
void ComponentLifecycle_on_replace_w_emplace(void);
void ComponentLifecycle_on_replace_w_set(void);
void ComponentLifecycle_on_replace_w_set_existing(void);
void ComponentLifecycle_on_replace_set_2_entities(void);
void ComponentLifecycle_copy_ctor_w_override(void);
void ComponentLifecycle_copy_ctor_w_override_w_emplace(void);
void ComponentLifecycle_copy_ctor_w_override_w_ensure(void);
void ComponentLifecycle_shrink(void);
void ComponentLifecycle_dtor_after_add_exclusive_component(void);
void ComponentLifecycle_dtor_after_add_exclusive_component_last(void);
void ComponentLifecycle_has_in_on_add_hook_new(void);
void ComponentLifecycle_has_in_on_add_hook_move(void);
void ComponentLifecycle_get_in_on_add_hook_new(void);
void ComponentLifecycle_get_in_on_add_hook_move(void);
void ComponentLifecycle_get_name_in_on_add_hook_move(void);
void ComponentLifecycle_change_ctor_hook_while_in_use(void);
void ComponentLifecycle_change_multiple_hooks_while_in_use(void);
void ComponentLifecycle_change_on_set_hook_while_in_use(void);
void ComponentLifecycle_change_hook_while_in_use_w_pair(void);
void ComponentLifecycle_add_hook_while_in_use(void);
void ComponentLifecycle_add_on_set_hook_while_in_use(void);
void ComponentLifecycle_value_move_ctor_invokes_move_ctor(void);
void ComponentLifecycle_on_validate_true_invokes_on_set(void);
void ComponentLifecycle_on_validate_false_blocks_on_set(void);
void ComponentLifecycle_on_validate_true_invokes_on_set_observer(void);
void ComponentLifecycle_on_validate_false_blocks_on_set_observer(void);
void ComponentLifecycle_on_validate_receives_value(void);
void ComponentLifecycle_on_validate_blocks_modified(void);
void ComponentLifecycle_on_validate_per_entity_in_bulk(void);
void ComponentLifecycle_on_validate_false_blocks_on_set_deferred(void);
void ComponentLifecycle_on_validate_true_invokes_on_set_deferred(void);
void ComponentLifecycle_fini_w_cached_query_in_component(void);
void ComponentLifecycle_fini_w_cached_query_in_component_on_entity(void);
void ComponentLifecycle_fini_w_cached_query_in_component_on_remove_observer(void);
void ComponentLifecycle_fini_w_uncached_query_in_component(void);
void ComponentLifecycle_delete_component_w_cached_query_in_component(void);
void ComponentLifecycle_locked_storage_on_add(void);
void ComponentLifecycle_locked_storage_on_set(void);
void ComponentLifecycle_locked_storage_on_remove(void);
void ComponentLifecycle_locked_storage_on_replace(void);
void ComponentLifecycle_locked_storage_ctor(void);
void ComponentLifecycle_locked_storage_dtor(void);
void ComponentLifecycle_locked_storage_copy(void);
void ComponentLifecycle_locked_storage_move(void);
void ComponentLifecycle_locked_storage_copy_ctor(void);
void ComponentLifecycle_locked_storage_move_ctor(void);
void ComponentLifecycle_locked_storage_ctor_move_dtor(void);
void ComponentLifecycle_locked_storage_move_dtor(void);
void ComponentLifecycle_delete_nonlast_w_ctor_move_dtor_no_move_ctor(void);
void ComponentLifecycle_delete_last_w_ctor_move_dtor_no_move_ctor(void);
void ComponentLifecycle_delete_nonlast_w_ctor_move_dtor_no_move_ctor_deferred(void);
void ComponentLifecycle_remove_nonlast_w_ctor_move_dtor_no_move_ctor(void);
void ComponentLifecycle_remove_nonlast_w_ctor_move_dtor_no_move_ctor_interleaved(void);
void ComponentLifecycle_remove_last_w_ctor_move_dtor_no_move_ctor(void);
void ComponentLifecycle_remove_nonlast_w_ctor_move_dtor_no_move_ctor_deferred(void);
void ComponentLifecycle_add_nonlast_w_ctor_move_dtor_no_move_ctor(void);
void ComponentLifecycle_delete_nonlast_dtor_only(void);
void ComponentLifecycle_remove_nonlast_dtor_only(void);
void ComponentLifecycle_remove_other_nonlast_dtor_only(void);
void ComponentLifecycle_add_nonlast_dtor_only(void);
void ComponentLifecycle_set_size_of_component_in_use(void);
void ComponentLifecycle_set_alignment_of_component_in_use(void);
void ComponentLifecycle_set_size_of_relationship_in_use(void);
void ComponentLifecycle_set_size_of_component_w_hooks_after_use(void);
void ComponentLifecycle_set_size_of_component_not_in_use(void);
void ComponentLifecycle_set_same_size_of_component_in_use(void);
void ComponentLifecycle_validate_set_size_wo_alignment(void);
void ComponentLifecycle_delete_component_after_ctor(void);
void ComponentLifecycle_reregister_deleted_component_after_ctor(void);
void ComponentLifecycle_reregister_component_deleted_while_in_use(void);
void ComponentLifecycle_reregister_deleted_component_after_enqueue(void);
void ComponentLifecycle_set_size_of_tag_in_use_as_pair_target(void);
void ComponentLifecycle_validate_set_size_of_tag_in_use_as_pair_target(void);
void ComponentLifecycle_validate_redefine_tag_in_use_as_pair_target(void);
void ComponentLifecycle_validate_redefine_base_struct_in_use(void);
void ComponentLifecycle_add_hook_while_in_use_as_pair_target(void);
void ComponentLifecycle_on_add_dont_fragment_remove_from_other_entity(void);
void ComponentLifecycle_on_add_dont_fragment_new_entity(void);
void ComponentLifecycle_on_remove_dont_fragment_new_entity(void);
void ComponentLifecycle_on_add_hook_new_entity_from_empty_entity(void);
void ComponentLifecycle_on_set_hook_create_entities_in_table_w_on_set_observer(void);

// Testsuite 'Pairs'
void Pairs_disable_toggle_component_and_toggle_pair(void);
void Pairs_type_w_one_pair(void);
void Pairs_type_w_two_pairs(void);
void Pairs_add_pair(void);
void Pairs_remove_pair(void);
void Pairs_add_tag_pair_for_tag(void);
void Pairs_add_tag_pair_for_component(void);
void Pairs_query_2_pairs(void);
void Pairs_query_2_pairs_2_instances_per_type(void);
void Pairs_query_pair_or_component(void);
void Pairs_query_pair_or_pair(void);
void Pairs_query_not_pair(void);
void Pairs_override_pair(void);
void Pairs_override_tag_pair(void);
void Pairs_pair_w_component_query(void);
void Pairs_on_add_pair(void);
void Pairs_on_add_pair_tag(void);
void Pairs_on_remove_pair(void);
void Pairs_on_remove_pair_tag(void);
void Pairs_on_remove_pair_on_delete(void);
void Pairs_on_remove_pair_tag_on_delete(void);
void Pairs_get_typeid_w_recycled_rel(void);
void Pairs_get_typeid_w_recycled_obj(void);
void Pairs_id_str_w_recycled_rel(void);
void Pairs_id_str_w_recycled_obj(void);
void Pairs_set_object_w_zero_sized_rel_comp(void);
void Pairs_dsl_pair(void);
void Pairs_dsl_pair_w_pred_wildcard(void);
void Pairs_dsl_pair_w_obj_wildcard(void);
void Pairs_dsl_pair_w_both_wildcard(void);
void Pairs_dsl_pair_w_explicit_subj_this(void);
void Pairs_dsl_pair_w_explicit_subj(void);
void Pairs_api_pair(void);
void Pairs_api_pair_w_pred_wildcard(void);
void Pairs_api_pair_w_obj_wildcard(void);
void Pairs_api_pair_w_both_wildcard(void);
void Pairs_api_pair_w_explicit_subj_this(void);
void Pairs_api_pair_w_explicit_subj(void);
void Pairs_typeid_from_tag(void);
void Pairs_typeid_from_component(void);
void Pairs_typeid_from_pair(void);
void Pairs_typeid_from_pair_w_rel_type(void);
void Pairs_typeid_from_pair_w_obj_type(void);
void Pairs_typeid_from_pair_w_rel_obj_type(void);
void Pairs_typeid_from_pair_w_rel_0_obj_type(void);
void Pairs_typeid_from_pair_w_rel_obj_0_type(void);
void Pairs_typeid_from_pair_w_rel_0_obj_0_type(void);
void Pairs_typeid_from_pair_with_0_obj(void);
void Pairs_typeid_from_pair_w_override(void);
void Pairs_typeid_from_pair_w_toggle(void);
void Pairs_tag_pair_w_rel_comp(void);
void Pairs_tag_pair_w_obj_comp(void);
void Pairs_tag_pair_w_rel_obj_comp(void);
void Pairs_get_tag_pair_w_rel_comp(void);
void Pairs_get_tag_pair_w_obj_comp(void);
void Pairs_get_tag_pair_w_rel_obj_comp(void);
void Pairs_tag_pair_w_childof_w_comp(void);
void Pairs_tag_pair_w_isa_w_comp(void);
void Pairs_get_1_target(void);
void Pairs_get_1_target_not_found(void);
void Pairs_get_n_targets(void);
void Pairs_get_target_from_base(void);
void Pairs_get_target_from_2nd_base(void);
void Pairs_get_target_from_base_w_pair_on_instance(void);
void Pairs_get_target_from_base_w_override_on_instance(void);
void Pairs_get_childof_target_from_base(void);
void Pairs_get_dontinherit_target_from_base(void);
void Pairs_get_target_for_id_from_self(void);
void Pairs_get_target_for_id_from_base(void);
void Pairs_get_target_for_id_from_nested_base(void);
void Pairs_get_target_for_id_not_found(void);
void Pairs_get_target_for_wildcard_from_self(void);
void Pairs_get_target_for_wildcard_from_base(void);
void Pairs_get_target_for_wildcard_from_nested_base(void);
void Pairs_get_target_for_id_from_empty(void);
void Pairs_get_target_for_id_from_empty_no_rel(void);
void Pairs_get_target_for_id_not_empty_not_found(void);
void Pairs_get_target_for_id_from_stage(void);
void Pairs_get_target_for_id_no_id(void);
void Pairs_get_parent(void);
void Pairs_get_parent_from_root(void);
void Pairs_ignore_childof_from_base(void);
void Pairs_add_exclusive_relation_twice(void);
void Pairs_add_same_exclusive_relation_twice(void);
void Pairs_set_exclusive_relation_twice(void);
void Pairs_add_exclusive_non_empty_table(void);
void Pairs_add_exclusive_non_empty_table_w_pairs(void);
void Pairs_add_pair_to_entity_w_exclusive_pair(void);
void Pairs_add_pair_to_entity_w_scope(void);
void Pairs_add_existing_exclusive_pair_after_pair(void);
void Pairs_add_remove_exclusive_property(void);
void Pairs_add_symmetric_relation(void);
void Pairs_remove_symmetric_relation(void);
void Pairs_delete_entity_w_symmetric_relation(void);
void Pairs_add_symmetric_exclusive_relation(void);
void Pairs_add_symmetric_recycled_relation(void);
void Pairs_symmetric_w_childof(void);
void Pairs_with(void);
void Pairs_2_with(void);
void Pairs_nested_with(void);
void Pairs_with_relation(void);
void Pairs_2_with_relation(void);
void Pairs_with_for_existing(void);
void Pairs_nested_with_relation(void);
void Pairs_cyclic_with(void);
void Pairs_cyclic_with_self(void);
void Pairs_cyclic_with_3(void);
void Pairs_cyclic_with_relation(void);
void Pairs_cyclic_with_component(void);
void Pairs_cyclic_with_deferred(void);
void Pairs_cyclic_with_w_dont_fragment(void);
void Pairs_65k_relations(void);
void Pairs_add_not_alive_relation(void);
void Pairs_remove_wildcard(void);
void Pairs_remove_relation_wildcard(void);
void Pairs_remove_wildcard_all(void);
void Pairs_inherit_exclusive(void);
void Pairs_dont_inherit(void);
void Pairs_has_wildcard_w_pair(void);
void Pairs_has_pair_wildcard_w_tag(void);
void Pairs_oneof_self(void);
void Pairs_oneof_other(void);
void Pairs_oneof_self_constraint_violated(void);
void Pairs_oneof_other_constraint_violated(void);
void Pairs_oneof_other_rel_parent_constraint_violated(void);
void Pairs_set_w_recycled_rel(void);
void Pairs_set_w_recycled_tgt(void);
void Pairs_force_relationship_on_component(void);
void Pairs_force_relationship_on_target(void);
void Pairs_force_relationship_on_target_trait(void);
void Pairs_force_relationship_on_relationship(void);
void Pairs_force_target_on_component(void);
void Pairs_force_target_on_relationship(void);
void Pairs_force_target_on_target(void);
void Pairs_disable_w_toggle_pair_rel_target_traits(void);
void Pairs_disable_toggle_pair_without_component_record(void);
void Pairs_relationship_with_exclusive(void);
void Pairs_add_value_pair(void);
void Pairs_add_value_pairs(void);
void Pairs_add_exclusive_value_pairs(void);
void Pairs_remove_value_pairs_wildcard(void);
void Pairs_value_pair_to_str(void);
void Pairs_has_value_pair_wildcard(void);
void Pairs_has_value_pair_any(void);
void Pairs_target_w_value_pair(void);
void Pairs_add_value_pair_w_0_target(void);
void Pairs_add_value_pair_w_0_target_w_isa(void);
void Pairs_add_to_entity_w_value_pair_0_target_w_isa(void);
void Pairs_inherit_relationship_trait(void);
void Pairs_childof_and_traversable_rel_in_opposite_directions(void);
void Pairs_traversable_rel_and_childof_in_opposite_directions(void);
void Pairs_childof_and_traversable_rel_in_opposite_directions_w_delete_parent(void);
void Pairs_childof_and_traversable_rel_in_opposite_directions_w_delete_child(void);
void Pairs_childof_and_traversable_rel_in_opposite_directions_w_up_query(void);
void Pairs_childof_and_traversable_rel_in_opposite_directions_w_cascade_query(void);
void Pairs_childof_and_traversable_rel_in_opposite_directions_w_observer(void);
void Pairs_2_traversable_rels_in_opposite_directions(void);
void Pairs_2_traversable_rels_in_opposite_directions_w_observer(void);
void Pairs_2_traversable_rels_in_opposite_directions_w_delete(void);
void Pairs_2_traversable_rels_in_opposite_directions_w_delete_target(void);
void Pairs_2_traversable_rels_in_opposite_directions_w_childof(void);
void Pairs_childof_and_isa_in_opposite_directions(void);
void Pairs_isa_and_childof_in_opposite_directions(void);
void Pairs_get_target_w_dont_fragment_component_tgt(void);
void Pairs_get_target_w_dont_fragment_component_tgt_mixed(void);
void Pairs_dont_fragment_rel_w_component_tgt(void);
void Pairs_dont_fragment_rel_w_component_tgt_mixed(void);
void Pairs_exclusive_rel_w_dont_fragment_component_tgt(void);
void Pairs_exclusive_dont_fragment_rel_w_component_tgt(void);
void Pairs_add_traversable_pair_cycle(void);
void Pairs_id_creates_cycle_isa(void);
void Pairs_id_creates_cycle_traversable(void);
void Pairs_id_creates_cycle_isa_ancestor(void);
void Pairs_detect_changes_query_w_any_target(void);
void Pairs_target_kind_entity_add_entity(void);
void Pairs_target_kind_entity_add_value(void);
void Pairs_target_kind_value_add_value(void);
void Pairs_target_kind_value_add_entity(void);
void Pairs_target_kind_entity_value(void);
void Pairs_target_kind_exclusive(void);
void Pairs_add_isa_value_pair(void);
void Pairs_add_childof_value_pair(void);
void Pairs_get_target_for_id_from_2nd_base_of_target(void);
void Pairs_add_value_pair_w_pair_for_same_rel_and_other_rel(void);

// Testsuite 'Trigger'
void Trigger_on_add_trigger_before_table(void);
void Trigger_on_add_trigger_after_table(void);
void Trigger_on_remove_trigger_before_table(void);
void Trigger_on_remove_trigger_after_table(void);
void Trigger_on_add_tag(void);
void Trigger_on_add_component(void);
void Trigger_on_add_wildcard(void);
void Trigger_on_add_wildcard_after_table(void);
void Trigger_on_add_pair(void);
void Trigger_on_add_pair_obj_wildcard(void);
void Trigger_on_add_pair_pred_wildcard(void);
void Trigger_on_add_pair_wildcard(void);
void Trigger_on_add_any(void);
void Trigger_on_remove_tag(void);
void Trigger_on_remove_component(void);
void Trigger_on_remove_wildcard(void);
void Trigger_on_remove_pair(void);
void Trigger_on_remove_pair_obj_wildcard(void);
void Trigger_on_remove_pair_pred_wildcard(void);
void Trigger_on_remove_pair_wildcard(void);
void Trigger_wildcard_pair_w_pred_component(void);
void Trigger_wildcard_pair_w_obj_component(void);
void Trigger_on_add_remove(void);
void Trigger_on_set_component(void);
void Trigger_on_set_wildcard(void);
void Trigger_on_set_pair(void);
void Trigger_on_set_pair_w_obj_wildcard(void);
void Trigger_on_set_pair_pred_wildcard(void);
void Trigger_on_set_pair_wildcard(void);
void Trigger_on_set_component_after_modified(void);
void Trigger_on_add_not_tag(void);
void Trigger_on_remove_not_tag(void);
void Trigger_on_add_superset(void);
void Trigger_on_add_superset_2_levels(void);
void Trigger_on_remove_superset(void);
void Trigger_on_add_superset_childof(void);
void Trigger_on_remove_superset_childof(void);
void Trigger_on_add_self_superset(void);
void Trigger_on_remove_self_superset(void);
void Trigger_add_twice(void);
void Trigger_remove_twice(void);
void Trigger_on_remove_w_clear(void);
void Trigger_on_remove_w_delete(void);
void Trigger_on_remove_w_world_fini(void);
void Trigger_on_add_w_clone(void);
void Trigger_add_in_trigger(void);
void Trigger_remove_in_trigger(void);
void Trigger_clear_in_trigger(void);
void Trigger_delete_in_trigger(void);
void Trigger_trigger_w_named_entity(void);
void Trigger_on_remove_tree(void);
void Trigger_set_get_context(void);
void Trigger_set_get_binding_context(void);
void Trigger_delete_trigger_w_delete_ctx(void);
void Trigger_trigger_w_index(void);
void Trigger_iter_type_set(void);
void Trigger_readonly_term(void);
void Trigger_trigger_on_prefab(void);
void Trigger_trigger_on_disabled(void);
void Trigger_trigger_on_prefab_tag(void);
void Trigger_trigger_on_disabled_tag(void);
void Trigger_trigger_cleanup_2_w_self_super_id(void);
void Trigger_on_add_yield_existing(void);
void Trigger_on_add_yield_existing_2_tables(void);
void Trigger_on_add_yield_existing_wildcard_pair(void);
void Trigger_on_set_yield_existing(void);
void Trigger_filter_term(void);
void Trigger_on_add_remove_after_exclusive_add(void);
void Trigger_on_add_base(void);
void Trigger_on_remove_base(void);
void Trigger_on_set_base(void);
void Trigger_on_unset_base(void);
void Trigger_on_add_base_superset_trigger(void);
void Trigger_on_add_base_superset_trigger_2_lvls(void);
void Trigger_on_add_base_2_entities(void);
void Trigger_on_add_base_2_entities_filter(void);
void Trigger_on_set_base_w_value_2_entities_instanced(void);
void Trigger_on_add_base_w_override(void);
void Trigger_on_set_base_w_override(void);
void Trigger_entity_source_1_trigger(void);
void Trigger_entity_source_2_triggers(void);
void Trigger_entity_source_base_set(void);
void Trigger_not_from_superset(void);
void Trigger_create_stresstest(void);
void Trigger_add_non_existing_entity(void);
void Trigger_on_add_self_trigger_with_add_isa(void);
void Trigger_on_set_self_trigger_with_add_isa(void);
void Trigger_notify_propagated_twice(void);
void Trigger_trigger_superset_wildcard(void);
void Trigger_remove_wildcard_1_id(void);
void Trigger_remove_wildcard_2_ids(void);
void Trigger_on_set_w_tag(void);
void Trigger_create_triggers_in_trigger(void);
void Trigger_on_add_superset_w_component(void);
void Trigger_on_set_superset_w_component(void);
void Trigger_on_add_base_superset_w_owned(void);
void Trigger_on_add_base_self_superset_w_owned(void);
void Trigger_on_set_self_from_child_of_prefab(void);
void Trigger_on_set_self_superset_from_child_of_prefab(void);
void Trigger_on_set_self_from_child_base_of_prefab(void);
void Trigger_on_set_self_superset_from_child_base_of_prefab(void);
void Trigger_on_set_self_auto_override(void);
void Trigger_on_set_self_superset_auto_override(void);
void Trigger_on_set_superset_auto_override(void);
void Trigger_on_set_self_on_instantiate_override(void);
void Trigger_on_set_self_up_on_instantiate_override(void);
void Trigger_on_set_up_on_instantiate_override(void);
void Trigger_not_only(void);
void Trigger_not_only_w_base(void);
void Trigger_not_only_w_base_no_match(void);
void Trigger_on_set_superset_after_filter_observer(void);
void Trigger_on_set_superset_after_filter_observer_w_on_add(void);
void Trigger_on_set_superset_after_filter_observer_w_on_add_isa_after_set(void);
void Trigger_on_set_superset_after_filter_observer_w_on_add_2(void);

// Testsuite 'Observer'
void Observer_on_set_observer_grow_table_w_stage(void);
void Observer_on_set_observer_delete_other_create_new_w_stage(void);
void Observer_on_set_observer_add_w_stage(void);
void Observer_on_set_observer_remove_w_stage(void);
void Observer_on_set_observer_delete_w_stage(void);
void Observer_on_set_multi_observer_add_w_stage(void);
void Observer_on_set_observer_set_existing_w_world(void);
void Observer_on_set_observer_set_existing_w_world_change_detection(void);
void Observer_on_set_observer_add_w_world(void);
void Observer_on_set_observer_remove_w_world(void);
void Observer_on_set_observer_delete_w_world(void);
void Observer_on_set_observer_new_in_table_w_world(void);
void Observer_on_set_multi_observer_add_w_world(void);
void Observer_multi_term_inheritable_component_owned(void);
void Observer_multi_term_inheritable_component_w_not_term(void);
void Observer_multi_term_inheritable_component_w_prefab_term(void);
void Observer_multi_term_inheritable_component_from_base(void);
void Observer_multi_term_inheritable_component_not_matched(void);
void Observer_on_add_before_edge(void);
void Observer_on_add_after_edge(void);
void Observer_on_add_wildcard_before_edge(void);
void Observer_on_add_wildcard_after_edge(void);
void Observer_on_add_R_wildcard_before_edge(void);
void Observer_on_add_R_wildcard_after_edge(void);
void Observer_on_add_wildcard_T_before_edge(void);
void Observer_on_add_wildcard_T_after_edge(void);
void Observer_on_add_wildcard_wildcard_before_edge(void);
void Observer_on_add_wildcard_wildcard_after_edge(void);
void Observer_on_add_any_before_edge(void);
void Observer_on_add_any_after_edge(void);
void Observer_on_remove_before_edge(void);
void Observer_on_remove_after_edge(void);
void Observer_on_remove_wildcard_before_edge(void);
void Observer_on_remove_wildcard_after_edge(void);
void Observer_on_remove_R_wildcard_before_edge(void);
void Observer_on_remove_R_wildcard_after_edge(void);
void Observer_on_remove_wildcard_T_before_edge(void);
void Observer_on_remove_wildcard_T_after_edge(void);
void Observer_on_remove_wildcard_wildcard_before_edge(void);
void Observer_on_remove_wildcard_wildcard_after_edge(void);
void Observer_on_remove_any_before_edge(void);
void Observer_on_remove_any_after_edge(void);
void Observer_2_terms_w_on_add(void);
void Observer_2_terms_w_on_remove(void);
void Observer_2_terms_w_on_set_value(void);
void Observer_2_terms_w_on_remove_value(void);
void Observer_2_terms_w_on_set_value_self_up(void);
void Observer_2_terms_w_on_remove_value_self_up(void);
void Observer_2_terms_w_on_add_2nd(void);
void Observer_2_terms_w_on_remove_2nd(void);
void Observer_2_pair_terms_w_on_add(void);
void Observer_2_pair_terms_w_on_remove(void);
void Observer_2_wildcard_pair_terms_w_on_add(void);
void Observer_2_wildcard_pair_terms_w_on_add_2_matching(void);
void Observer_2_wildcard_pair_terms_w_on_add_3_matching(void);
void Observer_2_wildcard_pair_terms_w_on_remove(void);
void Observer_on_set_n_entities(void);
void Observer_on_set_n_entities_2_comp(void);
void Observer_wildcard_pair_w_pred_component(void);
void Observer_wildcard_pair_w_obj_component(void);
void Observer_2_terms_1_not_w_on_add(void);
void Observer_2_terms_1_not_w_on_remove(void);
void Observer_2_terms_w_on_set(void);
void Observer_2_terms_w_un_set(void);
void Observer_3_terms_2_or_on_add(void);
void Observer_3_terms_2_or_on_remove(void);
void Observer_2_terms_w_from_entity_on_add(void);
void Observer_2_terms_on_remove_on_clear(void);
void Observer_2_terms_on_remove_on_delete(void);
void Observer_add_after_delete_observer(void);
void Observer_remove_after_delete_observer(void);
void Observer_delete_observer_w_ctx(void);
void Observer_update_ctx(void);
void Observer_init_failure_preserves_user_entity(void);
void Observer_partial_update_preserves_ctx(void);
void Observer_filter_w_strings(void);
void Observer_iter_type_set(void);
void Observer_readonly_term(void);
void Observer_trigger_on_prefab(void);
void Observer_trigger_on_disabled(void);
void Observer_unset_1_of_1(void);
void Observer_unset_1_of_2(void);
void Observer_unset_1_of_3(void);
void Observer_unset_on_delete_1(void);
void Observer_unset_on_delete_2(void);
void Observer_unset_on_delete_3(void);
void Observer_unset_on_fini_1(void);
void Observer_unset_on_fini_2(void);
void Observer_unset_on_fini_3(void);
void Observer_overlapping_unset_systems(void);
void Observer_unset_move_to_nonempty_table(void);
void Observer_write_in_unset(void);
void Observer_filter_term(void);
void Observer_2_terms_1_filter(void);
void Observer_3_terms_2_filter(void);
void Observer_and_from(void);
void Observer_or_from(void);
void Observer_and_from_empty(void);
void Observer_or_from_empty(void);
void Observer_and_from_empty_w_tag(void);
void Observer_or_from_empty_w_tag(void);
void Observer_or_from_child_init_error(void);
void Observer_notify_propagated_twice(void);
void Observer_on_add_yield_existing(void);
void Observer_on_add_yield_existing_2_tables(void);
void Observer_on_add_yield_existing_2_terms(void);
void Observer_on_add_yield_existing_wildcard(void);
void Observer_on_add_yield_existing_wildcard_multi(void);
void Observer_on_add_yield_existing_wildcard_multi_w_wildcard_pivot(void);
void Observer_on_remove_yield_existing(void);
void Observer_on_remove_yield_existing_2_tables(void);
void Observer_on_remove_yield_existing_2_terms(void);
void Observer_on_remove_yield_existing_wildcard(void);
void Observer_on_remove_yield_existing_wildcard_multi(void);
void Observer_on_remove_yield_existing_wildcard_multi_w_wildcard_pivot(void);
void Observer_on_add_remove_yield_existing(void);
void Observer_on_add_remove_yield_existing_flags(void);
void Observer_on_add_remove_no_on_add_yield_existing(void);
void Observer_on_add_remove_no_on_remove_yield_existing(void);
void Observer_yield_existing_flags_w_multi_observer(void);
void Observer_yield_on_create_without_on_add(void);
void Observer_yield_on_delete_without_on_remove(void);
void Observer_yield_existing_w_not_first_term(void);
void Observer_on_add_yield_existing_skip_prefab(void);
void Observer_on_add_yield_existing_skip_disabled(void);
void Observer_on_remove_yield_existing_skip_prefab(void);
void Observer_on_remove_yield_existing_skip_disabled(void);
void Observer_on_add_yield_existing_match_prefab(void);
void Observer_observer_superset_wildcard(void);
void Observer_observer_superset_wildcard_add_isa(void);
void Observer_observer_superset_wildcard_add_isa_at_offset(void);
void Observer_on_set_w_tag(void);
void Observer_mixed_on_set_w_tag(void);
void Observer_mixed_un_set_w_tag(void);
void Observer_match_base_w_id_at_offset(void);
void Observer_custom_run_action(void);
void Observer_custom_run_action_2_terms(void);
void Observer_custom_run_action_w_iter_next_2_terms(void);
void Observer_custom_run_action_w_field(void);
void Observer_custom_run_action_w_2_fields(void);
void Observer_custom_run_action_twice(void);
void Observer_custom_run_w_yield_existing(void);
void Observer_custom_run_w_yield_existing_1_field(void);
void Observer_custom_run_w_yield_existing_1_field_w_callback(void);
void Observer_custom_run_w_yield_existing_2_fields(void);
void Observer_custom_run_w_yield_existing_2_fields_w_callback(void);
void Observer_read_in_on_remove_after_add_other_w_not(void);
void Observer_observer_w_short_notation(void);
void Observer_observer_w_filter_term(void);
void Observer_multi_observer_w_ctx_free(void);
void Observer_propagate_after_on_delete_clear_action(void);
void Observer_on_add_after_batch_w_exclusive_adds(void);
void Observer_propagate_match_relationship_w_self_up(void);
void Observer_propagate_match_relationship_w_up(void);
void Observer_propagate_isa_of_parent_add(void);
void Observer_propagate_isa_of_parent_remove(void);
void Observer_propagate_isa_of_parent_set(void);
void Observer_propagate_add_childof_of_parent(void);
void Observer_propagate_add_childof_of_parent_w_siblings(void);
void Observer_propagate_add_childof_w_parent_w_base(void);
void Observer_propagate_remove_childof_w_parent_w_base(void);
void Observer_propagate_remove_childof_of_parent(void);
void Observer_propagate_add_isa_of_parent(void);
void Observer_propagate_remove_isa_of_parent(void);
void Observer_propagate_add_childof_of_base(void);
void Observer_propagate_remove_childof_of_base(void);
void Observer_emit_for_parent_w_prefab_child_and_instance(void);
void Observer_query_eval_w_component_that_triggered_observer(void);
void Observer_query_eval_w_pair_first_var_that_triggered_observer(void);
void Observer_query_eval_w_pair_second_var_that_triggered_observer(void);
void Observer_query_eval_w_pair_both_vars_that_triggered_observer(void);
void Observer_observer_w_2_fixed_src(void);
void Observer_1_term_wildcard_batched(void);
void Observer_2_terms_wildcard_batched(void);
void Observer_1_term_var_batched(void);
void Observer_2_terms_var_batched(void);
void Observer_2_terms_var_src_w_trait_batched(void);
void Observer_emit_for_recreated_id_after_remove_all(void);
void Observer_emit_for_recreated_id_after_remove_all_wildcard(void);
void Observer_emit_for_recreated_id_after_delete_with(void);
void Observer_emit_for_recreated_id_after_delete_with_wildcard(void);
void Observer_delete_observed_id(void);
void Observer_delete_observed_rel(void);
void Observer_delete_observed_tgt(void);
void Observer_on_add_2_pairs_w_uni_observer(void);
void Observer_on_add_2_pairs_w_multi_observer(void);
void Observer_on_set_2_pairs_w_uni_observer(void);
void Observer_on_set_2_pairs_w_multi_observer(void);
void Observer_on_remove_target_from_base_at_offset(void);
void Observer_on_remove_target_component_from_base_at_offset(void);
void Observer_filter_observer_after_observer(void);
void Observer_notify_after_defer_batched(void);
void Observer_notify_after_defer_batched_2_entities_in_table(void);
void Observer_notify_after_defer_batched_2_entities_in_table_w_tgt(void);
void Observer_wildcard_propagate_w_other_table(void);
void Observer_add_in_on_add_yield_existing(void);
void Observer_add_in_on_add_yield_existing_multi(void);
void Observer_add_in_on_remove_yield_existing(void);
void Observer_add_in_on_remove_yield_existing_multi(void);
void Observer_prefab_observer_no_query(void);
void Observer_disabled_observer_no_query(void);
void Observer_disable_observer(void);
void Observer_disable_observer_before_create(void);
void Observer_disable_multi_observer_before_create(void);
void Observer_disable_observer_module(void);
void Observer_disable_observer_module_nested(void);
void Observer_disable_observer_and_module(void);
void Observer_disable_multi_observer(void);
void Observer_disable_multi_observer_module(void);
void Observer_disable_multi_observer_module_nested(void);
void Observer_disable_multi_observer_and_module(void);
void Observer_disable_observer_deferred(void);
void Observer_disable_observer_module_deferred(void);
void Observer_enable_observer_w_remove_all(void);
void Observer_enable_observer_module_w_remove_all(void);
void Observer_tag_w_on_set_and_on_add(void);
void Observer_tag_w_on_set_and_on_add_reverse(void);
void Observer_on_add_pair_w_rel_any(void);
void Observer_on_remove_pair_w_rel_any(void);
void Observer_on_add_pair_w_tgt_any(void);
void Observer_on_remove_pair_w_tgt_any(void);
void Observer_on_add_pair_w_any_any(void);
void Observer_on_remove_pair_w_any_any(void);
void Observer_on_add_any(void);
void Observer_on_remove_any(void);
void Observer_get_filter(void);
void Observer_multi_observer_eval_count(void);
void Observer_yield_existing_uni_no_this(void);
void Observer_yield_existing_multi_no_this(void);
void Observer_observer_no_id_in_scope(void);
void Observer_register_comp_in_emit_named_entity(void);
void Observer_register_comp_w_macro_in_emit_named_entity(void);
void Observer_add_to_self_in_emit_entity(void);
void Observer_on_set_w_not_tag(void);
void Observer_on_set_w_not_component(void);
void Observer_wildcard_event(void);
void Observer_register_callback_after_run(void);
void Observer_register_run_after_callback(void);
void Observer_register_callback_after_run_ctx(void);
void Observer_register_run_after_callback_ctx(void);
void Observer_on_add_after_new_w_table(void);
void Observer_ref_flag_term_1(void);
void Observer_ref_flag_term_2(void);
void Observer_forward_up_flag_term_1(void);
void Observer_forward_up_flag_term_2(void);
void Observer_propagate_up_flag_term_1(void);
void Observer_propagate_up_flag_term_2(void);
void Observer_row_flag_term_1(void);
void Observer_row_flag_term_2(void);
void Observer_not_term_w_cached_query(void);
void Observer_ref_fields_after_observer_w_fixed_source(void);
void Observer_on_add_optional(void);
void Observer_on_remove_optional(void);
void Observer_on_add_multi_optional(void);
void Observer_on_remove_multi_optional(void);
void Observer_on_add_multi_only_optional(void);
void Observer_on_add_only_optional_w_other_component(void);
void Observer_on_add_only_optional_w_fixed_source_first(void);
void Observer_on_remove_multi_only_optional(void);
void Observer_on_add_multi_observers_w_prefab_instance(void);
void Observer_on_add_overlapping_multi_observers_w_prefab_instance(void);
void Observer_mask_propagated_component_after_reparent(void);
void Observer_2_up_terms_w_batched_add(void);
void Observer_on_table_create(void);
void Observer_on_table_create_is_deferred(void);
void Observer_on_table_create_is_deferred_batched(void);
void Observer_2_children_w_deferred_set(void);
void Observer_on_add_on_set_w_not_term(void);
void Observer_on_add_on_set_w_not_2_terms(void);
void Observer_observer_w_vars(void);
void Observer_observer_w_invalid_expr(void);
void Observer_create_observer_before_in_use_w_delete_component(void);
void Observer_create_observer_after_in_use_w_delete_component(void);
void Observer_create_trivial_component_observer_before_in_use_w_delete_component(void);
void Observer_create_trivial_component_observer_after_in_use_w_delete_component(void);
void Observer_create_trivial_pair_observer_before_in_use_w_delete_component(void);
void Observer_create_trivial_pair_observer_after_in_use_w_delete_component(void);
void Observer_create_multi_observer_before_in_use_w_delete_component(void);
void Observer_create_multi_observer_after_in_use_w_delete_component(void);
void Observer_on_set_override_after_on_add(void);
void Observer_on_set_two_overrides_after_on_add(void);
void Observer_1_term_on_add_is_set(void);
void Observer_1_term_on_remove_is_set(void);
void Observer_1_term_on_set_is_set(void);
void Observer_1_term_on_add_is_set_component(void);
void Observer_1_term_on_remove_is_set_component(void);
void Observer_2_terms_on_add_is_set(void);
void Observer_2_terms_on_remove_is_set(void);
void Observer_2_terms_on_set_is_set(void);
void Observer_2_terms_on_add_is_set_component(void);
void Observer_2_terms_on_remove_is_set_component(void);
void Observer_1_term_on_add_yield_existing_is_set(void);
void Observer_1_term_on_add_yield_existing_is_set_component(void);
void Observer_1_term_on_set_yield_existing_is_set(void);
void Observer_2_terms_on_add_yield_existing_is_set(void);
void Observer_2_terms_on_add_yield_existing_is_set_component(void);
void Observer_2_terms_on_set_yield_existing_is_set(void);
void Observer_2_singleton_terms_on_add(void);
void Observer_2_singleton_terms_on_remove(void);
void Observer_2_singleton_terms_on_set(void);
void Observer_yield_existing_on_remove(void);
void Observer_yield_existing_on_remove_singleton(void);
void Observer_yield_existing_on_remove_static_source(void);
void Observer_yield_existing_on_remove_deleted_static_source(void);
void Observer_on_set_singleton_set_component_named_entity(void);
void Observer_on_add_this_w_singleton_set_after_this(void);
void Observer_on_add_this_w_singleton_set_before_this(void);
void Observer_on_add_this_w_fixed_src_set_after_this(void);
void Observer_on_add_this_w_fixed_src_batched(void);
void Observer_on_set_this_w_singleton_set_after_2_entities(void);
void Observer_on_remove_this_w_singleton_remove_singleton(void);
void Observer_1_term_field_size(void);
void Observer_2_terms_field_size(void);
void Observer_1_up_term_field_size(void);
void Observer_2_up_terms_field_size(void);
void Observer_1_fixed_src_term_field_size(void);
void Observer_2_fixed_src_terms_field_size(void);
void Observer_1_singleton_term_field_size(void);
void Observer_2_singleton_terms_field_size(void);
void Observer_1_on_set_overridden_term_field_size(void);
void Observer_2_on_set_overridden_terms_field_size(void);
void Observer_1_on_set_after_remove_overridden_term_field_size(void);
void Observer_2_on_set_after_remove_overridden_terms_field_size(void);
void Observer_1_on_set_after_remove_overridden_term_field_size_defer(void);
void Observer_2_on_set_after_remove_overridden_terms_field_size_defer(void);
void Observer_1_term_field_size_w_tag(void);
void Observer_2_terms_field_size_w_tag(void);
void Observer_1_up_term_field_size_w_tag(void);
void Observer_2_up_terms_field_size_w_tag(void);
void Observer_1_fixed_src_term_field_size_w_tag(void);
void Observer_2_fixed_src_terms_field_size_w_tag(void);
void Observer_1_singleton_term_field_size_w_tag(void);
void Observer_2_singleton_terms_field_size_w_tag(void);
void Observer_1_on_set_overridden_term_field_size_w_tag(void);
void Observer_2_on_set_overridden_terms_field_size_w_tag(void);
void Observer_create_observer_in_observer(void);
void Observer_on_add_childof_w_parent_component(void);
void Observer_on_add_childof_w_parent_component_observer_after_table(void);
void Observer_on_add_childof_wildcard_w_parent_component(void);
void Observer_on_add_childof_any_w_parent_component(void);
void Observer_on_remove_childof_w_parent_component(void);
void Observer_on_add_childof_w_parent_component_multi_term(void);
void Observer_on_add_childof_wildcard_w_parent_component_multi_term(void);
void Observer_on_add_childof_wildcard_w_parent_component_multi_term_after_shrink(void);
void Observer_on_add_childof_wildcard_w_parent_component_multi_term_delete_observer(void);
void Observer_on_add_childof_any_w_parent_component_multi_term(void);
void Observer_on_remove_childof_w_parent_component_multi_term(void);
void Observer_up_forward_w_parent_component(void);
void Observer_up_propagate_w_parent_component(void);
void Observer_up_forward_w_parent_component_2_levels(void);
void Observer_up_forward_w_parent_component_2_levels_reverse(void);
void Observer_up_propagate_w_parent_component_2_levels(void);
void Observer_up_forward_w_parent_component_2_levels_mixed_1(void);
void Observer_up_forward_w_parent_component_2_levels_mixed_2(void);
void Observer_up_propagate_w_parent_component_2_levels_mixed_1(void);
void Observer_up_propagate_w_parent_component_2_levels_mixed_2(void);
void Observer_self_up_forward_w_parent_component(void);
void Observer_self_up_propagate_w_parent_component(void);
void Observer_self_up_forward_w_parent_component_2_levels(void);
void Observer_self_up_forward_w_parent_component_2_levels_reverse(void);
void Observer_self_up_propagate_w_parent_component_2_levels(void);
void Observer_self_up_forward_w_parent_component_2_levels_mixed_1(void);
void Observer_self_up_forward_w_parent_component_2_levels_mixed_2(void);
void Observer_self_up_propagate_w_parent_component_2_levels_mixed_1(void);
void Observer_self_up_propagate_w_parent_component_2_levels_mixed_2(void);
void Observer_up_forward_w_parent_component_reparent(void);
void Observer_self_up_forward_w_parent_component_reparent(void);
void Observer_up_propagate_w_parent_component_on_set(void);
void Observer_self_up_propagate_w_parent_component_on_set(void);
void Observer_up_forward_w_recycled_tag_generation_collision(void);
void Observer_on_add_w_recycled_component_generation_collision(void);
void Observer_forward_up_propagate_w_field(void);
void Observer_parent_on_set_w_exclusive_pair(void);
void Observer_cache_test_1(void);
void Observer_cache_test_2(void);
void Observer_cache_test_3(void);
void Observer_cache_test_4(void);
void Observer_cache_test_5(void);
void Observer_cache_test_6(void);
void Observer_cache_test_7(void);
void Observer_cache_test_8(void);
void Observer_cache_test_9(void);
void Observer_cache_test_10(void);
void Observer_cache_test_11(void);
void Observer_cache_test_12(void);
void Observer_cache_test_13(void);
void Observer_cache_test_14(void);
void Observer_cache_test_15(void);
void Observer_cache_test_16(void);
void Observer_cache_test_17(void);
void Observer_multi_term_on_set_w_base_and_3_instances_in_different_tables(void);
void Observer_propagate_isa_two_bases_dirty_reachable_cache(void);
void Observer_propagate_on_set_2_lvls(void);
void Observer_propagate_on_set_2_lvls_2_terms(void);
void Observer_propagate_masked_add_to_grandparent(void);
void Observer_propagate_masked_remove_from_grandparent(void);
void Observer_propagate_add_to_grandparent_invoked_for_parent(void);
void Observer_propagate_up_add_to_parent_w_child_owned(void);
void Observer_propagate_self_up_add_to_parent_w_child_owned(void);
void Observer_propagate_up_remove_from_parent_w_child_owned(void);
void Observer_propagate_self_up_remove_from_parent_w_child_owned(void);
void Observer_propagate_remove_from_parent_w_grandparent_owned(void);
void Observer_propagate_add_to_parent_w_grandparent_owned(void);
void Observer_propagate_add_to_grandparent(void);
void Observer_propagate_remove_from_grandparent(void);
void Observer_propagate_add_to_parent_w_subtree(void);
void Observer_propagate_add_stops_at_owned_table(void);
void Observer_propagate_reparent_w_both_parents_owned(void);
void Observer_propagate_reparent_from_owned_to_empty_parent(void);
void Observer_propagate_reparent_from_empty_to_owned_parent(void);
void Observer_propagate_reparent_parent_w_subtree(void);
void Observer_propagate_unparent_w_parent_owned(void);
void Observer_propagate_remove_first_wildcard_pair(void);
void Observer_propagate_add_second_wildcard_pair(void);
void Observer_propagate_isa_add_to_base(void);
void Observer_propagate_isa_remove_from_base(void);
void Observer_propagate_isa_remove_from_base_w_second_base(void);
void Observer_propagate_isa_add_to_second_base(void);
void Observer_propagate_isa_masked_add_to_base_of_base(void);
void Observer_propagate_isa_add_to_base_of_base(void);
void Observer_propagate_custom_rel_add_to_target(void);
void Observer_propagate_custom_rel_remove_from_target(void);
void Observer_propagate_custom_rel_masked_add(void);
void Observer_propagate_add_to_grandparent_w_parent_inherited(void);
void Observer_single_term_observer_w_var_get_var_pair_second_on_add(void);
void Observer_single_term_observer_w_var_get_var_pair_second_on_remove(void);
void Observer_single_term_observer_w_var_get_var_pair_first_on_add(void);
void Observer_single_term_observer_w_var_get_var_pair_both_vars_on_add(void);
void Observer_single_term_observer_w_var_get_var_pair_second_on_set(void);
void Observer_single_term_observer_w_var_get_var_pair_second_w_generation(void);
void Observer_single_term_observer_w_var_get_var_nested_invoke(void);
void Observer_single_term_observer_w_var_get_var_pair_second_on_delete_target(void);
void Observer_single_term_observer_wo_var_invoked_once_per_event(void);
void Observer_on_set_up_then_parent_move_add_grandchild(void);
void Observer_not_term_on_remove_add_negated_id_in_populated_table(void);
void Observer_not_term_on_add_remove_negated_id_in_populated_table(void);
void Observer_not_term_on_remove_add_negated_id_in_populated_table_w_data(void);
void Observer_not_term_on_add_remove_negated_id_in_populated_table_w_data(void);
void Observer_on_remove_delete_other_in_same_table_on_delete(void);
void Observer_on_remove_delete_other_in_same_table_on_remove(void);
void Observer_no_terms_custom_event(void);
void Observer_no_terms_custom_event_w_src(void);
void Observer_no_terms_on_add(void);
void Observer_not_term_on_remove_batched_w_remove(void);
void Observer_not_term_on_add_batched_w_add(void);
void Observer_not_term_on_remove_other_entity_matches_up_parent(void);
void Observer_not_term_on_remove_other_entity_matches_dont_fragment(void);
void Observer_on_add_dont_fragment_rel_w_var_target(void);
void Observer_up_observer_propagated_other_rel_restores_state(void);
void Observer_emit_parent_component_whole_table(void);
void Observer_global_observer_run_w_iter_next(void);
void Observer_on_add_up_isa_adds_to_base(void);
void Observer_on_add_up_isa_removes_from_base(void);
void Observer_on_add_up_isa_removes_from_base_propagate(void);
void Observer_on_add_up_isa_adds_to_base_propagate(void);
void Observer_yield_existing_deletes_other_observer(void);
void Observer_on_remove_up_delete_grandparent_nonfragmenting(void);
void Observer_multi_observer_event_id_past_int32_max(void);
void Observer_on_remove_other_table_on_delete(void);
void Observer_on_remove_other_table_on_delete_with(void);
void Observer_on_remove_other_table_on_delete_w_parent(void);
void Observer_wildcard_observer_w_dont_keep_alive_delete_relationship(void);
void Observer_on_add_new_table_after_delete_wildcard_event_observer(void);
void Observer_on_remove_2_terms_up_delete_parent_by_dont_fragment_target(void);
void Observer_on_add_observer_delete_entity_during_set(void);
void Observer_field_is_writeonly_1_component(void);
void Observer_or_w_childof_0_as_last_term(void);
void Observer_or_w_childof_0_as_first_term(void);
void Observer_run_iter_fini_w_other_observers(void);
void Observer_on_remove_dont_fragment_pair_after_delete_target(void);
void Observer_get_this_var_1_term(void);
void Observer_get_this_var_2_terms(void);
void Observer_childof_0_src_table_only(void);
void Observer_on_table_create_add_to_entity_that_creates_table(void);
void Observer_on_remove_2_terms_childof_remove_all_from_multiple_children(void);
void Observer_on_remove_replaced_exclusive_pair_after_replacing(void);
void Observer_on_remove_replaced_childof_after_replacing(void);
void Observer_run_iter_fini_2_terms(void);
void Observer_on_add_up_childof_after_add_other_traversable_pair_to_parent(void);

// Testsuite 'ObserverOnSet'
void ObserverOnSet_set_1_of_1(void);
void ObserverOnSet_set_1_of_2(void);
void ObserverOnSet_set_1_of_3(void);
void ObserverOnSet_set_1_of_2_1_from_base(void);
void ObserverOnSet_set_1_of_3_1_from_base(void);
void ObserverOnSet_add_base(void);
void ObserverOnSet_add_base_to_1_overridden(void);
void ObserverOnSet_add_base_to_2_overridden(void);
void ObserverOnSet_add_base_to_1_of_2_overridden(void);
void ObserverOnSet_on_set_after_remove_override(void);
void ObserverOnSet_on_set_after_remove_override_isa_before_add(void);
void ObserverOnSet_on_set_w_override_after_delete(void);
void ObserverOnSet_on_set_w_override_after_clear(void);
void ObserverOnSet_on_set_w_override_after_delete_w_ecs_init(void);
void ObserverOnSet_on_set_w_2_overrides(void);
void ObserverOnSet_no_set_after_remove_base(void);
void ObserverOnSet_add_to_current_in_on_set(void);
void ObserverOnSet_remove_from_current_in_on_set(void);
void ObserverOnSet_remove_set_component_in_on_set(void);
void ObserverOnSet_match_table_created_w_add_in_on_set(void);
void ObserverOnSet_set_optional(void);
void ObserverOnSet_set_optional_one_term(void);
void ObserverOnSet_set_optional_one_term_16_bytes(void);
void ObserverOnSet_set_from_nothing(void);
void ObserverOnSet_add_0_entity_in_on_set(void);
void ObserverOnSet_on_set_prefab(void);
void ObserverOnSet_on_set_event_for_auto_override(void);
void ObserverOnSet_on_set_event_for_auto_override_self_up(void);
void ObserverOnSet_on_set_event_for_remove_override(void);
void ObserverOnSet_on_set_event_for_remove_override_self_up(void);

// Testsuite 'TriggerOnAdd'
void TriggerOnAdd_setup(void);
void TriggerOnAdd_new_match_1_of_1(void);
void TriggerOnAdd_new_match_1_of_2(void);
void TriggerOnAdd_new_no_match_1(void);
void TriggerOnAdd_new_w_count_match_1_of_1(void);
void TriggerOnAdd_add_match_1_of_1(void);
void TriggerOnAdd_add_match_1_of_2(void);
void TriggerOnAdd_add_no_match_1(void);
void TriggerOnAdd_set_match_1_of_1(void);
void TriggerOnAdd_set_no_match_1(void);
void TriggerOnAdd_clone_match_1_of_1(void);
void TriggerOnAdd_clone_match_1_of_2(void);
void TriggerOnAdd_add_again_1(void);
void TriggerOnAdd_set_again_1(void);
void TriggerOnAdd_add_again_2(void);
void TriggerOnAdd_override_after_add_in_on_add(void);
void TriggerOnAdd_set_after_add_in_on_add(void);
void TriggerOnAdd_add_again_in_progress(void);
void TriggerOnAdd_add_in_progress_before_system_def(void);
void TriggerOnAdd_2_systems_w_table_creation(void);
void TriggerOnAdd_2_systems_w_table_creation_in_progress(void);
void TriggerOnAdd_sys_context(void);
void TriggerOnAdd_get_sys_context_from_param(void);
void TriggerOnAdd_on_add_in_on_add(void);
void TriggerOnAdd_on_remove_in_on_add(void);
void TriggerOnAdd_on_set_in_on_add(void);
void TriggerOnAdd_on_add_in_on_update(void);
void TriggerOnAdd_emplace(void);
void TriggerOnAdd_add_after_delete_trigger(void);
void TriggerOnAdd_add_after_delete_wildcard_id_trigger(void);

// Testsuite 'TriggerOnRemove'
void TriggerOnRemove_remove(void);
void TriggerOnRemove_remove_no_match(void);
void TriggerOnRemove_delete(void);
void TriggerOnRemove_delete_no_match(void);
void TriggerOnRemove_remove_watched(void);
void TriggerOnRemove_delete_watched(void);
void TriggerOnRemove_on_remove_in_on_update(void);
void TriggerOnRemove_valid_entity_after_delete(void);
void TriggerOnRemove_remove_after_delete_trigger(void);
void TriggerOnRemove_remove_after_delete_wildcard_id_trigger(void);
void TriggerOnRemove_has_removed_tag_trigger_1_tag(void);
void TriggerOnRemove_has_removed_tag_trigger_2_tags(void);

// Testsuite 'TriggerOnSet'
void TriggerOnSet_set(void);
void TriggerOnSet_set_new(void);
void TriggerOnSet_set_again(void);
void TriggerOnSet_clone(void);
void TriggerOnSet_clone_w_value(void);
void TriggerOnSet_set_and_add_system(void);
void TriggerOnSet_on_set_after_override(void);
void TriggerOnSet_on_set_after_override_w_new(void);
void TriggerOnSet_on_set_after_override_w_new_w_count(void);
void TriggerOnSet_on_set_after_override_1_of_2_overridden(void);
void TriggerOnSet_on_set_after_remove_override(void);
void TriggerOnSet_emplace(void);

// Testsuite 'Monitor'
void Monitor_1_comp(void);
void Monitor_2_comps(void);
void Monitor_1_comp_1_not(void);
void Monitor_1_parent(void);
void Monitor_1_comp_1_parent(void);
void Monitor_1_comp_prefab_new(void);
void Monitor_1_comp_prefab_add(void);
void Monitor_monitor_w_and(void);
void Monitor_monitor_w_or(void);
void Monitor_monitor_w_not(void);
void Monitor_monitor_w_optional(void);
void Monitor_monitor_w_superset(void);
void Monitor_monitor_w_self_superset(void);
void Monitor_monitor_w_wildcard(void);
void Monitor_monitor_at_fini(void);
void Monitor_monitor_other_table(void);
void Monitor_monitor_component(void);
void Monitor_yield_existing(void);
void Monitor_monitor_w_not_childof_wildcard(void);
void Monitor_monitor_w_neq_name(void);
void Monitor_monitor_w_parent_nonfragmenting_reparent(void);
void Monitor_not_only_new_empty(void);
void Monitor_not_only_delete_empty(void);
void Monitor_not_only_delete_w_component(void);
void Monitor_not_only_add_component(void);
void Monitor_not_only_new_child(void);
void Monitor_not_only_delete_child(void);
void Monitor_optional_only_new_empty(void);
void Monitor_optional_only_delete_w_component(void);
void Monitor_on_add_any_not_invoked_for_new_empty(void);
void Monitor_on_remove_any_not_invoked_for_delete_empty(void);
void Monitor_delete_pair_target_in_use(void);
void Monitor_dont_keep_alive_delete_pair_target(void);
void Monitor_dont_keep_alive_single_term_delete_target(void);
void Monitor_not_only_w_run_bypass_query(void);
void Monitor_childof_not_add_remove_not(void);
void Monitor_childof_not_add_remove_not_nonfragmenting(void);
void Monitor_childof_not_sibling_nonfragmenting(void);
void Monitor_childof_not_reparent(void);
void Monitor_childof_not_reparent_nonfragmenting(void);
void Monitor_childof_not_new_w_not(void);
void Monitor_childof_not_delete(void);
void Monitor_childof_not_delete_nonfragmenting(void);
void Monitor_childof_component_not_nonfragmenting(void);
void Monitor_monitor_adds_to_entity_from_entity_init(void);
void Monitor_childof_wildcard_delete_nonfragmenting(void);
void Monitor_up_delete_grandparent_nonfragmenting(void);
void Monitor_or_chain_first_delete(void);
void Monitor_or_chain_first_clear(void);
void Monitor_new_entity_on_stage_in_monitor_w_not_term(void);

// Testsuite 'Prefab'
void Prefab_setup(void);
void Prefab_disable_prefab_w_isa_variant(void);
void Prefab_new_w_prefab(void);
void Prefab_new_w_count_prefab(void);
void Prefab_new_w_type_w_prefab(void);
void Prefab_add_prefab(void);
void Prefab_remove_prefab_after_new(void);
void Prefab_remove_prefab_after_add(void);
void Prefab_override_component(void);
void Prefab_override_remove_component(void);
void Prefab_override_2_of_3_components_1_self(void);
void Prefab_new_type_w_1_override(void);
void Prefab_new_type_w_2_overrides(void);
void Prefab_get_ptr_prefab(void);
void Prefab_iterate_w_prefab_shared(void);
void Prefab_match_entity_prefab_w_system_optional(void);
void Prefab_prefab_in_system_expr(void);
void Prefab_dont_match_prefab(void);
void Prefab_has_on_instantiate_override(void);
void Prefab_has_on_instantiate_inherit(void);
void Prefab_has_on_instantiate_dont_inherit(void);
void Prefab_new_w_count_w_override(void);
void Prefab_new_w_count_w_override_w_on_set_hook(void);
void Prefab_override_2_components_different_size(void);
void Prefab_ignore_prefab_parent_component(void);
void Prefab_match_table_created_in_progress(void);
void Prefab_prefab_w_1_child(void);
void Prefab_prefab_w_2_children(void);
void Prefab_prefab_w_grandchild(void);
void Prefab_prefab_tree_1_2_1(void);
void Prefab_prefab_w_base_w_child(void);
void Prefab_prefab_w_child_w_base(void);
void Prefab_prefab_w_child_w_base_w_children(void);
void Prefab_prefab_w_child_new_w_count(void);
void Prefab_prefab_auto_override_child_component(void);
void Prefab_ignore_on_add(void);
void Prefab_ignore_on_remove(void);
void Prefab_ignore_on_set(void);
void Prefab_on_set_on_instance(void);
void Prefab_instantiate_in_progress(void);
void Prefab_copy_from_prefab_in_progress(void);
void Prefab_copy_from_prefab_first_instance_in_progress(void);
void Prefab_ref_after_realloc(void);
void Prefab_revalidate_ref_w_mixed_table_refs(void);
void Prefab_no_overwrite_on_2nd_add(void);
void Prefab_no_overwrite_on_2nd_add_in_progress(void);
void Prefab_no_instantiate_on_2nd_add(void);
void Prefab_no_instantiate_on_2nd_add_in_progress(void);
void Prefab_nested_prefab_in_progress_w_count(void);
void Prefab_nested_prefab_in_progress_w_count_set_after_override(void);
void Prefab_get_ptr_from_prefab_from_new_table_in_progress(void);
void Prefab_match_base(void);
void Prefab_match_base_after_add_in_prev_phase(void);
void Prefab_override_watched_prefab(void);
void Prefab_rematch_twice(void);
void Prefab_add_to_empty_base_in_system(void);
void Prefab_inherit_disabled(void);
void Prefab_clone_after_inherit_in_on_add(void);
void Prefab_override_from_nested(void);
void Prefab_create_multiple_nested_w_on_set(void);
void Prefab_create_multiple_nested_w_on_set_in_progress(void);
void Prefab_single_on_set_on_child_w_override(void);
void Prefab_auto_override(void);
void Prefab_auto_override_2(void);
void Prefab_auto_override_nested(void);
void Prefab_auto_override_pair(void);
void Prefab_auto_override_pair_w_component(void);
void Prefab_auto_override_2_pairs(void);
void Prefab_auto_override_2_pairs_w_component(void);
void Prefab_auto_override_2_pairs_same_obj(void);
void Prefab_prefab_instanceof_hierarchy(void);
void Prefab_override_tag(void);
void Prefab_empty_prefab(void);
void Prefab_instanceof_0(void);
void Prefab_instantiate_empty_child_table(void);
void Prefab_instantiate_emptied_child_table(void);
void Prefab_override_2_prefabs(void);
void Prefab_rematch_after_add_instanceof_to_parent(void);
void Prefab_child_of_instance(void);
void Prefab_rematch_after_prefab_delete(void);
void Prefab_add_tag_w_low_id_to_instance(void);
void Prefab_get_type_after_base_add(void);
void Prefab_get_type_after_recycled_base_add(void);
void Prefab_new_w_recycled_base(void);
void Prefab_add_recycled_base(void);
void Prefab_remove_recycled_base(void);
void Prefab_get_from_recycled_base(void);
void Prefab_override_from_recycled_base(void);
void Prefab_remove_override_from_recycled_base(void);
void Prefab_instantiate_tree_from_recycled_base(void);
void Prefab_rematch_after_add_to_recycled_base(void);
void Prefab_get_tag_from_2nd_base(void);
void Prefab_get_component_from_2nd_base(void);
void Prefab_get_component_from_1st_base(void);
void Prefab_get_component_from_2nd_base_of_base(void);
void Prefab_get_component_from_1st_base_of_base(void);
void Prefab_get_component_from_2nd_base_prefab_base(void);
void Prefab_get_component_from_1st_base_prefab_base(void);
void Prefab_get_component_from_2nd_base_of_base_prefab_base(void);
void Prefab_get_component_from_1st_base_of_base_prefab_base(void);
void Prefab_fail_on_override_final(void);
void Prefab_instantiate_tree_once(void);
void Prefab_nested_prefab_w_named_children(void);
void Prefab_dont_copy_children_for_non_prefab_base(void);
void Prefab_get_component_pair_from_base(void);
void Prefab_get_component_pair_from_prefab_base(void);
void Prefab_override_dont_inherit(void);
void Prefab_prefab_child_w_dont_inherit_component(void);
void Prefab_prefab_child_override(void);
void Prefab_prefab_child_override_w_exclusive_pair(void);
void Prefab_override_twice_w_add(void);
void Prefab_override_twice_w_set(void);
void Prefab_auto_override_copy_once(void);
void Prefab_always_override(void);
void Prefab_always_override_pair(void);
void Prefab_child_of_prefab_is_prefab(void);
void Prefab_child_of_prefab_w_prefab_is_prefab(void);
void Prefab_child_of_prefab_w_prefab_is_prefab_w_component(void);
void Prefab_override_exclusive(void);
void Prefab_override_exclusive_2_lvls(void);
void Prefab_hierarchy_w_recycled_id(void);
void Prefab_disable_prefab(void);
void Prefab_disable_nested_prefab(void);
void Prefab_prefab_w_children_w_isa_auto_override(void);
void Prefab_prefab_child_w_override(void);
void Prefab_prefab_child_w_override_and_higher_component(void);
void Prefab_prefab_child_w_override_and_lower_component(void);
void Prefab_prefab_1_child_offset_id(void);
void Prefab_prefab_2_children_offset_id(void);
void Prefab_prefab_3_children_offset_id(void);
void Prefab_prefab_2_children_2_types_offset_id(void);
void Prefab_prefab_3_children_3_types_offset_id(void);
void Prefab_prefab_2_children_2_types_reverse_offset_id(void);
void Prefab_prefab_3_children_3_types_reverse_offset_id(void);
void Prefab_prefab_2_lvl_nested_children_offset_id(void);
void Prefab_prefab_3_lvl_nested_children_offset_id(void);
void Prefab_prefab_recycled_children_offset_id(void);
void Prefab_prefab_recycled_instance_offset_id(void);
void Prefab_prefab_children_recycled_offset_id(void);
void Prefab_prefab_recycled_children_recycled_offset_id(void);
void Prefab_prefab_recycled_children_recycled_offset_id_different_generation(void);
void Prefab_prefab_1_child_offset_id_occupied(void);
void Prefab_prefab_1_child_offset_id_recycled_occupied(void);
void Prefab_prefab_child_offset_w_smaller_child_id(void);
void Prefab_prefab_children_w_gap_id(void);
void Prefab_prefab_ordered_children_1_child_offset_id(void);
void Prefab_prefab_ordered_children_2_children_offset_id(void);
void Prefab_prefab_ordered_children_3_children_offset_id(void);
void Prefab_prefab_ordered_children_2_children_2_types_offset_id(void);
void Prefab_prefab_ordered_children_3_children_3_types_offset_id(void);
void Prefab_prefab_ordered_children_2_children_2_types_reverse_offset_id(void);
void Prefab_prefab_ordered_children_3_children_3_types_reverse_offset_id(void);
void Prefab_prefab_ordered_children_2_lvl_nested_children_offset_id(void);
void Prefab_prefab_ordered_children_3_lvl_nested_children_offset_id(void);
void Prefab_prefab_ordered_children_recycled_children_offset_id(void);
void Prefab_prefab_ordered_children_recycled_instance_offset_id(void);
void Prefab_prefab_ordered_children_children_recycled_offset_id(void);
void Prefab_prefab_ordered_children_recycled_children_recycled_offset_id(void);
void Prefab_prefab_ordered_children_recycled_children_recycled_offset_id_different_generation(void);
void Prefab_prefab_ordered_children_1_child_offset_id_occupied(void);
void Prefab_prefab_ordered_children_1_child_offset_id_recycled_occupied(void);
void Prefab_prefab_ordered_children_child_offset_w_smaller_child_id(void);
void Prefab_prefab_w_union(void);
void Prefab_prefab_child_w_union(void);
void Prefab_prefab_w_union_and_component(void);
void Prefab_defer_instantiate_and_set_inherit_and_override(void);
void Prefab_defer_instantiate_and_set_inherit_and_new(void);
void Prefab_instantiate_while_defer_suspended(void);
void Prefab_instantiate_w_union_while_defer_suspended(void);
void Prefab_instantiate_w_sparse_component_while_defer_suspended(void);
void Prefab_instantiate_w_sparse_tag_while_defer_suspended(void);
void Prefab_instantiate_w_sparse_pair_while_defer_suspended(void);
void Prefab_instantiate_w_sparse_pair_tag_while_defer_suspended(void);
void Prefab_instantiate_w_non_fragmenting_component_while_defer_suspended(void);
void Prefab_instantiate_w_non_fragmenting_tag_while_defer_suspended(void);
void Prefab_instantiate_w_non_fragmenting_pair_while_defer_suspended(void);
void Prefab_instantiate_w_non_fragmenting_pair_tag_while_defer_suspended(void);
void Prefab_create_instances_w_override_and_ctor(void);
void Prefab_create_instances_w_override_and_copy_ctor(void);
void Prefab_create_instances_w_override_and_on_add(void);
void Prefab_create_instances_w_override_and_on_set(void);
void Prefab_remove_all(void);
void Prefab_delete_with(void);
void Prefab_prefab_children_after_adding_prefab(void);
void Prefab_add_base_w_exclusive_override(void);
void Prefab_add_base_w_exclusive_dont_fragment_override(void);
void Prefab_add_base_w_exclusive_dont_fragment_override_w_value(void);
void Prefab_fini_w_prefab_child_exclusive_pair_delete_with(void);
void Prefab_delete_with_component_used_by_prefab(void);
void Prefab_delete_component_used_by_prefab(void);
void Prefab_prefab_child_auto_override_pair_low_rel_id(void);
void Prefab_reparent_to_prefab_is_prefab(void);
void Prefab_add_same_childof_to_prefab_parent_w_name(void);
void Prefab_override_exclusive_pair_w_value(void);
void Prefab_add_component_to_prefab_after_instantiate(void);
void Prefab_add_tag_to_prefab_after_instantiate(void);
void Prefab_set_new_component_on_prefab_after_instantiate(void);
void Prefab_remove_component_from_prefab_after_instantiate(void);
void Prefab_add_component_to_prefab_after_instantiate_from_non_empty_table(void);
void Prefab_add_component_to_nested_prefab_after_instantiate(void);
void Prefab_add_component_to_nested_prefab_child_after_instantiate(void);
void Prefab_add_component_to_prefab_after_instances_deleted(void);
void Prefab_add_component_to_prefab_after_instances_deleted_and_table_cleanup(void);
void Prefab_set_existing_component_on_prefab_after_instantiate(void);
void Prefab_add_component_to_prefab_before_instantiate(void);
void Prefab_fini_w_instantiated_prefab(void);
void Prefab_add_inherit_component_to_prefab_after_instantiate(void);
void Prefab_remove_inherit_component_from_prefab_after_instantiate(void);
void Prefab_add_dont_inherit_component_to_prefab_after_instantiate(void);
void Prefab_add_override_trait_component_to_prefab_after_instantiate(void);
void Prefab_add_component_to_prefab_after_instantiate_new_instance_same_table(void);
void Prefab_add_component_to_prefab_after_instantiate_existing_dst_table(void);
void Prefab_remove_component_from_prefab_after_instantiate_new_instance(void);
void Prefab_add_component_to_nested_prefab_after_instantiate_new_instance(void);
void Prefab_add_inherit_w_override_with_to_prefab_after_instantiate(void);
void Prefab_add_component_to_prefab_during_instantiate(void);
void Prefab_add_component_to_prefab_during_instantiate_w_parent(void);
void Prefab_dont_inherit_dont_fragment_component(void);
void Prefab_instantiate_children_copy(void);
void Prefab_instantiate_children_inherit(void);
void Prefab_instantiate_children_inherit_w_inherited_component(void);
void Prefab_instantiate_children_inherit_w_auto_override(void);
void Prefab_instantiate_children_inherit_w_on_set(void);
void Prefab_instantiate_children_inherit_nested(void);
void Prefab_instantiate_children_inherit_nested_inherit(void);
void Prefab_instantiate_children_inherit_ordered_children(void);
void Prefab_instantiate_children_inherit_unnamed(void);
void Prefab_instantiate_children_inherit_prefab_variant(void);
void Prefab_instantiate_children_dont_inherit(void);
void Prefab_instantiate_children_dont_inherit_nested(void);
void Prefab_instantiate_children_dont_inherit_prefab_variant(void);
void Prefab_instantiate_children_change_policy(void);
void Prefab_add_override_after_base_remove(void);
void Prefab_instantiate_child_id_w_deleted_slot(void);
void Prefab_add_prefab_to_parent_w_children_in_multiple_tables(void);
void Prefab_child_w_auto_override_dont_fragment(void);
void Prefab_parent_child_w_auto_override_dont_fragment(void);
void Prefab_delete_instance_in_on_add_observer_for_child(void);
void Prefab_add_inheritable_component_w_base_w_derived_tag(void);
void Prefab_auto_override_dont_fragment_prefab_variant(void);
void Prefab_add_isa_w_existing_dont_fragment_component(void);
void Prefab_change_base_of_variant_in_on_add_observer_for_child(void);
void Prefab_children_sparse_on_set_after_add_to_child(void);
void Prefab_clone_instance_w_child(void);

// Testsuite 'World'
void World_setup(void);
void World_progress_w_0(void);
void World_progress_w_t(void);
void World_range_get(void);
void World_range_add_existing_staged(void);
void World_range_add_in_range_staged(void);
void World_range_recycled_in_range(void);
void World_range_switch_preserves_recycled(void);
void World_range_no_cross_recycle(void);
void World_range_delete_outside_range(void);
void World_range_multiple_switches(void);
void World_range_unbounded(void);
void World_range_delete_outside_all_ranges(void);
void World_range_set_clears_pre_existing_not_alive(void);
void World_range_three_ranges_binary_search(void);
void World_range_set_same_range(void);
void World_range_bulk_new(void);
void World_range_delete_w_components(void);
void World_range_recycle_then_fresh(void);
void World_range_delete_recycled_same_range(void);
void World_range_invalid_max_lt_min(void);
void World_range_set_unknown_range(void);
void World_range_overlapping_assert(void);
void World_range_overlapping_at_boundary_assert(void);
void World_range_new_after_delete_assert(void);
void World_range_adjacent_no_overlap(void);
void World_range_recycle_last_id_n_times(void);
void World_range_cascade_delete_across_ranges(void);
void World_range_deferred_delete_across_ranges(void);
void World_range_randomized_10_ranges(void);
void World_range_exhausted(void);
void World_range_delete_recycled_to_correct_range(void);
void World_range_create_small_range_from_1(void);
void World_range_create_large_range_from_1(void);
void World_range_prefab_spawn_deferred_after_range_switch(void);
void World_range_new_from_range(void);
void World_range_new_from_range_active(void);
void World_range_new_from_range_recycled(void);
void World_range_new_from_range_recycled_after_switch(void);
void World_range_new_from_range_delete(void);
void World_range_new_from_range_then_set(void);
void World_range_new_from_range_deferred(void);
void World_range_new_from_range_exhausted(void);
void World_range_new_from_range_unknown_range(void);
void World_range_new_from_range_null(void);
void World_phases(void);
void World_phases_w_merging(void);
void World_phases_match_in_create(void);
void World_measure_time(void);
void World_control_fps(void);
void World_control_fps_random_system(void);
void World_control_fps_random_app(void);
void World_measure_fps_vs_actual(void);
void World_measure_delta_time_vs_actual(void);
void World_system_time_scale(void);
void World_quit(void);
void World_get_delta_time(void);
void World_get_delta_time_auto(void);
void World_recreate_world(void);
void World_recreate_world_w_component(void);
void World_no_threading(void);
void World_no_time(void);
void World_is_entity_enabled(void);
void World_ensure_empty_root(void);
void World_register_alias_twice_same_entity(void);
void World_register_alias_twice_different_entity(void);
void World_redefine_component(void);
void World_delete_empty_tables_after_mini(void);
void World_delete_empty_tables_after_init(void);
void World_delete_empty_tables_w_add_hook_clear(void);
void World_delete_empty_tables_w_add_hook_delete(void);
void World_delete_empty_tables_w_add_hook_clear_delete(void);
void World_delete_empty_tables_w_add_hook_clear_before_delete(void);
void World_delete_empty_tables_w_remove_hook_clear(void);
void World_delete_empty_tables_w_remove_hook_delete(void);
void World_delete_empty_tables_w_remove_hook_clear_delete(void);
void World_delete_empty_tables_w_remove_hook_clear_before_delete(void);
void World_delete_empty_tables_w_set_hook_clear(void);
void World_delete_empty_tables_w_set_hook_delete(void);
void World_delete_empty_tables_w_set_hook_clear_delete(void);
void World_delete_empty_tables_w_set_hook_clear_before_delete(void);
void World_delete_empty_tables_w_add_hook_clear_empty_table(void);
void World_delete_empty_tables_w_remove_hook_clear_empty_table(void);
void World_delete_empty_tables_w_set_hook_clear_empty_table(void);
void World_delete_empty_tables_w_add_hook_delete_empty_table(void);
void World_delete_empty_tables_w_remove_hook_delete_empty_table(void);
void World_delete_empty_tables_w_set_hook_delete_empty_table(void);
void World_delete_1000_empty_tables(void);
void World_use_after_delete_empty(void);
void World_use_after_clear_empty(void);
void World_use_after_delete_empty_w_component(void);
void World_use_after_clear_empty_w_component(void);
void World_use_after_clear_empty_w_component_w_lifecycle(void);
void World_use_after_clear_unused(void);
void World_ensure_in_at_fini(void);
void World_get_type_info(void);
void World_get_type_info_after_delete_with(void);
void World_get_type_info_after_reuse(void);
void World_no_name_prefix_after_init(void);
void World_component_init_w_name_prefix(void);
void World_component_macro_w_name_prefix(void);
void World_set_get_context(void);
void World_set_get_binding_context(void);
void World_set_get_context_w_free(void);
void World_set_get_binding_context_w_free(void);
void World_get_entities(void);
void World_run_post_frame(void);
void World_run_post_frame_outside_of_frame(void);
void World_get_flags(void);
void World_fini_queue_overflow(void);
void World_exclusive_on_delete(void);
void World_exclusive_on_delete_target(void);
void World_exclusive_on_instantiate(void);
void World_world_init_fini_log_all(void);
void World_mini_shrink_fini(void);
void World_init_shrink_fini(void);
void World_init_shrink_twice_fini(void);
void World_init_create_delete_entities_shrink_fini(void);
void World_init_create_delete_random_1_entities_shrink_fini(void);
void World_init_create_delete_random_2_entities_shrink_fini(void);
void World_recreate_tables_after_shrink(void);
void World_delete_empty_component_record_w_shrink(void);
void World_delete_empty_hi_component_record_w_shrink(void);
void World_delete_empty_queried_for_component_record_w_shrink(void);
void World_delete_empty_sparse_component_record_w_shrink(void);
void World_delete_empty_dont_fragment_component_record_w_shrink(void);
void World_dont_delete_non_empty_component_record_w_shrink(void);
void World_dont_delete_non_empty_queried_for_component_record_w_shrink(void);
void World_dont_delete_non_empty_sparse_component_record_w_shrink(void);
void World_dont_delete_non_empty_dont_fragment_component_record_w_shrink(void);
void World_remove_from_traversable_after_shrink(void);
void World_shrink_non_fragmenting_childof(void);
void World_mini_all_tables_builtin(void);
void World_mini_all_tables_builtin_after_add(void);
void World_user_component_not_builtin(void);
void World_remove_builtin_from_builtin(void);
void World_remove_from_builtin(void);
void World_reparent_builtin(void);
void World_clear_builtin(void);
void World_delete_builtin(void);
void World_rename_builtin(void);
void World_remove_name_builtin(void);
void World_fini_w_scoped_component_added_to_builtin(void);
void World_fini_w_root_component_added_to_builtin(void);
void World_fini_w_scoped_tag_added_to_builtin(void);
void World_fini_w_scoped_component_set_on_builtin(void);
void World_delete_scoped_component_added_to_builtin(void);
void World_delete_scope_of_component_added_to_builtin(void);
void World_delete_flecs(void);
void World_delete_flecs_core(void);
void World_remove_name_from_flecs(void);
void World_reparent_flecs(void);
void World_rename_flecs(void);
void World_reparent_flecs_core(void);
void World_rename_flecs_core(void);
void World_user_entity_w_flecs_parent(void);
void World_add_exclusive_after_query(void);
void World_add_with_after_query(void);
void World_add_oneof_after_query(void);
void World_add_oneof_pair_after_query(void);
void World_add_final_after_query(void);
void World_add_isa_after_query(void);
void World_add_isa_after_query_tgt(void);
void World_add_inheritable_after_query(void);
void World_add_isa_after_query_after_inheritable(void);
void World_add_isa_after_query_after_isa(void);
void World_add_on_instantiate_inherit_after_query(void);
void World_add_sparse_after_query(void);
void World_add_dont_fragment_after_query(void);
void World_add_can_toggle_after_query(void);
void World_add_traversable_after_query(void);
void World_add_exclusive_after_pair_query(void);
void World_add_with_after_pair_query(void);
void World_add_oneof_after_pair_query(void);
void World_add_oneof_pair_after_pair_query(void);
void World_add_final_after_pair_query(void);
void World_add_isa_after_pair_query(void);
void World_add_isa_after_pair_query_tgt(void);
void World_add_inheritable_after_pair_query(void);
void World_add_isa_after_pair_query_after_inheritable(void);
void World_add_isa_after_pair_query_after_isa(void);
void World_add_on_instantiate_inherit_after_pair_query(void);
void World_add_sparse_after_pair_query(void);
void World_add_dont_fragment_after_pair_query(void);
void World_add_can_toggle_after_pair_query(void);
void World_add_traversable_after_pair_query(void);
void World_set_component_after_in_use(void);
void World_delete_empty_tables_w_offset(void);
void World_delete_empty_tables_w_offset_out_of_range(void);
void World_delete_empty_tables_w_offset_wrap_around(void);
void World_delete_empty_tables_return_value(void);
void World_delete_empty_tables_stop_at_end(void);
void World_delete_empty_tables_stop_at_end_offset_past_end(void);
void World_delete_empty_tables_stop_at_end_time_budget(void);
void World_delete_empty_tables_max_edges(void);
void World_delete_empty_tables_max_edges_saturate_generation(void);
void World_set_stage_count_0(void);
void World_add_to_world_while_readonly(void);
void World_bulk_init_while_readonly(void);
void World_new_w_table_while_readonly(void);
void World_delete_empty_tables_while_readonly(void);
void World_range_make_alive_recycled_id_of_inactive_range(void);
void World_range_make_alive_one_of_multiple_recycled_ids_of_inactive_range(void);
void World_set_invalid_frame_settings(void);
void World_copy_map_type_in_storage_order(void);
void World_range_new_from_range_after_make_alive_recycled_id_from_before_range(void);

// Testsuite 'ExclusiveAccess'
void ExclusiveAccess_self(void);
void ExclusiveAccess_self_world_fini(void);
void ExclusiveAccess_begin_twice(void);
void ExclusiveAccess_end_without_begin(void);
void ExclusiveAccess_mismatching_begin(void);
void ExclusiveAccess_mismatching_end(void);
void ExclusiveAccess_lock_world(void);
void ExclusiveAccess_fini_while_locked_world(void);
void ExclusiveAccess_fini_while_locked_world_unlocked(void);
void ExclusiveAccess_shrink_while_locked_world(void);
void ExclusiveAccess_other_new(void);
void ExclusiveAccess_other_world_new_low_id(void);
void ExclusiveAccess_other_delete(void);
void ExclusiveAccess_other_clear(void);
void ExclusiveAccess_other_add(void);
void ExclusiveAccess_other_add_existing(void);
void ExclusiveAccess_other_remove(void);
void ExclusiveAccess_other_remove_non_existing(void);
void ExclusiveAccess_other_set(void);
void ExclusiveAccess_other_set_existing(void);
void ExclusiveAccess_other_ensure(void);
void ExclusiveAccess_other_ensure_existing(void);
void ExclusiveAccess_other_emplace(void);
void ExclusiveAccess_other_emplace_existing(void);
void ExclusiveAccess_other_defer_begin(void);
void ExclusiveAccess_other_defer_end(void);
void ExclusiveAccess_other_create_query(void);
void ExclusiveAccess_other_create_mut_query(void);
void ExclusiveAccess_other_create_cached_query(void);
void ExclusiveAccess_other_create_table(void);
void ExclusiveAccess_other_register_component(void);
void ExclusiveAccess_other_each(void);
void ExclusiveAccess_other_iter_query(void);
void ExclusiveAccess_other_iter_mut_query(void);
void ExclusiveAccess_other_iter_cached_query(void);
void ExclusiveAccess_other_iter_mut_cached_query(void);
void ExclusiveAccess_other_iter_children(void);
void ExclusiveAccess_other_world_fini(void);
void ExclusiveAccess_other_world_bulk_init(void);
void ExclusiveAccess_other_world_get(void);
void ExclusiveAccess_other_world_get_mut(void);
void ExclusiveAccess_other_world_get_target(void);
void ExclusiveAccess_other_world_get_target_for(void);
void ExclusiveAccess_other_world_get_parent(void);
void ExclusiveAccess_other_world_ref_init(void);
void ExclusiveAccess_other_world_ref_get(void);
void ExclusiveAccess_other_world_has(void);
void ExclusiveAccess_other_world_owns(void);
void ExclusiveAccess_other_disable_component(void);
void ExclusiveAccess_other_is_component_enabled(void);
void ExclusiveAccess_other_set_child_order(void);
void ExclusiveAccess_other_get_depth(void);
void ExclusiveAccess_other_is_valid(void);
void ExclusiveAccess_other_is_alive(void);
void ExclusiveAccess_other_get_alive(void);
void ExclusiveAccess_other_make_alive(void);
void ExclusiveAccess_other_exists(void);
void ExclusiveAccess_other_set_version(void);
void ExclusiveAccess_other_get_table(void);
void ExclusiveAccess_other_get_type(void);
void ExclusiveAccess_other_get_name(void);
void ExclusiveAccess_other_get_path(void);
void ExclusiveAccess_locked_new(void);
void ExclusiveAccess_locked_world_new_low_id(void);
void ExclusiveAccess_locked_delete(void);
void ExclusiveAccess_locked_clear(void);
void ExclusiveAccess_locked_add(void);
void ExclusiveAccess_locked_add_existing(void);
void ExclusiveAccess_locked_remove(void);
void ExclusiveAccess_locked_remove_non_existing(void);
void ExclusiveAccess_locked_set(void);
void ExclusiveAccess_locked_set_existing(void);
void ExclusiveAccess_locked_ensure(void);
void ExclusiveAccess_locked_ensure_existing(void);
void ExclusiveAccess_locked_emplace(void);
void ExclusiveAccess_locked_emplace_existing(void);
void ExclusiveAccess_locked_defer_begin(void);
void ExclusiveAccess_locked_defer_end(void);
void ExclusiveAccess_locked_create_query(void);
void ExclusiveAccess_locked_create_mut_query(void);
void ExclusiveAccess_locked_create_cached_query(void);
void ExclusiveAccess_locked_create_table(void);
void ExclusiveAccess_locked_register_component(void);
void ExclusiveAccess_locked_each(void);
void ExclusiveAccess_locked_iter_query(void);
void ExclusiveAccess_locked_iter_mut_query(void);
void ExclusiveAccess_locked_iter_cached_query(void);
void ExclusiveAccess_locked_iter_mut_cached_query(void);
void ExclusiveAccess_locked_iter_children(void);
void ExclusiveAccess_locked_iter_children_w_children(void);
void ExclusiveAccess_locked_count_id(void);
void ExclusiveAccess_locked_world_fini(void);
void ExclusiveAccess_locked_world_bulk_init(void);
void ExclusiveAccess_locked_world_get(void);
void ExclusiveAccess_locked_world_get_mut(void);
void ExclusiveAccess_locked_world_get_target(void);
void ExclusiveAccess_locked_world_get_target_for(void);
void ExclusiveAccess_locked_world_get_parent(void);
void ExclusiveAccess_locked_world_ref_init(void);
void ExclusiveAccess_locked_world_ref_get(void);
void ExclusiveAccess_locked_world_has(void);
void ExclusiveAccess_locked_world_owns(void);
void ExclusiveAccess_locked_disable_component(void);
void ExclusiveAccess_locked_is_component_enabled(void);
void ExclusiveAccess_locked_set_child_order(void);
void ExclusiveAccess_locked_get_depth(void);
void ExclusiveAccess_locked_is_valid(void);
void ExclusiveAccess_locked_is_alive(void);
void ExclusiveAccess_locked_get_alive(void);
void ExclusiveAccess_locked_make_alive(void);
void ExclusiveAccess_locked_exists(void);
void ExclusiveAccess_locked_set_version(void);
void ExclusiveAccess_locked_get_table(void);
void ExclusiveAccess_locked_get_type(void);
void ExclusiveAccess_locked_get_name(void);
void ExclusiveAccess_locked_get_path(void);
void ExclusiveAccess_other_w_name_read(void);
void ExclusiveAccess_other_w_name_write(void);

// Testsuite 'WorldInfo'
void WorldInfo_get_tick(void);
void WorldInfo_table_count(void);
void WorldInfo_table_create_count(void);
void WorldInfo_table_delete_count(void);
void WorldInfo_id_tag_component_count(void);
void WorldInfo_id_pair_count(void);

// Testsuite 'Type'
void Type_setup(void);
void Type_type_of_1_tostr(void);
void Type_type_of_2_tostr(void);
void Type_type_of_2_tostr_no_id(void);
void Type_get_type(void);
void Type_get_type_from_empty(void);
void Type_get_type_from_0(void);
void Type_type_to_expr_pair(void);
void Type_type_to_expr_pair_w_comp(void);
void Type_type_to_expr_scope(void);
void Type_type_to_expr_pair_w_override(void);
void Type_entity_str(void);
void Type_entity_path_str(void);
void Type_entity_instanceof_str(void);
void Type_entity_childof_str(void);
void Type_entity_pair_str(void);
void Type_role_pair_str(void);
void Type_role_owned_str(void);
void Type_role_disabled_str(void);

// Testsuite 'Commands'
void Commands_observer_commands_before_next_command(void);
void Commands_nested_observer_command_queues(void);
void Commands_defer_ensure_dont_fragment_w_set(void);
void Commands_is_deferred(void);
void Commands_stage_always_deferred(void);
void Commands_defer_new(void);
void Commands_defer_bulk_new(void);
void Commands_defer_add(void);
void Commands_defer_add_two(void);
void Commands_defer_remove(void);
void Commands_defer_remove_two(void);
void Commands_defer_set(void);
void Commands_defer_set_large(void);
void Commands_defer_set_large_non_trivial(void);
void Commands_defer_set_non_trivial(void);
void Commands_defer_batched_set_large(void);
void Commands_defer_batched_set_large_non_trivial(void);
void Commands_defer_batched_set_non_trivial(void);
void Commands_defer_delete(void);
void Commands_defer_twice(void);
void Commands_defer_twice_in_progress(void);
void Commands_run_w_defer(void);
void Commands_system_in_progress_w_defer(void);
void Commands_defer_ensure(void);
void Commands_defer_ensure_twice(void);
void Commands_defer_ensure_twice_w_remove(void);
void Commands_defer_ensure_after_set(void);
void Commands_defer_ensure_3x_vector_append(void);
void Commands_defer_ensure_3x_vector_append_existing(void);
void Commands_defer_ensure_no_modify(void);
void Commands_defer_ensure_w_modify(void);
void Commands_defer_modify(void);
void Commands_defer_set_pair(void);
void Commands_defer_clear(void);
void Commands_defer_add_after_delete(void);
void Commands_defer_set_after_delete(void);
void Commands_defer_ensure_after_delete(void);
void Commands_defer_ensure_after_delete_2nd_to_last(void);
void Commands_defer_add_child_to_deleted_parent(void);
void Commands_recreate_deleted_entity_while_deferred(void);
void Commands_defer_add_to_recycled_id(void);
void Commands_defer_add_to_recycled_id_w_role(void);
void Commands_defer_add_to_recycled_relation(void);
void Commands_defer_add_to_recycled_object(void);
void Commands_defer_add_to_recycled_object_childof(void);
void Commands_defer_add_to_deleted_id(void);
void Commands_defer_add_to_deleted_id_w_role(void);
void Commands_defer_add_to_deleted_relation(void);
void Commands_defer_add_to_deleted_object(void);
void Commands_defer_add_to_deleted_object_childof(void);
void Commands_defer_delete_added_id(void);
void Commands_defer_delete_added_id_w_role(void);
void Commands_defer_delete_added_relation(void);
void Commands_defer_delete_added_object(void);
void Commands_discard_add(void);
void Commands_discard_remove(void);
void Commands_discard_add_two(void);
void Commands_discard_remove_two(void);
void Commands_discard_child(void);
void Commands_discard_child_w_add(void);
void Commands_world_operations_with_pending_stage(void);
void Commands_defer_ensure_pair(void);
void Commands_async_stage_add(void);
void Commands_async_stage_add_twice(void);
void Commands_async_stage_remove(void);
void Commands_async_stage_clear(void);
void Commands_async_stage_delete(void);
void Commands_async_stage_new(void);
void Commands_async_stage_readonly(void);
void Commands_register_component_while_in_progress(void);
void Commands_register_component_while_staged(void);
void Commands_register_component_while_deferred(void);
void Commands_defer_enable(void);
void Commands_defer_disable(void);
void Commands_defer_enable_from_stage(void);
void Commands_defer_toggle(void);
void Commands_defer_toggle_from_stage(void);
void Commands_defer_delete_with(void);
void Commands_defer_remove_all(void);
void Commands_deferred_modified_after_remove(void);
void Commands_merge_cleanup_ops_before_delete(void);
void Commands_merge_nested_cleanup_ops_before_delete(void);
void Commands_defer_suspend_resume(void);
void Commands_create_observer_while_deferred(void);
void Commands_create_query_while_deferred(void);
void Commands_update_observer_while_deferred(void);
void Commands_defer_set_large_component(void);
void Commands_defer_while_suspend_readonly(void);
void Commands_defer_while_suspend_readonly_w_existing_commands(void);
void Commands_defer_remove_after_set(void);
void Commands_defer_remove_after_set_w_observer(void);
void Commands_defer_override_after_remove(void);
void Commands_defer_override_after_remove_3_ops(void);
void Commands_defer_override_after_remove_63_commands(void);
void Commands_defer_override_after_remove_64_commands(void);
void Commands_defer_override_after_remove_65_commands(void);
void Commands_defer_override_after_remove_96_commands(void);
void Commands_defer_override_after_remove_255_commands(void);
void Commands_flush_stage_to_deferred_world(void);
void Commands_add_in_observer_during_merge(void);
void Commands_add_in_observer_during_merge_2_commands(void);
void Commands_add_2_in_observer_while_on_remove_for_delete(void);
void Commands_add_2_in_observer_while_on_remove_for_delete_child(void);
void Commands_add_2_in_observer_while_on_remove_for_delete_recycled_id(void);
void Commands_add_2_in_observer_while_on_remove_for_deferred_delete_recycled_id(void);
void Commands_defer_add_after_clear(void);
void Commands_defer_cmd_after_modified(void);
void Commands_defer_remove_after_emplace_different_id(void);
void Commands_defer_remove_after_set_and_emplace_different_id(void);
void Commands_clear_after_add_to_nonempty(void);
void Commands_remove_after_add_to_nonempty(void);
void Commands_register_while_deferred_with_n_stages(void);
void Commands_defer_2_sets_w_multi_observer(void);
void Commands_defer_2_ensures_w_multi_observer(void);
void Commands_defer_2_ensures_no_modified_w_multi_observer(void);
void Commands_exists_remove_set(void);
void Commands_absent_remove_set(void);
void Commands_exists_set_remove(void);
void Commands_absent_set_remove(void);
void Commands_exists_remove_ensure(void);
void Commands_absent_remove_ensure(void);
void Commands_exists_ensure_remove(void);
void Commands_absent_ensure_remove(void);
void Commands_exists_set_w_ensure(void);
void Commands_absent_set_invoke_on_set(void);
void Commands_exists_set_invoke_on_set(void);
void Commands_defer_ensure_no_on_set(void);
void Commands_defer_existing_ensure_no_on_set(void);
void Commands_ensure_override(void);
void Commands_set_override(void);
void Commands_absent_ensure_for_entity_w_tag(void);
void Commands_defer_2_sets_w_observer_same_component(void);
void Commands_defer_2_sets_w_observer_other_component(void);
void Commands_on_remove_after_deferred_clear_and_add(void);
void Commands_defer_delete_recycle_same_id(void);
void Commands_observer_while_defer_suspended(void);
void Commands_on_add_hook_while_defer_suspended(void);
void Commands_on_set_hook_while_defer_suspended(void);
void Commands_on_remove_hook_while_defer_suspended(void);
void Commands_on_set_hook_batched_is_deferred(void);
void Commands_add_path(void);
void Commands_add_path_to_deleted_parent(void);
void Commands_add_path_nested(void);
void Commands_add_path_nested_to_deleted_parent(void);
void Commands_add_path_nested_to_created_deleted_parent(void);
void Commands_add_path_w_stage(void);
void Commands_add_path_to_deleted_parent_w_stage(void);
void Commands_add_path_nested_w_stage(void);
void Commands_add_path_nested_to_deleted_parent_w_stage(void);
void Commands_add_path_nested_to_created_deleted_parent_w_stage(void);
void Commands_defer_emplace_w_arg(void);
void Commands_defer_emplace_existing_w_arg(void);
void Commands_mixed_on_add_on_set_w_set_w_batching(void);
void Commands_mixed_on_add_on_set_w_emplace(void);
void Commands_add_isa_set_w_override_batched(void);
void Commands_add_set_isa_w_override_batched(void);
void Commands_add_batched_set_with(void);
void Commands_defer_emplace_after_remove(void);
void Commands_defer_emplace_2nd(void);
void Commands_batched_w_table_change_in_observer(void);
void Commands_redefine_named_in_threaded_app(void);
void Commands_batched_cmd_w_component_init(void);
void Commands_deep_command_nesting(void);
void Commands_ensure_from_2_stages(void);
void Commands_batch_w_old_and_recycled_id(void);
void Commands_batch_w_two_named_entities_one_reparent(void);
void Commands_batch_w_two_named_entities_one_reparent_w_remove(void);
void Commands_batch_new_w_parent_w_name(void);
void Commands_enable_component_from_stage(void);
void Commands_on_replace_w_set(void);
void Commands_on_replace_w_set_twice(void);
void Commands_on_replace_w_set_existing(void);
void Commands_on_replace_w_set_existing_twice(void);
void Commands_on_replace_w_set_batched(void);
void Commands_on_replace_w_set_batched_twice(void);
void Commands_on_replace_w_set_batched_existing(void);
void Commands_on_replace_w_set_batched_existing_twice(void);
void Commands_set_existing_after_remove(void);
void Commands_set_existing_after_remove_move_table(void);
void Commands_set_existing_after_remove_w_is_a(void);
void Commands_set_existing_after_remove_w_is_a_move_table(void);
void Commands_set_existing_after_remove_2_stages(void);
void Commands_on_replace_w_set_batched_grow_table_in_hook(void);
void Commands_defer_batched_add_after_delete(void);
void Commands_defer_add_remove_childof_w_dont_fragment(void);
void Commands_defer_remove_dont_fragment_on_cascade_deleted_child(void);
void Commands_defer_remove_override_on_remove_value(void);
void Commands_defer_remove_add_on_remove_on_add(void);
void Commands_defer_remove_add_remove_on_remove_count(void);
void Commands_defer_remove_set_other(void);
void Commands_defer_remove_two_set_removed(void);
void Commands_defer_remove_two_set_other(void);
void Commands_defer_remove_ensure_other(void);
void Commands_defer_remove_two_ensure_other(void);
void Commands_defer_remove_two_ensure_removed_override(void);
void Commands_defer_remove_ensure_removed_override(void);
void Commands_defer_remove_wildcard_set_pair(void);
void Commands_defer_set_interleaved_entities(void);
void Commands_defer_ensure_remove_wildcard_ensure_pair(void);
void Commands_defer_remove_two_set_other_get_before_merge(void);
void Commands_stage_free_w_pending_commands(void);
void Commands_discard_set_name_cmd_during_fini(void);
void Commands_merge_cmds_for_deleted_component(void);
void Commands_merge_event_cmd_for_deleted_event_type(void);
void Commands_discard_event_cmd_for_deleted_event_type(void);
void Commands_merge_cmds_for_deleted_component_w_dtor(void);
void Commands_set_in_on_remove_during_clear(void);
void Commands_set_in_on_remove_during_deferred_clear(void);
void Commands_set_in_on_remove_during_clear_w_override(void);
void Commands_set_sparse_in_on_remove_during_clear(void);
void Commands_set_dont_fragment_in_on_remove_during_remove(void);
void Commands_ensure_in_on_remove_during_clear(void);
void Commands_set_dont_fragment_in_on_remove_during_clear(void);
void Commands_set_from_multiple_stages_in_threads(void);
void Commands_defer_set_pair_w_deleted_target(void);
void Commands_defer_ensure_pair_w_deleted_target(void);
void Commands_defer_set_pair_w_deleted_target_delete_policy(void);
void Commands_defer_set_dont_fragment_clear(void);
void Commands_defer_ensure_dont_fragment_clear(void);
void Commands_defer_add_dont_fragment_clear(void);
void Commands_defer_add_new_dont_fragment_tag_clear(void);
void Commands_defer_clear_existing_dont_fragment(void);
void Commands_defer_emplace_clear(void);
void Commands_defer_add_after_remove_all(void);
void Commands_defer_add_after_delete_with(void);
void Commands_defer_reparent_after_delete_parent(void);
void Commands_defer_add_after_remove_all_private_stage(void);
void Commands_defer_set_after_remove_all(void);
void Commands_shrink_releases_command_stack(void);
void Commands_shrink_releases_command_entries(void);
void Commands_bulk_new_on_stage_delete_entity_before_merge(void);
void Commands_add_child_to_deleted_parent_w_id_recycled_during_merge(void);
void Commands_new_w_parent_named_w_on_add_observer_that_deletes_child(void);
void Commands_defer_bulk_new_count_0(void);

// Testsuite 'SingleThreadStaging'
void SingleThreadStaging_setup(void);
void SingleThreadStaging_new_empty(void);
void SingleThreadStaging_new_w_component(void);
void SingleThreadStaging_new_empty_w_count(void);
void SingleThreadStaging_new_component_w_count(void);
void SingleThreadStaging_add_to_new_empty(void);
void SingleThreadStaging_2_add_to_new_empty(void);
void SingleThreadStaging_add_remove_same_to_new_empty(void);
void SingleThreadStaging_add_remove_2_same_to_new_empty(void);
void SingleThreadStaging_add_remove_same_to_new_w_component(void);
void SingleThreadStaging_2_add_1_remove_to_new_empty(void);
void SingleThreadStaging_2_add_1_remove_same_to_new_empty(void);
void SingleThreadStaging_clone(void);
void SingleThreadStaging_clone_w_value(void);
void SingleThreadStaging_add_to_current(void);
void SingleThreadStaging_2_add_to_current(void);
void SingleThreadStaging_remove_from_current(void);
void SingleThreadStaging_remove_2_from_current(void);
void SingleThreadStaging_add_remove_same_to_current(void);
void SingleThreadStaging_add_remove_same_existing_to_current(void);
void SingleThreadStaging_remove_add_same_to_current(void);
void SingleThreadStaging_remove_add_same_existing_to_current(void);
void SingleThreadStaging_add_remove_2_same_to_current(void);
void SingleThreadStaging_add_remove_2_same_existing_to_current(void);
void SingleThreadStaging_remove_add_2_same_to_current(void);
void SingleThreadStaging_remove_add_2_same_existing_to_current(void);
void SingleThreadStaging_add_remove_different_to_current(void);
void SingleThreadStaging_add_remove_add_same_to_current(void);
void SingleThreadStaging_2_add_1_remove_to_current(void);
void SingleThreadStaging_1_add_2_remove_to_current(void);
void SingleThreadStaging_delete_current(void);
void SingleThreadStaging_delete_even(void);
void SingleThreadStaging_delete_new_empty(void);
void SingleThreadStaging_delete_new_w_component(void);
void SingleThreadStaging_set_current(void);
void SingleThreadStaging_set_new_empty(void);
void SingleThreadStaging_set_new_w_component(void);
void SingleThreadStaging_set_existing_new_w_component(void);
void SingleThreadStaging_set_new_after_add(void);
void SingleThreadStaging_remove_after_set(void);
void SingleThreadStaging_delete_after_set(void);
void SingleThreadStaging_add_to_current_in_on_add(void);
void SingleThreadStaging_remove_from_current_in_on_add(void);
void SingleThreadStaging_match_table_created_in_progress(void);
void SingleThreadStaging_match_table_created_w_new_in_progress(void);
void SingleThreadStaging_match_table_created_w_new_in_on_set(void);
void SingleThreadStaging_merge_table_w_container_added_in_progress(void);
void SingleThreadStaging_merge_table_w_container_added_on_set(void);
void SingleThreadStaging_merge_table_w_container_added_on_set_reverse(void);
void SingleThreadStaging_merge_after_tasks(void);
void SingleThreadStaging_override_after_remove_in_progress(void);
void SingleThreadStaging_get_parent_in_progress(void);
void SingleThreadStaging_merge_once(void);
void SingleThreadStaging_clear_stage_after_merge(void);
void SingleThreadStaging_ensureable(void);
void SingleThreadStaging_ensureable_from_main(void);
void SingleThreadStaging_ensureable_w_add(void);
void SingleThreadStaging_on_add_after_new_type_in_progress(void);
void SingleThreadStaging_lock_table(void);
void SingleThreadStaging_recursive_lock_table(void);
void SingleThreadStaging_modify_after_lock(void);
void SingleThreadStaging_table_is_locked(void);
void SingleThreadStaging_get_object_from_stage(void);
void SingleThreadStaging_add_to_world_while_readonly(void);
void SingleThreadStaging_add_to_world_and_stage_while_readonly(void);
void SingleThreadStaging_lookup_after_stage_count_change(void);
void SingleThreadStaging_lookup_w_scope_after_stage_count_change(void);
void SingleThreadStaging_delete_stage_entity_after_progress(void);

// Testsuite 'Stresstests'
void Stresstests_setup(void);
void Stresstests_create_1m_set_two_components(void);
void Stresstests_create_delete_entity_random_components(void);
void Stresstests_set_entity_random_components(void);
void Stresstests_create_delete_entity_random_components_staged(void);
void Stresstests_set_entity_random_components_staged(void);
void Stresstests_create_delete_entity_random_components_2_threads(void);
void Stresstests_set_entity_random_components_2_threads(void);
void Stresstests_create_delete_entity_random_components_6_threads(void);
void Stresstests_set_entity_random_components_6_threads(void);
void Stresstests_create_delete_entity_random_components_12_threads(void);
void Stresstests_set_entity_random_components_12_threads(void);
void Stresstests_create_2m_entities_1_comp(void);
void Stresstests_create_2m_entities_bulk_1_comp(void);
void Stresstests_add_1k_tags(void);

// Testsuite 'Table'
void Table_get_index(void);
void Table_get_index_after_tag(void);
void Table_get_index_not_in_table(void);
void Table_get_index_tag(void);
void Table_get_index_pair(void);
void Table_get_index_pair_tag(void);
void Table_get_column(void);
void Table_get_column_for_tag(void);
void Table_get_column_for_low_tag(void);
void Table_get_column_for_high_component(void);
void Table_get_column_for_component_after_tag(void);
void Table_get_column_w_offset(void);
void Table_get_id(void);
void Table_get_component(void);
void Table_get_pair(void);
void Table_get_from_stage(void);
void Table_get_depth(void);
void Table_get_depth_non_acyclic(void);
void Table_get_depth_2_paths(void);
void Table_get_column_size(void);
void Table_has_id(void);
void Table_has_pair(void);
void Table_has_wildcard_pair(void);
void Table_has_any_pair(void);
void Table_get_target_out_of_range(void);
void Table_clear_table_kills_entities(void);
void Table_clear_table_cleans_up_targets(void);
void Table_clear_table_recycled_id_inherits_nothing(void);
void Table_clear_table_pair_on_own_entity(void);
void Table_clear_table_non_fragmenting_child(void);
void Table_clear_table_on_remove_target_alive(void);
void Table_clear_table_entity_moved_in_survives(void);
void Table_clear_table_delete_in_on_remove(void);
void Table_clear_table_flush_observer_commands(void);
void Table_clear_table_on_delete_panic(void);
void Table_clear_table_add_new(void);
void Table_clear_table_check_size(void);
void Table_clear_table_twice_check_size(void);
void Table_clear_table_on_remove_hooks(void);
void Table_clear_table_on_remove_observer(void);
void Table_65_records_w_tgt(void);
void Table_find_w_dont_fragment(void);
void Table_clear_table_toggle_reset(void);
void Table_empty_flag_new(void);
void Table_empty_flag_new_w_id(void);
void Table_empty_flag_delete(void);
void Table_empty_flag_clear(void);
void Table_empty_flag_bulk_init(void);
void Table_empty_flag_table_clear(void);
void Table_empty_flag_on_delete_delete_children(void);
void Table_add_id_readonly(void);
void Table_remove_id_readonly(void);
void Table_find_readonly(void);
void Table_swap_rows_out_of_range(void);
void Table_delete_table_w_sparse_edges(void);
void Table_column_size_overflow(void);

// Testsuite 'Poly'
void Poly_on_set_poly_observer(void);
void Poly_on_set_poly_query(void);
void Poly_on_set_poly_system(void);
void Poly_free_query_entity(void);
void Poly_poly_copy_illegal(void);

// Testsuite 'Internals'
void Internals_setup(void);
void Internals_noinline_attribute_on_gnu_and_msvc(void);
void Internals_always_inline_attribute_on_clang_only(void);
void Internals_os_memset_n_w_expression_count(void);
void Internals_deactivate_table(void);
void Internals_activate_table(void);
void Internals_activate_deactivate_table(void);
void Internals_activate_deactivate_reactive(void);
void Internals_activate_deactivate_activate_other(void);
void Internals_no_double_system_table_after_merge(void);
void Internals_recreate_deleted_table(void);
void Internals_no_duplicate_root_table_id(void);
void Internals_override_os_api_w_addon(void);
void Internals_override_os_api_strdup_not_called_w_null(void);
void Internals_records_resize_on_override(void);
void Internals_table_observed_after_add(void);
void Internals_table_observed_after_remove(void);
void Internals_table_observed_after_clear(void);
void Internals_table_observed_after_delete(void);
void Internals_table_observed_after_on_remove(void);
void Internals_table_observed_after_entity_flag(void);
void Internals_table_create_leak_check(void);
void Internals_component_record_has_table(void);
void Internals_component_record_iter_tables(void);
void Internals_table_get_records(void);
void Internals_childof_tgt_exists_after_query(void);
void Internals_component_record_depth_root(void);
void Internals_component_record_depth_parent(void);
void Internals_component_record_depth_nested_parent(void);
void Internals_component_record_depth_after_reparent(void);
void Internals_component_record_depth_after_reparent_different_depth(void);
void Internals_component_record_depth_nested_after_reparent(void);
void Internals_component_record_depth_nested_after_reparent_different_depth(void);
void Internals_component_record_depth_after_parent_remove(void);
void Internals_component_record_depth_nested_after_parent_remove(void);
void Internals_component_record_depth_after_parent_add(void);
void Internals_component_record_depth_nested_after_parent_add(void);
void Internals_component_record_depth_after_clear(void);
void Internals_component_record_depth_nested_after_clear(void);
void Internals_component_record_depth_after_batched_clear(void);
void Internals_non_fragmenting_component_record_depth_parent(void);
void Internals_non_fragmenting_component_record_depth_nested_parent(void);
void Internals_non_fragmenting_component_record_depth_after_reparent(void);
void Internals_non_fragmenting_component_record_depth_after_reparent_different_depth(void);
void Internals_non_fragmenting_component_record_depth_nested_after_reparent(void);
void Internals_non_fragmenting_component_record_depth_nested_after_reparent_different_depth(void);
void Internals_non_fragmenting_component_record_depth_after_parent_remove(void);
void Internals_non_fragmenting_component_record_depth_nested_after_parent_remove(void);
void Internals_non_fragmenting_component_record_depth_after_parent_add(void);
void Internals_non_fragmenting_component_record_depth_nested_after_parent_add(void);
void Internals_component_record_for_value_pair(void);
void Internals_create_65k_tables(void);
void Internals_cond_timedwait_timeout(void);
void Internals_cond_timedwait_zero_timeout(void);
void Internals_cond_timedwait_signal(void);
void Internals_cond_timedwait_broadcast(void);
void Internals_thread_join_returns_result(void);
void Internals_task_join_returns_result(void);

// Testsuite 'Error'
void Error_setup(void);
void Error_abort(void);
void Error_abort_w_param(void);
void Error_override_abort(void);
void Error_assert_true(void);
void Error_assert_false(void);
void Error_assert_false_w_param(void);
void Error_error_codes(void);
void Error_log_dbg(void);
void Error_log_log(void);
void Error_log_warning(void);
void Error_log_error(void);
void Error_last_error(void);
void Error_set_log_level_return(void);
void Error_print_backtrace(void);
void Error_log_capture_nested_recursion(void);
void Error_log_collect_errors(void);
void Error_log_collect_errors_nested_capture(void);
void Error_log_collect_errors_nested(void);
void Error_log_collect_errors_restores_level(void);
void Error_log_collect_errors_nested_forwards_log(void);
void Error_log_pop_after_level_change(void);
void Error_log_capture_ignores_os_err_from_other_thread(void);

// Testsuite 'StackAlloc'
void StackAlloc_init_fini(void);
void StackAlloc_multiple_overlapping_cursors(void);

bake_test_case Id_testcases[] = {
    {
        "long_entity_from_str",
        Id_long_entity_from_str
    },
    {
        "0_is_wildcard",
        Id_0_is_wildcard
    },
    {
        "wildcard_is_wildcard",
        Id_wildcard_is_wildcard
    },
    {
        "any_is_wildcard",
        Id_any_is_wildcard
    },
    {
        "entity_is_wildcard",
        Id_entity_is_wildcard
    },
    {
        "pair_is_wildcard",
        Id_pair_is_wildcard
    },
    {
        "pair_w_rel_wildcard_is_wildcard",
        Id_pair_w_rel_wildcard_is_wildcard
    },
    {
        "pair_w_obj_wildcard_is_wildcard",
        Id_pair_w_obj_wildcard_is_wildcard
    },
    {
        "pair_w_wildcard_wildcard_is_wildcard",
        Id_pair_w_wildcard_wildcard_is_wildcard
    },
    {
        "pair_w_rel_any_is_wildcard",
        Id_pair_w_rel_any_is_wildcard
    },
    {
        "pair_w_obj_any_is_wildcard",
        Id_pair_w_obj_any_is_wildcard
    },
    {
        "pair_w_any_any_is_wildcard",
        Id_pair_w_any_any_is_wildcard
    },
    {
        "pair_w_override_is_wildcard",
        Id_pair_w_override_is_wildcard
    },
    {
        "pair_w_toggle_is_wildcard",
        Id_pair_w_toggle_is_wildcard
    },
    {
        "tag_id_is_tag",
        Id_tag_id_is_tag
    },
    {
        "component_id_is_tag",
        Id_component_id_is_tag
    },
    {
        "pair_id_is_tag",
        Id_pair_id_is_tag
    },
    {
        "pair_id_w_rel_component_is_tag",
        Id_pair_id_w_rel_component_is_tag
    },
    {
        "pair_id_w_obj_component_is_tag",
        Id_pair_id_w_obj_component_is_tag
    },
    {
        "pair_id_w_rel_component_obj_wildcard_is_tag",
        Id_pair_id_w_rel_component_obj_wildcard_is_tag
    },
    {
        "pair_id_w_tag_property_w_obj_component_is_tag",
        Id_pair_id_w_tag_property_w_obj_component_is_tag
    },
    {
        "pair_id_w_tag_property_w_obj_wildcard_is_tag",
        Id_pair_id_w_tag_property_w_obj_wildcard_is_tag
    },
    {
        "pair_w_rel_wildcard_is_tag",
        Id_pair_w_rel_wildcard_is_tag
    },
    {
        "pair_w_obj_wildcard_is_tag",
        Id_pair_w_obj_wildcard_is_tag
    },
    {
        "pair_w_rel_tag_obj_wildcard_is_tag",
        Id_pair_w_rel_tag_obj_wildcard_is_tag
    },
    {
        "pair_w_wildcard_wildcard_is_tag",
        Id_pair_w_wildcard_wildcard_is_tag
    },
    {
        "pair_w_rel_any_is_tag",
        Id_pair_w_rel_any_is_tag
    },
    {
        "pair_w_obj_any_is_tag",
        Id_pair_w_obj_any_is_tag
    },
    {
        "pair_w_rel_tag_obj_any_is_tag",
        Id_pair_w_rel_tag_obj_any_is_tag
    },
    {
        "pair_w_any_any_is_tag",
        Id_pair_w_any_any_is_tag
    },
    {
        "id_w_override_is_tag",
        Id_id_w_override_is_tag
    },
    {
        "id_w_toggle_is_tag",
        Id_id_w_toggle_is_tag
    },
    {
        "pair_id_override_is_tag",
        Id_pair_id_override_is_tag
    },
    {
        "pair_id_toggle_is_tag",
        Id_pair_id_toggle_is_tag
    },
    {
        "make_pair",
        Id_make_pair
    },
    {
        "make_pair_of_pair",
        Id_make_pair_of_pair
    },
    {
        "make_pair_of_pair_tgt",
        Id_make_pair_of_pair_tgt
    },
    {
        "0_entity",
        Id_0_entity
    },
    {
        "entity_from_str",
        Id_entity_from_str
    },
    {
        "unresolved_entity_from_str",
        Id_unresolved_entity_from_str
    },
    {
        "scoped_entity_from_str",
        Id_scoped_entity_from_str
    },
    {
        "template_entity_from_str",
        Id_template_entity_from_str
    },
    {
        "pair_from_str",
        Id_pair_from_str
    },
    {
        "unresolved_pair_from_str",
        Id_unresolved_pair_from_str
    },
    {
        "wildcard_pair_from_str",
        Id_wildcard_pair_from_str
    },
    {
        "any_pair_from_str",
        Id_any_pair_from_str
    },
    {
        "invalid_pair",
        Id_invalid_pair
    },
    {
        "pair_from_str_too_many_args",
        Id_pair_from_str_too_many_args
    },
    {
        "value_pair_is_wildcard",
        Id_value_pair_is_wildcard
    },
    {
        "value_pair_w_rel_wildcard_is_wildcard",
        Id_value_pair_w_rel_wildcard_is_wildcard
    },
    {
        "value_pair_w_obj_wildcard_is_wildcard",
        Id_value_pair_w_obj_wildcard_is_wildcard
    },
    {
        "value_pair_w_wildcard_wildcard_is_wildcard",
        Id_value_pair_w_wildcard_wildcard_is_wildcard
    },
    {
        "value_pair_w_rel_any_is_wildcard",
        Id_value_pair_w_rel_any_is_wildcard
    },
    {
        "value_pair_w_obj_any_is_wildcard",
        Id_value_pair_w_obj_any_is_wildcard
    },
    {
        "value_pair_w_any_any_is_wildcard",
        Id_value_pair_w_any_any_is_wildcard
    },
    {
        "value_pair_w_override_is_wildcard",
        Id_value_pair_w_override_is_wildcard
    },
    {
        "value_pair_w_toggle_is_wildcard",
        Id_value_pair_w_toggle_is_wildcard
    },
    {
        "value_pair_id_is_tag",
        Id_value_pair_id_is_tag
    },
    {
        "value_pair_id_w_rel_component_is_tag",
        Id_value_pair_id_w_rel_component_is_tag
    },
    {
        "value_pair_id_w_obj_component_is_tag",
        Id_value_pair_id_w_obj_component_is_tag
    },
    {
        "value_pair_id_w_rel_component_obj_wildcard_is_tag",
        Id_value_pair_id_w_rel_component_obj_wildcard_is_tag
    },
    {
        "value_pair_id_w_obj_wildcard_is_tag",
        Id_value_pair_id_w_obj_wildcard_is_tag
    },
    {
        "value_pair_id_w_tag_property_w_obj_component_is_tag",
        Id_value_pair_id_w_tag_property_w_obj_component_is_tag
    },
    {
        "value_pair_id_w_tag_property_w_obj_wildcard_is_tag",
        Id_value_pair_id_w_tag_property_w_obj_wildcard_is_tag
    },
    {
        "value_pair_w_rel_wildcard_is_tag",
        Id_value_pair_w_rel_wildcard_is_tag
    },
    {
        "value_pair_w_wildcard_wildcard_is_tag",
        Id_value_pair_w_wildcard_wildcard_is_tag
    },
    {
        "value_pair_w_rel_any_is_tag",
        Id_value_pair_w_rel_any_is_tag
    },
    {
        "value_pair_w_obj_any_is_tag",
        Id_value_pair_w_obj_any_is_tag
    },
    {
        "value_pair_w_rel_tag_obj_any_is_tag",
        Id_value_pair_w_rel_tag_obj_any_is_tag
    },
    {
        "value_pair_w_any_any_is_tag",
        Id_value_pair_w_any_any_is_tag
    },
    {
        "value_pair_id_override_is_tag",
        Id_value_pair_id_override_is_tag
    },
    {
        "value_pair_id_toggle_is_tag",
        Id_value_pair_id_toggle_is_tag
    },
    {
        "value_pair_from_str",
        Id_value_pair_from_str
    },
    {
        "value_wildcard_pair_from_str",
        Id_value_wildcard_pair_from_str
    },
    {
        "value_any_pair_from_str",
        Id_value_any_pair_from_str
    },
    {
        "value_pair_match_pair",
        Id_value_pair_match_pair
    },
    {
        "value_wildcard_pair_match_pair",
        Id_value_wildcard_pair_match_pair
    },
    {
        "pair_match_value_pair",
        Id_pair_match_value_pair
    },
    {
        "wildcard_pair_match_value_pair",
        Id_wildcard_pair_match_value_pair
    },
    {
        "toggle_id_is_valid",
        Id_toggle_id_is_valid
    },
    {
        "toggle_id_w_not_alive_entity_is_valid",
        Id_toggle_id_w_not_alive_entity_is_valid
    },
    {
        "in_use_from_stage",
        Id_in_use_from_stage
    },
    {
        "get_flags_from_stage",
        Id_get_flags_from_stage
    },
    {
        "pair_from_str_from_stage",
        Id_pair_from_str_from_stage
    },
    {
        "validate_set_value_checked_component",
        Id_validate_set_value_checked_component
    }
};

bake_test_case Entity_testcases[] = {
    {
        "init_id",
        Entity_init_id
    },
    {
        "init_id_exceed_32_bits",
        Entity_init_id_exceed_32_bits
    },
    {
        "init_id_name",
        Entity_init_id_name
    },
    {
        "init_id_path",
        Entity_init_id_path
    },
    {
        "init_id_w_scope",
        Entity_init_id_w_scope
    },
    {
        "init_id_name_w_scope",
        Entity_init_id_name_w_scope
    },
    {
        "init_id_path_w_scope",
        Entity_init_id_path_w_scope
    },
    {
        "init_id_fullpath_w_scope",
        Entity_init_id_fullpath_w_scope
    },
    {
        "init_id_fullpath_w_scope_existing",
        Entity_init_id_fullpath_w_scope_existing
    },
    {
        "init_id_path_w_sep",
        Entity_init_id_path_w_sep
    },
    {
        "find_id_name",
        Entity_find_id_name
    },
    {
        "find_w_existing_id_name",
        Entity_find_w_existing_id_name
    },
    {
        "find_id_name_w_scope",
        Entity_find_id_name_w_scope
    },
    {
        "find_id_path",
        Entity_find_id_path
    },
    {
        "find_id_path_w_scope",
        Entity_find_id_path_w_scope
    },
    {
        "find_id_name_match",
        Entity_find_id_name_match
    },
    {
        "find_id_name_match_w_scope",
        Entity_find_id_name_match_w_scope
    },
    {
        "find_id_path_match",
        Entity_find_id_path_match
    },
    {
        "find_id_path_match_w_scope",
        Entity_find_id_path_match_w_scope
    },
    {
        "find_id_name_mismatch",
        Entity_find_id_name_mismatch
    },
    {
        "find_id_name_mismatch_w_scope",
        Entity_find_id_name_mismatch_w_scope
    },
    {
        "find_id_path_mismatch",
        Entity_find_id_path_mismatch
    },
    {
        "find_id_path_mismatch_w_scope",
        Entity_find_id_path_mismatch_w_scope
    },
    {
        "init_w_scope_name",
        Entity_init_w_scope_name
    },
    {
        "init_w_core_name",
        Entity_init_w_core_name
    },
    {
        "is_valid",
        Entity_is_valid
    },
    {
        "is_valid_w_24_bit_generation",
        Entity_is_valid_w_24_bit_generation
    },
    {
        "is_valid_w_dead_zone_bits",
        Entity_is_valid_w_dead_zone_bits
    },
    {
        "is_recycled_valid",
        Entity_is_recycled_valid
    },
    {
        "is_0_valid",
        Entity_is_0_valid
    },
    {
        "is_junk_valid",
        Entity_is_junk_valid
    },
    {
        "is_not_alive_valid",
        Entity_is_not_alive_valid
    },
    {
        "is_nonzero_gen_valid",
        Entity_is_nonzero_gen_valid
    },
    {
        "is_get_alive_alive",
        Entity_is_get_alive_alive
    },
    {
        "get_alive_after_delete",
        Entity_get_alive_after_delete
    },
    {
        "get_alive_after_delete_twice",
        Entity_get_alive_after_delete_twice
    },
    {
        "init_w_name_deferred",
        Entity_init_w_name_deferred
    },
    {
        "init_w_name_twice_deferred",
        Entity_init_w_name_twice_deferred
    },
    {
        "init_w_nested_name_twice_deferred",
        Entity_init_w_nested_name_twice_deferred
    },
    {
        "init_w_childof_name_twice_deferred",
        Entity_init_w_childof_name_twice_deferred
    },
    {
        "init_w_childof_nested_name_twice_deferred",
        Entity_init_w_childof_nested_name_twice_deferred
    },
    {
        "init_w_name_staged",
        Entity_init_w_name_staged
    },
    {
        "record_find_for_empty",
        Entity_record_find_for_empty
    },
    {
        "record_find",
        Entity_record_find
    },
    {
        "record_find_from_stage",
        Entity_record_find_from_stage
    },
    {
        "record_get_id",
        Entity_record_get_id
    },
    {
        "record_get_id_for_empty",
        Entity_record_get_id_for_empty
    },
    {
        "make_alive_zero_gen",
        Entity_make_alive_zero_gen
    },
    {
        "make_alive_nonzero_gen",
        Entity_make_alive_nonzero_gen
    },
    {
        "make_alive_zero_gen_exists",
        Entity_make_alive_zero_gen_exists
    },
    {
        "make_alive_nonzero_gen_exists",
        Entity_make_alive_nonzero_gen_exists
    },
    {
        "make_alive_zero_gen_exists_alive",
        Entity_make_alive_zero_gen_exists_alive
    },
    {
        "make_alive_nonzero_gen_exists_alive",
        Entity_make_alive_nonzero_gen_exists_alive
    },
    {
        "make_alive_pair_nonzero_tgt",
        Entity_make_alive_pair_nonzero_tgt
    },
    {
        "make_alive_pair_nonzero_existing_tgt",
        Entity_make_alive_pair_nonzero_existing_tgt
    },
    {
        "set_scope_w_entity_init_from_stage",
        Entity_set_scope_w_entity_init_from_stage
    },
    {
        "entity_init_w_scope_twice",
        Entity_entity_init_w_scope_twice
    },
    {
        "entity_init_w_childof_twice",
        Entity_entity_init_w_childof_twice
    },
    {
        "entity_init_w_childof_nested_name_twice",
        Entity_entity_init_w_childof_nested_name_twice
    },
    {
        "entity_init_w_childof_and_scope",
        Entity_entity_init_w_childof_and_scope
    },
    {
        "entity_init_w_childof_and_scope_and_scoped_name",
        Entity_entity_init_w_childof_and_scope_and_scoped_name
    },
    {
        "entity_init_w_childof_and_no_name",
        Entity_entity_init_w_childof_and_no_name
    },
    {
        "deferred_entity_init_w_childof_and_scope",
        Entity_deferred_entity_init_w_childof_and_scope
    },
    {
        "deferred_entity_init_w_childof_and_scope_and_scoped_name",
        Entity_deferred_entity_init_w_childof_and_scope_and_scoped_name
    },
    {
        "deferred_entity_init_w_childof_and_no_name",
        Entity_deferred_entity_init_w_childof_and_no_name
    },
    {
        "entity_init_w_empty_string_name",
        Entity_entity_init_w_empty_string_name
    },
    {
        "entity_init_w_empty_string_symbol",
        Entity_entity_init_w_empty_string_symbol
    },
    {
        "set_name_w_0_twice",
        Entity_set_name_w_0_twice
    },
    {
        "new_entity_twice",
        Entity_new_entity_twice
    },
    {
        "new_entity_scoped_twice",
        Entity_new_entity_scoped_twice
    },
    {
        "defer_component_init",
        Entity_defer_component_init
    },
    {
        "defer_component_init_w_symbol",
        Entity_defer_component_init_w_symbol
    },
    {
        "defer_entity_init_w_symbol",
        Entity_defer_entity_init_w_symbol
    },
    {
        "staged_set_name_n_stages",
        Entity_staged_set_name_n_stages
    },
    {
        "staged_set_symbol_n_stages",
        Entity_staged_set_symbol_n_stages
    },
    {
        "entity_init_w_add_childof_no_name",
        Entity_entity_init_w_add_childof_no_name
    },
    {
        "entity_w_short_notation",
        Entity_entity_w_short_notation
    },
    {
        "override_inherited_symbol",
        Entity_override_inherited_symbol
    },
    {
        "use_low_id_for_component",
        Entity_use_low_id_for_component
    },
    {
        "get_depth",
        Entity_get_depth
    },
    {
        "get_depth_non_acyclic",
        Entity_get_depth_non_acyclic
    },
    {
        "get_depth_empty",
        Entity_get_depth_empty
    },
    {
        "get_depth_2_paths",
        Entity_get_depth_2_paths
    },
    {
        "entity_init_w_empty_sep",
        Entity_entity_init_w_empty_sep
    },
    {
        "entity_init_w_empty_sep_from_scope",
        Entity_entity_init_w_empty_sep_from_scope
    },
    {
        "entity_init_w_empty_sep_w_prefix",
        Entity_entity_init_w_empty_sep_w_prefix
    },
    {
        "set_name_w_same_ptr",
        Entity_set_name_w_same_ptr
    },
    {
        "set_name_w_overlapping_ptr",
        Entity_set_name_w_overlapping_ptr
    },
    {
        "defer_set_name_w_overlapping_ptr",
        Entity_defer_set_name_w_overlapping_ptr
    },
    {
        "make_alive_from_stage",
        Entity_make_alive_from_stage
    },
    {
        "make_alive_after_deleted_1_entity",
        Entity_make_alive_after_deleted_1_entity
    },
    {
        "make_alive_after_deleted_2_entities",
        Entity_make_alive_after_deleted_2_entities
    },
    {
        "defer_entity_init_w_set_name_w_add_childof",
        Entity_defer_entity_init_w_set_name_w_add_childof
    },
    {
        "entity_w_digit_name",
        Entity_entity_w_digit_name
    },
    {
        "entity_w_existing_digit_name",
        Entity_entity_w_existing_digit_name
    },
    {
        "entity_from_digit",
        Entity_entity_from_digit
    },
    {
        "entity_from_existing_digit",
        Entity_entity_from_existing_digit
    },
    {
        "entity_from_digit_path",
        Entity_entity_from_digit_path
    },
    {
        "entity_from_existing_digit_path",
        Entity_entity_from_existing_digit_path
    },
    {
        "entity_from_digit_0_path",
        Entity_entity_from_digit_0_path
    },
    {
        "entity_from_conflicting_digit",
        Entity_entity_from_conflicting_digit
    },
    {
        "set_version_on_nonempty_entity",
        Entity_set_version_on_nonempty_entity
    },
    {
        "set_version_while_deferred",
        Entity_set_version_while_deferred
    },
    {
        "set_version_on_not_alive",
        Entity_set_version_on_not_alive
    },
    {
        "get_version_after_reuse",
        Entity_get_version_after_reuse
    },
    {
        "add_ids_w_on_add",
        Entity_add_ids_w_on_add
    },
    {
        "add_ids_w_cmd_in_observer",
        Entity_add_ids_w_cmd_in_observer
    },
    {
        "entity_init_existing_no_sep",
        Entity_entity_init_existing_no_sep
    },
    {
        "insert_1_comp",
        Entity_insert_1_comp
    },
    {
        "insert_2_comp",
        Entity_insert_2_comp
    },
    {
        "insert_1_comp_1_tag",
        Entity_insert_1_comp_1_tag
    },
    {
        "entity_w_parent",
        Entity_entity_w_parent
    },
    {
        "entity_w_parent_w_name",
        Entity_entity_w_parent_w_name
    },
    {
        "entity_w_new_id_and_double_dot",
        Entity_entity_w_new_id_and_double_dot
    },
    {
        "entity_w_existing_id_and_double_dot",
        Entity_entity_w_existing_id_and_double_dot
    },
    {
        "entity_w_empty_path_elem",
        Entity_entity_w_empty_path_elem
    },
    {
        "new_from_path_w_empty_path_elem",
        Entity_new_from_path_w_empty_path_elem
    },
    {
        "entity_w_large_id_name",
        Entity_entity_w_large_id_name
    },
    {
        "toggle_component",
        Entity_toggle_component
    },
    {
        "toggle_component_before_add",
        Entity_toggle_component_before_add
    },
    {
        "entity_init_w_name_of_deleted_id",
        Entity_entity_init_w_name_of_deleted_id
    },
    {
        "entity_init_w_invalid_id_name",
        Entity_entity_init_w_invalid_id_name
    },
    {
        "new_from_path_exceeds_max_depth",
        Entity_new_from_path_exceeds_max_depth
    },
    {
        "new_from_path_w_parent_exceeds_max_depth",
        Entity_new_from_path_w_parent_exceeds_max_depth
    },
    {
        "set_version_named_entity_then_rename",
        Entity_set_version_named_entity_then_rename
    },
    {
        "set_version_on_component",
        Entity_set_version_on_component
    }
};

bake_test_case Each_testcases[] = {
    {
        "each_tag",
        Each_each_tag
    },
    {
        "each_component",
        Each_each_component
    },
    {
        "each_pair",
        Each_each_pair
    },
    {
        "each_pair_rel_wildcard",
        Each_each_pair_rel_wildcard
    },
    {
        "each_pair_tgt_wildcard",
        Each_each_pair_tgt_wildcard
    },
    {
        "each_root_entities",
        Each_each_root_entities
    },
    {
        "each_empty_root_entities",
        Each_each_empty_root_entities
    },
    {
        "each_sparse_component",
        Each_each_sparse_component
    },
    {
        "each_sparse_pair_rel_wildcard",
        Each_each_sparse_pair_rel_wildcard
    },
    {
        "each_dont_fragment_tag",
        Each_each_dont_fragment_tag
    },
    {
        "each_dont_fragment_component",
        Each_each_dont_fragment_component
    },
    {
        "each_dont_fragment_pair",
        Each_each_dont_fragment_pair
    },
    {
        "each_dont_fragment_pair_rel_wildcard",
        Each_each_dont_fragment_pair_rel_wildcard
    },
    {
        "each_dont_fragment_pair_rel_wildcard_w_empty_tgt",
        Each_each_dont_fragment_pair_rel_wildcard_w_empty_tgt
    },
    {
        "each_dont_fragment_exclusive_pair_rel_wildcard",
        Each_each_dont_fragment_exclusive_pair_rel_wildcard
    },
    {
        "each_dont_fragment_pair_tgt_wildcard",
        Each_each_dont_fragment_pair_tgt_wildcard
    },
    {
        "each_dont_fragment_wildcard_wildcard",
        Each_each_dont_fragment_wildcard_wildcard
    },
    {
        "each_dont_fragment_empty",
        Each_each_dont_fragment_empty
    },
    {
        "each_rel_wildcard_w_dont_fragment_component_tgt",
        Each_each_rel_wildcard_w_dont_fragment_component_tgt
    },
    {
        "each_rel_wildcard_w_dont_fragment_component_tgt_mixed",
        Each_each_rel_wildcard_w_dont_fragment_component_tgt_mixed
    },
    {
        "each_dont_fragment_rel_wildcard_w_component_tgt_mixed",
        Each_each_dont_fragment_rel_wildcard_w_component_tgt_mixed
    },
    {
        "each_any_pair",
        Each_each_any_pair
    }
};

bake_test_case Iter_testcases[] = {
    {
        "page_iter_0_0",
        Iter_page_iter_0_0
    },
    {
        "page_iter_1_0",
        Iter_page_iter_1_0
    },
    {
        "page_iter_0_1",
        Iter_page_iter_0_1
    },
    {
        "page_iter_n_0",
        Iter_page_iter_n_0
    },
    {
        "page_iter_0_n",
        Iter_page_iter_0_n
    },
    {
        "page_iter_m_n",
        Iter_page_iter_m_n
    },
    {
        "page_iter_skip_1_table",
        Iter_page_iter_skip_1_table
    },
    {
        "page_iter_skip_2_tables",
        Iter_page_iter_skip_2_tables
    },
    {
        "page_iter_no_match",
        Iter_page_iter_no_match
    },
    {
        "worker_iter_1",
        Iter_worker_iter_1
    },
    {
        "worker_iter_2",
        Iter_worker_iter_2
    },
    {
        "worker_iter_3",
        Iter_worker_iter_3
    },
    {
        "worker_iter_4",
        Iter_worker_iter_4
    },
    {
        "paged_iter_w_shared_comp",
        Iter_paged_iter_w_shared_comp
    },
    {
        "worker_iter_w_shared_comp",
        Iter_worker_iter_w_shared_comp
    },
    {
        "paged_iter_w_task_query",
        Iter_paged_iter_w_task_query
    },
    {
        "worker_iter_w_task_query",
        Iter_worker_iter_w_task_query
    },
    {
        "worker_iter_w_singleton",
        Iter_worker_iter_w_singleton
    },
    {
        "worker_iter_w_singleton_component",
        Iter_worker_iter_w_singleton_component
    },
    {
        "paged_iter_w_singleton",
        Iter_paged_iter_w_singleton
    },
    {
        "paged_iter_w_singleton_component",
        Iter_paged_iter_w_singleton_component
    },
    {
        "page_iter_w_offset_skip_1_archetype",
        Iter_page_iter_w_offset_skip_1_archetype
    },
    {
        "page_iter_w_offset_skip_1_archetype_plus_one",
        Iter_page_iter_w_offset_skip_1_archetype_plus_one
    },
    {
        "page_iter_w_offset_skip_2_archetypes",
        Iter_page_iter_w_offset_skip_2_archetypes
    },
    {
        "page_iter_w_limit_skip_1_archetype",
        Iter_page_iter_w_limit_skip_1_archetype
    },
    {
        "page_iter_w_limit_skip_1_archetype_minus_one",
        Iter_page_iter_w_limit_skip_1_archetype_minus_one
    },
    {
        "page_iter_w_limit_skip_2_archetypes",
        Iter_page_iter_w_limit_skip_2_archetypes
    },
    {
        "page_iter_w_offset_1_limit_max",
        Iter_page_iter_w_offset_1_limit_max
    },
    {
        "page_iter_w_offset_1_limit_minus_1",
        Iter_page_iter_w_offset_1_limit_minus_1
    },
    {
        "page_iter_w_offset_2_type_limit_max",
        Iter_page_iter_w_offset_2_type_limit_max
    },
    {
        "page_iter_w_offset_2_type_limit_minus_1",
        Iter_page_iter_w_offset_2_type_limit_minus_1
    },
    {
        "page_iter_w_limit_1_all_offsets",
        Iter_page_iter_w_limit_1_all_offsets
    },
    {
        "page_iter_w_offset_out_of_bounds",
        Iter_page_iter_w_offset_out_of_bounds
    },
    {
        "page_iter_w_limit_out_of_bounds",
        Iter_page_iter_w_limit_out_of_bounds
    },
    {
        "page_iter_comb_10_entities_1_type",
        Iter_page_iter_comb_10_entities_1_type
    },
    {
        "page_iter_comb_10_entities_2_types",
        Iter_page_iter_comb_10_entities_2_types
    },
    {
        "count",
        Iter_count
    },
    {
        "iter_restore_stack_iter",
        Iter_iter_restore_stack_iter
    },
    {
        "interleaved_iter",
        Iter_interleaved_iter
    },
    {
        "get_first",
        Iter_get_first
    },
    {
        "page_iter_w_only_tag",
        Iter_page_iter_w_only_tag
    },
    {
        "worker_iter_w_only_tag",
        Iter_worker_iter_w_only_tag
    },
    {
        "page_iter_w_inout_none",
        Iter_page_iter_w_inout_none
    },
    {
        "worker_iter_w_inout_none",
        Iter_worker_iter_w_inout_none
    },
    {
        "page_iter_w_ctx",
        Iter_page_iter_w_ctx
    },
    {
        "page_iter_w_binding_ctx",
        Iter_page_iter_w_binding_ctx
    },
    {
        "worker_iter_w_ctx",
        Iter_worker_iter_w_ctx
    },
    {
        "worker_iter_w_binding_ctx",
        Iter_worker_iter_w_binding_ctx
    },
    {
        "column_index_owned",
        Iter_column_index_owned
    },
    {
        "column_index_shared",
        Iter_column_index_shared
    },
    {
        "column_index_not",
        Iter_column_index_not
    },
    {
        "column_index_trivial_cache",
        Iter_column_index_trivial_cache
    },
    {
        "column_index_shared_cached",
        Iter_column_index_shared_cached
    },
    {
        "column_index_optional_not_set",
        Iter_column_index_optional_not_set
    },
    {
        "iter_trivial_cache_w_write_field",
        Iter_iter_trivial_cache_w_write_field
    },
    {
        "page_iter_w_fini",
        Iter_page_iter_w_fini
    },
    {
        "worker_iter_w_fini",
        Iter_worker_iter_w_fini
    },
    {
        "rule_page_iter_w_fini",
        Iter_rule_page_iter_w_fini
    },
    {
        "rule_worker_iter_w_fini",
        Iter_rule_worker_iter_w_fini
    },
    {
        "uncached_query_w_many_vars_no_leak",
        Iter_uncached_query_w_many_vars_no_leak
    },
    {
        "get_var_deleted_entity",
        Iter_get_var_deleted_entity
    },
    {
        "field_column_dont_fragment",
        Iter_field_column_dont_fragment
    },
    {
        "set_var_to_wildcard_dont_fragment",
        Iter_set_var_to_wildcard_dont_fragment
    },
    {
        "set_var_to_wildcard_matches_all_values",
        Iter_set_var_to_wildcard_matches_all_values
    },
    {
        "page_iter_w_limit_no_this",
        Iter_page_iter_w_limit_no_this
    },
    {
        "page_iter_w_offset_no_this",
        Iter_page_iter_w_offset_no_this
    },
    {
        "page_iter_0_0_w_empty_table",
        Iter_page_iter_0_0_w_empty_table
    },
    {
        "page_iter_w_offset_in_result_w_table_offset",
        Iter_page_iter_w_offset_in_result_w_table_offset
    }
};

bake_test_case ComponentInheritance_testcases[] = {
    {
        "has_2_lvl",
        ComponentInheritance_has_2_lvl
    },
    {
        "has_3_lvl",
        ComponentInheritance_has_3_lvl
    },
    {
        "has_not_derived",
        ComponentInheritance_has_not_derived
    },
    {
        "owns_2_lvl",
        ComponentInheritance_owns_2_lvl
    },
    {
        "owns_3_lvl",
        ComponentInheritance_owns_3_lvl
    },
    {
        "get_2_lvl",
        ComponentInheritance_get_2_lvl
    },
    {
        "get_3_lvl",
        ComponentInheritance_get_3_lvl
    },
    {
        "search_2_lvl",
        ComponentInheritance_search_2_lvl
    },
    {
        "search_3_lvl",
        ComponentInheritance_search_3_lvl
    },
    {
        "search_base_no_match",
        ComponentInheritance_search_base_no_match
    },
    {
        "search_base_w_base_only",
        ComponentInheritance_search_base_w_base_only
    },
    {
        "search_base_w_single_derived",
        ComponentInheritance_search_base_w_single_derived
    },
    {
        "search_base_w_two_derived",
        ComponentInheritance_search_base_w_two_derived
    },
    {
        "search_two_derived_for_base",
        ComponentInheritance_search_two_derived_for_base
    },
    {
        "search_base_and_derived_for_base",
        ComponentInheritance_search_base_and_derived_for_base
    },
    {
        "add_isa_after_use_not_allowed",
        ComponentInheritance_add_isa_after_use_not_allowed
    },
    {
        "remove_isa_after_use_not_allowed",
        ComponentInheritance_remove_isa_after_use_not_allowed
    },
    {
        "remove_isa_middle_3_lvl_not_allowed",
        ComponentInheritance_remove_isa_middle_3_lvl_not_allowed
    },
    {
        "base_and_derived_same_table",
        ComponentInheritance_base_and_derived_same_table
    },
    {
        "diamond_allowed",
        ComponentInheritance_diamond_allowed
    },
    {
        "derived_w_multiple_isa_bases",
        ComponentInheritance_derived_w_multiple_isa_bases
    },
    {
        "delete_with_base_deletes_derived",
        ComponentInheritance_delete_with_base_deletes_derived
    },
    {
        "delete_with_base_deletes_derived_3_lvl",
        ComponentInheritance_delete_with_base_deletes_derived_3_lvl
    },
    {
        "delete_with_middle_keeps_base",
        ComponentInheritance_delete_with_middle_keeps_base
    },
    {
        "remove_all_base_removes_derived",
        ComponentInheritance_remove_all_base_removes_derived
    },
    {
        "get_mut_via_base",
        ComponentInheritance_get_mut_via_base
    },
    {
        "get_sparse_via_base",
        ComponentInheritance_get_sparse_via_base
    },
    {
        "get_mut_sparse_via_base",
        ComponentInheritance_get_mut_sparse_via_base
    },
    {
        "get_sparse_derived_via_non_sparse_base",
        ComponentInheritance_get_sparse_derived_via_non_sparse_base
    },
    {
        "each_base_matches_derived",
        ComponentInheritance_each_base_matches_derived
    },
    {
        "count_base_counts_derived",
        ComponentInheritance_count_base_counts_derived
    },
    {
        "ensure_via_base",
        ComponentInheritance_ensure_via_base
    },
    {
        "id_in_use_base",
        ComponentInheritance_id_in_use_base
    },
    {
        "clone_derived",
        ComponentInheritance_clone_derived
    },
    {
        "low_id_base",
        ComponentInheritance_low_id_base
    },
    {
        "recycled_base",
        ComponentInheritance_recycled_base
    },
    {
        "wide_hierarchy",
        ComponentInheritance_wide_hierarchy
    },
    {
        "change_isa_deferred",
        ComponentInheritance_change_isa_deferred
    },
    {
        "cyclic_isa_not_allowed",
        ComponentInheritance_cyclic_isa_not_allowed
    },
    {
        "has_tag_base",
        ComponentInheritance_has_tag_base
    },
    {
        "get_tag_base_asserts",
        ComponentInheritance_get_tag_base_asserts
    },
    {
        "get_tag_base_w_data_derived",
        ComponentInheritance_get_tag_base_w_data_derived
    },
    {
        "delete_base_component_entity",
        ComponentInheritance_delete_base_component_entity
    },
    {
        "delete_derived_component_entity",
        ComponentInheritance_delete_derived_component_entity
    },
    {
        "clear_with_derived",
        ComponentInheritance_clear_with_derived
    },
    {
        "add_base_to_derived",
        ComponentInheritance_add_base_to_derived
    },
    {
        "multi_derived_has",
        ComponentInheritance_multi_derived_has
    },
    {
        "multi_derived_search_first",
        ComponentInheritance_multi_derived_search_first
    },
    {
        "multi_derived_count",
        ComponentInheritance_multi_derived_count
    },
    {
        "multi_derived_each_once",
        ComponentInheritance_multi_derived_each_once
    },
    {
        "multi_derived_get_returns_first",
        ComponentInheritance_multi_derived_get_returns_first
    },
    {
        "multi_derived_remove_one_keeps_base",
        ComponentInheritance_multi_derived_remove_one_keeps_base
    },
    {
        "multi_derived_remove_both_loses_base",
        ComponentInheritance_multi_derived_remove_both_loses_base
    },
    {
        "multi_derived_3_lvl_mixed",
        ComponentInheritance_multi_derived_3_lvl_mixed
    },
    {
        "multi_derived_delete_with",
        ComponentInheritance_multi_derived_delete_with
    },
    {
        "multi_derived_remove_all",
        ComponentInheritance_multi_derived_remove_all
    },
    {
        "multi_derived_clone",
        ComponentInheritance_multi_derived_clone
    },
    {
        "multi_derived_three_bases",
        ComponentInheritance_multi_derived_three_bases
    },
    {
        "multi_derived_component_diamond_plus_extra",
        ComponentInheritance_multi_derived_component_diamond_plus_extra
    },
    {
        "multi_derived_id_in_use",
        ComponentInheritance_multi_derived_id_in_use
    },
    {
        "multi_derived_deferred",
        ComponentInheritance_multi_derived_deferred
    },
    {
        "pair_rel_has",
        ComponentInheritance_pair_rel_has
    },
    {
        "pair_rel_3_lvl",
        ComponentInheritance_pair_rel_3_lvl
    },
    {
        "pair_rel_search",
        ComponentInheritance_pair_rel_search
    },
    {
        "pair_rel_unrelated",
        ComponentInheritance_pair_rel_unrelated
    },
    {
        "pair_rel_target_not_inherited",
        ComponentInheritance_pair_rel_target_not_inherited
    },
    {
        "pair_rel_different_target",
        ComponentInheritance_pair_rel_different_target
    },
    {
        "pair_rel_add_isa_after_use_not_allowed",
        ComponentInheritance_pair_rel_add_isa_after_use_not_allowed
    },
    {
        "pair_rel_remove_isa_after_use_not_allowed",
        ComponentInheritance_pair_rel_remove_isa_after_use_not_allowed
    },
    {
        "pair_rel_multi",
        ComponentInheritance_pair_rel_multi
    },
    {
        "pair_rel_wildcard",
        ComponentInheritance_pair_rel_wildcard
    },
    {
        "pair_rel_wildcard_unrelated",
        ComponentInheritance_pair_rel_wildcard_unrelated
    },
    {
        "depth_w_derived_pairs_non_contiguous",
        ComponentInheritance_depth_w_derived_pairs_non_contiguous
    },
    {
        "field_at_sparse_derived",
        ComponentInheritance_field_at_sparse_derived
    },
    {
        "field_at_sparse_derived_up",
        ComponentInheritance_field_at_sparse_derived_up
    }
};

bake_test_case Search_testcases[] = {
    {
        "search",
        Search_search
    },
    {
        "search_wildcard",
        Search_search_wildcard
    },
    {
        "search_wildcard_w_offset",
        Search_search_wildcard_w_offset
    },
    {
        "search_relation_wildcard_w_offset",
        Search_search_relation_wildcard_w_offset
    },
    {
        "search_pair_w_any_rel",
        Search_search_pair_w_any_rel
    },
    {
        "search_pair_w_any_obj",
        Search_search_pair_w_any_obj
    },
    {
        "search_follow_relation_lvl_0",
        Search_search_follow_relation_lvl_0
    },
    {
        "search_follow_relation_lvl_1",
        Search_search_follow_relation_lvl_1
    },
    {
        "search_follow_relation_lvl_2",
        Search_search_follow_relation_lvl_2
    },
    {
        "search_follow_relation_lvl_3",
        Search_search_follow_relation_lvl_3
    },
    {
        "search_first_lvl_1",
        Search_search_first_lvl_1
    },
    {
        "search_first_lvl_2",
        Search_search_first_lvl_2
    },
    {
        "search_first_lvl_3",
        Search_search_first_lvl_3
    },
    {
        "search_relation_wildcard",
        Search_search_relation_wildcard
    },
    {
        "search_relation_at_offset",
        Search_search_relation_at_offset
    },
    {
        "search_relation_inherit_from_parent",
        Search_search_relation_inherit_from_parent
    },
    {
        "search_relation_dont_inherit",
        Search_search_relation_dont_inherit
    },
    {
        "search_relation_dont_inherit_from_parent",
        Search_search_relation_dont_inherit_from_parent
    },
    {
        "search_relation_exclusive",
        Search_search_relation_exclusive
    },
    {
        "search_relation_at_offset_component_from_base",
        Search_search_relation_at_offset_component_from_base
    }
};

bake_test_case Event_testcases[] = {
    {
        "table_1_id_w_trigger",
        Event_table_1_id_w_trigger
    },
    {
        "table_2_ids_w_trigger",
        Event_table_2_ids_w_trigger
    },
    {
        "table_1_id_w_observer",
        Event_table_1_id_w_observer
    },
    {
        "table_2_ids_w_observer",
        Event_table_2_ids_w_observer
    },
    {
        "emit_event_for_empty_table",
        Event_emit_event_for_empty_table
    },
    {
        "emit_table_event",
        Event_emit_table_event
    },
    {
        "emit_staged_from_world",
        Event_emit_staged_from_world
    },
    {
        "emit_staged_from_stage",
        Event_emit_staged_from_stage
    },
    {
        "emit_staged_from_world_observer",
        Event_emit_staged_from_world_observer
    },
    {
        "emit_staged_from_stage_observer",
        Event_emit_staged_from_stage_observer
    },
    {
        "emit_for_entity",
        Event_emit_for_entity
    },
    {
        "emit_for_unused_observed_id",
        Event_emit_for_unused_observed_id
    },
    {
        "emit_custom_for_any",
        Event_emit_custom_for_any
    },
    {
        "emit_custom_implicit_any",
        Event_emit_custom_implicit_any
    },
    {
        "emit_custom_empty_type",
        Event_emit_custom_empty_type
    },
    {
        "emit_w_param",
        Event_emit_w_param
    },
    {
        "emit_w_param_multi_observer",
        Event_emit_w_param_multi_observer
    },
    {
        "emit_w_const_param",
        Event_emit_w_const_param
    },
    {
        "emit_nested",
        Event_emit_nested
    },
    {
        "emit_for_empty_entity",
        Event_emit_for_empty_entity
    },
    {
        "enqueue_event_1_id",
        Event_enqueue_event_1_id
    },
    {
        "enqueue_event_2_ids",
        Event_enqueue_event_2_ids
    },
    {
        "enqueue_event_for_id_removed_before_merge",
        Event_enqueue_event_for_id_removed_before_merge
    },
    {
        "enqueue_event_for_deleted_id_before_merge",
        Event_enqueue_event_for_deleted_id_before_merge
    },
    {
        "enqueue_event_w_data",
        Event_enqueue_event_w_data
    },
    {
        "enqueue_event_w_data_move",
        Event_enqueue_event_w_data_move
    },
    {
        "enqueue_event_w_data_copy",
        Event_enqueue_event_w_data_copy
    },
    {
        "enqueue_event_w_const_data_no_copy",
        Event_enqueue_event_w_const_data_no_copy
    },
    {
        "enqueue_event_not_alive",
        Event_enqueue_event_not_alive
    },
    {
        "enqueue_event_not_alive_w_data_move",
        Event_enqueue_event_not_alive_w_data_move
    },
    {
        "enqueue_event_not_alive_w_data_copy",
        Event_enqueue_event_not_alive_w_data_copy
    },
    {
        "enqueue_event_not_alive_after_delete_during_merge",
        Event_enqueue_event_not_alive_after_delete_during_merge
    },
    {
        "enqueue_event_not_alive_w_data_move_after_delete_during_merge",
        Event_enqueue_event_not_alive_w_data_move_after_delete_during_merge
    },
    {
        "enqueue_event_not_alive_w_data_copy_after_delete_during_merge",
        Event_enqueue_event_not_alive_w_data_copy_after_delete_during_merge
    },
    {
        "enqueue_event_not_deferred",
        Event_enqueue_event_not_deferred
    },
    {
        "enqueue_event_not_deferred_to_async",
        Event_enqueue_event_not_deferred_to_async
    },
    {
        "enqueue_custom_implicit_any",
        Event_enqueue_custom_implicit_any
    },
    {
        "enqueue_custom_after_large_cmd",
        Event_enqueue_custom_after_large_cmd
    },
    {
        "enqueue_on_readonly_world",
        Event_enqueue_on_readonly_world
    },
    {
        "enqueue_event_w_large_payload_no_leak",
        Event_enqueue_event_w_large_payload_no_leak
    }
};

bake_test_case New_testcases[] = {
    {
        "empty",
        New_empty
    },
    {
        "component",
        New_component
    },
    {
        "tag",
        New_tag
    },
    {
        "redefine_component",
        New_redefine_component
    },
    {
        "recycle_id_empty",
        New_recycle_id_empty
    },
    {
        "recycle_id_w_entity",
        New_recycle_id_w_entity
    },
    {
        "recycle_empty_staged_delete",
        New_recycle_empty_staged_delete
    },
    {
        "recycle_staged_delete",
        New_recycle_staged_delete
    },
    {
        "new_component_id",
        New_new_component_id
    },
    {
        "new_hi_component_id",
        New_new_hi_component_id
    },
    {
        "new_component_id_skip_used",
        New_new_component_id_skip_used
    },
    {
        "new_component_id_skip_to_hi_id",
        New_new_component_id_skip_to_hi_id
    },
    {
        "new_w_entity_0",
        New_new_w_entity_0
    },
    {
        "create_w_explicit_id_2_worlds",
        New_create_w_explicit_id_2_worlds
    },
    {
        "new_w_table",
        New_new_w_table
    },
    {
        "new_w_null_table",
        New_new_w_null_table
    },
    {
        "new_w_table_component",
        New_new_w_table_component
    },
    {
        "new_w_table_sparse_component",
        New_new_w_table_sparse_component
    },
    {
        "new_w_table_override",
        New_new_w_table_override
    }
};

bake_test_case New_w_Count_testcases[] = {
    {
        "empty",
        New_w_Count_empty
    },
    {
        "component",
        New_w_Count_component
    },
    {
        "tag",
        New_w_Count_tag
    },
    {
        "bulk_ids_w_1_exceed_32_bits",
        New_w_Count_bulk_ids_w_1_exceed_32_bits
    },
    {
        "bulk_ids_w_2_exceed_32_bits",
        New_w_Count_bulk_ids_w_2_exceed_32_bits
    },
    {
        "bulk_init_empty",
        New_w_Count_bulk_init_empty
    },
    {
        "bulk_init_empty_w_entities",
        New_w_Count_bulk_init_empty_w_entities
    },
    {
        "bulk_init_1_tag",
        New_w_Count_bulk_init_1_tag
    },
    {
        "bulk_init_1_tag_w_entities",
        New_w_Count_bulk_init_1_tag_w_entities
    },
    {
        "bulk_init_2_tags",
        New_w_Count_bulk_init_2_tags
    },
    {
        "bulk_init_1_component",
        New_w_Count_bulk_init_1_component
    },
    {
        "bulk_init_2_components",
        New_w_Count_bulk_init_2_components
    },
    {
        "bulk_init_1_component_w_value",
        New_w_Count_bulk_init_1_component_w_value
    },
    {
        "bulk_init_2_components_w_value",
        New_w_Count_bulk_init_2_components_w_value
    },
    {
        "bulk_init_2_components_tag_w_value",
        New_w_Count_bulk_init_2_components_tag_w_value
    },
    {
        "add_after_bulk",
        New_w_Count_add_after_bulk
    },
    {
        "add_after_bulk_w_component",
        New_w_Count_add_after_bulk_w_component
    },
    {
        "add_after_bulk_w_ctor",
        New_w_Count_add_after_bulk_w_ctor
    },
    {
        "recycle_1_of_2",
        New_w_Count_recycle_1_of_2
    },
    {
        "recycle_1_of_3",
        New_w_Count_recycle_1_of_3
    },
    {
        "recycle_2_of_3",
        New_w_Count_recycle_2_of_3
    },
    {
        "bulk_init_w_table",
        New_w_Count_bulk_init_w_table
    },
    {
        "bulk_init_w_alive_entity",
        New_w_Count_bulk_init_w_alive_entity
    },
    {
        "bulk_init_w_cmd_in_on_add_hook",
        New_w_Count_bulk_init_w_cmd_in_on_add_hook
    },
    {
        "bulk_init_w_cmd_in_on_add_observer",
        New_w_Count_bulk_init_w_cmd_in_on_add_observer
    },
    {
        "bulk_init_tag_w_data",
        New_w_Count_bulk_init_tag_w_data
    },
    {
        "bulk_init_w_table_on_add_observer",
        New_w_Count_bulk_init_w_table_on_add_observer
    },
    {
        "bulk_init_w_table_sparse",
        New_w_Count_bulk_init_w_table_sparse
    },
    {
        "bulk_init_w_table_from_table_find_w_with",
        New_w_Count_bulk_init_w_table_from_table_find_w_with
    },
    {
        "bulk_init_w_data_for_id_not_in_table",
        New_w_Count_bulk_init_w_data_for_id_not_in_table
    },
    {
        "bulk_new_dont_fragment_tag",
        New_w_Count_bulk_new_dont_fragment_tag
    },
    {
        "bulk_init_dont_fragment_component",
        New_w_Count_bulk_init_dont_fragment_component
    },
    {
        "bulk_new_count_0",
        New_w_Count_bulk_new_count_0
    },
    {
        "bulk_init_sparse_create_entities_in_on_set_hook",
        New_w_Count_bulk_init_sparse_create_entities_in_on_set_hook
    },
    {
        "bulk_init_dont_fragment_remove_from_next_in_on_set_hook",
        New_w_Count_bulk_init_dont_fragment_remove_from_next_in_on_set_hook
    },
    {
        "bulk_init_create_entities_in_on_set_hook_w_on_validate_hook",
        New_w_Count_bulk_init_create_entities_in_on_set_hook_w_on_validate_hook
    },
    {
        "bulk_init_w_2_targets_of_exclusive_dont_fragment",
        New_w_Count_bulk_init_w_2_targets_of_exclusive_dont_fragment
    }
};

bake_test_case Add_testcases[] = {
    {
        "component",
        Add_component
    },
    {
        "component_again",
        Add_component_again
    },
    {
        "2_components",
        Add_2_components
    },
    {
        "2_components_again",
        Add_2_components_again
    },
    {
        "2_components_overlap",
        Add_2_components_overlap
    },
    {
        "component_to_nonempty",
        Add_component_to_nonempty
    },
    {
        "component_to_nonempty_again",
        Add_component_to_nonempty_again
    },
    {
        "component_to_nonempty_overlap",
        Add_component_to_nonempty_overlap
    },
    {
        "tag",
        Add_tag
    },
    {
        "add_entity",
        Add_add_entity
    },
    {
        "remove_entity",
        Add_remove_entity
    },
    {
        "add_0_entity",
        Add_add_0_entity
    },
    {
        "remove_0_entity",
        Add_remove_0_entity
    },
    {
        "invalid_add_wildcard",
        Add_invalid_add_wildcard
    },
    {
        "invalid_add_pair_w_wildcard",
        Add_invalid_add_pair_w_wildcard
    },
    {
        "invalid_add_pair_w_wildcard_rel",
        Add_invalid_add_pair_w_wildcard_rel
    },
    {
        "invalid_add_pair_w_wildcard_obj",
        Add_invalid_add_pair_w_wildcard_obj
    },
    {
        "invalid_add_any",
        Add_invalid_add_any
    },
    {
        "invalid_add_pair_w_any",
        Add_invalid_add_pair_w_any
    },
    {
        "invalid_add_pair_w_any_rel",
        Add_invalid_add_pair_w_any_rel
    },
    {
        "invalid_add_pair_w_any_obj",
        Add_invalid_add_pair_w_any_obj
    },
    {
        "invalid_pair_w_0",
        Add_invalid_pair_w_0
    },
    {
        "invalid_pair_w_0_rel",
        Add_invalid_pair_w_0_rel
    },
    {
        "invalid_pair_w_0_obj",
        Add_invalid_pair_w_0_obj
    },
    {
        "add_random_id",
        Add_add_random_id
    },
    {
        "table_of_added_not_alive_id",
        Add_table_of_added_not_alive_id
    },
    {
        "table_of_added_not_alive_pair",
        Add_table_of_added_not_alive_pair
    },
    {
        "validate_add_on_delete_invalid_target_to_component_in_use",
        Add_validate_add_on_delete_invalid_target_to_component_in_use
    },
    {
        "validate_add_on_delete_target_invalid_target",
        Add_validate_add_on_delete_target_invalid_target
    },
    {
        "validate_add_on_instantiate_invalid_target",
        Add_validate_add_on_instantiate_invalid_target
    },
    {
        "validate_add_type_to_non_component",
        Add_validate_add_type_to_non_component
    },
    {
        "validate_add_enum_to_tag_in_use",
        Add_validate_add_enum_to_tag_in_use
    },
    {
        "validate_add_childof_exceeds_max_depth",
        Add_validate_add_childof_exceeds_max_depth
    },
    {
        "validate_set_member_w_type_not_alive",
        Add_validate_set_member_w_type_not_alive
    },
    {
        "validate_set_member_w_type_of_parent",
        Add_validate_set_member_w_type_of_parent
    },
    {
        "validate_set_member_w_type_that_contains_parent",
        Add_validate_set_member_w_type_that_contains_parent
    },
    {
        "validate_set_type_kind_wo_kind_component",
        Add_validate_set_type_kind_wo_kind_component
    },
    {
        "validate_set_struct_w_member_of_own_type",
        Add_validate_set_struct_w_member_of_own_type
    },
    {
        "validate_set_struct_w_member_wo_type",
        Add_validate_set_struct_w_member_wo_type
    },
    {
        "validate_set_struct_w_member_wo_name",
        Add_validate_set_struct_w_member_wo_name
    },
    {
        "validate_set_struct_w_member_type_not_alive",
        Add_validate_set_struct_w_member_type_not_alive
    },
    {
        "validate_set_enum_w_underlying_type_not_alive",
        Add_validate_set_enum_w_underlying_type_not_alive
    },
    {
        "validate_add_parent_to_builtin_entity",
        Add_validate_add_parent_to_builtin_entity
    },
    {
        "validate_add_singleton_to_other_entity",
        Add_validate_add_singleton_to_other_entity
    }
};

bake_test_case Remove_testcases[] = {
    {
        "zero",
        Remove_zero
    },
    {
        "1_of_1",
        Remove_1_of_1
    },
    {
        "1_of_2",
        Remove_1_of_2
    },
    {
        "2_of_2",
        Remove_2_of_2
    },
    {
        "2_of_3",
        Remove_2_of_3
    },
    {
        "1_of_1_again",
        Remove_1_of_1_again
    },
    {
        "2_again",
        Remove_2_again
    },
    {
        "2_overlap",
        Remove_2_overlap
    },
    {
        "1_from_empty",
        Remove_1_from_empty
    },
    {
        "not_added",
        Remove_not_added
    },
    {
        "remove_wildcard",
        Remove_remove_wildcard
    },
    {
        "remove_some_wildcard_pair",
        Remove_remove_some_wildcard_pair
    },
    {
        "remove_all_tgt_wildcard_pair",
        Remove_remove_all_tgt_wildcard_pair
    },
    {
        "remove_all_rel_wildcard_pair",
        Remove_remove_all_rel_wildcard_pair
    },
    {
        "remove_w_on_remove_removing_other",
        Remove_remove_w_on_remove_removing_other
    },
    {
        "remove_w_on_remove_removing_other_w_stage",
        Remove_remove_w_on_remove_removing_other_w_stage
    },
    {
        "remove_all_dont_fragment_component",
        Remove_remove_all_dont_fragment_component
    },
    {
        "remove_all_dont_fragment_tag",
        Remove_remove_all_dont_fragment_tag
    },
    {
        "remove_all_dont_fragment_pair",
        Remove_remove_all_dont_fragment_pair
    },
    {
        "remove_all_dont_fragment_component_tgt",
        Remove_remove_all_dont_fragment_component_tgt
    },
    {
        "remove_rel_wildcard_w_dont_fragment_component_tgt",
        Remove_remove_rel_wildcard_w_dont_fragment_component_tgt
    },
    {
        "validate_remove_component_of_reflected_type",
        Remove_validate_remove_component_of_reflected_type
    }
};

bake_test_case GlobalComponentIds_testcases[] = {
    {
        "declare",
        GlobalComponentIds_declare
    },
    {
        "declare_w_entity",
        GlobalComponentIds_declare_w_entity
    },
    {
        "declare_2_world",
        GlobalComponentIds_declare_2_world
    },
    {
        "declare_tag",
        GlobalComponentIds_declare_tag
    },
    {
        "declare_tag_w_entity",
        GlobalComponentIds_declare_tag_w_entity
    },
    {
        "declare_entity",
        GlobalComponentIds_declare_entity
    },
    {
        "reuse_300_component_ids",
        GlobalComponentIds_reuse_300_component_ids
    }
};

bake_test_case Sparse_testcases[] = {
    {
        "has",
        Sparse_has
    },
    {
        "has_pair",
        Sparse_has_pair
    },
    {
        "has_pair_wildcard",
        Sparse_has_pair_wildcard
    },
    {
        "owns",
        Sparse_owns
    },
    {
        "owns_pair",
        Sparse_owns_pair
    },
    {
        "owns_pair_wildcard",
        Sparse_owns_pair_wildcard
    },
    {
        "get",
        Sparse_get
    },
    {
        "get_wildcard",
        Sparse_get_wildcard
    },
    {
        "add_remove",
        Sparse_add_remove
    },
    {
        "add_remove_tag",
        Sparse_add_remove_tag
    },
    {
        "add_remove_pair",
        Sparse_add_remove_pair
    },
    {
        "add_remove_pair_tag",
        Sparse_add_remove_pair_tag
    },
    {
        "add_remove_twice_w_hooks",
        Sparse_add_remove_twice_w_hooks
    },
    {
        "add_remove_add",
        Sparse_add_remove_add
    },
    {
        "add_remove_add_exclusive",
        Sparse_add_remove_add_exclusive
    },
    {
        "remove_after_add_non_sparse",
        Sparse_remove_after_add_non_sparse
    },
    {
        "remove_after_add_non_sparse_pair",
        Sparse_remove_after_add_non_sparse_pair
    },
    {
        "remove_pair_wildcard_rel",
        Sparse_remove_pair_wildcard_rel
    },
    {
        "remove_pair_wildcard_tgt",
        Sparse_remove_pair_wildcard_tgt
    },
    {
        "remove_pair_wildcard_tgt_exclusive",
        Sparse_remove_pair_wildcard_tgt_exclusive
    },
    {
        "remove_pair_wildcard_tgt_w_observer",
        Sparse_remove_pair_wildcard_tgt_w_observer
    },
    {
        "remove_pair_wildcard_tgt_exclusive_w_observer",
        Sparse_remove_pair_wildcard_tgt_exclusive_w_observer
    },
    {
        "get_mut",
        Sparse_get_mut
    },
    {
        "ensure",
        Sparse_ensure
    },
    {
        "ensure_twice_w_hooks",
        Sparse_ensure_twice_w_hooks
    },
    {
        "emplace",
        Sparse_emplace
    },
    {
        "emplace_twice_w_hooks",
        Sparse_emplace_twice_w_hooks
    },
    {
        "emplace_no_is_new",
        Sparse_emplace_no_is_new
    },
    {
        "set",
        Sparse_set
    },
    {
        "clone",
        Sparse_clone
    },
    {
        "clone_w_value",
        Sparse_clone_w_value
    },
    {
        "clone_pair",
        Sparse_clone_pair
    },
    {
        "clone_pair_w_value",
        Sparse_clone_pair_w_value
    },
    {
        "clone_tag",
        Sparse_clone_tag
    },
    {
        "clone_tag_w_value",
        Sparse_clone_tag_w_value
    },
    {
        "clone_tag_pair",
        Sparse_clone_tag_pair
    },
    {
        "clone_tag_pair_w_value",
        Sparse_clone_tag_pair_w_value
    },
    {
        "modified_no_on_set",
        Sparse_modified_no_on_set
    },
    {
        "insert_1",
        Sparse_insert_1
    },
    {
        "insert_2",
        Sparse_insert_2
    },
    {
        "get_ref",
        Sparse_get_ref
    },
    {
        "update_ref",
        Sparse_update_ref
    },
    {
        "get_recycled",
        Sparse_get_recycled
    },
    {
        "get_mut_recycled",
        Sparse_get_mut_recycled
    },
    {
        "ensure_recycled",
        Sparse_ensure_recycled
    },
    {
        "emplace_recycled",
        Sparse_emplace_recycled
    },
    {
        "set_recycled",
        Sparse_set_recycled
    },
    {
        "get_ref_recycled",
        Sparse_get_ref_recycled
    },
    {
        "test_stable_ptr",
        Sparse_test_stable_ptr
    },
    {
        "has_after_remove",
        Sparse_has_after_remove
    },
    {
        "has_after_clear",
        Sparse_has_after_clear
    },
    {
        "get_after_remove",
        Sparse_get_after_remove
    },
    {
        "get_mut_after_remove",
        Sparse_get_mut_after_remove
    },
    {
        "has_tag_after_remove",
        Sparse_has_tag_after_remove
    },
    {
        "has_tag_after_clear",
        Sparse_has_tag_after_clear
    },
    {
        "has_tag_after_delete",
        Sparse_has_tag_after_delete
    },
    {
        "sparse_w_hole",
        Sparse_sparse_w_hole
    },
    {
        "record_get",
        Sparse_record_get
    },
    {
        "has_inherited",
        Sparse_has_inherited
    },
    {
        "owns_inherited",
        Sparse_owns_inherited
    },
    {
        "get_inherited",
        Sparse_get_inherited
    },
    {
        "get_mut_inherited",
        Sparse_get_mut_inherited
    },
    {
        "ensure_inherited",
        Sparse_ensure_inherited
    },
    {
        "emplace_inherited",
        Sparse_emplace_inherited
    },
    {
        "override_component",
        Sparse_override_component
    },
    {
        "override_component_2_lvls",
        Sparse_override_component_2_lvls
    },
    {
        "override_tag",
        Sparse_override_tag
    },
    {
        "override_pair",
        Sparse_override_pair
    },
    {
        "has_override_after_delete",
        Sparse_has_override_after_delete
    },
    {
        "has_override_after_clear",
        Sparse_has_override_after_clear
    },
    {
        "dont_override_inherited",
        Sparse_dont_override_inherited
    },
    {
        "delete_w_override_component",
        Sparse_delete_w_override_component
    },
    {
        "delete_w_override_on_remove_isa",
        Sparse_delete_w_override_on_remove_isa
    },
    {
        "auto_override_component",
        Sparse_auto_override_component
    },
    {
        "auto_override_component_no_value",
        Sparse_auto_override_component_no_value
    },
    {
        "manual_override_component",
        Sparse_manual_override_component
    },
    {
        "bulk_init",
        Sparse_bulk_init
    },
    {
        "bulk_init_w_non_sparse",
        Sparse_bulk_init_w_non_sparse
    },
    {
        "ctor_after_emplace",
        Sparse_ctor_after_emplace
    },
    {
        "ctor_dtor_after_remove",
        Sparse_ctor_dtor_after_remove
    },
    {
        "ctor_dtor_after_clear",
        Sparse_ctor_dtor_after_clear
    },
    {
        "ctor_dtor_after_delete",
        Sparse_ctor_dtor_after_delete
    },
    {
        "ctor_dtor_after_fini",
        Sparse_ctor_dtor_after_fini
    },
    {
        "on_add_remove_after_remove",
        Sparse_on_add_remove_after_remove
    },
    {
        "on_add_remove_after_clear",
        Sparse_on_add_remove_after_clear
    },
    {
        "on_add_remove_after_delete",
        Sparse_on_add_remove_after_delete
    },
    {
        "on_add_remove_after_fini",
        Sparse_on_add_remove_after_fini
    },
    {
        "on_set_after_set",
        Sparse_on_set_after_set
    },
    {
        "on_set_after_modified",
        Sparse_on_set_after_modified
    },
    {
        "on_set_at_offset",
        Sparse_on_set_at_offset
    },
    {
        "on_set_after_clone",
        Sparse_on_set_after_clone
    },
    {
        "on_set_after_bulk_init",
        Sparse_on_set_after_bulk_init
    },
    {
        "on_add_observer",
        Sparse_on_add_observer
    },
    {
        "on_add_observer_tag",
        Sparse_on_add_observer_tag
    },
    {
        "on_set_observer_set",
        Sparse_on_set_observer_set
    },
    {
        "on_set_observer_modified",
        Sparse_on_set_observer_modified
    },
    {
        "on_set_observer_insert",
        Sparse_on_set_observer_insert
    },
    {
        "on_set_observer_w_override",
        Sparse_on_set_observer_w_override
    },
    {
        "on_set_observer_w_child_override",
        Sparse_on_set_observer_w_child_override
    },
    {
        "on_set_observer_w_n_children_override",
        Sparse_on_set_observer_w_n_children_override
    },
    {
        "on_set_observer_w_child_override_parent_hierarchy",
        Sparse_on_set_observer_w_child_override_parent_hierarchy
    },
    {
        "on_set_observer_w_n_children_override_parent_hierarchy",
        Sparse_on_set_observer_w_n_children_override_parent_hierarchy
    },
    {
        "on_set_observer_w_child_override_and_on_add_observer",
        Sparse_on_set_observer_w_child_override_and_on_add_observer
    },
    {
        "on_remove_observer_remove",
        Sparse_on_remove_observer_remove
    },
    {
        "on_remove_observer_clear",
        Sparse_on_remove_observer_clear
    },
    {
        "on_remove_observer_delete",
        Sparse_on_remove_observer_delete
    },
    {
        "on_remove_observer_fini",
        Sparse_on_remove_observer_fini
    },
    {
        "on_remove_observer_tag",
        Sparse_on_remove_observer_tag
    },
    {
        "on_set_after_remove_override",
        Sparse_on_set_after_remove_override
    },
    {
        "on_add_observer_2_terms",
        Sparse_on_add_observer_2_terms
    },
    {
        "on_set_observer_2_terms",
        Sparse_on_set_observer_2_terms
    },
    {
        "on_remove_observer_2_terms",
        Sparse_on_remove_observer_2_terms
    },
    {
        "sparse_relationship",
        Sparse_sparse_relationship
    },
    {
        "sparse_relationship_second",
        Sparse_sparse_relationship_second
    },
    {
        "exclusive_pair",
        Sparse_exclusive_pair
    },
    {
        "exclusive_pair_w_data",
        Sparse_exclusive_pair_w_data
    },
    {
        "exclusive_pair_w_hooks",
        Sparse_exclusive_pair_w_hooks
    },
    {
        "exclusive_pair_w_observers",
        Sparse_exclusive_pair_w_observers
    },
    {
        "target_1_pair",
        Sparse_target_1_pair
    },
    {
        "target_2_pairs",
        Sparse_target_2_pairs
    },
    {
        "target_exclusive_pair",
        Sparse_target_exclusive_pair
    },
    {
        "target_exclusive_pair_after_change",
        Sparse_target_exclusive_pair_after_change
    },
    {
        "target_exclusive_pair_after_add_same",
        Sparse_target_exclusive_pair_after_add_same
    },
    {
        "target_from_base",
        Sparse_target_from_base
    },
    {
        "target_for_base",
        Sparse_target_for_base
    },
    {
        "target_for_self_sparse_component",
        Sparse_target_for_self_sparse_component
    },
    {
        "target_for_base_sparse_component",
        Sparse_target_for_base_sparse_component
    },
    {
        "exclusive_target_from_base",
        Sparse_exclusive_target_from_base
    },
    {
        "defer_ensure",
        Sparse_defer_ensure
    },
    {
        "defer_ensure_w_modified",
        Sparse_defer_ensure_w_modified
    },
    {
        "defer_emplace",
        Sparse_defer_emplace
    },
    {
        "defer_emplace_w_modified",
        Sparse_defer_emplace_w_modified
    },
    {
        "defer_set",
        Sparse_defer_set
    },
    {
        "defer_ensure_existing",
        Sparse_defer_ensure_existing
    },
    {
        "defer_ensure_existing_twice",
        Sparse_defer_ensure_existing_twice
    },
    {
        "defer_ensure_w_modified_existing",
        Sparse_defer_ensure_w_modified_existing
    },
    {
        "defer_emplace_existing",
        Sparse_defer_emplace_existing
    },
    {
        "defer_emplace_w_modified_existing",
        Sparse_defer_emplace_w_modified_existing
    },
    {
        "defer_set_existing",
        Sparse_defer_set_existing
    },
    {
        "defer_batched_ensure",
        Sparse_defer_batched_ensure
    },
    {
        "defer_batched_ensure_w_modified",
        Sparse_defer_batched_ensure_w_modified
    },
    {
        "defer_batched_emplace",
        Sparse_defer_batched_emplace
    },
    {
        "defer_batched_emplace_w_modified",
        Sparse_defer_batched_emplace_w_modified
    },
    {
        "defer_batched_set",
        Sparse_defer_batched_set
    },
    {
        "defer_batched_set_w_fragmenting",
        Sparse_defer_batched_set_w_fragmenting
    },
    {
        "defer_batched_ensure_existing",
        Sparse_defer_batched_ensure_existing
    },
    {
        "defer_batched_ensure_existing_twice",
        Sparse_defer_batched_ensure_existing_twice
    },
    {
        "defer_batched_ensure_w_modified_existing",
        Sparse_defer_batched_ensure_w_modified_existing
    },
    {
        "defer_batched_emplace_existing",
        Sparse_defer_batched_emplace_existing
    },
    {
        "defer_batched_emplace_w_modified_existing",
        Sparse_defer_batched_emplace_w_modified_existing
    },
    {
        "defer_batched_set_existing",
        Sparse_defer_batched_set_existing
    },
    {
        "defer_batched_set_remove",
        Sparse_defer_batched_set_remove
    },
    {
        "defer_batched_set_remove_existing",
        Sparse_defer_batched_set_remove_existing
    },
    {
        "defer_batched_add",
        Sparse_defer_batched_add
    },
    {
        "defer_batched_add_pair",
        Sparse_defer_batched_add_pair
    },
    {
        "defer_batched_add_exclusive_pair",
        Sparse_defer_batched_add_exclusive_pair
    },
    {
        "defer_batched_add_tag",
        Sparse_defer_batched_add_tag
    },
    {
        "defer_batched_add_pair_tag",
        Sparse_defer_batched_add_pair_tag
    },
    {
        "defer_batched_add_exclusive_pair_tag",
        Sparse_defer_batched_add_exclusive_pair_tag
    },
    {
        "defer_batched_remove",
        Sparse_defer_batched_remove
    },
    {
        "defer_batched_remove_pair",
        Sparse_defer_batched_remove_pair
    },
    {
        "defer_batched_remove_exclusive_pair",
        Sparse_defer_batched_remove_exclusive_pair
    },
    {
        "defer_batched_remove_tag",
        Sparse_defer_batched_remove_tag
    },
    {
        "defer_batched_remove_pair_tag",
        Sparse_defer_batched_remove_pair_tag
    },
    {
        "defer_batched_remove_exclusive_pair_tag",
        Sparse_defer_batched_remove_exclusive_pair_tag
    },
    {
        "defer_change_exclusive",
        Sparse_defer_change_exclusive
    },
    {
        "defer_add_pair_2_commands",
        Sparse_defer_add_pair_2_commands
    },
    {
        "defer_add_pair_exclusive_2_commands",
        Sparse_defer_add_pair_exclusive_2_commands
    },
    {
        "dont_fragment_trait_without_sparse_trait",
        Sparse_dont_fragment_trait_without_sparse_trait
    },
    {
        "on_delete_sparse_remove",
        Sparse_on_delete_sparse_remove
    },
    {
        "on_delete_sparse_delete",
        Sparse_on_delete_sparse_delete
    },
    {
        "on_delete_sparse_panic",
        Sparse_on_delete_sparse_panic
    },
    {
        "on_delete_target_sparse_remove",
        Sparse_on_delete_target_sparse_remove
    },
    {
        "on_delete_target_sparse_delete",
        Sparse_on_delete_target_sparse_delete
    },
    {
        "component_delete_sparse_multiple_entities",
        Sparse_component_delete_sparse_multiple_entities
    },
    {
        "on_delete_target_sparse_panic",
        Sparse_on_delete_target_sparse_panic
    },
    {
        "delete_relationship",
        Sparse_delete_relationship
    },
    {
        "delete_parent_of_relationship",
        Sparse_delete_parent_of_relationship
    },
    {
        "delete_exclusive_relationship",
        Sparse_delete_exclusive_relationship
    },
    {
        "delete_parent_of_exclusive_relationship",
        Sparse_delete_parent_of_exclusive_relationship
    },
    {
        "add_before_recycle_non_sparse",
        Sparse_add_before_recycle_non_sparse
    },
    {
        "add_before_recycle_sparse",
        Sparse_add_before_recycle_sparse
    },
    {
        "add_pair_before_recycle_non_sparse_relationship",
        Sparse_add_pair_before_recycle_non_sparse_relationship
    },
    {
        "add_pair_before_recycle_sparse_relationship",
        Sparse_add_pair_before_recycle_sparse_relationship
    },
    {
        "add_pair_before_recycle_sparse_target",
        Sparse_add_pair_before_recycle_sparse_target
    },
    {
        "remove_before_recycle_non_sparse",
        Sparse_remove_before_recycle_non_sparse
    },
    {
        "remove_before_recycle_sparse",
        Sparse_remove_before_recycle_sparse
    },
    {
        "remove_pair_before_recycle_non_sparse_relationship",
        Sparse_remove_pair_before_recycle_non_sparse_relationship
    },
    {
        "remove_pair_before_recycle_sparse_relationship",
        Sparse_remove_pair_before_recycle_sparse_relationship
    },
    {
        "remove_pair_before_recycle_sparse_target",
        Sparse_remove_pair_before_recycle_sparse_target
    },
    {
        "recycle_after_delete_table",
        Sparse_recycle_after_delete_table
    },
    {
        "recycle_pair_after_delete_table",
        Sparse_recycle_pair_after_delete_table
    },
    {
        "add_sparse_pair_to_recycled",
        Sparse_add_sparse_pair_to_recycled
    },
    {
        "entity_w_sparse_pair_to_child_delete_child",
        Sparse_entity_w_sparse_pair_to_child_delete_child
    },
    {
        "entity_w_sparse_pair_to_child_delete_parent",
        Sparse_entity_w_sparse_pair_to_child_delete_parent
    },
    {
        "entity_w_sparse_pair_to_recycled_child_delete_child",
        Sparse_entity_w_sparse_pair_to_recycled_child_delete_child
    },
    {
        "entity_w_sparse_pair_to_recycled_child_delete_parent",
        Sparse_entity_w_sparse_pair_to_recycled_child_delete_parent
    },
    {
        "entity_w_sparse_pair_to_child_delete_child_exclusive",
        Sparse_entity_w_sparse_pair_to_child_delete_child_exclusive
    },
    {
        "entity_w_sparse_pair_to_child_delete_parent_exclusive",
        Sparse_entity_w_sparse_pair_to_child_delete_parent_exclusive
    },
    {
        "entity_w_sparse_pair_to_recycled_child_delete_child_exclusive",
        Sparse_entity_w_sparse_pair_to_recycled_child_delete_child_exclusive
    },
    {
        "entity_w_sparse_pair_to_recycled_child_delete_parent_exclusive",
        Sparse_entity_w_sparse_pair_to_recycled_child_delete_parent_exclusive
    },
    {
        "fini_w_sparse_tgt_in_module",
        Sparse_fini_w_sparse_tgt_in_module
    },
    {
        "add_not_alive_target",
        Sparse_add_not_alive_target
    },
    {
        "deferred_delete_w_symmetric",
        Sparse_deferred_delete_w_symmetric
    },
    {
        "query_after_delete",
        Sparse_query_after_delete
    },
    {
        "query_after_delete_symmetric",
        Sparse_query_after_delete_symmetric
    },
    {
        "instantiate_prefab_w_component_w_with_sparse",
        Sparse_instantiate_prefab_w_component_w_with_sparse
    },
    {
        "children_for_sparse",
        Sparse_children_for_sparse
    },
    {
        "children_for_sparse_no_children",
        Sparse_children_for_sparse_no_children
    },
    {
        "children_for_sparse_after_delete_children",
        Sparse_children_for_sparse_after_delete_children
    },
    {
        "on_remove_before_hook_before_dtor",
        Sparse_on_remove_before_hook_before_dtor
    },
    {
        "on_remove_before_hook_before_dtor_pair",
        Sparse_on_remove_before_hook_before_dtor_pair
    },
    {
        "check_sparse_in_regular_observer",
        Sparse_check_sparse_in_regular_observer
    },
    {
        "check_sparse_target_in_regular_observer",
        Sparse_check_sparse_target_in_regular_observer
    },
    {
        "check_sparse_exclusive_target_in_regular_observer",
        Sparse_check_sparse_exclusive_target_in_regular_observer
    },
    {
        "check_regular_in_sparse_observer",
        Sparse_check_regular_in_sparse_observer
    },
    {
        "check_regular_target_in_sparse_observer",
        Sparse_check_regular_target_in_sparse_observer
    },
    {
        "check_regular_exclusive_target_in_sparse_observer",
        Sparse_check_regular_exclusive_target_in_sparse_observer
    },
    {
        "child_of_component_w_sparse",
        Sparse_child_of_component_w_sparse
    },
    {
        "child_of_component_w_sparse_exclusive",
        Sparse_child_of_component_w_sparse_exclusive
    },
    {
        "create_entity_in_on_remove",
        Sparse_create_entity_in_on_remove
    },
    {
        "defer_add_two_sparse_w_observer",
        Sparse_defer_add_two_sparse_w_observer
    },
    {
        "defer_remove_two_sparse_w_observer",
        Sparse_defer_remove_two_sparse_w_observer
    },
    {
        "defer_set_batch_two_sparse_w_observer",
        Sparse_defer_set_batch_two_sparse_w_observer
    },
    {
        "defer_set_w_sparse_w_observer",
        Sparse_defer_set_w_sparse_w_observer
    },
    {
        "defer_ensure_modified_w_sparse_w_observer",
        Sparse_defer_ensure_modified_w_sparse_w_observer
    },
    {
        "defer_remove_override",
        Sparse_defer_remove_override
    },
    {
        "defer_remove_add_override",
        Sparse_defer_remove_add_override
    },
    {
        "defer_remove_override_on_remove_value",
        Sparse_defer_remove_override_on_remove_value
    },
    {
        "defer_remove_set",
        Sparse_defer_remove_set
    },
    {
        "fini_w_dont_fragment_pair_prefab_exclusive_delete_with",
        Sparse_fini_w_dont_fragment_pair_prefab_exclusive_delete_with
    },
    {
        "remove_childof_pair_w_dont_fragment_component",
        Sparse_remove_childof_pair_w_dont_fragment_component
    },
    {
        "remove_zeroes_storage",
        Sparse_remove_zeroes_storage
    },
    {
        "instantiate_prefab_w_tag_on_add_observer",
        Sparse_instantiate_prefab_w_tag_on_add_observer
    },
    {
        "fini_w_dont_fragment_component_on_prefab_child",
        Sparse_fini_w_dont_fragment_component_on_prefab_child
    },
    {
        "fini_w_dont_fragment_inherit_component_on_prefab_child",
        Sparse_fini_w_dont_fragment_inherit_component_on_prefab_child
    },
    {
        "delete_instance_w_dont_fragment_component_on_prefab_child",
        Sparse_delete_instance_w_dont_fragment_component_on_prefab_child
    },
    {
        "fini_w_dont_fragment_component_on_prefab_child_w_up_query",
        Sparse_fini_w_dont_fragment_component_on_prefab_child_w_up_query
    },
    {
        "fini_w_dont_fragment_component_w_isa_in_module",
        Sparse_fini_w_dont_fragment_component_w_isa_in_module
    },
    {
        "fini_w_dont_fragment_inherit_component_w_isa_in_module",
        Sparse_fini_w_dont_fragment_inherit_component_w_isa_in_module
    },
    {
        "fini_w_dont_fragment_component_w_isa_prefab_in_module",
        Sparse_fini_w_dont_fragment_component_w_isa_prefab_in_module
    },
    {
        "add_dont_fragment_tag_w_with_deferred",
        Sparse_add_dont_fragment_tag_w_with_deferred
    },
    {
        "add_dont_fragment_tag_w_with_dont_fragment",
        Sparse_add_dont_fragment_tag_w_with_dont_fragment
    },
    {
        "remove_before_add_remove",
        Sparse_remove_before_add_remove
    },
    {
        "remove_before_add_remove_other_entity",
        Sparse_remove_before_add_remove_other_entity
    },
    {
        "dont_fragment_tag_w_with_dont_fragment_tag",
        Sparse_dont_fragment_tag_w_with_dont_fragment_tag
    },
    {
        "dont_fragment_tag_w_with_dont_fragment_tag_deferred",
        Sparse_dont_fragment_tag_w_with_dont_fragment_tag_deferred
    },
    {
        "dont_fragment_tag_w_with_dont_fragment_tag_chain",
        Sparse_dont_fragment_tag_w_with_dont_fragment_tag_chain
    },
    {
        "dont_fragment_tag_w_with_added_after_use",
        Sparse_dont_fragment_tag_w_with_added_after_use
    },
    {
        "dont_fragment_pair_w_with_dont_fragment_pair",
        Sparse_dont_fragment_pair_w_with_dont_fragment_pair
    },
    {
        "dont_fragment_tag_w_with_fragmenting_tag",
        Sparse_dont_fragment_tag_w_with_fragmenting_tag
    },
    {
        "dont_fragment_added_to_tag_w_with_fragmenting_tag",
        Sparse_dont_fragment_added_to_tag_w_with_fragmenting_tag
    },
    {
        "dont_fragment_tag_w_cyclic_with",
        Sparse_dont_fragment_tag_w_cyclic_with
    },
    {
        "dont_fragment_pair_w_cyclic_with",
        Sparse_dont_fragment_pair_w_cyclic_with
    },
    {
        "dont_fragment_emplace_pair_get_target",
        Sparse_dont_fragment_emplace_pair_get_target
    },
    {
        "dont_fragment_emplace_exclusive_pair",
        Sparse_dont_fragment_emplace_exclusive_pair
    },
    {
        "dont_fragment_exclusive_remove_stale_tgt",
        Sparse_dont_fragment_exclusive_remove_stale_tgt
    },
    {
        "field_at_no_data_field",
        Sparse_field_at_no_data_field
    },
    {
        "instantiate_parent_child_w_inherited",
        Sparse_instantiate_parent_child_w_inherited
    },
    {
        "add_remove_in_stage_w_hooks",
        Sparse_add_remove_in_stage_w_hooks
    },
    {
        "shrink_after_delete_high_id",
        Sparse_shrink_after_delete_high_id
    },
    {
        "set_after_shrink_w_removed",
        Sparse_set_after_shrink_w_removed
    }
};

bake_test_case NonFragmentingChildOf_testcases[] = {
    {
        "convert_storage_childof_observer",
        NonFragmentingChildOf_convert_storage_childof_observer
    },
    {
        "convert_storage_keeps_membership",
        NonFragmentingChildOf_convert_storage_keeps_membership
    },
    {
        "defer_convert_storage_keeps_membership",
        NonFragmentingChildOf_defer_convert_storage_keeps_membership
    },
    {
        "convert_storage_reparents",
        NonFragmentingChildOf_convert_storage_reparents
    },
    {
        "defer_convert_storage_reparents",
        NonFragmentingChildOf_defer_convert_storage_reparents
    },
    {
        "defer_add_childof_then_set_parent_to_prev_parent",
        NonFragmentingChildOf_defer_add_childof_then_set_parent_to_prev_parent
    },
    {
        "remove_all_childof_preserves_prefabs",
        NonFragmentingChildOf_remove_all_childof_preserves_prefabs
    },
    {
        "remove_all_target_preserves_prefabs",
        NonFragmentingChildOf_remove_all_target_preserves_prefabs
    },
    {
        "delete_with_childof_preserves_prefabs",
        NonFragmentingChildOf_delete_with_childof_preserves_prefabs
    },
    {
        "delete_with_target_preserves_prefabs",
        NonFragmentingChildOf_delete_with_target_preserves_prefabs
    },
    {
        "remove_all_childof_mixed",
        NonFragmentingChildOf_remove_all_childof_mixed
    },
    {
        "remove_all_target_mixed",
        NonFragmentingChildOf_remove_all_target_mixed
    },
    {
        "delete_parent_w_child_used_as_tag",
        NonFragmentingChildOf_delete_parent_w_child_used_as_tag
    },
    {
        "remove_all_parent_w_childof_observer",
        NonFragmentingChildOf_remove_all_parent_w_childof_observer
    },
    {
        "child_count_after_delete_parent",
        NonFragmentingChildOf_child_count_after_delete_parent
    },
    {
        "set_parent_no_ordered_children",
        NonFragmentingChildOf_set_parent_no_ordered_children
    },
    {
        "add_ordered_children_before_set_parent",
        NonFragmentingChildOf_add_ordered_children_before_set_parent
    },
    {
        "add_ordered_children_after_set_parent",
        NonFragmentingChildOf_add_ordered_children_after_set_parent
    },
    {
        "set_0_parent",
        NonFragmentingChildOf_set_0_parent
    },
    {
        "set_parent",
        NonFragmentingChildOf_set_parent
    },
    {
        "insert_parent",
        NonFragmentingChildOf_insert_parent
    },
    {
        "remove_parent",
        NonFragmentingChildOf_remove_parent
    },
    {
        "clear_child",
        NonFragmentingChildOf_clear_child
    },
    {
        "delete_child",
        NonFragmentingChildOf_delete_child
    },
    {
        "delete_named_child_recycle_id",
        NonFragmentingChildOf_delete_named_child_recycle_id
    },
    {
        "reparent",
        NonFragmentingChildOf_reparent
    },
    {
        "set_parent_2_children",
        NonFragmentingChildOf_set_parent_2_children
    },
    {
        "remove_parent_2_children",
        NonFragmentingChildOf_remove_parent_2_children
    },
    {
        "clear_2_children",
        NonFragmentingChildOf_clear_2_children
    },
    {
        "delete_2_children",
        NonFragmentingChildOf_delete_2_children
    },
    {
        "reparent_2_children",
        NonFragmentingChildOf_reparent_2_children
    },
    {
        "delete_parent",
        NonFragmentingChildOf_delete_parent
    },
    {
        "delete_parent_2_children",
        NonFragmentingChildOf_delete_parent_2_children
    },
    {
        "mixed_childof",
        NonFragmentingChildOf_mixed_childof
    },
    {
        "convert_childof_to_parent_appends",
        NonFragmentingChildOf_convert_childof_to_parent_appends
    },
    {
        "convert_childof_to_parent_other_parent_and_back_appends",
        NonFragmentingChildOf_convert_childof_to_parent_other_parent_and_back_appends
    },
    {
        "set_same_parent_twice_keeps_order",
        NonFragmentingChildOf_set_same_parent_twice_keeps_order
    },
    {
        "add_childof_to_parent_component_appends",
        NonFragmentingChildOf_add_childof_to_parent_component_appends
    },
    {
        "deferred_set_same_parent_keeps_order",
        NonFragmentingChildOf_deferred_set_same_parent_keeps_order
    },
    {
        "deferred_convert_childof_to_parent_appends",
        NonFragmentingChildOf_deferred_convert_childof_to_parent_appends
    },
    {
        "remove_parent_then_add_childof_appends_last",
        NonFragmentingChildOf_remove_parent_then_add_childof_appends_last
    },
    {
        "reparent_to_other_parent_appends_last",
        NonFragmentingChildOf_reparent_to_other_parent_appends_last
    },
    {
        "delete_parent_w_mixed_childof",
        NonFragmentingChildOf_delete_parent_w_mixed_childof
    },
    {
        "delete_nested_parent",
        NonFragmentingChildOf_delete_nested_parent
    },
    {
        "delete_nested_mixed_parent",
        NonFragmentingChildOf_delete_nested_mixed_parent
    },
    {
        "remove_ordered_children_trait_w_children",
        NonFragmentingChildOf_remove_ordered_children_trait_w_children
    },
    {
        "remove_ordered_children_trait_w_deleted_child",
        NonFragmentingChildOf_remove_ordered_children_trait_w_deleted_child
    },
    {
        "remove_ordered_children_trait_w_deleted_children",
        NonFragmentingChildOf_remove_ordered_children_trait_w_deleted_children
    },
    {
        "remove_ordered_children_trait_w_deleted_children_reverse",
        NonFragmentingChildOf_remove_ordered_children_trait_w_deleted_children_reverse
    },
    {
        "clear_parent_w_ordered_children_trait",
        NonFragmentingChildOf_clear_parent_w_ordered_children_trait
    },
    {
        "get_parent",
        NonFragmentingChildOf_get_parent
    },
    {
        "get_parent_2",
        NonFragmentingChildOf_get_parent_2
    },
    {
        "get_parent_3",
        NonFragmentingChildOf_get_parent_3
    },
    {
        "get_parent_4",
        NonFragmentingChildOf_get_parent_4
    },
    {
        "get_parent_5",
        NonFragmentingChildOf_get_parent_5
    },
    {
        "get_parent_6",
        NonFragmentingChildOf_get_parent_6
    },
    {
        "get_target",
        NonFragmentingChildOf_get_target
    },
    {
        "table_child_count",
        NonFragmentingChildOf_table_child_count
    },
    {
        "table_child_count_2",
        NonFragmentingChildOf_table_child_count_2
    },
    {
        "table_child_count_set_parent_after_tag",
        NonFragmentingChildOf_table_child_count_set_parent_after_tag
    },
    {
        "table_child_count_after_add",
        NonFragmentingChildOf_table_child_count_after_add
    },
    {
        "table_child_count_after_remove",
        NonFragmentingChildOf_table_child_count_after_remove
    },
    {
        "table_child_count_after_remove_all",
        NonFragmentingChildOf_table_child_count_after_remove_all
    },
    {
        "table_child_count_after_clear",
        NonFragmentingChildOf_table_child_count_after_clear
    },
    {
        "table_child_count_after_delete",
        NonFragmentingChildOf_table_child_count_after_delete
    },
    {
        "table_child_count_n_children",
        NonFragmentingChildOf_table_child_count_n_children
    },
    {
        "table_child_count_n_children_remove_parent",
        NonFragmentingChildOf_table_child_count_n_children_remove_parent
    },
    {
        "table_child_count_n_children_delete_children",
        NonFragmentingChildOf_table_child_count_n_children_delete_children
    },
    {
        "table_child_count_n_children_remove_parent_reverse",
        NonFragmentingChildOf_table_child_count_n_children_remove_parent_reverse
    },
    {
        "table_child_count_n_children_delete_children_reverse",
        NonFragmentingChildOf_table_child_count_n_children_delete_children_reverse
    },
    {
        "depth_after_parent_set",
        NonFragmentingChildOf_depth_after_parent_set
    },
    {
        "depth_after_nested_parent_set",
        NonFragmentingChildOf_depth_after_nested_parent_set
    },
    {
        "depth_after_parent_replace",
        NonFragmentingChildOf_depth_after_parent_replace
    },
    {
        "depth_after_parent_replace_different_depth",
        NonFragmentingChildOf_depth_after_parent_replace_different_depth
    },
    {
        "depth_after_parent_remove",
        NonFragmentingChildOf_depth_after_parent_remove
    },
    {
        "depth_after_parent_set_parent",
        NonFragmentingChildOf_depth_after_parent_set_parent
    },
    {
        "depth_after_parent_remove_parent",
        NonFragmentingChildOf_depth_after_parent_remove_parent
    },
    {
        "depth_after_parent_remove_other_sibling_parent",
        NonFragmentingChildOf_depth_after_parent_remove_other_sibling_parent
    },
    {
        "depth_after_parent_set_parent_sibling_traversable_no_children",
        NonFragmentingChildOf_depth_after_parent_set_parent_sibling_traversable_no_children
    },
    {
        "depth_after_parent_reparent",
        NonFragmentingChildOf_depth_after_parent_reparent
    },
    {
        "depth_after_parent_reparent_different_depth",
        NonFragmentingChildOf_depth_after_parent_reparent_different_depth
    },
    {
        "depth_after_parent_set_parent_nested",
        NonFragmentingChildOf_depth_after_parent_set_parent_nested
    },
    {
        "depth_after_parent_remove_parent_nested",
        NonFragmentingChildOf_depth_after_parent_remove_parent_nested
    },
    {
        "depth_after_parent_reparent_nested",
        NonFragmentingChildOf_depth_after_parent_reparent_nested
    },
    {
        "depth_after_parent_reparent_different_depth_nested",
        NonFragmentingChildOf_depth_after_parent_reparent_different_depth_nested
    },
    {
        "defer_delete_parent_and_base",
        NonFragmentingChildOf_defer_delete_parent_and_base
    },
    {
        "defer_delete_parent_and_tag",
        NonFragmentingChildOf_defer_delete_parent_and_tag
    },
    {
        "target_for",
        NonFragmentingChildOf_target_for
    },
    {
        "target_for_twice",
        NonFragmentingChildOf_target_for_twice
    },
    {
        "search",
        NonFragmentingChildOf_search
    },
    {
        "search_twice",
        NonFragmentingChildOf_search_twice
    },
    {
        "target_for_2_lvls_parent",
        NonFragmentingChildOf_target_for_2_lvls_parent
    },
    {
        "target_for_2_lvls_childof",
        NonFragmentingChildOf_target_for_2_lvls_childof
    },
    {
        "target_for_3_lvls_childof_childof",
        NonFragmentingChildOf_target_for_3_lvls_childof_childof
    },
    {
        "target_for_3_lvls_childof_parent",
        NonFragmentingChildOf_target_for_3_lvls_childof_parent
    },
    {
        "target_for_3_lvls_parent_childof",
        NonFragmentingChildOf_target_for_3_lvls_parent_childof
    },
    {
        "target_for_3_lvls_parent_parent",
        NonFragmentingChildOf_target_for_3_lvls_parent_parent
    },
    {
        "target_for_2_lvls_parent_parent",
        NonFragmentingChildOf_target_for_2_lvls_parent_parent
    },
    {
        "target_for_self_parent",
        NonFragmentingChildOf_target_for_self_parent
    },
    {
        "target_for_inherited",
        NonFragmentingChildOf_target_for_inherited
    },
    {
        "target_for_2_lvls_parent_inherited",
        NonFragmentingChildOf_target_for_2_lvls_parent_inherited
    },
    {
        "target_for_2_lvls_childof_inherited",
        NonFragmentingChildOf_target_for_2_lvls_childof_inherited
    },
    {
        "target_for_3_lvls_childof_childof_inherited",
        NonFragmentingChildOf_target_for_3_lvls_childof_childof_inherited
    },
    {
        "target_for_3_lvls_childof_parent_inherited",
        NonFragmentingChildOf_target_for_3_lvls_childof_parent_inherited
    },
    {
        "target_for_3_lvls_parent_childof_inherited",
        NonFragmentingChildOf_target_for_3_lvls_parent_childof_inherited
    },
    {
        "target_for_3_lvls_parent_parent_inherited",
        NonFragmentingChildOf_target_for_3_lvls_parent_parent_inherited
    },
    {
        "target_for_wildcard",
        NonFragmentingChildOf_target_for_wildcard
    },
    {
        "target_for_wildcard_2_lvls_parent",
        NonFragmentingChildOf_target_for_wildcard_2_lvls_parent
    },
    {
        "target_for_wildcard_2_lvls_childof",
        NonFragmentingChildOf_target_for_wildcard_2_lvls_childof
    },
    {
        "target_for_wildcard_3_lvls_childof_childof",
        NonFragmentingChildOf_target_for_wildcard_3_lvls_childof_childof
    },
    {
        "target_for_wildcard_3_lvls_childof_parent",
        NonFragmentingChildOf_target_for_wildcard_3_lvls_childof_parent
    },
    {
        "target_for_wildcard_3_lvls_parent_childof",
        NonFragmentingChildOf_target_for_wildcard_3_lvls_parent_childof
    },
    {
        "target_for_wildcard_3_lvls_parent_parent",
        NonFragmentingChildOf_target_for_wildcard_3_lvls_parent_parent
    },
    {
        "parent_has_traversable_flag",
        NonFragmentingChildOf_parent_has_traversable_flag
    },
    {
        "get_2_ordered_children",
        NonFragmentingChildOf_get_2_ordered_children
    },
    {
        "get_2_ordered_children_mixed",
        NonFragmentingChildOf_get_2_ordered_children_mixed
    },
    {
        "get_2_ordered_children_mixed_2",
        NonFragmentingChildOf_get_2_ordered_children_mixed_2
    },
    {
        "3_levels_2_children",
        NonFragmentingChildOf_3_levels_2_children
    },
    {
        "3_levels_2_children_cleanup_order_after_delete",
        NonFragmentingChildOf_3_levels_2_children_cleanup_order_after_delete
    },
    {
        "3_levels_2_children_cleanup_order_after_fini",
        NonFragmentingChildOf_3_levels_2_children_cleanup_order_after_fini
    },
    {
        "named_children_same_table_w_same_name",
        NonFragmentingChildOf_named_children_same_table_w_same_name
    },
    {
        "add_parent_to_entity_w_component",
        NonFragmentingChildOf_add_parent_to_entity_w_component
    },
    {
        "add_parent_to_prefab",
        NonFragmentingChildOf_add_parent_to_prefab
    },
    {
        "add_parent_to_prefab_after_add_parent",
        NonFragmentingChildOf_add_parent_to_prefab_after_add_parent
    },
    {
        "reparent_to_prefab",
        NonFragmentingChildOf_reparent_to_prefab
    },
    {
        "lookup",
        NonFragmentingChildOf_lookup
    },
    {
        "lookup_2_lvls",
        NonFragmentingChildOf_lookup_2_lvls
    },
    {
        "lookup_from",
        NonFragmentingChildOf_lookup_from
    },
    {
        "lookup_from_2_lvls",
        NonFragmentingChildOf_lookup_from_2_lvls
    },
    {
        "lookup_after_reparent",
        NonFragmentingChildOf_lookup_after_reparent
    },
    {
        "lookup_after_reparent_second_child",
        NonFragmentingChildOf_lookup_after_reparent_second_child
    },
    {
        "lookup_after_remove_parent",
        NonFragmentingChildOf_lookup_after_remove_parent
    },
    {
        "lookup_after_clear",
        NonFragmentingChildOf_lookup_after_clear
    },
    {
        "lookup_after_delete",
        NonFragmentingChildOf_lookup_after_delete
    },
    {
        "set_name_after_create",
        NonFragmentingChildOf_set_name_after_create
    },
    {
        "deep_hierarchy",
        NonFragmentingChildOf_deep_hierarchy
    },
    {
        "create_delete_mixed_tree",
        NonFragmentingChildOf_create_delete_mixed_tree
    },
    {
        "create_delete_tree_w_tgt_of_other_rel_1",
        NonFragmentingChildOf_create_delete_tree_w_tgt_of_other_rel_1
    },
    {
        "create_delete_tree_w_tgt_of_other_rel_2",
        NonFragmentingChildOf_create_delete_tree_w_tgt_of_other_rel_2
    },
    {
        "create_delete_tree_w_tgt_of_other_rel_3",
        NonFragmentingChildOf_create_delete_tree_w_tgt_of_other_rel_3
    },
    {
        "create_delete_tree_w_tgt_of_other_rel_4",
        NonFragmentingChildOf_create_delete_tree_w_tgt_of_other_rel_4
    },
    {
        "prefab_child_has_prefab_w_insert",
        NonFragmentingChildOf_prefab_child_has_prefab_w_insert
    },
    {
        "prefab_child_has_prefab_w_new_child",
        NonFragmentingChildOf_prefab_child_has_prefab_w_new_child
    },
    {
        "prefab_child_has_prefab_w_set",
        NonFragmentingChildOf_prefab_child_has_prefab_w_set
    },
    {
        "prefab_child_nested_has_prefab_w_insert",
        NonFragmentingChildOf_prefab_child_nested_has_prefab_w_insert
    },
    {
        "prefab_child_nested_has_prefab_w_new_child",
        NonFragmentingChildOf_prefab_child_nested_has_prefab_w_new_child
    },
    {
        "prefab_child_nested_has_prefab_w_set",
        NonFragmentingChildOf_prefab_child_nested_has_prefab_w_set
    },
    {
        "prefab_variant_w_children",
        NonFragmentingChildOf_prefab_variant_w_children
    },
    {
        "prefab_variant_w_nested_children",
        NonFragmentingChildOf_prefab_variant_w_nested_children
    },
    {
        "instantiate_tree_1_child",
        NonFragmentingChildOf_instantiate_tree_1_child
    },
    {
        "instantiate_tree_2_children",
        NonFragmentingChildOf_instantiate_tree_2_children
    },
    {
        "instantiate_tree_3_children",
        NonFragmentingChildOf_instantiate_tree_3_children
    },
    {
        "instantiate_tree_w_on_set_up_childof_observer_crash",
        NonFragmentingChildOf_instantiate_tree_w_on_set_up_childof_observer_crash
    },
    {
        "instantiate_tree_w_on_add_childof_observer",
        NonFragmentingChildOf_instantiate_tree_w_on_add_childof_observer
    },
    {
        "instantiate_w_dont_inherit",
        NonFragmentingChildOf_instantiate_w_dont_inherit
    },
    {
        "instantiate_w_inherit",
        NonFragmentingChildOf_instantiate_w_inherit
    },
    {
        "instantiate_w_inherit_on_set_hook",
        NonFragmentingChildOf_instantiate_w_inherit_on_set_hook
    },
    {
        "instantiate_w_override_on_set_hook",
        NonFragmentingChildOf_instantiate_w_override_on_set_hook
    },
    {
        "instantiate_w_auto_override",
        NonFragmentingChildOf_instantiate_w_auto_override
    },
    {
        "instantiate_w_isa",
        NonFragmentingChildOf_instantiate_w_isa
    },
    {
        "instantiate_tree_twice",
        NonFragmentingChildOf_instantiate_tree_twice
    },
    {
        "instantiate_tree_twice_different_table",
        NonFragmentingChildOf_instantiate_tree_twice_different_table
    },
    {
        "instantiate_tree_after_add_to_prefab_child",
        NonFragmentingChildOf_instantiate_tree_after_add_to_prefab_child
    },
    {
        "instantiate_tree_after_remove_from_prefab_child",
        NonFragmentingChildOf_instantiate_tree_after_remove_from_prefab_child
    },
    {
        "instantiate_tree_after_add_to_nested_prefab_child",
        NonFragmentingChildOf_instantiate_tree_after_add_to_nested_prefab_child
    },
    {
        "instantiate_tree_w_recycled_component_id",
        NonFragmentingChildOf_instantiate_tree_w_recycled_component_id
    },
    {
        "instantiate_childof_tree_w_recycled_dont_inherit_id",
        NonFragmentingChildOf_instantiate_childof_tree_w_recycled_dont_inherit_id
    },
    {
        "instantiate_tree_at_depth_1_w_parent",
        NonFragmentingChildOf_instantiate_tree_at_depth_1_w_parent
    },
    {
        "instantiate_tree_at_depth_2_w_parent",
        NonFragmentingChildOf_instantiate_tree_at_depth_2_w_parent
    },
    {
        "instantiate_tree_at_depth_n_w_parent",
        NonFragmentingChildOf_instantiate_tree_at_depth_n_w_parent
    },
    {
        "instantiate_tree_at_depth_1_w_childof",
        NonFragmentingChildOf_instantiate_tree_at_depth_1_w_childof
    },
    {
        "instantiate_tree_at_depth_2_w_childof",
        NonFragmentingChildOf_instantiate_tree_at_depth_2_w_childof
    },
    {
        "instantiate_tree_at_depth_n_w_childof",
        NonFragmentingChildOf_instantiate_tree_at_depth_n_w_childof
    },
    {
        "delete_parent_of_instantiated_tree_w_childof",
        NonFragmentingChildOf_delete_parent_of_instantiated_tree_w_childof
    },
    {
        "reparent_instantiated_tree_w_parent",
        NonFragmentingChildOf_reparent_instantiated_tree_w_parent
    },
    {
        "reparent_instantiated_tree_w_childof",
        NonFragmentingChildOf_reparent_instantiated_tree_w_childof
    },
    {
        "instantiate_instance_after_remove_all_tag",
        NonFragmentingChildOf_instantiate_instance_after_remove_all_tag
    },
    {
        "instantiate_instance_after_delete_with_tag",
        NonFragmentingChildOf_instantiate_instance_after_delete_with_tag
    },
    {
        "instantiate_instance_after_shrink",
        NonFragmentingChildOf_instantiate_instance_after_shrink
    },
    {
        "instantiate_instance_after_delete_empty_tables",
        NonFragmentingChildOf_instantiate_instance_after_delete_empty_tables
    },
    {
        "get_instance_child_from_prefab",
        NonFragmentingChildOf_get_instance_child_from_prefab
    },
    {
        "get_instance_child_from_prefab_variant",
        NonFragmentingChildOf_get_instance_child_from_prefab_variant
    },
    {
        "named_prefab_hierarchy",
        NonFragmentingChildOf_named_prefab_hierarchy
    },
    {
        "named_prefab_variant_hierarchy",
        NonFragmentingChildOf_named_prefab_variant_hierarchy
    },
    {
        "named_prefab_hierarchy_new_w_parent",
        NonFragmentingChildOf_named_prefab_hierarchy_new_w_parent
    },
    {
        "named_prefab_variant_hierarchy_new_w_parent",
        NonFragmentingChildOf_named_prefab_variant_hierarchy_new_w_parent
    },
    {
        "delete_with_parent",
        NonFragmentingChildOf_delete_with_parent
    },
    {
        "delete_with_parent_nested",
        NonFragmentingChildOf_delete_with_parent_nested
    },
    {
        "delete_with_parent_nested_2",
        NonFragmentingChildOf_delete_with_parent_nested_2
    },
    {
        "delete_with_parent_nested_3",
        NonFragmentingChildOf_delete_with_parent_nested_3
    },
    {
        "delete_with_target_empty_record_reparent",
        NonFragmentingChildOf_delete_with_target_empty_record_reparent
    },
    {
        "delete_with_parent_w_up_observer",
        NonFragmentingChildOf_delete_with_parent_w_up_observer
    },
    {
        "delete_with_parent_nested_w_up_observer",
        NonFragmentingChildOf_delete_with_parent_nested_w_up_observer
    },
    {
        "fini_nested_w_up_observer_delete_targets",
        NonFragmentingChildOf_fini_nested_w_up_observer_delete_targets
    },
    {
        "fini_stale_up_observer_after_delete_with",
        NonFragmentingChildOf_fini_stale_up_observer_after_delete_with
    },
    {
        "delete_with_parent_mixed_nested_w_up_observer",
        NonFragmentingChildOf_delete_with_parent_mixed_nested_w_up_observer
    },
    {
        "delete_with_observer_iterates_children",
        NonFragmentingChildOf_delete_with_observer_iterates_children
    },
    {
        "delete_with_observer_iterates_siblings",
        NonFragmentingChildOf_delete_with_observer_iterates_siblings
    },
    {
        "delete_tree_1",
        NonFragmentingChildOf_delete_tree_1
    },
    {
        "delete_tree_2",
        NonFragmentingChildOf_delete_tree_2
    },
    {
        "delete_tree_3",
        NonFragmentingChildOf_delete_tree_3
    },
    {
        "delete_tree_4",
        NonFragmentingChildOf_delete_tree_4
    },
    {
        "delete_tree_5",
        NonFragmentingChildOf_delete_tree_5
    },
    {
        "delete_tree_6",
        NonFragmentingChildOf_delete_tree_6
    },
    {
        "delete_tree_7",
        NonFragmentingChildOf_delete_tree_7
    },
    {
        "add_parent_to_childof_child",
        NonFragmentingChildOf_add_parent_to_childof_child
    },
    {
        "add_childof_to_parent_child",
        NonFragmentingChildOf_add_childof_to_parent_child
    },
    {
        "add_parent_to_childof_child_same_parent",
        NonFragmentingChildOf_add_parent_to_childof_child_same_parent
    },
    {
        "add_childof_to_parent_child_same_parent",
        NonFragmentingChildOf_add_childof_to_parent_child_same_parent
    },
    {
        "new_w_parent_w_same_name_twice",
        NonFragmentingChildOf_new_w_parent_w_same_name_twice
    },
    {
        "new_w_parent_named_after_delete",
        NonFragmentingChildOf_new_w_parent_named_after_delete
    },
    {
        "defer_new_w_parent",
        NonFragmentingChildOf_defer_new_w_parent
    },
    {
        "defer_new_w_parent_w_name",
        NonFragmentingChildOf_defer_new_w_parent_w_name
    },
    {
        "defer_new_w_parent_w_same_name_twice",
        NonFragmentingChildOf_defer_new_w_parent_w_same_name_twice
    },
    {
        "new_w_parent_from_stage",
        NonFragmentingChildOf_new_w_parent_from_stage
    },
    {
        "new_w_parent_w_name_from_stage",
        NonFragmentingChildOf_new_w_parent_w_name_from_stage
    },
    {
        "new_w_parent_childof_on_add_observer",
        NonFragmentingChildOf_new_w_parent_childof_on_add_observer
    },
    {
        "new_w_parent_childof_up_observer",
        NonFragmentingChildOf_new_w_parent_childof_up_observer
    },
    {
        "new_w_parent_readonly_new_table",
        NonFragmentingChildOf_new_w_parent_readonly_new_table
    },
    {
        "new_w_parent_w_name_readonly_new_table",
        NonFragmentingChildOf_new_w_parent_w_name_readonly_new_table
    },
    {
        "delete_named_child_not_last_row",
        NonFragmentingChildOf_delete_named_child_not_last_row
    },
    {
        "delete_parent_w_named_children",
        NonFragmentingChildOf_delete_parent_w_named_children
    },
    {
        "fini_w_named_children",
        NonFragmentingChildOf_fini_w_named_children
    },
    {
        "delete_parents_w_named_children",
        NonFragmentingChildOf_delete_parents_w_named_children
    },
    {
        "prefab_instance_w_dont_fragment_tag",
        NonFragmentingChildOf_prefab_instance_w_dont_fragment_tag
    },
    {
        "prefab_instance_w_dont_fragment_component",
        NonFragmentingChildOf_prefab_instance_w_dont_fragment_component
    },
    {
        "prefab_instance_w_inherit_dont_fragment_component",
        NonFragmentingChildOf_prefab_instance_w_inherit_dont_fragment_component
    },
    {
        "instantiate_recycled_prefab",
        NonFragmentingChildOf_instantiate_recycled_prefab
    },
    {
        "defer_set_parent_batched",
        NonFragmentingChildOf_defer_set_parent_batched
    },
    {
        "defer_new_w_parent_batched",
        NonFragmentingChildOf_defer_new_w_parent_batched
    },
    {
        "defer_set_after_remove_instance",
        NonFragmentingChildOf_defer_set_after_remove_instance
    },
    {
        "delete_parent_w_n_children_after_delete_1_child",
        NonFragmentingChildOf_delete_parent_w_n_children_after_delete_1_child
    },
    {
        "prefab_1_child_offset_id",
        NonFragmentingChildOf_prefab_1_child_offset_id
    },
    {
        "prefab_2_children_offset_id",
        NonFragmentingChildOf_prefab_2_children_offset_id
    },
    {
        "prefab_3_children_offset_id",
        NonFragmentingChildOf_prefab_3_children_offset_id
    },
    {
        "prefab_2_children_2_types_offset_id",
        NonFragmentingChildOf_prefab_2_children_2_types_offset_id
    },
    {
        "prefab_3_children_3_types_offset_id",
        NonFragmentingChildOf_prefab_3_children_3_types_offset_id
    },
    {
        "prefab_2_children_2_types_reverse_offset_id",
        NonFragmentingChildOf_prefab_2_children_2_types_reverse_offset_id
    },
    {
        "prefab_3_children_3_types_reverse_offset_id",
        NonFragmentingChildOf_prefab_3_children_3_types_reverse_offset_id
    },
    {
        "prefab_2_lvl_nested_children_offset_id",
        NonFragmentingChildOf_prefab_2_lvl_nested_children_offset_id
    },
    {
        "prefab_3_lvl_nested_children_offset_id",
        NonFragmentingChildOf_prefab_3_lvl_nested_children_offset_id
    },
    {
        "prefab_recycled_children_offset_id",
        NonFragmentingChildOf_prefab_recycled_children_offset_id
    },
    {
        "prefab_recycled_instance_offset_id",
        NonFragmentingChildOf_prefab_recycled_instance_offset_id
    },
    {
        "prefab_children_recycled_offset_id",
        NonFragmentingChildOf_prefab_children_recycled_offset_id
    },
    {
        "prefab_recycled_children_recycled_offset_id",
        NonFragmentingChildOf_prefab_recycled_children_recycled_offset_id
    },
    {
        "prefab_recycled_children_recycled_offset_id_different_generation",
        NonFragmentingChildOf_prefab_recycled_children_recycled_offset_id_different_generation
    },
    {
        "prefab_1_child_offset_id_occupied",
        NonFragmentingChildOf_prefab_1_child_offset_id_occupied
    },
    {
        "prefab_1_child_offset_id_recycled_occupied",
        NonFragmentingChildOf_prefab_1_child_offset_id_recycled_occupied
    },
    {
        "prefab_child_offset_w_smaller_child_id",
        NonFragmentingChildOf_prefab_child_offset_w_smaller_child_id
    },
    {
        "prefab_ordered_children_1_child_offset_id",
        NonFragmentingChildOf_prefab_ordered_children_1_child_offset_id
    },
    {
        "prefab_ordered_children_2_children_offset_id",
        NonFragmentingChildOf_prefab_ordered_children_2_children_offset_id
    },
    {
        "prefab_ordered_children_3_children_offset_id",
        NonFragmentingChildOf_prefab_ordered_children_3_children_offset_id
    },
    {
        "prefab_ordered_children_2_children_2_types_offset_id",
        NonFragmentingChildOf_prefab_ordered_children_2_children_2_types_offset_id
    },
    {
        "prefab_ordered_children_3_children_3_types_offset_id",
        NonFragmentingChildOf_prefab_ordered_children_3_children_3_types_offset_id
    },
    {
        "prefab_ordered_children_2_children_2_types_reverse_offset_id",
        NonFragmentingChildOf_prefab_ordered_children_2_children_2_types_reverse_offset_id
    },
    {
        "prefab_ordered_children_3_children_3_types_reverse_offset_id",
        NonFragmentingChildOf_prefab_ordered_children_3_children_3_types_reverse_offset_id
    },
    {
        "prefab_ordered_children_2_lvl_nested_children_offset_id",
        NonFragmentingChildOf_prefab_ordered_children_2_lvl_nested_children_offset_id
    },
    {
        "prefab_ordered_children_3_lvl_nested_children_offset_id",
        NonFragmentingChildOf_prefab_ordered_children_3_lvl_nested_children_offset_id
    },
    {
        "prefab_ordered_children_recycled_children_offset_id",
        NonFragmentingChildOf_prefab_ordered_children_recycled_children_offset_id
    },
    {
        "prefab_ordered_children_recycled_instance_offset_id",
        NonFragmentingChildOf_prefab_ordered_children_recycled_instance_offset_id
    },
    {
        "prefab_ordered_children_children_recycled_offset_id",
        NonFragmentingChildOf_prefab_ordered_children_children_recycled_offset_id
    },
    {
        "prefab_ordered_children_recycled_children_recycled_offset_id",
        NonFragmentingChildOf_prefab_ordered_children_recycled_children_recycled_offset_id
    },
    {
        "prefab_ordered_children_recycled_children_recycled_offset_id_different_generation",
        NonFragmentingChildOf_prefab_ordered_children_recycled_children_recycled_offset_id_different_generation
    },
    {
        "prefab_ordered_children_1_child_offset_id_occupied",
        NonFragmentingChildOf_prefab_ordered_children_1_child_offset_id_occupied
    },
    {
        "prefab_ordered_children_1_child_offset_id_recycled_occupied",
        NonFragmentingChildOf_prefab_ordered_children_1_child_offset_id_recycled_occupied
    },
    {
        "prefab_ordered_children_child_offset_w_smaller_child_id",
        NonFragmentingChildOf_prefab_ordered_children_child_offset_w_smaller_child_id
    },
    {
        "prefab_children_w_gap_id",
        NonFragmentingChildOf_prefab_children_w_gap_id
    },
    {
        "defer_set_parent_to_deleted",
        NonFragmentingChildOf_defer_set_parent_to_deleted
    },
    {
        "defer_set_parent_to_deleted_batched",
        NonFragmentingChildOf_defer_set_parent_to_deleted_batched
    },
    {
        "defer_set_parent_to_deleted_w_on_remove",
        NonFragmentingChildOf_defer_set_parent_to_deleted_w_on_remove
    },
    {
        "defer_set_parent_to_deleted_batched_w_on_remove",
        NonFragmentingChildOf_defer_set_parent_to_deleted_batched_w_on_remove
    },
    {
        "defer_set_existing_parent_to_deleted",
        NonFragmentingChildOf_defer_set_existing_parent_to_deleted
    },
    {
        "defer_set_existing_parent_to_deleted_batched",
        NonFragmentingChildOf_defer_set_existing_parent_to_deleted_batched
    },
    {
        "defer_reparent_to_deleted_parent_two_stages",
        NonFragmentingChildOf_defer_reparent_to_deleted_parent_two_stages
    },
    {
        "defer_reparent_to_deleted_parent_two_stages_batched",
        NonFragmentingChildOf_defer_reparent_to_deleted_parent_two_stages_batched
    },
    {
        "defer_reparent_named_child_to_deleted_parent_two_stages",
        NonFragmentingChildOf_defer_reparent_named_child_to_deleted_parent_two_stages
    },
    {
        "defer_remove_set_parent_different_stages",
        NonFragmentingChildOf_defer_remove_set_parent_different_stages
    },
    {
        "defer_remove_set_parent_different_stages_batched",
        NonFragmentingChildOf_defer_remove_set_parent_different_stages_batched
    },
    {
        "defer_remove_set_parent_different_stages_w_observer",
        NonFragmentingChildOf_defer_remove_set_parent_different_stages_w_observer
    },
    {
        "defer_reparent_to_deleted_parent",
        NonFragmentingChildOf_defer_reparent_to_deleted_parent
    },
    {
        "defer_set_remove_set_parent_cycle",
        NonFragmentingChildOf_defer_set_remove_set_parent_cycle
    },
    {
        "delete_mixed_tree_1",
        NonFragmentingChildOf_delete_mixed_tree_1
    },
    {
        "delete_mixed_tree_2",
        NonFragmentingChildOf_delete_mixed_tree_2
    },
    {
        "delete_mixed_tree_3",
        NonFragmentingChildOf_delete_mixed_tree_3
    },
    {
        "delete_mixed_tree_4",
        NonFragmentingChildOf_delete_mixed_tree_4
    },
    {
        "delete_mixed_tree_5",
        NonFragmentingChildOf_delete_mixed_tree_5
    },
    {
        "add_prefab_tag_after_hierarchy_creation",
        NonFragmentingChildOf_add_prefab_tag_after_hierarchy_creation
    },
    {
        "defer_add_prefab_tag_after_hierarchy_creation",
        NonFragmentingChildOf_defer_add_prefab_tag_after_hierarchy_creation
    },
    {
        "add_prefab_tag_after_hierarchy_creation_2",
        NonFragmentingChildOf_add_prefab_tag_after_hierarchy_creation_2
    },
    {
        "defer_add_prefab_tag_after_hierarchy_creation_2",
        NonFragmentingChildOf_defer_add_prefab_tag_after_hierarchy_creation_2
    },
    {
        "defer_set_parent_and_remove_tag",
        NonFragmentingChildOf_defer_set_parent_and_remove_tag
    },
    {
        "defer_set_parent_to_deleted_entity",
        NonFragmentingChildOf_defer_set_parent_to_deleted_entity
    },
    {
        "defer_reparent_to_deleted_entity_w_sparse",
        NonFragmentingChildOf_defer_reparent_to_deleted_entity_w_sparse
    },
    {
        "set_parent_to_deleted_entity_w_ordered_child",
        NonFragmentingChildOf_set_parent_to_deleted_entity_w_ordered_child
    },
    {
        "delete_component_of_prefab_child",
        NonFragmentingChildOf_delete_component_of_prefab_child
    },
    {
        "fini_delete_component_of_prefab_child",
        NonFragmentingChildOf_fini_delete_component_of_prefab_child
    },
    {
        "delete_pair_of_prefab_child",
        NonFragmentingChildOf_delete_pair_of_prefab_child
    },
    {
        "fini_delete_pair_of_prefab_child",
        NonFragmentingChildOf_fini_delete_pair_of_prefab_child
    },
    {
        "fini_w_mixed_childof_different_parents",
        NonFragmentingChildOf_fini_w_mixed_childof_different_parents
    },
    {
        "fini_w_ordered_child_w_up_traversable",
        NonFragmentingChildOf_fini_w_ordered_child_w_up_traversable
    },
    {
        "defer_reparent_mixed_childof",
        NonFragmentingChildOf_defer_reparent_mixed_childof
    },
    {
        "prefab_parent_w_mixed_childof",
        NonFragmentingChildOf_prefab_parent_w_mixed_childof
    },
    {
        "instantiate_tree_after_add_child",
        NonFragmentingChildOf_instantiate_tree_after_add_child
    },
    {
        "set_parent_w_childof_observer_and_wildcard_event_observer",
        NonFragmentingChildOf_set_parent_w_childof_observer_and_wildcard_event_observer
    },
    {
        "prefab_get_target_after_delete_instance_child",
        NonFragmentingChildOf_prefab_get_target_after_delete_instance_child
    },
    {
        "defer_remove_add_batched_w_sibling_in_table",
        NonFragmentingChildOf_defer_remove_add_batched_w_sibling_in_table
    },
    {
        "instantiate_tree_after_rename_child",
        NonFragmentingChildOf_instantiate_tree_after_rename_child
    },
    {
        "fini_w_instantiated_prefab_non_fragmenting_child",
        NonFragmentingChildOf_fini_w_instantiated_prefab_non_fragmenting_child
    },
    {
        "delete_instantiated_prefab_non_fragmenting_child",
        NonFragmentingChildOf_delete_instantiated_prefab_non_fragmenting_child
    },
    {
        "delete_instanced_prefab_non_fragmenting_child",
        NonFragmentingChildOf_delete_instanced_prefab_non_fragmenting_child
    },
    {
        "delete_instanced_nested_prefab_non_fragmenting_child",
        NonFragmentingChildOf_delete_instanced_nested_prefab_non_fragmenting_child
    },
    {
        "delete_nested_prefab_after_delete_instance_and_shrink",
        NonFragmentingChildOf_delete_nested_prefab_after_delete_instance_and_shrink
    },
    {
        "convert_childof_to_parent",
        NonFragmentingChildOf_convert_childof_to_parent
    },
    {
        "convert_childof_to_parent_3_children",
        NonFragmentingChildOf_convert_childof_to_parent_3_children
    },
    {
        "convert_childof_to_parent_3_children_remove_childof_first",
        NonFragmentingChildOf_convert_childof_to_parent_3_children_remove_childof_first
    },
    {
        "convert_childof_to_parent_3_children_w_ordered_children",
        NonFragmentingChildOf_convert_childof_to_parent_3_children_w_ordered_children
    },
    {
        "convert_childof_to_parent_nested",
        NonFragmentingChildOf_convert_childof_to_parent_nested
    },
    {
        "convert_childof_to_parent_w_named_children",
        NonFragmentingChildOf_convert_childof_to_parent_w_named_children
    },
    {
        "remove_childof_after_convert_sibling",
        NonFragmentingChildOf_remove_childof_after_convert_sibling
    },
    {
        "up_not_observer_defer_remove_add_batched",
        NonFragmentingChildOf_up_not_observer_defer_remove_add_batched
    },
    {
        "multi_term_up_observer_visits_all_siblings",
        NonFragmentingChildOf_multi_term_up_observer_visits_all_siblings
    },
    {
        "multi_term_up_observer_propagates_to_subtree",
        NonFragmentingChildOf_multi_term_up_observer_propagates_to_subtree
    },
    {
        "instantiate_prefab_child_w_nested_children",
        NonFragmentingChildOf_instantiate_prefab_child_w_nested_children
    },
    {
        "delete_root_of_instantiated_prefab_child_w_nested_children",
        NonFragmentingChildOf_delete_root_of_instantiated_prefab_child_w_nested_children
    },
    {
        "delete_root_of_prefab_child_w_mixed_children_and_other_targets",
        NonFragmentingChildOf_delete_root_of_prefab_child_w_mixed_children_and_other_targets
    },
    {
        "delete_root_of_child_w_mixed_children_and_other_targets_cleanup_order",
        NonFragmentingChildOf_delete_root_of_child_w_mixed_children_and_other_targets_cleanup_order
    },
    {
        "delete_target_of_children_w_different_parents_childof_observer",
        NonFragmentingChildOf_delete_target_of_children_w_different_parents_childof_observer
    },
    {
        "delete_parent_w_observer_deleting_sibling",
        NonFragmentingChildOf_delete_parent_w_observer_deleting_sibling
    },
    {
        "delete_parent_w_observer_reparenting_sibling",
        NonFragmentingChildOf_delete_parent_w_observer_reparenting_sibling
    },
    {
        "delete_parent_used_as_target_w_observer_deleting_sibling",
        NonFragmentingChildOf_delete_parent_used_as_target_w_observer_deleting_sibling
    },
    {
        "delete_parent_used_as_target_w_observer_reparenting_sibling",
        NonFragmentingChildOf_delete_parent_used_as_target_w_observer_reparenting_sibling
    },
    {
        "delete_mixed_hierarchy_w_on_remove_up_observer",
        NonFragmentingChildOf_delete_mixed_hierarchy_w_on_remove_up_observer
    },
    {
        "delete_root_w_parent_table_cleared_before_children",
        NonFragmentingChildOf_delete_root_w_parent_table_cleared_before_children
    },
    {
        "delete_root_w_ordered_parent_table_cleared_before_children",
        NonFragmentingChildOf_delete_root_w_ordered_parent_table_cleared_before_children
    },
    {
        "instantiate_children_copy",
        NonFragmentingChildOf_instantiate_children_copy
    },
    {
        "instantiate_children_copy_w_inherited_component",
        NonFragmentingChildOf_instantiate_children_copy_w_inherited_component
    },
    {
        "instantiate_children_copy_w_sparse",
        NonFragmentingChildOf_instantiate_children_copy_w_sparse
    },
    {
        "instantiate_children_copy_w_isa",
        NonFragmentingChildOf_instantiate_children_copy_w_isa
    },
    {
        "instantiate_children_copy_w_on_set",
        NonFragmentingChildOf_instantiate_children_copy_w_on_set
    },
    {
        "instantiate_children_copy_nested",
        NonFragmentingChildOf_instantiate_children_copy_nested
    },
    {
        "instantiate_children_copy_nested_inherit",
        NonFragmentingChildOf_instantiate_children_copy_nested_inherit
    },
    {
        "instantiate_children_copy_prefab_variant",
        NonFragmentingChildOf_instantiate_children_copy_prefab_variant
    },
    {
        "instantiate_children_inherit",
        NonFragmentingChildOf_instantiate_children_inherit
    },
    {
        "instantiate_children_dont_inherit",
        NonFragmentingChildOf_instantiate_children_dont_inherit
    },
    {
        "instantiate_children_dont_inherit_nested",
        NonFragmentingChildOf_instantiate_children_dont_inherit_nested
    },
    {
        "delete_parent_after_remove_all_wildcard_target",
        NonFragmentingChildOf_delete_parent_after_remove_all_wildcard_target
    },
    {
        "on_remove_add_isa_to_deleted_parent",
        NonFragmentingChildOf_on_remove_add_isa_to_deleted_parent
    },
    {
        "on_remove_add_isa_to_deleted_parent_w_stage",
        NonFragmentingChildOf_on_remove_add_isa_to_deleted_parent_w_stage
    },
    {
        "prefab_get_target_after_delete_instance_children",
        NonFragmentingChildOf_prefab_get_target_after_delete_instance_children
    },
    {
        "id_creates_cycle_parent",
        NonFragmentingChildOf_id_creates_cycle_parent
    },
    {
        "cached_childof_term_match_new_parent_table",
        NonFragmentingChildOf_cached_childof_term_match_new_parent_table
    },
    {
        "cached_childof_term_delete_parent_table",
        NonFragmentingChildOf_cached_childof_term_delete_parent_table
    },
    {
        "delete_parent_w_childof_grandchild_cleanup_order",
        NonFragmentingChildOf_delete_parent_w_childof_grandchild_cleanup_order
    },
    {
        "delete_parent_w_mixed_children_w_childof_grandchild_cleanup_order",
        NonFragmentingChildOf_delete_parent_w_mixed_children_w_childof_grandchild_cleanup_order
    },
    {
        "validate_children_of_instantiated_prefab",
        NonFragmentingChildOf_validate_children_of_instantiated_prefab
    },
    {
        "validate_children_of_instantiated_prefab_child",
        NonFragmentingChildOf_validate_children_of_instantiated_prefab_child
    },
    {
        "validate_children_of_prefab_w_owner",
        NonFragmentingChildOf_validate_children_of_prefab_w_owner
    },
    {
        "prefab_get_target_after_delete_prefab_child_before_instantiate",
        NonFragmentingChildOf_prefab_get_target_after_delete_prefab_child_before_instantiate
    },
    {
        "delete_tree_w_on_delete_target_pairs_to_child",
        NonFragmentingChildOf_delete_tree_w_on_delete_target_pairs_to_child
    },
    {
        "delete_with_pair_to_child_of_matched_entity",
        NonFragmentingChildOf_delete_with_pair_to_child_of_matched_entity
    },
    {
        "delete_after_new_w_parent_in_on_remove",
        NonFragmentingChildOf_delete_after_new_w_parent_in_on_remove
    },
    {
        "bulk_init_w_parent_value",
        NonFragmentingChildOf_bulk_init_w_parent_value
    },
    {
        "clone_child_w_value",
        NonFragmentingChildOf_clone_child_w_value
    },
    {
        "clone_prefab_w_child_after_instantiate",
        NonFragmentingChildOf_clone_prefab_w_child_after_instantiate
    },
    {
        "prefab_get_target_w_childof_child_before_parent_child",
        NonFragmentingChildOf_prefab_get_target_w_childof_child_before_parent_child
    },
    {
        "fini_child_of_entity_w_parent_component_wo_value",
        NonFragmentingChildOf_fini_child_of_entity_w_parent_component_wo_value
    }
};

bake_test_case Hierarchies_testcases[] = {
    {
        "empty_scope",
        Hierarchies_empty_scope
    },
    {
        "get_parent",
        Hierarchies_get_parent
    },
    {
        "get_parent_from_nested",
        Hierarchies_get_parent_from_nested
    },
    {
        "get_parent_from_nested_2",
        Hierarchies_get_parent_from_nested_2
    },
    {
        "get_target_negative_index",
        Hierarchies_get_target_negative_index
    },
    {
        "get_object_from_0",
        Hierarchies_get_object_from_0
    },
    {
        "tree_iter_empty",
        Hierarchies_tree_iter_empty
    },
    {
        "tree_iter_1_table",
        Hierarchies_tree_iter_1_table
    },
    {
        "tree_iter_2_tables",
        Hierarchies_tree_iter_2_tables
    },
    {
        "tree_iter_parent_0",
        Hierarchies_tree_iter_parent_0
    },
    {
        "tree_iter_parent_wildcard",
        Hierarchies_tree_iter_parent_wildcard
    },
    {
        "tree_iter_parent_any",
        Hierarchies_tree_iter_parent_any
    },
    {
        "path_depth_0",
        Hierarchies_path_depth_0
    },
    {
        "path_depth_1",
        Hierarchies_path_depth_1
    },
    {
        "path_depth_2",
        Hierarchies_path_depth_2
    },
    {
        "path_core",
        Hierarchies_path_core
    },
    {
        "path_core_w_prefix",
        Hierarchies_path_core_w_prefix
    },
    {
        "path_core_w_empty_prefix",
        Hierarchies_path_core_w_empty_prefix
    },
    {
        "path_this_w_empty_prefix",
        Hierarchies_path_this_w_empty_prefix
    },
    {
        "path_wildcard_w_empty_prefix",
        Hierarchies_path_wildcard_w_empty_prefix
    },
    {
        "path_any_w_empty_prefix",
        Hierarchies_path_any_w_empty_prefix
    },
    {
        "path_w_buf",
        Hierarchies_path_w_buf
    },
    {
        "rel_path_from_root",
        Hierarchies_rel_path_from_root
    },
    {
        "rel_path_from_self",
        Hierarchies_rel_path_from_self
    },
    {
        "rel_path_depth_1",
        Hierarchies_rel_path_depth_1
    },
    {
        "rel_path_depth_2",
        Hierarchies_rel_path_depth_2
    },
    {
        "rel_path_no_match",
        Hierarchies_rel_path_no_match
    },
    {
        "path_custom_sep",
        Hierarchies_path_custom_sep
    },
    {
        "path_custom_prefix",
        Hierarchies_path_custom_prefix
    },
    {
        "path_prefix_rel_match",
        Hierarchies_path_prefix_rel_match
    },
    {
        "path_prefix_rel_no_match",
        Hierarchies_path_prefix_rel_no_match
    },
    {
        "path_escaped_sep",
        Hierarchies_path_escaped_sep
    },
    {
        "path_escaped_two_sep",
        Hierarchies_path_escaped_two_sep
    },
    {
        "path_escaped_two_consecutive_sep",
        Hierarchies_path_escaped_two_consecutive_sep
    },
    {
        "path_escaped_sep_at_begin",
        Hierarchies_path_escaped_sep_at_begin
    },
    {
        "path_escaped_sep_at_end",
        Hierarchies_path_escaped_sep_at_end
    },
    {
        "path_escaped_sep_w_parent",
        Hierarchies_path_escaped_sep_w_parent
    },
    {
        "path_only_escaped_sep",
        Hierarchies_path_only_escaped_sep
    },
    {
        "path_only_escaped_sep_w_parent",
        Hierarchies_path_only_escaped_sep_w_parent
    },
    {
        "path_only_escaped_two_sep",
        Hierarchies_path_only_escaped_two_sep
    },
    {
        "path_only_escaped_two_sep_w_parent",
        Hierarchies_path_only_escaped_two_sep_w_parent
    },
    {
        "fullpath_for_core",
        Hierarchies_fullpath_for_core
    },
    {
        "path_w_number",
        Hierarchies_path_w_number
    },
    {
        "path_w_entity_id",
        Hierarchies_path_w_entity_id
    },
    {
        "recreated_parent_w_named_children",
        Hierarchies_recreated_parent_w_named_children
    },
    {
        "lookup_depth_0",
        Hierarchies_lookup_depth_0
    },
    {
        "lookup_depth_1",
        Hierarchies_lookup_depth_1
    },
    {
        "lookup_depth_2",
        Hierarchies_lookup_depth_2
    },
    {
        "lookup_rel_0",
        Hierarchies_lookup_rel_0
    },
    {
        "lookup_rel_1",
        Hierarchies_lookup_rel_1
    },
    {
        "lookup_rel_2",
        Hierarchies_lookup_rel_2
    },
    {
        "lookup_custom_sep",
        Hierarchies_lookup_custom_sep
    },
    {
        "lookup_custom_prefix",
        Hierarchies_lookup_custom_prefix
    },
    {
        "lookup_custom_prefix_from_root",
        Hierarchies_lookup_custom_prefix_from_root
    },
    {
        "lookup_self",
        Hierarchies_lookup_self
    },
    {
        "lookup_in_parent_from_scope",
        Hierarchies_lookup_in_parent_from_scope
    },
    {
        "lookup_in_root_from_scope",
        Hierarchies_lookup_in_root_from_scope
    },
    {
        "lookup_number",
        Hierarchies_lookup_number
    },
    {
        "lookup_entity_id",
        Hierarchies_lookup_entity_id
    },
    {
        "delete_children",
        Hierarchies_delete_children
    },
    {
        "scope_set",
        Hierarchies_scope_set
    },
    {
        "scope_set_again",
        Hierarchies_scope_set_again
    },
    {
        "scope_set_w_lookup",
        Hierarchies_scope_set_w_lookup
    },
    {
        "scope_component",
        Hierarchies_scope_component
    },
    {
        "scope_component_no_macro",
        Hierarchies_scope_component_no_macro
    },
    {
        "new_from_path_depth_0",
        Hierarchies_new_from_path_depth_0
    },
    {
        "new_from_path_depth_1",
        Hierarchies_new_from_path_depth_1
    },
    {
        "new_from_path_depth_2",
        Hierarchies_new_from_path_depth_2
    },
    {
        "new_from_path_existing_depth_0",
        Hierarchies_new_from_path_existing_depth_0
    },
    {
        "new_from_path_existing_depth_1",
        Hierarchies_new_from_path_existing_depth_1
    },
    {
        "new_from_path_existing_depth_2",
        Hierarchies_new_from_path_existing_depth_2
    },
    {
        "new_from_path_w_wildcard_id_parent",
        Hierarchies_new_from_path_w_wildcard_id_parent
    },
    {
        "new_from_path_w_any_id_parent",
        Hierarchies_new_from_path_w_any_id_parent
    },
    {
        "add_path_w_any_id_parent",
        Hierarchies_add_path_w_any_id_parent
    },
    {
        "add_path_depth_0",
        Hierarchies_add_path_depth_0
    },
    {
        "add_path_depth_1",
        Hierarchies_add_path_depth_1
    },
    {
        "add_path_depth_2",
        Hierarchies_add_path_depth_2
    },
    {
        "add_path_existing_depth_0",
        Hierarchies_add_path_existing_depth_0
    },
    {
        "add_path_existing_depth_1",
        Hierarchies_add_path_existing_depth_1
    },
    {
        "add_path_existing_depth_2",
        Hierarchies_add_path_existing_depth_2
    },
    {
        "add_path_existing_intermediate",
        Hierarchies_add_path_existing_intermediate
    },
    {
        "add_path_existing_three_entities",
        Hierarchies_add_path_existing_three_entities
    },
    {
        "add_path_existing_renames_entity",
        Hierarchies_add_path_existing_renames_entity
    },
    {
        "add_path_existing_in_different_scopes",
        Hierarchies_add_path_existing_in_different_scopes
    },
    {
        "add_path_existing_returns_user_entity",
        Hierarchies_add_path_existing_returns_user_entity
    },
    {
        "add_path_existing_via_entity_init",
        Hierarchies_add_path_existing_via_entity_init
    },
    {
        "add_path_from_scope",
        Hierarchies_add_path_from_scope
    },
    {
        "add_path_from_scope_new_entity",
        Hierarchies_add_path_from_scope_new_entity
    },
    {
        "add_root_path_to_child",
        Hierarchies_add_root_path_to_child
    },
    {
        "add_parent_path_from_root_to_child",
        Hierarchies_add_parent_path_from_root_to_child
    },
    {
        "delete_child",
        Hierarchies_delete_child
    },
    {
        "delete_2_children",
        Hierarchies_delete_2_children
    },
    {
        "delete_2_children_different_type",
        Hierarchies_delete_2_children_different_type
    },
    {
        "delete_tree_2_levels",
        Hierarchies_delete_tree_2_levels
    },
    {
        "delete_tree_3_levels",
        Hierarchies_delete_tree_3_levels
    },
    {
        "delete_tree_empty_table",
        Hierarchies_delete_tree_empty_table
    },
    {
        "delete_tree_recreate",
        Hierarchies_delete_tree_recreate
    },
    {
        "delete_tree_w_onremove",
        Hierarchies_delete_tree_w_onremove
    },
    {
        "delete_tree_w_dtor",
        Hierarchies_delete_tree_w_dtor
    },
    {
        "get_child_count",
        Hierarchies_get_child_count
    },
    {
        "get_child_count_2_tables",
        Hierarchies_get_child_count_2_tables
    },
    {
        "get_child_count_no_children",
        Hierarchies_get_child_count_no_children
    },
    {
        "scope_iter_after_delete_tree",
        Hierarchies_scope_iter_after_delete_tree
    },
    {
        "add_child_after_delete_tree",
        Hierarchies_add_child_after_delete_tree
    },
    {
        "add_child_to_recycled_parent",
        Hierarchies_add_child_to_recycled_parent
    },
    {
        "get_type_after_recycled_parent_add",
        Hierarchies_get_type_after_recycled_parent_add
    },
    {
        "long_name_depth_0",
        Hierarchies_long_name_depth_0
    },
    {
        "long_name_depth_1",
        Hierarchies_long_name_depth_1
    },
    {
        "long_name_depth_2",
        Hierarchies_long_name_depth_2
    },
    {
        "ensure_1_parent_after_adding_2",
        Hierarchies_ensure_1_parent_after_adding_2
    },
    {
        "ensure_child_alive_after_deleting_prev_parent",
        Hierarchies_ensure_child_alive_after_deleting_prev_parent
    },
    {
        "lookup_after_root_to_parent_move",
        Hierarchies_lookup_after_root_to_parent_move
    },
    {
        "lookup_after_parent_to_root_move",
        Hierarchies_lookup_after_parent_to_root_move
    },
    {
        "lookup_after_parent_to_parent_move",
        Hierarchies_lookup_after_parent_to_parent_move
    },
    {
        "lookup_after_clear_from_root",
        Hierarchies_lookup_after_clear_from_root
    },
    {
        "lookup_after_clear_from_parent",
        Hierarchies_lookup_after_clear_from_parent
    },
    {
        "lookup_after_delete_from_root",
        Hierarchies_lookup_after_delete_from_root
    },
    {
        "lookup_after_delete_from_parent",
        Hierarchies_lookup_after_delete_from_parent
    },
    {
        "defer_batch_remove_name_w_add_childof",
        Hierarchies_defer_batch_remove_name_w_add_childof
    },
    {
        "defer_batch_remove_childof_w_add_name",
        Hierarchies_defer_batch_remove_childof_w_add_name
    },
    {
        "defer_batch_remove_add_childof_same_pair_named",
        Hierarchies_defer_batch_remove_add_childof_same_pair_named
    },
    {
        "add_path_w_sep_null_path",
        Hierarchies_add_path_w_sep_null_path
    },
    {
        "add_parent_wo_value_add_component",
        Hierarchies_add_parent_wo_value_add_component
    },
    {
        "get_parent_parent_wo_value",
        Hierarchies_get_parent_parent_wo_value
    }
};

bake_test_case OrderedChildren_testcases[] = {
    {
        "iter_no_children",
        OrderedChildren_iter_no_children
    },
    {
        "children_1_table",
        OrderedChildren_children_1_table
    },
    {
        "children_2_tables",
        OrderedChildren_children_2_tables
    },
    {
        "children_1_table_delete",
        OrderedChildren_children_1_table_delete
    },
    {
        "children_1_table_clear",
        OrderedChildren_children_1_table_clear
    },
    {
        "children_1_table_remove_parent",
        OrderedChildren_children_1_table_remove_parent
    },
    {
        "children_1_table_remove_wildcard",
        OrderedChildren_children_1_table_remove_wildcard
    },
    {
        "children_1_table_reparent",
        OrderedChildren_children_1_table_reparent
    },
    {
        "children_1_table_reparent_ordered",
        OrderedChildren_children_1_table_reparent_ordered
    },
    {
        "children_2_tables_delete",
        OrderedChildren_children_2_tables_delete
    },
    {
        "children_2_tables_clear",
        OrderedChildren_children_2_tables_clear
    },
    {
        "children_2_tables_remove_parent",
        OrderedChildren_children_2_tables_remove_parent
    },
    {
        "children_2_tables_remove_wildcard",
        OrderedChildren_children_2_tables_remove_wildcard
    },
    {
        "children_2_tables_reparent",
        OrderedChildren_children_2_tables_reparent
    },
    {
        "children_2_tables_reparent_ordered",
        OrderedChildren_children_2_tables_reparent_ordered
    },
    {
        "delete_parent",
        OrderedChildren_delete_parent
    },
    {
        "delete_with_parent",
        OrderedChildren_delete_with_parent
    },
    {
        "delete_with_tag_all_children",
        OrderedChildren_delete_with_tag_all_children
    },
    {
        "delete_with_tag_some_children",
        OrderedChildren_delete_with_tag_some_children
    },
    {
        "add_remove_ordered_children_after_in_use",
        OrderedChildren_add_remove_ordered_children_after_in_use
    },
    {
        "add_remove_ordered_children_no_children",
        OrderedChildren_add_remove_ordered_children_no_children
    },
    {
        "add_child_after_late_ordered_children",
        OrderedChildren_add_child_after_late_ordered_children
    },
    {
        "change_order_no_children",
        OrderedChildren_change_order_no_children
    },
    {
        "change_order_mismatching_child_count",
        OrderedChildren_change_order_mismatching_child_count
    },
    {
        "change_order_mismatching_child_id",
        OrderedChildren_change_order_mismatching_child_id
    },
    {
        "change_order_double_child_id",
        OrderedChildren_change_order_double_child_id
    },
    {
        "change_order_null_children_nonzero_count",
        OrderedChildren_change_order_null_children_nonzero_count
    },
    {
        "change_order_not_null_children_zero_count",
        OrderedChildren_change_order_not_null_children_zero_count
    },
    {
        "change_order_on_parent_without_ordered_children",
        OrderedChildren_change_order_on_parent_without_ordered_children
    },
    {
        "change_order",
        OrderedChildren_change_order
    },
    {
        "ordered_children_w_name",
        OrderedChildren_ordered_children_w_name
    },
    {
        "get_ordered_children_empty",
        OrderedChildren_get_ordered_children_empty
    },
    {
        "get_ordered_children_invalid",
        OrderedChildren_get_ordered_children_invalid
    },
    {
        "get_ordered_children",
        OrderedChildren_get_ordered_children
    },
    {
        "get_ordered_children_from_stage",
        OrderedChildren_get_ordered_children_from_stage
    },
    {
        "get_ordered_children_from_prefab_instance_no_children",
        OrderedChildren_get_ordered_children_from_prefab_instance_no_children
    },
    {
        "get_ordered_children_from_prefab_instance_3_children",
        OrderedChildren_get_ordered_children_from_prefab_instance_3_children
    },
    {
        "get_ordered_children_from_prefab_instance_3_children_different_table",
        OrderedChildren_get_ordered_children_from_prefab_instance_3_children_different_table
    },
    {
        "get_ordered_children_from_prefab_instance_nested_children",
        OrderedChildren_get_ordered_children_from_prefab_instance_nested_children
    },
    {
        "prefab_w_nested_ordered_children",
        OrderedChildren_prefab_w_nested_ordered_children
    },
    {
        "prefab_w_nested_ordered_children_2",
        OrderedChildren_prefab_w_nested_ordered_children_2
    },
    {
        "prefab_get_target_after_reorder",
        OrderedChildren_prefab_get_target_after_reorder
    },
    {
        "prefab_get_target_reorder_before_instantiate",
        OrderedChildren_prefab_get_target_reorder_before_instantiate
    },
    {
        "recreate_named_child",
        OrderedChildren_recreate_named_child
    },
    {
        "lookup_after_move_to_root",
        OrderedChildren_lookup_after_move_to_root
    },
    {
        "lookup_after_clear",
        OrderedChildren_lookup_after_clear
    },
    {
        "bulk_create_ordered_children",
        OrderedChildren_bulk_create_ordered_children
    },
    {
        "get_ordered_children_from_prefab_instance_nested_children",
        OrderedChildren_get_ordered_children_from_prefab_instance_nested_children
    },
    {
        "ordered_children_parent_is_traversable",
        OrderedChildren_ordered_children_parent_is_traversable
    },
    {
        "clone_child_get_ordered_children",
        OrderedChildren_clone_child_get_ordered_children
    },
    {
        "clone_child_remove_parent",
        OrderedChildren_clone_child_remove_parent
    },
    {
        "clone_child_delete_clone",
        OrderedChildren_clone_child_delete_clone
    },
    {
        "clone_child_delete_parent",
        OrderedChildren_clone_child_delete_parent
    },
    {
        "clone_child_fini",
        OrderedChildren_clone_child_fini
    },
    {
        "clone_child_w_parent_component_sibling_remove_parent",
        OrderedChildren_clone_child_w_parent_component_sibling_remove_parent
    },
    {
        "add_ordered_children_after_prefab_w_children",
        OrderedChildren_add_ordered_children_after_prefab_w_children
    },
    {
        "defer_reparent_then_remove_childof",
        OrderedChildren_defer_reparent_then_remove_childof
    },
    {
        "defer_set_parent_after_remove_parent_order",
        OrderedChildren_defer_set_parent_after_remove_parent_order
    },
    {
        "defer_set_parent_after_add_childof_order",
        OrderedChildren_defer_set_parent_after_add_childof_order
    },
    {
        "set_child_order_from_stage",
        OrderedChildren_set_child_order_from_stage
    },
    {
        "new_w_table",
        OrderedChildren_new_w_table
    }
};

bake_test_case Has_testcases[] = {
    {
        "1_of_1",
        Has_1_of_1
    },
    {
        "1_of_2",
        Has_1_of_2
    },
    {
        "1_of_empty",
        Has_1_of_empty
    },
    {
        "has_in_progress",
        Has_has_in_progress
    },
    {
        "has_of_zero",
        Has_has_of_zero
    },
    {
        "owns",
        Has_owns
    },
    {
        "owns_wildcard",
        Has_owns_wildcard
    },
    {
        "owns_wildcard_pair",
        Has_owns_wildcard_pair
    },
    {
        "has_entity",
        Has_has_entity
    },
    {
        "has_entity_0",
        Has_has_entity_0
    },
    {
        "has_entity_0_component",
        Has_has_entity_0_component
    },
    {
        "has_entity_owned",
        Has_has_entity_owned
    },
    {
        "has_entity_owned_0",
        Has_has_entity_owned_0
    },
    {
        "has_entity_owned_0_component",
        Has_has_entity_owned_0_component
    },
    {
        "has_wildcard",
        Has_has_wildcard
    },
    {
        "has_wildcard_pair",
        Has_has_wildcard_pair
    },
    {
        "has_childof_w_parent",
        Has_has_childof_w_parent
    },
    {
        "has_childof_wildcard_w_parent",
        Has_has_childof_wildcard_w_parent
    },
    {
        "owns_childof_w_parent",
        Has_owns_childof_w_parent
    },
    {
        "owns_childof_wildcard_w_parent",
        Has_owns_childof_wildcard_w_parent
    },
    {
        "has_rel_wildcard_w_dont_fragment_component_tgt",
        Has_has_rel_wildcard_w_dont_fragment_component_tgt
    },
    {
        "shares_id",
        Has_shares_id
    },
    {
        "shares_id_not_shared",
        Has_shares_id_not_shared
    },
    {
        "shares_pair",
        Has_shares_pair
    },
    {
        "shares_pair_not_shared",
        Has_shares_pair_not_shared
    },
    {
        "shares",
        Has_shares
    },
    {
        "shares_not_shared",
        Has_shares_not_shared
    }
};

bake_test_case Count_testcases[] = {
    {
        "count_empty",
        Count_count_empty
    },
    {
        "count_w_entity_0",
        Count_count_w_entity_0
    },
    {
        "count_1_component",
        Count_count_1_component
    },
    {
        "count_disabled",
        Count_count_disabled
    },
    {
        "count_prefab",
        Count_count_prefab
    },
    {
        "count_sparse_pair_rel_wildcard",
        Count_count_sparse_pair_rel_wildcard
    },
    {
        "count_dont_fragment_component",
        Count_count_dont_fragment_component
    },
    {
        "count_dont_fragment_pair_rel_wildcard",
        Count_count_dont_fragment_pair_rel_wildcard
    },
    {
        "count_rel_wildcard_w_dont_fragment_component_tgt",
        Count_count_rel_wildcard_w_dont_fragment_component_tgt
    },
    {
        "count_childof_w_parent_component",
        Count_count_childof_w_parent_component
    },
    {
        "count_childof_wildcard_w_parent_component",
        Count_count_childof_wildcard_w_parent_component
    }
};

bake_test_case Get_component_testcases[] = {
    {
        "get_inherited_tag_w_isa",
        Get_component_get_inherited_tag_w_isa
    },
    {
        "get_1_from_1",
        Get_component_get_1_from_1
    },
    {
        "get_1_from_2",
        Get_component_get_1_from_2
    },
    {
        "get_2_from_2",
        Get_component_get_2_from_2
    },
    {
        "get_2_from_3",
        Get_component_get_2_from_3
    },
    {
        "get_1_from_2_in_progress_from_main_stage",
        Get_component_get_1_from_2_in_progress_from_main_stage
    },
    {
        "get_1_from_2_add_in_progress",
        Get_component_get_1_from_2_add_in_progress
    },
    {
        "get_both_from_2_add_in_progress",
        Get_component_get_both_from_2_add_in_progress
    },
    {
        "get_both_from_2_add_remove_in_progress",
        Get_component_get_both_from_2_add_remove_in_progress
    },
    {
        "get_childof_component",
        Get_component_get_childof_component
    },
    {
        "ensure_equal_get",
        Get_component_ensure_equal_get
    },
    {
        "get_tag",
        Get_component_get_tag
    },
    {
        "get_pair_tag",
        Get_component_get_pair_tag
    },
    {
        "get_wildcard",
        Get_component_get_wildcard
    },
    {
        "get_sparse",
        Get_component_get_sparse
    },
    {
        "get_sparse_w_dont_fragment",
        Get_component_get_sparse_w_dont_fragment
    },
    {
        "get_sparse_w_pair",
        Get_component_get_sparse_w_pair
    },
    {
        "get_sparse_w_non_sparse",
        Get_component_get_sparse_w_non_sparse
    },
    {
        "get_sparse_w_inherit",
        Get_component_get_sparse_w_inherit
    },
    {
        "get_sparse_w_wildcard",
        Get_component_get_sparse_w_wildcard
    }
};

bake_test_case Reference_testcases[] = {
    {
        "get_ref",
        Reference_get_ref
    },
    {
        "get_ref_after_add",
        Reference_get_ref_after_add
    },
    {
        "get_ref_after_add_other",
        Reference_get_ref_after_add_other
    },
    {
        "get_ref_after_remove",
        Reference_get_ref_after_remove
    },
    {
        "get_ref_after_remove_other",
        Reference_get_ref_after_remove_other
    },
    {
        "get_ref_after_remove_component",
        Reference_get_ref_after_remove_component
    },
    {
        "get_ref_after_delete",
        Reference_get_ref_after_delete
    },
    {
        "get_ref_after_delete_other",
        Reference_get_ref_after_delete_other
    },
    {
        "get_ref_after_delete_child",
        Reference_get_ref_after_delete_child
    },
    {
        "get_ref_after_clear",
        Reference_get_ref_after_clear
    },
    {
        "get_ref_after_clear_table",
        Reference_get_ref_after_clear_table
    },
    {
        "get_ref_after_clear_other",
        Reference_get_ref_after_clear_other
    },
    {
        "get_ref_after_realloc",
        Reference_get_ref_after_realloc
    },
    {
        "get_ref_after_realloc_w_lifecycle",
        Reference_get_ref_after_realloc_w_lifecycle
    },
    {
        "get_ref_staged",
        Reference_get_ref_staged
    },
    {
        "get_ref_after_new_in_stage",
        Reference_get_ref_after_new_in_stage
    },
    {
        "get_ref_monitored",
        Reference_get_ref_monitored
    },
    {
        "get_ref_w_low_id_tag",
        Reference_get_ref_w_low_id_tag
    },
    {
        "get_ref_w_low_id_tag_after_add",
        Reference_get_ref_w_low_id_tag_after_add
    },
    {
        "get_nonexisting",
        Reference_get_nonexisting
    },
    {
        "aba_table",
        Reference_aba_table
    },
    {
        "recycled_table",
        Reference_recycled_table
    },
    {
        "recycled_table_twice",
        Reference_recycled_table_twice
    },
    {
        "ref_after_shrink",
        Reference_ref_after_shrink
    },
    {
        "ref_after_shrink_2",
        Reference_ref_after_shrink_2
    },
    {
        "ref_after_shrink_w_freed_pages",
        Reference_ref_after_shrink_w_freed_pages
    },
    {
        "ref_from_ptr",
        Reference_ref_from_ptr
    },
    {
        "ref_from_ptr_after_add",
        Reference_ref_from_ptr_after_add
    },
    {
        "ref_from_ptr_after_delete",
        Reference_ref_from_ptr_after_delete
    },
    {
        "ref_from_ptr_inherited",
        Reference_ref_from_ptr_inherited
    },
    {
        "ref_from_ptr_invalid_ptr",
        Reference_ref_from_ptr_invalid_ptr
    },
    {
        "ref_modified",
        Reference_ref_modified
    },
    {
        "ref_modified_w_on_set_hook",
        Reference_ref_modified_w_on_set_hook
    },
    {
        "ref_modified_after_add",
        Reference_ref_modified_after_add
    },
    {
        "ref_modified_before_update",
        Reference_ref_modified_before_update
    },
    {
        "ref_modified_deferred",
        Reference_ref_modified_deferred
    },
    {
        "ref_modified_staged",
        Reference_ref_modified_staged
    },
    {
        "ref_modified_change_detection",
        Reference_ref_modified_change_detection
    },
    {
        "ref_modified_sparse",
        Reference_ref_modified_sparse
    },
    {
        "ref_modified_after_remove",
        Reference_ref_modified_after_remove
    },
    {
        "get_ref_after_remove_all_from_kept_table",
        Reference_get_ref_after_remove_all_from_kept_table
    },
    {
        "ref_get_const",
        Reference_ref_get_const
    },
    {
        "ref_get_const_after_add",
        Reference_ref_get_const_after_add
    },
    {
        "ref_get_const_does_not_update",
        Reference_ref_get_const_does_not_update
    },
    {
        "ref_get_const_after_remove_component",
        Reference_ref_get_const_after_remove_component
    },
    {
        "ref_get_after_many_table_changes",
        Reference_ref_get_after_many_table_changes
    },
    {
        "get_ref_after_delete_in_other_range",
        Reference_get_ref_after_delete_in_other_range
    },
    {
        "get_ref_after_remove_dont_fragment_component",
        Reference_get_ref_after_remove_dont_fragment_component
    }
};

bake_test_case Delete_testcases[] = {
    {
        "delete_1",
        Delete_delete_1
    },
    {
        "delete_1_again",
        Delete_delete_1_again
    },
    {
        "delete_recycled_tag_again",
        Delete_delete_recycled_tag_again
    },
    {
        "delete_empty",
        Delete_delete_empty
    },
    {
        "delete_nonexist",
        Delete_delete_nonexist
    },
    {
        "delete_1st_of_3",
        Delete_delete_1st_of_3
    },
    {
        "delete_2nd_of_3",
        Delete_delete_2nd_of_3
    },
    {
        "delete_3rd_of_3",
        Delete_delete_3rd_of_3
    },
    {
        "delete_2_of_3",
        Delete_delete_2_of_3
    },
    {
        "delete_3_of_3",
        Delete_delete_3_of_3
    },
    {
        "delete_w_on_remove",
        Delete_delete_w_on_remove
    },
    {
        "clear_1_component",
        Delete_clear_1_component
    },
    {
        "clear_2_components",
        Delete_clear_2_components
    },
    {
        "alive_after_delete",
        Delete_alive_after_delete
    },
    {
        "alive_after_clear",
        Delete_alive_after_clear
    },
    {
        "alive_after_staged_delete",
        Delete_alive_after_staged_delete
    },
    {
        "alive_while_staged",
        Delete_alive_while_staged
    },
    {
        "alive_while_staged_w_delete",
        Delete_alive_while_staged_w_delete
    },
    {
        "alive_while_staged_w_delete_recycled_id",
        Delete_alive_while_staged_w_delete_recycled_id
    },
    {
        "alive_after_recycle",
        Delete_alive_after_recycle
    },
    {
        "delete_recycled",
        Delete_delete_recycled
    },
    {
        "get_alive_for_alive",
        Delete_get_alive_for_alive
    },
    {
        "get_alive_for_recycled",
        Delete_get_alive_for_recycled
    },
    {
        "get_alive_for_not_alive",
        Delete_get_alive_for_not_alive
    },
    {
        "get_alive_w_generation_for_recycled_alive",
        Delete_get_alive_w_generation_for_recycled_alive
    },
    {
        "get_alive_w_generation_for_recycled_not_alive",
        Delete_get_alive_w_generation_for_recycled_not_alive
    },
    {
        "get_alive_for_0",
        Delete_get_alive_for_0
    },
    {
        "get_alive_for_nonexistent",
        Delete_get_alive_for_nonexistent
    },
    {
        "move_w_dtor_move",
        Delete_move_w_dtor_move
    },
    {
        "move_w_dtor_no_move",
        Delete_move_w_dtor_no_move
    },
    {
        "move_w_no_dtor_move",
        Delete_move_w_no_dtor_move
    },
    {
        "wrap_generation_count",
        Delete_wrap_generation_count
    },
    {
        "no_wrap_generation_count_after_16_bits",
        Delete_no_wrap_generation_count_after_16_bits
    },
    {
        "delete_w_on_remove_removing_other",
        Delete_delete_w_on_remove_removing_other
    },
    {
        "delete_w_on_remove_removing_other_w_stage",
        Delete_delete_w_on_remove_removing_other_w_stage
    },
    {
        "clear_w_on_remove_removing_other",
        Delete_clear_w_on_remove_removing_other
    },
    {
        "clear_w_on_remove_removing_other_w_stage",
        Delete_clear_w_on_remove_removing_other_w_stage
    },
    {
        "delete_w_on_remove_hook_removing_other",
        Delete_delete_w_on_remove_hook_removing_other
    },
    {
        "delete_w_on_remove_hook_removing_other_w_stage",
        Delete_delete_w_on_remove_hook_removing_other_w_stage
    },
    {
        "validate_delete_builtin",
        Delete_validate_delete_builtin
    },
    {
        "validate_delete_flecs_core",
        Delete_validate_delete_flecs_core
    }
};

bake_test_case OnDelete_testcases[] = {
    {
        "flags",
        OnDelete_flags
    },
    {
        "id_default",
        OnDelete_id_default
    },
    {
        "id_remove",
        OnDelete_id_remove
    },
    {
        "id_delete",
        OnDelete_id_delete
    },
    {
        "relation_default",
        OnDelete_relation_default
    },
    {
        "relation_remove",
        OnDelete_relation_remove
    },
    {
        "relation_delete",
        OnDelete_relation_delete
    },
    {
        "object_default",
        OnDelete_object_default
    },
    {
        "object_remove",
        OnDelete_object_remove
    },
    {
        "object_delete",
        OnDelete_object_delete
    },
    {
        "id_throw",
        OnDelete_id_throw
    },
    {
        "relation_throw",
        OnDelete_relation_throw
    },
    {
        "object_throw",
        OnDelete_object_throw
    },
    {
        "object_mixed",
        OnDelete_object_mixed
    },
    {
        "id_remove_no_instances",
        OnDelete_id_remove_no_instances
    },
    {
        "id_delete_no_instances",
        OnDelete_id_delete_no_instances
    },
    {
        "id_throw_no_instances",
        OnDelete_id_throw_no_instances
    },
    {
        "cyclic_self",
        OnDelete_cyclic_self
    },
    {
        "nonempty_cyclic_self",
        OnDelete_nonempty_cyclic_self
    },
    {
        "cyclic_id_default",
        OnDelete_cyclic_id_default
    },
    {
        "cyclic_id_remove",
        OnDelete_cyclic_id_remove
    },
    {
        "cyclic_id_remove_both",
        OnDelete_cyclic_id_remove_both
    },
    {
        "cyclic_id_delete",
        OnDelete_cyclic_id_delete
    },
    {
        "cyclic_id_delete_both",
        OnDelete_cyclic_id_delete_both
    },
    {
        "cyclic_relation_remove",
        OnDelete_cyclic_relation_remove
    },
    {
        "cyclic_relation_remove_both",
        OnDelete_cyclic_relation_remove_both
    },
    {
        "cyclic_relation_delete",
        OnDelete_cyclic_relation_delete
    },
    {
        "cyclic_relation_delete_both",
        OnDelete_cyclic_relation_delete_both
    },
    {
        "cyclic_object_default",
        OnDelete_cyclic_object_default
    },
    {
        "cyclic_object_remove",
        OnDelete_cyclic_object_remove
    },
    {
        "cyclic_object_delete",
        OnDelete_cyclic_object_delete
    },
    {
        "cyclic_overlapping_table",
        OnDelete_cyclic_overlapping_table
    },
    {
        "cyclic_overlapping_new_tables",
        OnDelete_cyclic_overlapping_new_tables
    },
    {
        "cyclic_object_mixed",
        OnDelete_cyclic_object_mixed
    },
    {
        "cyclic_storage_table",
        OnDelete_cyclic_storage_table
    },
    {
        "cyclic_storage_table_2",
        OnDelete_cyclic_storage_table_2
    },
    {
        "cyclic_set_empty",
        OnDelete_cyclic_set_empty
    },
    {
        "2_acyclic_relations_w_cycle",
        OnDelete_2_acyclic_relations_w_cycle
    },
    {
        "remove_2_comps",
        OnDelete_remove_2_comps
    },
    {
        "remove_2_comps_to_existing_table",
        OnDelete_remove_2_comps_to_existing_table
    },
    {
        "delete_recursive",
        OnDelete_delete_recursive
    },
    {
        "component_throw",
        OnDelete_component_throw
    },
    {
        "remove_2_relations",
        OnDelete_remove_2_relations
    },
    {
        "remove_object_w_2_relations",
        OnDelete_remove_object_w_2_relations
    },
    {
        "remove_object_w_5_relations",
        OnDelete_remove_object_w_5_relations
    },
    {
        "remove_object_w_50_relations",
        OnDelete_remove_object_w_50_relations
    },
    {
        "remove_object_w_50_relations_3_tables",
        OnDelete_remove_object_w_50_relations_3_tables
    },
    {
        "remove_object_w_3_relations_interleaved",
        OnDelete_remove_object_w_3_relations_interleaved
    },
    {
        "remove_id_from_2_tables",
        OnDelete_remove_id_from_2_tables
    },
    {
        "remove_relation_from_2_tables",
        OnDelete_remove_relation_from_2_tables
    },
    {
        "remove_object_from_2_tables",
        OnDelete_remove_object_from_2_tables
    },
    {
        "remove_id_and_relation",
        OnDelete_remove_id_and_relation
    },
    {
        "remove_id_and_relation_from_2_tables",
        OnDelete_remove_id_and_relation_from_2_tables
    },
    {
        "stresstest_many_objects",
        OnDelete_stresstest_many_objects
    },
    {
        "stresstest_many_relations",
        OnDelete_stresstest_many_relations
    },
    {
        "stresstest_many_objects_on_delete",
        OnDelete_stresstest_many_objects_on_delete
    },
    {
        "stresstest_many_relations_on_delete",
        OnDelete_stresstest_many_relations_on_delete
    },
    {
        "empty_table_w_on_remove",
        OnDelete_empty_table_w_on_remove
    },
    {
        "delete_table_in_on_remove_during_fini",
        OnDelete_delete_table_in_on_remove_during_fini
    },
    {
        "delete_other_in_on_remove_during_fini",
        OnDelete_delete_other_in_on_remove_during_fini
    },
    {
        "remove_id_w_role",
        OnDelete_remove_id_w_role
    },
    {
        "remove_rel_w_override_pair",
        OnDelete_remove_rel_w_override_pair
    },
    {
        "remove_obj_w_override_pair",
        OnDelete_remove_obj_w_override_pair
    },
    {
        "remove_rel_w_override_pair_after_on_delete_target",
        OnDelete_remove_rel_w_override_pair_after_on_delete_target
    },
    {
        "remove_rel_w_override_pair_2_ids",
        OnDelete_remove_rel_w_override_pair_2_ids
    },
    {
        "remove_obj_w_override_pair_2_ids",
        OnDelete_remove_obj_w_override_pair_2_ids
    },
    {
        "remove_obj_w_override_pair_3_ids",
        OnDelete_remove_obj_w_override_pair_3_ids
    },
    {
        "remove_mixed_w_override_pair_3_ids",
        OnDelete_remove_mixed_w_override_pair_3_ids
    },
    {
        "merge_pair_component",
        OnDelete_merge_pair_component
    },
    {
        "delete_with_tag",
        OnDelete_delete_with_tag
    },
    {
        "delete_with_component",
        OnDelete_delete_with_component
    },
    {
        "delete_with_pair",
        OnDelete_delete_with_pair
    },
    {
        "delete_with_object_wildcard",
        OnDelete_delete_with_object_wildcard
    },
    {
        "delete_with_relation_wildcard",
        OnDelete_delete_with_relation_wildcard
    },
    {
        "delete_with_component_after_delete_cyclic_self",
        OnDelete_delete_with_component_after_delete_cyclic_self
    },
    {
        "delete_with_component_after_delete_cyclic",
        OnDelete_delete_with_component_after_delete_cyclic
    },
    {
        "delete_with_component_after_delete_cyclic_w_alive_moved",
        OnDelete_delete_with_component_after_delete_cyclic_w_alive_moved
    },
    {
        "delete_all_with_entity",
        OnDelete_delete_all_with_entity
    },
    {
        "remove_childof_entity",
        OnDelete_remove_childof_entity
    },
    {
        "remove_childof_wildcard",
        OnDelete_remove_childof_wildcard
    },
    {
        "delete_child_of_delete_with",
        OnDelete_delete_child_of_delete_with
    },
    {
        "deep_clean_64",
        OnDelete_deep_clean_64
    },
    {
        "deep_clean_256",
        OnDelete_deep_clean_256
    },
    {
        "id_w_disabled",
        OnDelete_id_w_disabled
    },
    {
        "id_to_no_disabled",
        OnDelete_id_to_no_disabled
    },
    {
        "remove_on_delete_action",
        OnDelete_remove_on_delete_action
    },
    {
        "delete_with_w_relation",
        OnDelete_delete_with_w_relation
    },
    {
        "delete_self_in_on_remove",
        OnDelete_delete_self_in_on_remove
    },
    {
        "delete_nested_in_on_remove",
        OnDelete_delete_nested_in_on_remove
    },
    {
        "add_deleted_in_on_remove",
        OnDelete_add_deleted_in_on_remove
    },
    {
        "delete_tree_w_query",
        OnDelete_delete_tree_w_query
    },
    {
        "fini_cleanup_order",
        OnDelete_fini_cleanup_order
    },
    {
        "fini_cleanup_order_root_id_w_trait",
        OnDelete_fini_cleanup_order_root_id_w_trait
    },
    {
        "fini_cleanup_order_entity_after_singleton",
        OnDelete_fini_cleanup_order_entity_after_singleton
    },
    {
        "fini_cleanup_order_entity_after_component",
        OnDelete_fini_cleanup_order_entity_after_component
    },
    {
        "fini_cleanup_order_empty_entity_after_component",
        OnDelete_fini_cleanup_order_empty_entity_after_component
    },
    {
        "on_delete_parent_w_in_use_id_w_remove",
        OnDelete_on_delete_parent_w_in_use_id_w_remove
    },
    {
        "on_delete_parent_w_in_use_id_w_delete",
        OnDelete_on_delete_parent_w_in_use_id_w_delete
    },
    {
        "create_after_delete_with",
        OnDelete_create_after_delete_with
    },
    {
        "delete_with_inherited_tag",
        OnDelete_delete_with_inherited_tag
    },
    {
        "delete_with_inherited_tag_w_query",
        OnDelete_delete_with_inherited_tag_w_query
    },
    {
        "delete_with_inherited_tag_w_observer",
        OnDelete_delete_with_inherited_tag_w_observer
    },
    {
        "delete_symmetric_relation",
        OnDelete_delete_symmetric_relation
    },
    {
        "delete_observed_symmetric_relation",
        OnDelete_delete_observed_symmetric_relation
    },
    {
        "nested_delete_with",
        OnDelete_nested_delete_with
    },
    {
        "deferred_delete_with_after_create_named",
        OnDelete_deferred_delete_with_after_create_named
    },
    {
        "deferred_delete_with_childof_after_create_named",
        OnDelete_deferred_delete_with_childof_after_create_named
    },
    {
        "match_marked_for_deletion",
        OnDelete_match_marked_for_deletion
    },
    {
        "delete_w_low_rel_mixed_cleanup",
        OnDelete_delete_w_low_rel_mixed_cleanup
    },
    {
        "delete_w_low_rel_mixed_cleanup_interleaved_ids",
        OnDelete_delete_w_low_rel_mixed_cleanup_interleaved_ids
    },
    {
        "fini_query_w_singleton_in_scope_no_module",
        OnDelete_fini_query_w_singleton_in_scope_no_module
    },
    {
        "fini_query_w_singleton_in_module",
        OnDelete_fini_query_w_singleton_in_module
    },
    {
        "fini_observer_w_relationship_in_scope",
        OnDelete_fini_observer_w_relationship_in_scope
    },
    {
        "add_on_delete_from_prefab",
        OnDelete_add_on_delete_from_prefab
    },
    {
        "add_on_delete_from_disabled",
        OnDelete_add_on_delete_from_disabled
    },
    {
        "delete_on_delete_from_prefab",
        OnDelete_delete_on_delete_from_prefab
    },
    {
        "delete_on_delete_from_disabled",
        OnDelete_delete_on_delete_from_disabled
    },
    {
        "delete_all_w_component_cycle",
        OnDelete_delete_all_w_component_cycle
    },
    {
        "remove_all_1",
        OnDelete_remove_all_1
    },
    {
        "remove_all_2",
        OnDelete_remove_all_2
    },
    {
        "remove_all_3",
        OnDelete_remove_all_3
    },
    {
        "delete_with_1",
        OnDelete_delete_with_1
    },
    {
        "delete_with_2",
        OnDelete_delete_with_2
    },
    {
        "delete_with_3",
        OnDelete_delete_with_3
    },
    {
        "empty_after_remove",
        OnDelete_empty_after_remove
    },
    {
        "remove_target_no_intermediate_table",
        OnDelete_remove_target_no_intermediate_table
    },
    {
        "remove_target_no_intermediate_table_3_pairs",
        OnDelete_remove_target_no_intermediate_table_3_pairs
    },
    {
        "delete_parent_w_isa_base_that_inherits_from_disabled_child",
        OnDelete_delete_parent_w_isa_base_that_inherits_from_disabled_child
    },
    {
        "delete_with_w_on_remove_removing_other",
        OnDelete_delete_with_w_on_remove_removing_other
    },
    {
        "delete_with_w_on_remove_removing_other_w_stage",
        OnDelete_delete_with_w_on_remove_removing_other_w_stage
    },
    {
        "remove_all_w_on_remove_removing_other",
        OnDelete_remove_all_w_on_remove_removing_other
    },
    {
        "remove_all_w_on_remove_removing_other_w_stage",
        OnDelete_remove_all_w_on_remove_removing_other_w_stage
    },
    {
        "delete_parent_w_on_remove_removing_other_from_child",
        OnDelete_delete_parent_w_on_remove_removing_other_from_child
    },
    {
        "delete_parent_w_on_remove_removing_other_from_child_w_stage",
        OnDelete_delete_parent_w_on_remove_removing_other_from_child_w_stage
    },
    {
        "delete_rel_w_dont_fragment_component_tgt",
        OnDelete_delete_rel_w_dont_fragment_component_tgt
    },
    {
        "dont_fragment_delete_target_w_child",
        OnDelete_dont_fragment_delete_target_w_child
    },
    {
        "delete_builtin_childof",
        OnDelete_delete_builtin_childof
    },
    {
        "delete_builtin_any",
        OnDelete_delete_builtin_any
    },
    {
        "delete_target_w_cached_up_query",
        OnDelete_delete_target_w_cached_up_query
    },
    {
        "delete_with_panic_component_and_user",
        OnDelete_delete_with_panic_component_and_user
    },
    {
        "delete_with_panic_target_and_user",
        OnDelete_delete_with_panic_target_and_user
    },
    {
        "delete_query_entity_w_self_as_term",
        OnDelete_delete_query_entity_w_self_as_term
    },
    {
        "delete_parent_of_query_entity_w_self_as_term",
        OnDelete_delete_parent_of_query_entity_w_self_as_term
    },
    {
        "delete_recycled_parent_after_new_w_parent_in_on_remove",
        OnDelete_delete_recycled_parent_after_new_w_parent_in_on_remove
    }
};

bake_test_case Set_testcases[] = {
    {
        "set_type_kind_wo_kind_component_from_script",
        Set_set_type_kind_wo_kind_component_from_script
    },
    {
        "set_empty",
        Set_set_empty
    },
    {
        "set_nonempty",
        Set_set_nonempty
    },
    {
        "set_non_empty_override",
        Set_set_non_empty_override
    },
    {
        "set_again",
        Set_set_again
    },
    {
        "set_2",
        Set_set_2
    },
    {
        "add_set",
        Set_add_set
    },
    {
        "set_add",
        Set_set_add
    },
    {
        "set_add_other",
        Set_set_add_other
    },
    {
        "set_remove",
        Set_set_remove
    },
    {
        "set_remove_other",
        Set_set_remove_other
    },
    {
        "set_remove_twice",
        Set_set_remove_twice
    },
    {
        "set_and_new",
        Set_set_and_new
    },
    {
        "set_null",
        Set_set_null
    },
    {
        "ensure_new",
        Set_ensure_new
    },
    {
        "ensure_existing",
        Set_ensure_existing
    },
    {
        "ensure_tag_new",
        Set_ensure_tag_new
    },
    {
        "ensure_tag_existing",
        Set_ensure_tag_existing
    },
    {
        "ensure_tag_new_w_comp",
        Set_ensure_tag_new_w_comp
    },
    {
        "ensure_tag_existing_w_comp",
        Set_ensure_tag_existing_w_comp
    },
    {
        "ensure_tag_new_w_pair",
        Set_ensure_tag_new_w_pair
    },
    {
        "ensure_tag_existing_w_pair",
        Set_ensure_tag_existing_w_pair
    },
    {
        "get_mut_not_existing",
        Set_get_mut_not_existing
    },
    {
        "get_mut_existing",
        Set_get_mut_existing
    },
    {
        "get_mut_tag",
        Set_get_mut_tag
    },
    {
        "get_mut_pair",
        Set_get_mut_pair
    },
    {
        "get_mut_pair_second",
        Set_get_mut_pair_second
    },
    {
        "modified_w_on_set",
        Set_modified_w_on_set
    },
    {
        "modified_no_component",
        Set_modified_no_component
    },
    {
        "modified_tag",
        Set_modified_tag
    },
    {
        "modified_pair_tag",
        Set_modified_pair_tag
    },
    {
        "ensure_w_add_in_on_add",
        Set_ensure_w_add_in_on_add
    },
    {
        "ensure_w_remove_in_on_add",
        Set_ensure_w_remove_in_on_add
    },
    {
        "ensure_w_realloc_in_on_add",
        Set_ensure_w_realloc_in_on_add
    },
    {
        "emplace",
        Set_emplace
    },
    {
        "emplace_2",
        Set_emplace_2
    },
    {
        "emplace_existing",
        Set_emplace_existing
    },
    {
        "emplace_w_move",
        Set_emplace_w_move
    },
    {
        "emplace_w_observer_w_add",
        Set_emplace_w_observer_w_add
    },
    {
        "emplace_existing_w_check",
        Set_emplace_existing_w_check
    },
    {
        "emplace_pair",
        Set_emplace_pair
    },
    {
        "set_w_on_add_adding_other",
        Set_set_w_on_add_adding_other
    },
    {
        "set_w_on_add_adding_other_w_stage",
        Set_set_w_on_add_adding_other_w_stage
    },
    {
        "set_id_w_wrong_size",
        Set_set_id_w_wrong_size
    },
    {
        "ensure_w_size_0",
        Set_ensure_w_size_0
    },
    {
        "ensure_w_size_0_deferred",
        Set_ensure_w_size_0_deferred
    }
};

bake_test_case Lookup_testcases[] = {
    {
        "lookup",
        Lookup_lookup
    },
    {
        "lookup_component",
        Lookup_lookup_component
    },
    {
        "lookup_not_found",
        Lookup_lookup_not_found
    },
    {
        "lookup_child",
        Lookup_lookup_child
    },
    {
        "lookup_w_null_name",
        Lookup_lookup_w_null_name
    },
    {
        "lookup_after_name_reset",
        Lookup_lookup_after_name_reset
    },
    {
        "get_name",
        Lookup_get_name
    },
    {
        "get_name_no_name",
        Lookup_get_name_no_name
    },
    {
        "get_name_from_empty",
        Lookup_get_name_from_empty
    },
    {
        "lookup_by_id",
        Lookup_lookup_by_id
    },
    {
        "lookup_path_anonymous_parent",
        Lookup_lookup_path_anonymous_parent
    },
    {
        "lookup_path_0_parent",
        Lookup_lookup_path_0_parent
    },
    {
        "lookup_path_0_parent_w_scope",
        Lookup_lookup_path_0_parent_w_scope
    },
    {
        "lookup_path_name_id",
        Lookup_lookup_path_name_id
    },
    {
        "lookup_path_name_id_not_in_parent",
        Lookup_lookup_path_name_id_not_in_parent
    },
    {
        "lookup_path_name_name_id",
        Lookup_lookup_path_name_name_id
    },
    {
        "lookup_path_name_name_id_not_in_parent",
        Lookup_lookup_path_name_name_id_not_in_parent
    },
    {
        "lookup_path_name_id_name",
        Lookup_lookup_path_name_id_name
    },
    {
        "lookup_path_name_id_name_not_in_parent",
        Lookup_lookup_path_name_id_name_not_in_parent
    },
    {
        "lookup_path_id_name_name",
        Lookup_lookup_path_id_name_name
    },
    {
        "lookup_path_id_name_name_not_alive",
        Lookup_lookup_path_id_name_name_not_alive
    },
    {
        "lookup_path_name_id_recycled",
        Lookup_lookup_path_name_id_recycled
    },
    {
        "lookup_path_name_name_id_recycled",
        Lookup_lookup_path_name_name_id_recycled
    },
    {
        "lookup_path_name_id_name_recycled",
        Lookup_lookup_path_name_id_name_recycled
    },
    {
        "lookup_path_id_name_name_recycled",
        Lookup_lookup_path_id_name_name_recycled
    },
    {
        "lookup_recycled_by_id",
        Lookup_lookup_recycled_by_id
    },
    {
        "lookup_symbol_by_id",
        Lookup_lookup_symbol_by_id
    },
    {
        "lookup_name_w_digit",
        Lookup_lookup_name_w_digit
    },
    {
        "lookup_symbol_w_digit",
        Lookup_lookup_symbol_w_digit
    },
    {
        "lookup_path_w_digit",
        Lookup_lookup_path_w_digit
    },
    {
        "lookup_name_w_spaces",
        Lookup_lookup_name_w_spaces
    },
    {
        "lookup_path_w_spaces",
        Lookup_lookup_path_w_spaces
    },
    {
        "lookup_number",
        Lookup_lookup_number
    },
    {
        "lookup_number_path",
        Lookup_lookup_number_path
    },
    {
        "lookup_number_0",
        Lookup_lookup_number_0
    },
    {
        "set_name_of_existing",
        Lookup_set_name_of_existing
    },
    {
        "change_name_of_existing",
        Lookup_change_name_of_existing
    },
    {
        "lookup_alias",
        Lookup_lookup_alias
    },
    {
        "lookup_scoped_alias",
        Lookup_lookup_scoped_alias
    },
    {
        "define_duplicate_alias",
        Lookup_define_duplicate_alias
    },
    {
        "lookup_null",
        Lookup_lookup_null
    },
    {
        "lookup_symbol_null",
        Lookup_lookup_symbol_null
    },
    {
        "lookup_this",
        Lookup_lookup_this
    },
    {
        "lookup_wildcard",
        Lookup_lookup_wildcard
    },
    {
        "lookup_any",
        Lookup_lookup_any
    },
    {
        "lookup_variable",
        Lookup_lookup_variable
    },
    {
        "lookup_path_this",
        Lookup_lookup_path_this
    },
    {
        "lookup_path_wildcard",
        Lookup_lookup_path_wildcard
    },
    {
        "lookup_path_this_from_scope",
        Lookup_lookup_path_this_from_scope
    },
    {
        "lookup_path_wildcard_from_scope",
        Lookup_lookup_path_wildcard_from_scope
    },
    {
        "resolve_builtin_symbols",
        Lookup_resolve_builtin_symbols
    },
    {
        "lookup_from_scope_staged",
        Lookup_lookup_from_scope_staged
    },
    {
        "lookup_core",
        Lookup_lookup_core
    },
    {
        "lookup_core_from_stage",
        Lookup_lookup_core_from_stage
    },
    {
        "lookup_custom_search_path",
        Lookup_lookup_custom_search_path
    },
    {
        "lookup_custom_search_path_from_stage",
        Lookup_lookup_custom_search_path_from_stage
    },
    {
        "lookup_id_from_stage",
        Lookup_lookup_id_from_stage
    },
    {
        "lookup_custom_search_path_n_elems",
        Lookup_lookup_custom_search_path_n_elems
    },
    {
        "set_same_name",
        Lookup_set_same_name
    },
    {
        "set_same_name_after_reparenting",
        Lookup_set_same_name_after_reparenting
    },
    {
        "defer_set_name",
        Lookup_defer_set_name
    },
    {
        "defer_set_same_name",
        Lookup_defer_set_same_name
    },
    {
        "lookup_invalid_digit",
        Lookup_lookup_invalid_digit
    },
    {
        "lookup_child_invalid_digit",
        Lookup_lookup_child_invalid_digit
    },
    {
        "lookup_digit_from_wrong_scope",
        Lookup_lookup_digit_from_wrong_scope
    },
    {
        "lookup_core_entity_from_wrong_scope",
        Lookup_lookup_core_entity_from_wrong_scope
    },
    {
        "lookup_alias_w_number",
        Lookup_lookup_alias_w_number
    },
    {
        "lookup_symbol_path",
        Lookup_lookup_symbol_path
    },
    {
        "lookup_name_escaped_sep",
        Lookup_lookup_name_escaped_sep
    },
    {
        "lookup_path_escaped_sep",
        Lookup_lookup_path_escaped_sep
    },
    {
        "lookup_name_63_chars",
        Lookup_lookup_name_63_chars
    },
    {
        "lookup_name_64_chars",
        Lookup_lookup_name_64_chars
    },
    {
        "lookup_name_65_chars",
        Lookup_lookup_name_65_chars
    },
    {
        "lookup_path_63_chars",
        Lookup_lookup_path_63_chars
    },
    {
        "lookup_path_64_chars",
        Lookup_lookup_path_64_chars
    },
    {
        "lookup_path_65_chars",
        Lookup_lookup_path_65_chars
    },
    {
        "lookup_malformed",
        Lookup_lookup_malformed
    },
    {
        "set_duplicate_name",
        Lookup_set_duplicate_name
    },
    {
        "set_duplicate_name_in_scope",
        Lookup_set_duplicate_name_in_scope
    },
    {
        "set_duplicate_name_three_entities",
        Lookup_set_duplicate_name_three_entities
    },
    {
        "set_duplicate_name_then_delete_owner",
        Lookup_set_duplicate_name_then_delete_owner
    },
    {
        "set_duplicate_name_then_rename_owner",
        Lookup_set_duplicate_name_then_rename_owner
    },
    {
        "set_duplicate_name_then_rename_displaced",
        Lookup_set_duplicate_name_then_rename_displaced
    },
    {
        "set_duplicate_name_then_delete_displaced",
        Lookup_set_duplicate_name_then_delete_displaced
    },
    {
        "duplicate_names_different_scopes",
        Lookup_duplicate_names_different_scopes
    },
    {
        "set_duplicate_name_via_explicit_id",
        Lookup_set_duplicate_name_via_explicit_id
    },
    {
        "set_duplicate_name_then_reparent_owner",
        Lookup_set_duplicate_name_then_reparent_owner
    },
    {
        "set_duplicate_name_resets_to_self",
        Lookup_set_duplicate_name_resets_to_self
    },
    {
        "lookup_name_w_trailing_backslash",
        Lookup_lookup_name_w_trailing_backslash
    },
    {
        "lookup_id_w_trailing_name",
        Lookup_lookup_id_w_trailing_name
    },
    {
        "delete_entity_w_empty_name",
        Lookup_delete_entity_w_empty_name
    }
};

bake_test_case Singleton_testcases[] = {
    {
        "add_singleton",
        Singleton_add_singleton
    },
    {
        "remove_singleton",
        Singleton_remove_singleton
    },
    {
        "set_get_singleton",
        Singleton_set_get_singleton
    },
    {
        "get_mut_singleton",
        Singleton_get_mut_singleton
    },
    {
        "ensure_singleton",
        Singleton_ensure_singleton
    },
    {
        "emplace_singleton",
        Singleton_emplace_singleton
    },
    {
        "singleton_system",
        Singleton_singleton_system
    },
    {
        "trait_add_singleton_to_self",
        Singleton_trait_add_singleton_to_self
    },
    {
        "trait_add_singleton_pair_to_self",
        Singleton_trait_add_singleton_pair_to_self
    },
    {
        "trait_add_singleton_to_other",
        Singleton_trait_add_singleton_to_other
    },
    {
        "trait_add_singleton_pair_to_other",
        Singleton_trait_add_singleton_pair_to_other
    },
    {
        "add_trait_after_in_use",
        Singleton_add_trait_after_in_use
    },
    {
        "add_trait_after_pair_in_use",
        Singleton_add_trait_after_pair_in_use
    },
    {
        "has",
        Singleton_has
    },
    {
        "has_component",
        Singleton_has_component
    },
    {
        "add_pair",
        Singleton_add_pair
    },
    {
        "remove_pair",
        Singleton_remove_pair
    },
    {
        "add_pair_exclusive",
        Singleton_add_pair_exclusive
    },
    {
        "remove_pair_exclusive",
        Singleton_remove_pair_exclusive
    },
    {
        "set_get_pair",
        Singleton_set_get_pair
    },
    {
        "get_mut_pair",
        Singleton_get_mut_pair
    },
    {
        "ensure_pair",
        Singleton_ensure_pair
    },
    {
        "emplace_pair",
        Singleton_emplace_pair
    },
    {
        "modified_pair",
        Singleton_modified_pair
    }
};

bake_test_case Clone_testcases[] = {
    {
        "empty",
        Clone_empty
    },
    {
        "empty_w_value",
        Clone_empty_w_value
    },
    {
        "null",
        Clone_null
    },
    {
        "null_w_value",
        Clone_null_w_value
    },
    {
        "1_component",
        Clone_1_component
    },
    {
        "2_component",
        Clone_2_component
    },
    {
        "1_component_w_value",
        Clone_1_component_w_value
    },
    {
        "1_component_w_lifecycle",
        Clone_1_component_w_lifecycle
    },
    {
        "2_component_w_value",
        Clone_2_component_w_value
    },
    {
        "3_component",
        Clone_3_component
    },
    {
        "3_component_w_value",
        Clone_3_component_w_value
    },
    {
        "tag",
        Clone_tag
    },
    {
        "tag_w_value",
        Clone_tag_w_value
    },
    {
        "1_tag_1_component",
        Clone_1_tag_1_component
    },
    {
        "1_tag_1_component_w_value",
        Clone_1_tag_1_component_w_value
    },
    {
        "clone_w_name",
        Clone_clone_w_name
    },
    {
        "clone_component",
        Clone_clone_component
    },
    {
        "clone_component_w_value",
        Clone_clone_component_w_value
    },
    {
        "clone_component_w_entity",
        Clone_clone_component_w_entity
    },
    {
        "clone_component_w_entity_w_value",
        Clone_clone_component_w_entity_w_value
    },
    {
        "clone_after_delete_deferred",
        Clone_clone_after_delete_deferred
    },
    {
        "clone_pair_component_w_value_w_name",
        Clone_clone_pair_component_w_value_w_name
    },
    {
        "clone_w_value_dtor_no_copy",
        Clone_clone_w_value_dtor_no_copy
    },
    {
        "clone_w_value_sparse_dtor_no_copy",
        Clone_clone_w_value_sparse_dtor_no_copy
    },
    {
        "clone_w_value_dont_fragment_dtor_no_copy",
        Clone_clone_w_value_dont_fragment_dtor_no_copy
    },
    {
        "clone_dont_fragment_dtor_no_copy",
        Clone_clone_dont_fragment_dtor_no_copy
    },
    {
        "clone_w_value_w_add_in_on_set_observer",
        Clone_clone_w_value_w_add_in_on_set_observer
    },
    {
        "clone_w_value_w_remove_in_on_set_observer",
        Clone_clone_w_value_w_remove_in_on_set_observer
    },
    {
        "clone_w_value_w_delete_in_on_set_observer",
        Clone_clone_w_value_w_delete_in_on_set_observer
    },
    {
        "clone_w_value_w_get_other_in_on_set_observer",
        Clone_clone_w_value_w_get_other_in_on_set_observer
    }
};

bake_test_case ComponentLifecycle_testcases[] = {
    {
        "ctor_on_add",
        ComponentLifecycle_ctor_on_add
    },
    {
        "ctor_on_new",
        ComponentLifecycle_ctor_on_new
    },
    {
        "dtor_on_remove",
        ComponentLifecycle_dtor_on_remove
    },
    {
        "dtor_on_delete",
        ComponentLifecycle_dtor_on_delete
    },
    {
        "copy_on_set",
        ComponentLifecycle_copy_on_set
    },
    {
        "copy_on_override",
        ComponentLifecycle_copy_on_override
    },
    {
        "copy_on_clone",
        ComponentLifecycle_copy_on_clone
    },
    {
        "no_copy_on_move",
        ComponentLifecycle_no_copy_on_move
    },
    {
        "ctor_on_tag",
        ComponentLifecycle_ctor_on_tag
    },
    {
        "dtor_on_tag",
        ComponentLifecycle_dtor_on_tag
    },
    {
        "copy_on_tag",
        ComponentLifecycle_copy_on_tag
    },
    {
        "move_on_tag",
        ComponentLifecycle_move_on_tag
    },
    {
        "merge_to_different_table",
        ComponentLifecycle_merge_to_different_table
    },
    {
        "merge_to_new_table",
        ComponentLifecycle_merge_to_new_table
    },
    {
        "delete_in_stage",
        ComponentLifecycle_delete_in_stage
    },
    {
        "ctor_on_add_pair",
        ComponentLifecycle_ctor_on_add_pair
    },
    {
        "ctor_on_add_pair_tag",
        ComponentLifecycle_ctor_on_add_pair_tag
    },
    {
        "ctor_on_move_pair",
        ComponentLifecycle_ctor_on_move_pair
    },
    {
        "move_on_realloc",
        ComponentLifecycle_move_on_realloc
    },
    {
        "move_on_bulk_new",
        ComponentLifecycle_move_on_bulk_new
    },
    {
        "on_add_on_bulk_new",
        ComponentLifecycle_on_add_on_bulk_new
    },
    {
        "move_on_delete",
        ComponentLifecycle_move_on_delete
    },
    {
        "move_dtor_on_delete",
        ComponentLifecycle_move_dtor_on_delete
    },
    {
        "copy_on_override_pair",
        ComponentLifecycle_copy_on_override_pair
    },
    {
        "copy_on_override_pair_tag",
        ComponentLifecycle_copy_on_override_pair_tag
    },
    {
        "copy_on_set_pair",
        ComponentLifecycle_copy_on_set_pair
    },
    {
        "copy_on_set_pair_tag",
        ComponentLifecycle_copy_on_set_pair_tag
    },
    {
        "allow_lifecycle_overwrite_equal_callbacks",
        ComponentLifecycle_allow_lifecycle_overwrite_equal_callbacks
    },
    {
        "set_lifecycle_after_trigger",
        ComponentLifecycle_set_lifecycle_after_trigger
    },
    {
        "valid_entity_in_dtor_after_delete",
        ComponentLifecycle_valid_entity_in_dtor_after_delete
    },
    {
        "ctor_w_emplace",
        ComponentLifecycle_ctor_w_emplace
    },
    {
        "ctor_w_emplace_defer",
        ComponentLifecycle_ctor_w_emplace_defer
    },
    {
        "ctor_w_emplace_defer_use_move_ctor",
        ComponentLifecycle_ctor_w_emplace_defer_use_move_ctor
    },
    {
        "ctor_w_emplace_defer_twice",
        ComponentLifecycle_ctor_w_emplace_defer_twice
    },
    {
        "ctor_w_emplace_defer_existing",
        ComponentLifecycle_ctor_w_emplace_defer_existing
    },
    {
        "on_add_w_emplace",
        ComponentLifecycle_on_add_w_emplace
    },
    {
        "on_add_w_emplace_existing",
        ComponentLifecycle_on_add_w_emplace_existing
    },
    {
        "on_add_w_emplace_defer",
        ComponentLifecycle_on_add_w_emplace_defer
    },
    {
        "merge_async_stage_w_emplace",
        ComponentLifecycle_merge_async_stage_w_emplace
    },
    {
        "merge_async_stage_w_emplace_to_deferred_world",
        ComponentLifecycle_merge_async_stage_w_emplace_to_deferred_world
    },
    {
        "emplace_grow_w_existing_component",
        ComponentLifecycle_emplace_grow_w_existing_component
    },
    {
        "ctor_w_emplace_w_with",
        ComponentLifecycle_ctor_w_emplace_w_with
    },
    {
        "ctor_w_emplace_w_with_defer",
        ComponentLifecycle_ctor_w_emplace_w_with_defer
    },
    {
        "emplace_2_components_defer",
        ComponentLifecycle_emplace_2_components_defer
    },
    {
        "set_and_emplace_defer",
        ComponentLifecycle_set_and_emplace_defer
    },
    {
        "emplace_2_components_w_with_defer",
        ComponentLifecycle_emplace_2_components_w_with_defer
    },
    {
        "set_and_emplace_w_with_defer",
        ComponentLifecycle_set_and_emplace_w_with_defer
    },
    {
        "ctor_w_emplace_w_with_sparse",
        ComponentLifecycle_ctor_w_emplace_w_with_sparse
    },
    {
        "ctor_w_emplace_w_with_chain",
        ComponentLifecycle_ctor_w_emplace_w_with_chain
    },
    {
        "ctor_w_emplace_w_with_existing_component",
        ComponentLifecycle_ctor_w_emplace_w_with_existing_component
    },
    {
        "ctor_w_emplace_exclusive_pair",
        ComponentLifecycle_ctor_w_emplace_exclusive_pair
    },
    {
        "dtor_on_fini",
        ComponentLifecycle_dtor_on_fini
    },
    {
        "valid_type_in_dtor_on_fini",
        ComponentLifecycle_valid_type_in_dtor_on_fini
    },
    {
        "valid_other_type_of_entity_in_dtor_on_fini",
        ComponentLifecycle_valid_other_type_of_entity_in_dtor_on_fini
    },
    {
        "delete_in_dtor_other_type_on_fini",
        ComponentLifecycle_delete_in_dtor_other_type_on_fini
    },
    {
        "delete_in_dtor_other_type_on_delete_parent",
        ComponentLifecycle_delete_in_dtor_other_type_on_delete_parent
    },
    {
        "delete_in_dtor_other_type_on_delete",
        ComponentLifecycle_delete_in_dtor_other_type_on_delete
    },
    {
        "delete_self_in_dtor_on_delete",
        ComponentLifecycle_delete_self_in_dtor_on_delete
    },
    {
        "on_set_after_set",
        ComponentLifecycle_on_set_after_set
    },
    {
        "on_add_after_new",
        ComponentLifecycle_on_add_after_new
    },
    {
        "on_add_after_add",
        ComponentLifecycle_on_add_after_add
    },
    {
        "on_add_after_set",
        ComponentLifecycle_on_add_after_set
    },
    {
        "on_remove_after_remove",
        ComponentLifecycle_on_remove_after_remove
    },
    {
        "on_remove_after_clear",
        ComponentLifecycle_on_remove_after_clear
    },
    {
        "on_remove_after_delete",
        ComponentLifecycle_on_remove_after_delete
    },
    {
        "on_remove_after_remove_all",
        ComponentLifecycle_on_remove_after_remove_all
    },
    {
        "free_component_new_id_while_fini",
        ComponentLifecycle_free_component_new_id_while_fini
    },
    {
        "dtor_component_new_id_while_fini",
        ComponentLifecycle_dtor_component_new_id_while_fini
    },
    {
        "free_component_new_pair_id_while_fini",
        ComponentLifecycle_free_component_new_pair_id_while_fini
    },
    {
        "dtor_component_new_pair_id_while_fini",
        ComponentLifecycle_dtor_component_new_pair_id_while_fini
    },
    {
        "free_component_new_obj_pair_id_while_fini",
        ComponentLifecycle_free_component_new_obj_pair_id_while_fini
    },
    {
        "dtor_component_new_obj_pair_id_while_fini",
        ComponentLifecycle_dtor_component_new_obj_pair_id_while_fini
    },
    {
        "ctor_move_dtor_after_resize",
        ComponentLifecycle_ctor_move_dtor_after_resize
    },
    {
        "ctx_free",
        ComponentLifecycle_ctx_free
    },
    {
        "binding_ctx_free",
        ComponentLifecycle_binding_ctx_free
    },
    {
        "lifecycle_ctx_free",
        ComponentLifecycle_lifecycle_ctx_free
    },
    {
        "ctx_free_after_delete_component",
        ComponentLifecycle_ctx_free_after_delete_component
    },
    {
        "binding_ctx_free_after_delete_component",
        ComponentLifecycle_binding_ctx_free_after_delete_component
    },
    {
        "lifecycle_ctx_free_after_delete_component",
        ComponentLifecycle_lifecycle_ctx_free_after_delete_component
    },
    {
        "on_add_ctx",
        ComponentLifecycle_on_add_ctx
    },
    {
        "on_remove_ctx",
        ComponentLifecycle_on_remove_ctx
    },
    {
        "on_set_ctx",
        ComponentLifecycle_on_set_ctx
    },
    {
        "on_add_w_existing_component",
        ComponentLifecycle_on_add_w_existing_component
    },
    {
        "on_remove_w_existing_component",
        ComponentLifecycle_on_remove_w_existing_component
    },
    {
        "component_init_set_hooks",
        ComponentLifecycle_component_init_set_hooks
    },
    {
        "component_init_name_from_type_info",
        ComponentLifecycle_component_init_name_from_type_info
    },
    {
        "component_init_scoped_name_from_type_info",
        ComponentLifecycle_component_init_scoped_name_from_type_info
    },
    {
        "component_init_w_recycled_id",
        ComponentLifecycle_component_init_w_recycled_id
    },
    {
        "component_init_w_recycled_non_component_id",
        ComponentLifecycle_component_init_w_recycled_non_component_id
    },
    {
        "on_add_after_ctor_w_add",
        ComponentLifecycle_on_add_after_ctor_w_add
    },
    {
        "on_add_after_ctor_w_add_to",
        ComponentLifecycle_on_add_after_ctor_w_add_to
    },
    {
        "with_before_hooks",
        ComponentLifecycle_with_before_hooks
    },
    {
        "with_component_on_add",
        ComponentLifecycle_with_component_on_add
    },
    {
        "with_recycled_target",
        ComponentLifecycle_with_recycled_target
    },
    {
        "move_ctor_on_move",
        ComponentLifecycle_move_ctor_on_move
    },
    {
        "ptr_to_self",
        ComponentLifecycle_ptr_to_self
    },
    {
        "ctor_move_dtor_from_move_ctor",
        ComponentLifecycle_ctor_move_dtor_from_move_ctor
    },
    {
        "on_add_hook_check_offset",
        ComponentLifecycle_on_add_hook_check_offset
    },
    {
        "on_remove_hook_check_offset",
        ComponentLifecycle_on_remove_hook_check_offset
    },
    {
        "on_set_hook_check_offset",
        ComponentLifecycle_on_set_hook_check_offset
    },
    {
        "on_set_hook_on_override",
        ComponentLifecycle_on_set_hook_on_override
    },
    {
        "on_set_hook_on_auto_override",
        ComponentLifecycle_on_set_hook_on_auto_override
    },
    {
        "on_set_hook_on_override_pair",
        ComponentLifecycle_on_set_hook_on_override_pair
    },
    {
        "batched_set_new_component_w_lifecycle",
        ComponentLifecycle_batched_set_new_component_w_lifecycle
    },
    {
        "batched_ensure_new_component_w_lifecycle",
        ComponentLifecycle_batched_ensure_new_component_w_lifecycle
    },
    {
        "on_nested_prefab_copy_test_invokes_copy_count",
        ComponentLifecycle_on_nested_prefab_copy_test_invokes_copy_count
    },
    {
        "no_move_no_move_ctor_with_move_dtor_with_ctor_move_dtor",
        ComponentLifecycle_no_move_no_move_ctor_with_move_dtor_with_ctor_move_dtor
    },
    {
        "new_w_table_ctor",
        ComponentLifecycle_new_w_table_ctor
    },
    {
        "new_w_table_on_add_hook",
        ComponentLifecycle_new_w_table_on_add_hook
    },
    {
        "count_in_on_add",
        ComponentLifecycle_count_in_on_add
    },
    {
        "count_in_on_remove",
        ComponentLifecycle_count_in_on_remove
    },
    {
        "illegal_ctor",
        ComponentLifecycle_illegal_ctor
    },
    {
        "illegal_dtor",
        ComponentLifecycle_illegal_dtor
    },
    {
        "illegal_move",
        ComponentLifecycle_illegal_move
    },
    {
        "illegal_copy",
        ComponentLifecycle_illegal_copy
    },
    {
        "illegal_move_ctor",
        ComponentLifecycle_illegal_move_ctor
    },
    {
        "illegal_move_and_ctor",
        ComponentLifecycle_illegal_move_and_ctor
    },
    {
        "illegal_copy_ctor",
        ComponentLifecycle_illegal_copy_ctor
    },
    {
        "illegal_copy_and_ctor",
        ComponentLifecycle_illegal_copy_and_ctor
    },
    {
        "illegal_ctor_w_ctor",
        ComponentLifecycle_illegal_ctor_w_ctor
    },
    {
        "illegal_dtor_w_dtor",
        ComponentLifecycle_illegal_dtor_w_dtor
    },
    {
        "illegal_move_w_move",
        ComponentLifecycle_illegal_move_w_move
    },
    {
        "illegal_copy_w_copy",
        ComponentLifecycle_illegal_copy_w_copy
    },
    {
        "illegal_move_ctor_w_move_ctor",
        ComponentLifecycle_illegal_move_ctor_w_move_ctor
    },
    {
        "illegal_copy_ctor_w_copy_ctor",
        ComponentLifecycle_illegal_copy_ctor_w_copy_ctor
    },
    {
        "illegal_move_ctor_w_ctor_and_move",
        ComponentLifecycle_illegal_move_ctor_w_ctor_and_move
    },
    {
        "illegal_copy_ctor_w_ctor_and_copy",
        ComponentLifecycle_illegal_copy_ctor_w_ctor_and_copy
    },
    {
        "ctor_flags",
        ComponentLifecycle_ctor_flags
    },
    {
        "dtor_flags",
        ComponentLifecycle_dtor_flags
    },
    {
        "move_flags",
        ComponentLifecycle_move_flags
    },
    {
        "copy_flags",
        ComponentLifecycle_copy_flags
    },
    {
        "ctor_move_dtor_flags",
        ComponentLifecycle_ctor_move_dtor_flags
    },
    {
        "move_dtor_flags",
        ComponentLifecycle_move_dtor_flags
    },
    {
        "cmp_flags",
        ComponentLifecycle_cmp_flags
    },
    {
        "equals_flags",
        ComponentLifecycle_equals_flags
    },
    {
        "cmp_wo_cmp_hook",
        ComponentLifecycle_cmp_wo_cmp_hook
    },
    {
        "equals_wo_equals_hook",
        ComponentLifecycle_equals_wo_equals_hook
    },
    {
        "on_replace_w_get_mut",
        ComponentLifecycle_on_replace_w_get_mut
    },
    {
        "on_replace_w_ensure",
        ComponentLifecycle_on_replace_w_ensure
    },
    {
        "on_replace_w_emplace",
        ComponentLifecycle_on_replace_w_emplace
    },
    {
        "on_replace_w_set",
        ComponentLifecycle_on_replace_w_set
    },
    {
        "on_replace_w_set_existing",
        ComponentLifecycle_on_replace_w_set_existing
    },
    {
        "on_replace_set_2_entities",
        ComponentLifecycle_on_replace_set_2_entities
    },
    {
        "copy_ctor_w_override",
        ComponentLifecycle_copy_ctor_w_override
    },
    {
        "copy_ctor_w_override_w_emplace",
        ComponentLifecycle_copy_ctor_w_override_w_emplace
    },
    {
        "copy_ctor_w_override_w_ensure",
        ComponentLifecycle_copy_ctor_w_override_w_ensure
    },
    {
        "shrink",
        ComponentLifecycle_shrink
    },
    {
        "dtor_after_add_exclusive_component",
        ComponentLifecycle_dtor_after_add_exclusive_component
    },
    {
        "dtor_after_add_exclusive_component_last",
        ComponentLifecycle_dtor_after_add_exclusive_component_last
    },
    {
        "has_in_on_add_hook_new",
        ComponentLifecycle_has_in_on_add_hook_new
    },
    {
        "has_in_on_add_hook_move",
        ComponentLifecycle_has_in_on_add_hook_move
    },
    {
        "get_in_on_add_hook_new",
        ComponentLifecycle_get_in_on_add_hook_new
    },
    {
        "get_in_on_add_hook_move",
        ComponentLifecycle_get_in_on_add_hook_move
    },
    {
        "get_name_in_on_add_hook_move",
        ComponentLifecycle_get_name_in_on_add_hook_move
    },
    {
        "change_ctor_hook_while_in_use",
        ComponentLifecycle_change_ctor_hook_while_in_use
    },
    {
        "change_multiple_hooks_while_in_use",
        ComponentLifecycle_change_multiple_hooks_while_in_use
    },
    {
        "change_on_set_hook_while_in_use",
        ComponentLifecycle_change_on_set_hook_while_in_use
    },
    {
        "change_hook_while_in_use_w_pair",
        ComponentLifecycle_change_hook_while_in_use_w_pair
    },
    {
        "add_hook_while_in_use",
        ComponentLifecycle_add_hook_while_in_use
    },
    {
        "add_on_set_hook_while_in_use",
        ComponentLifecycle_add_on_set_hook_while_in_use
    },
    {
        "value_move_ctor_invokes_move_ctor",
        ComponentLifecycle_value_move_ctor_invokes_move_ctor
    },
    {
        "on_validate_true_invokes_on_set",
        ComponentLifecycle_on_validate_true_invokes_on_set
    },
    {
        "on_validate_false_blocks_on_set",
        ComponentLifecycle_on_validate_false_blocks_on_set
    },
    {
        "on_validate_true_invokes_on_set_observer",
        ComponentLifecycle_on_validate_true_invokes_on_set_observer
    },
    {
        "on_validate_false_blocks_on_set_observer",
        ComponentLifecycle_on_validate_false_blocks_on_set_observer
    },
    {
        "on_validate_receives_value",
        ComponentLifecycle_on_validate_receives_value
    },
    {
        "on_validate_blocks_modified",
        ComponentLifecycle_on_validate_blocks_modified
    },
    {
        "on_validate_per_entity_in_bulk",
        ComponentLifecycle_on_validate_per_entity_in_bulk
    },
    {
        "on_validate_false_blocks_on_set_deferred",
        ComponentLifecycle_on_validate_false_blocks_on_set_deferred
    },
    {
        "on_validate_true_invokes_on_set_deferred",
        ComponentLifecycle_on_validate_true_invokes_on_set_deferred
    },
    {
        "fini_w_cached_query_in_component",
        ComponentLifecycle_fini_w_cached_query_in_component
    },
    {
        "fini_w_cached_query_in_component_on_entity",
        ComponentLifecycle_fini_w_cached_query_in_component_on_entity
    },
    {
        "fini_w_cached_query_in_component_on_remove_observer",
        ComponentLifecycle_fini_w_cached_query_in_component_on_remove_observer
    },
    {
        "fini_w_uncached_query_in_component",
        ComponentLifecycle_fini_w_uncached_query_in_component
    },
    {
        "delete_component_w_cached_query_in_component",
        ComponentLifecycle_delete_component_w_cached_query_in_component
    },
    {
        "locked_storage_on_add",
        ComponentLifecycle_locked_storage_on_add
    },
    {
        "locked_storage_on_set",
        ComponentLifecycle_locked_storage_on_set
    },
    {
        "locked_storage_on_remove",
        ComponentLifecycle_locked_storage_on_remove
    },
    {
        "locked_storage_on_replace",
        ComponentLifecycle_locked_storage_on_replace
    },
    {
        "locked_storage_ctor",
        ComponentLifecycle_locked_storage_ctor
    },
    {
        "locked_storage_dtor",
        ComponentLifecycle_locked_storage_dtor
    },
    {
        "locked_storage_copy",
        ComponentLifecycle_locked_storage_copy
    },
    {
        "locked_storage_move",
        ComponentLifecycle_locked_storage_move
    },
    {
        "locked_storage_copy_ctor",
        ComponentLifecycle_locked_storage_copy_ctor
    },
    {
        "locked_storage_move_ctor",
        ComponentLifecycle_locked_storage_move_ctor
    },
    {
        "locked_storage_ctor_move_dtor",
        ComponentLifecycle_locked_storage_ctor_move_dtor
    },
    {
        "locked_storage_move_dtor",
        ComponentLifecycle_locked_storage_move_dtor
    },
    {
        "delete_nonlast_w_ctor_move_dtor_no_move_ctor",
        ComponentLifecycle_delete_nonlast_w_ctor_move_dtor_no_move_ctor
    },
    {
        "delete_last_w_ctor_move_dtor_no_move_ctor",
        ComponentLifecycle_delete_last_w_ctor_move_dtor_no_move_ctor
    },
    {
        "delete_nonlast_w_ctor_move_dtor_no_move_ctor_deferred",
        ComponentLifecycle_delete_nonlast_w_ctor_move_dtor_no_move_ctor_deferred
    },
    {
        "remove_nonlast_w_ctor_move_dtor_no_move_ctor",
        ComponentLifecycle_remove_nonlast_w_ctor_move_dtor_no_move_ctor
    },
    {
        "remove_nonlast_w_ctor_move_dtor_no_move_ctor_interleaved",
        ComponentLifecycle_remove_nonlast_w_ctor_move_dtor_no_move_ctor_interleaved
    },
    {
        "remove_last_w_ctor_move_dtor_no_move_ctor",
        ComponentLifecycle_remove_last_w_ctor_move_dtor_no_move_ctor
    },
    {
        "remove_nonlast_w_ctor_move_dtor_no_move_ctor_deferred",
        ComponentLifecycle_remove_nonlast_w_ctor_move_dtor_no_move_ctor_deferred
    },
    {
        "add_nonlast_w_ctor_move_dtor_no_move_ctor",
        ComponentLifecycle_add_nonlast_w_ctor_move_dtor_no_move_ctor
    },
    {
        "delete_nonlast_dtor_only",
        ComponentLifecycle_delete_nonlast_dtor_only
    },
    {
        "remove_nonlast_dtor_only",
        ComponentLifecycle_remove_nonlast_dtor_only
    },
    {
        "remove_other_nonlast_dtor_only",
        ComponentLifecycle_remove_other_nonlast_dtor_only
    },
    {
        "add_nonlast_dtor_only",
        ComponentLifecycle_add_nonlast_dtor_only
    },
    {
        "set_size_of_component_in_use",
        ComponentLifecycle_set_size_of_component_in_use
    },
    {
        "set_alignment_of_component_in_use",
        ComponentLifecycle_set_alignment_of_component_in_use
    },
    {
        "set_size_of_relationship_in_use",
        ComponentLifecycle_set_size_of_relationship_in_use
    },
    {
        "set_size_of_component_w_hooks_after_use",
        ComponentLifecycle_set_size_of_component_w_hooks_after_use
    },
    {
        "set_size_of_component_not_in_use",
        ComponentLifecycle_set_size_of_component_not_in_use
    },
    {
        "set_same_size_of_component_in_use",
        ComponentLifecycle_set_same_size_of_component_in_use
    },
    {
        "validate_set_size_wo_alignment",
        ComponentLifecycle_validate_set_size_wo_alignment
    },
    {
        "delete_component_after_ctor",
        ComponentLifecycle_delete_component_after_ctor
    },
    {
        "reregister_deleted_component_after_ctor",
        ComponentLifecycle_reregister_deleted_component_after_ctor
    },
    {
        "reregister_component_deleted_while_in_use",
        ComponentLifecycle_reregister_component_deleted_while_in_use
    },
    {
        "reregister_deleted_component_after_enqueue",
        ComponentLifecycle_reregister_deleted_component_after_enqueue
    },
    {
        "set_size_of_tag_in_use_as_pair_target",
        ComponentLifecycle_set_size_of_tag_in_use_as_pair_target
    },
    {
        "validate_set_size_of_tag_in_use_as_pair_target",
        ComponentLifecycle_validate_set_size_of_tag_in_use_as_pair_target
    },
    {
        "validate_redefine_tag_in_use_as_pair_target",
        ComponentLifecycle_validate_redefine_tag_in_use_as_pair_target
    },
    {
        "validate_redefine_base_struct_in_use",
        ComponentLifecycle_validate_redefine_base_struct_in_use
    },
    {
        "add_hook_while_in_use_as_pair_target",
        ComponentLifecycle_add_hook_while_in_use_as_pair_target
    },
    {
        "on_add_dont_fragment_remove_from_other_entity",
        ComponentLifecycle_on_add_dont_fragment_remove_from_other_entity
    },
    {
        "on_add_dont_fragment_new_entity",
        ComponentLifecycle_on_add_dont_fragment_new_entity
    },
    {
        "on_remove_dont_fragment_new_entity",
        ComponentLifecycle_on_remove_dont_fragment_new_entity
    },
    {
        "on_add_hook_new_entity_from_empty_entity",
        ComponentLifecycle_on_add_hook_new_entity_from_empty_entity
    },
    {
        "on_set_hook_create_entities_in_table_w_on_set_observer",
        ComponentLifecycle_on_set_hook_create_entities_in_table_w_on_set_observer
    }
};

bake_test_case Pairs_testcases[] = {
    {
        "disable_toggle_component_and_toggle_pair",
        Pairs_disable_toggle_component_and_toggle_pair
    },
    {
        "type_w_one_pair",
        Pairs_type_w_one_pair
    },
    {
        "type_w_two_pairs",
        Pairs_type_w_two_pairs
    },
    {
        "add_pair",
        Pairs_add_pair
    },
    {
        "remove_pair",
        Pairs_remove_pair
    },
    {
        "add_tag_pair_for_tag",
        Pairs_add_tag_pair_for_tag
    },
    {
        "add_tag_pair_for_component",
        Pairs_add_tag_pair_for_component
    },
    {
        "query_2_pairs",
        Pairs_query_2_pairs
    },
    {
        "query_2_pairs_2_instances_per_type",
        Pairs_query_2_pairs_2_instances_per_type
    },
    {
        "query_pair_or_component",
        Pairs_query_pair_or_component
    },
    {
        "query_pair_or_pair",
        Pairs_query_pair_or_pair
    },
    {
        "query_not_pair",
        Pairs_query_not_pair
    },
    {
        "override_pair",
        Pairs_override_pair
    },
    {
        "override_tag_pair",
        Pairs_override_tag_pair
    },
    {
        "pair_w_component_query",
        Pairs_pair_w_component_query
    },
    {
        "on_add_pair",
        Pairs_on_add_pair
    },
    {
        "on_add_pair_tag",
        Pairs_on_add_pair_tag
    },
    {
        "on_remove_pair",
        Pairs_on_remove_pair
    },
    {
        "on_remove_pair_tag",
        Pairs_on_remove_pair_tag
    },
    {
        "on_remove_pair_on_delete",
        Pairs_on_remove_pair_on_delete
    },
    {
        "on_remove_pair_tag_on_delete",
        Pairs_on_remove_pair_tag_on_delete
    },
    {
        "get_typeid_w_recycled_rel",
        Pairs_get_typeid_w_recycled_rel
    },
    {
        "get_typeid_w_recycled_obj",
        Pairs_get_typeid_w_recycled_obj
    },
    {
        "id_str_w_recycled_rel",
        Pairs_id_str_w_recycled_rel
    },
    {
        "id_str_w_recycled_obj",
        Pairs_id_str_w_recycled_obj
    },
    {
        "set_object_w_zero_sized_rel_comp",
        Pairs_set_object_w_zero_sized_rel_comp
    },
    {
        "dsl_pair",
        Pairs_dsl_pair
    },
    {
        "dsl_pair_w_pred_wildcard",
        Pairs_dsl_pair_w_pred_wildcard
    },
    {
        "dsl_pair_w_obj_wildcard",
        Pairs_dsl_pair_w_obj_wildcard
    },
    {
        "dsl_pair_w_both_wildcard",
        Pairs_dsl_pair_w_both_wildcard
    },
    {
        "dsl_pair_w_explicit_subj_this",
        Pairs_dsl_pair_w_explicit_subj_this
    },
    {
        "dsl_pair_w_explicit_subj",
        Pairs_dsl_pair_w_explicit_subj
    },
    {
        "api_pair",
        Pairs_api_pair
    },
    {
        "api_pair_w_pred_wildcard",
        Pairs_api_pair_w_pred_wildcard
    },
    {
        "api_pair_w_obj_wildcard",
        Pairs_api_pair_w_obj_wildcard
    },
    {
        "api_pair_w_both_wildcard",
        Pairs_api_pair_w_both_wildcard
    },
    {
        "api_pair_w_explicit_subj_this",
        Pairs_api_pair_w_explicit_subj_this
    },
    {
        "api_pair_w_explicit_subj",
        Pairs_api_pair_w_explicit_subj
    },
    {
        "typeid_from_tag",
        Pairs_typeid_from_tag
    },
    {
        "typeid_from_component",
        Pairs_typeid_from_component
    },
    {
        "typeid_from_pair",
        Pairs_typeid_from_pair
    },
    {
        "typeid_from_pair_w_rel_type",
        Pairs_typeid_from_pair_w_rel_type
    },
    {
        "typeid_from_pair_w_obj_type",
        Pairs_typeid_from_pair_w_obj_type
    },
    {
        "typeid_from_pair_w_rel_obj_type",
        Pairs_typeid_from_pair_w_rel_obj_type
    },
    {
        "typeid_from_pair_w_rel_0_obj_type",
        Pairs_typeid_from_pair_w_rel_0_obj_type
    },
    {
        "typeid_from_pair_w_rel_obj_0_type",
        Pairs_typeid_from_pair_w_rel_obj_0_type
    },
    {
        "typeid_from_pair_w_rel_0_obj_0_type",
        Pairs_typeid_from_pair_w_rel_0_obj_0_type
    },
    {
        "typeid_from_pair_with_0_obj",
        Pairs_typeid_from_pair_with_0_obj
    },
    {
        "typeid_from_pair_w_override",
        Pairs_typeid_from_pair_w_override
    },
    {
        "typeid_from_pair_w_toggle",
        Pairs_typeid_from_pair_w_toggle
    },
    {
        "tag_pair_w_rel_comp",
        Pairs_tag_pair_w_rel_comp
    },
    {
        "tag_pair_w_obj_comp",
        Pairs_tag_pair_w_obj_comp
    },
    {
        "tag_pair_w_rel_obj_comp",
        Pairs_tag_pair_w_rel_obj_comp
    },
    {
        "get_tag_pair_w_rel_comp",
        Pairs_get_tag_pair_w_rel_comp
    },
    {
        "get_tag_pair_w_obj_comp",
        Pairs_get_tag_pair_w_obj_comp
    },
    {
        "get_tag_pair_w_rel_obj_comp",
        Pairs_get_tag_pair_w_rel_obj_comp
    },
    {
        "tag_pair_w_childof_w_comp",
        Pairs_tag_pair_w_childof_w_comp
    },
    {
        "tag_pair_w_isa_w_comp",
        Pairs_tag_pair_w_isa_w_comp
    },
    {
        "get_1_target",
        Pairs_get_1_target
    },
    {
        "get_1_target_not_found",
        Pairs_get_1_target_not_found
    },
    {
        "get_n_targets",
        Pairs_get_n_targets
    },
    {
        "get_target_from_base",
        Pairs_get_target_from_base
    },
    {
        "get_target_from_2nd_base",
        Pairs_get_target_from_2nd_base
    },
    {
        "get_target_from_base_w_pair_on_instance",
        Pairs_get_target_from_base_w_pair_on_instance
    },
    {
        "get_target_from_base_w_override_on_instance",
        Pairs_get_target_from_base_w_override_on_instance
    },
    {
        "get_childof_target_from_base",
        Pairs_get_childof_target_from_base
    },
    {
        "get_dontinherit_target_from_base",
        Pairs_get_dontinherit_target_from_base
    },
    {
        "get_target_for_id_from_self",
        Pairs_get_target_for_id_from_self
    },
    {
        "get_target_for_id_from_base",
        Pairs_get_target_for_id_from_base
    },
    {
        "get_target_for_id_from_nested_base",
        Pairs_get_target_for_id_from_nested_base
    },
    {
        "get_target_for_id_not_found",
        Pairs_get_target_for_id_not_found
    },
    {
        "get_target_for_wildcard_from_self",
        Pairs_get_target_for_wildcard_from_self
    },
    {
        "get_target_for_wildcard_from_base",
        Pairs_get_target_for_wildcard_from_base
    },
    {
        "get_target_for_wildcard_from_nested_base",
        Pairs_get_target_for_wildcard_from_nested_base
    },
    {
        "get_target_for_id_from_empty",
        Pairs_get_target_for_id_from_empty
    },
    {
        "get_target_for_id_from_empty_no_rel",
        Pairs_get_target_for_id_from_empty_no_rel
    },
    {
        "get_target_for_id_not_empty_not_found",
        Pairs_get_target_for_id_not_empty_not_found
    },
    {
        "get_target_for_id_from_stage",
        Pairs_get_target_for_id_from_stage
    },
    {
        "get_target_for_id_no_id",
        Pairs_get_target_for_id_no_id
    },
    {
        "get_parent",
        Pairs_get_parent
    },
    {
        "get_parent_from_root",
        Pairs_get_parent_from_root
    },
    {
        "ignore_childof_from_base",
        Pairs_ignore_childof_from_base
    },
    {
        "add_exclusive_relation_twice",
        Pairs_add_exclusive_relation_twice
    },
    {
        "add_same_exclusive_relation_twice",
        Pairs_add_same_exclusive_relation_twice
    },
    {
        "set_exclusive_relation_twice",
        Pairs_set_exclusive_relation_twice
    },
    {
        "add_exclusive_non_empty_table",
        Pairs_add_exclusive_non_empty_table
    },
    {
        "add_exclusive_non_empty_table_w_pairs",
        Pairs_add_exclusive_non_empty_table_w_pairs
    },
    {
        "add_pair_to_entity_w_exclusive_pair",
        Pairs_add_pair_to_entity_w_exclusive_pair
    },
    {
        "add_pair_to_entity_w_scope",
        Pairs_add_pair_to_entity_w_scope
    },
    {
        "add_existing_exclusive_pair_after_pair",
        Pairs_add_existing_exclusive_pair_after_pair
    },
    {
        "add_remove_exclusive_property",
        Pairs_add_remove_exclusive_property
    },
    {
        "add_symmetric_relation",
        Pairs_add_symmetric_relation
    },
    {
        "remove_symmetric_relation",
        Pairs_remove_symmetric_relation
    },
    {
        "delete_entity_w_symmetric_relation",
        Pairs_delete_entity_w_symmetric_relation
    },
    {
        "add_symmetric_exclusive_relation",
        Pairs_add_symmetric_exclusive_relation
    },
    {
        "add_symmetric_recycled_relation",
        Pairs_add_symmetric_recycled_relation
    },
    {
        "symmetric_w_childof",
        Pairs_symmetric_w_childof
    },
    {
        "with",
        Pairs_with
    },
    {
        "2_with",
        Pairs_2_with
    },
    {
        "nested_with",
        Pairs_nested_with
    },
    {
        "with_relation",
        Pairs_with_relation
    },
    {
        "2_with_relation",
        Pairs_2_with_relation
    },
    {
        "with_for_existing",
        Pairs_with_for_existing
    },
    {
        "nested_with_relation",
        Pairs_nested_with_relation
    },
    {
        "cyclic_with",
        Pairs_cyclic_with
    },
    {
        "cyclic_with_self",
        Pairs_cyclic_with_self
    },
    {
        "cyclic_with_3",
        Pairs_cyclic_with_3
    },
    {
        "cyclic_with_relation",
        Pairs_cyclic_with_relation
    },
    {
        "cyclic_with_component",
        Pairs_cyclic_with_component
    },
    {
        "cyclic_with_deferred",
        Pairs_cyclic_with_deferred
    },
    {
        "cyclic_with_w_dont_fragment",
        Pairs_cyclic_with_w_dont_fragment
    },
    {
        "65k_relations",
        Pairs_65k_relations
    },
    {
        "add_not_alive_relation",
        Pairs_add_not_alive_relation
    },
    {
        "remove_wildcard",
        Pairs_remove_wildcard
    },
    {
        "remove_relation_wildcard",
        Pairs_remove_relation_wildcard
    },
    {
        "remove_wildcard_all",
        Pairs_remove_wildcard_all
    },
    {
        "inherit_exclusive",
        Pairs_inherit_exclusive
    },
    {
        "dont_inherit",
        Pairs_dont_inherit
    },
    {
        "has_wildcard_w_pair",
        Pairs_has_wildcard_w_pair
    },
    {
        "has_pair_wildcard_w_tag",
        Pairs_has_pair_wildcard_w_tag
    },
    {
        "oneof_self",
        Pairs_oneof_self
    },
    {
        "oneof_other",
        Pairs_oneof_other
    },
    {
        "oneof_self_constraint_violated",
        Pairs_oneof_self_constraint_violated
    },
    {
        "oneof_other_constraint_violated",
        Pairs_oneof_other_constraint_violated
    },
    {
        "oneof_other_rel_parent_constraint_violated",
        Pairs_oneof_other_rel_parent_constraint_violated
    },
    {
        "set_w_recycled_rel",
        Pairs_set_w_recycled_rel
    },
    {
        "set_w_recycled_tgt",
        Pairs_set_w_recycled_tgt
    },
    {
        "force_relationship_on_component",
        Pairs_force_relationship_on_component
    },
    {
        "force_relationship_on_target",
        Pairs_force_relationship_on_target
    },
    {
        "force_relationship_on_target_trait",
        Pairs_force_relationship_on_target_trait
    },
    {
        "force_relationship_on_relationship",
        Pairs_force_relationship_on_relationship
    },
    {
        "force_target_on_component",
        Pairs_force_target_on_component
    },
    {
        "force_target_on_relationship",
        Pairs_force_target_on_relationship
    },
    {
        "force_target_on_target",
        Pairs_force_target_on_target
    },
    {
        "disable_w_toggle_pair_rel_target_traits",
        Pairs_disable_w_toggle_pair_rel_target_traits
    },
    {
        "disable_toggle_pair_without_component_record",
        Pairs_disable_toggle_pair_without_component_record
    },
    {
        "relationship_with_exclusive",
        Pairs_relationship_with_exclusive
    },
    {
        "add_value_pair",
        Pairs_add_value_pair
    },
    {
        "add_value_pairs",
        Pairs_add_value_pairs
    },
    {
        "add_exclusive_value_pairs",
        Pairs_add_exclusive_value_pairs
    },
    {
        "remove_value_pairs_wildcard",
        Pairs_remove_value_pairs_wildcard
    },
    {
        "value_pair_to_str",
        Pairs_value_pair_to_str
    },
    {
        "has_value_pair_wildcard",
        Pairs_has_value_pair_wildcard
    },
    {
        "has_value_pair_any",
        Pairs_has_value_pair_any
    },
    {
        "target_w_value_pair",
        Pairs_target_w_value_pair
    },
    {
        "add_value_pair_w_0_target",
        Pairs_add_value_pair_w_0_target
    },
    {
        "add_value_pair_w_0_target_w_isa",
        Pairs_add_value_pair_w_0_target_w_isa
    },
    {
        "add_to_entity_w_value_pair_0_target_w_isa",
        Pairs_add_to_entity_w_value_pair_0_target_w_isa
    },
    {
        "inherit_relationship_trait",
        Pairs_inherit_relationship_trait
    },
    {
        "childof_and_traversable_rel_in_opposite_directions",
        Pairs_childof_and_traversable_rel_in_opposite_directions
    },
    {
        "traversable_rel_and_childof_in_opposite_directions",
        Pairs_traversable_rel_and_childof_in_opposite_directions
    },
    {
        "childof_and_traversable_rel_in_opposite_directions_w_delete_parent",
        Pairs_childof_and_traversable_rel_in_opposite_directions_w_delete_parent
    },
    {
        "childof_and_traversable_rel_in_opposite_directions_w_delete_child",
        Pairs_childof_and_traversable_rel_in_opposite_directions_w_delete_child
    },
    {
        "childof_and_traversable_rel_in_opposite_directions_w_up_query",
        Pairs_childof_and_traversable_rel_in_opposite_directions_w_up_query
    },
    {
        "childof_and_traversable_rel_in_opposite_directions_w_cascade_query",
        Pairs_childof_and_traversable_rel_in_opposite_directions_w_cascade_query
    },
    {
        "childof_and_traversable_rel_in_opposite_directions_w_observer",
        Pairs_childof_and_traversable_rel_in_opposite_directions_w_observer
    },
    {
        "2_traversable_rels_in_opposite_directions",
        Pairs_2_traversable_rels_in_opposite_directions
    },
    {
        "2_traversable_rels_in_opposite_directions_w_observer",
        Pairs_2_traversable_rels_in_opposite_directions_w_observer
    },
    {
        "2_traversable_rels_in_opposite_directions_w_delete",
        Pairs_2_traversable_rels_in_opposite_directions_w_delete
    },
    {
        "2_traversable_rels_in_opposite_directions_w_delete_target",
        Pairs_2_traversable_rels_in_opposite_directions_w_delete_target
    },
    {
        "2_traversable_rels_in_opposite_directions_w_childof",
        Pairs_2_traversable_rels_in_opposite_directions_w_childof
    },
    {
        "childof_and_isa_in_opposite_directions",
        Pairs_childof_and_isa_in_opposite_directions
    },
    {
        "isa_and_childof_in_opposite_directions",
        Pairs_isa_and_childof_in_opposite_directions
    },
    {
        "get_target_w_dont_fragment_component_tgt",
        Pairs_get_target_w_dont_fragment_component_tgt
    },
    {
        "get_target_w_dont_fragment_component_tgt_mixed",
        Pairs_get_target_w_dont_fragment_component_tgt_mixed
    },
    {
        "dont_fragment_rel_w_component_tgt",
        Pairs_dont_fragment_rel_w_component_tgt
    },
    {
        "dont_fragment_rel_w_component_tgt_mixed",
        Pairs_dont_fragment_rel_w_component_tgt_mixed
    },
    {
        "exclusive_rel_w_dont_fragment_component_tgt",
        Pairs_exclusive_rel_w_dont_fragment_component_tgt
    },
    {
        "exclusive_dont_fragment_rel_w_component_tgt",
        Pairs_exclusive_dont_fragment_rel_w_component_tgt
    },
    {
        "add_traversable_pair_cycle",
        Pairs_add_traversable_pair_cycle
    },
    {
        "id_creates_cycle_isa",
        Pairs_id_creates_cycle_isa
    },
    {
        "id_creates_cycle_traversable",
        Pairs_id_creates_cycle_traversable
    },
    {
        "id_creates_cycle_isa_ancestor",
        Pairs_id_creates_cycle_isa_ancestor
    },
    {
        "detect_changes_query_w_any_target",
        Pairs_detect_changes_query_w_any_target
    },
    {
        "target_kind_entity_add_entity",
        Pairs_target_kind_entity_add_entity
    },
    {
        "target_kind_entity_add_value",
        Pairs_target_kind_entity_add_value
    },
    {
        "target_kind_value_add_value",
        Pairs_target_kind_value_add_value
    },
    {
        "target_kind_value_add_entity",
        Pairs_target_kind_value_add_entity
    },
    {
        "target_kind_entity_value",
        Pairs_target_kind_entity_value
    },
    {
        "target_kind_exclusive",
        Pairs_target_kind_exclusive
    },
    {
        "add_isa_value_pair",
        Pairs_add_isa_value_pair
    },
    {
        "add_childof_value_pair",
        Pairs_add_childof_value_pair
    },
    {
        "get_target_for_id_from_2nd_base_of_target",
        Pairs_get_target_for_id_from_2nd_base_of_target
    },
    {
        "add_value_pair_w_pair_for_same_rel_and_other_rel",
        Pairs_add_value_pair_w_pair_for_same_rel_and_other_rel
    }
};

bake_test_case Trigger_testcases[] = {
    {
        "on_add_trigger_before_table",
        Trigger_on_add_trigger_before_table
    },
    {
        "on_add_trigger_after_table",
        Trigger_on_add_trigger_after_table
    },
    {
        "on_remove_trigger_before_table",
        Trigger_on_remove_trigger_before_table
    },
    {
        "on_remove_trigger_after_table",
        Trigger_on_remove_trigger_after_table
    },
    {
        "on_add_tag",
        Trigger_on_add_tag
    },
    {
        "on_add_component",
        Trigger_on_add_component
    },
    {
        "on_add_wildcard",
        Trigger_on_add_wildcard
    },
    {
        "on_add_wildcard_after_table",
        Trigger_on_add_wildcard_after_table
    },
    {
        "on_add_pair",
        Trigger_on_add_pair
    },
    {
        "on_add_pair_obj_wildcard",
        Trigger_on_add_pair_obj_wildcard
    },
    {
        "on_add_pair_pred_wildcard",
        Trigger_on_add_pair_pred_wildcard
    },
    {
        "on_add_pair_wildcard",
        Trigger_on_add_pair_wildcard
    },
    {
        "on_add_any",
        Trigger_on_add_any
    },
    {
        "on_remove_tag",
        Trigger_on_remove_tag
    },
    {
        "on_remove_component",
        Trigger_on_remove_component
    },
    {
        "on_remove_wildcard",
        Trigger_on_remove_wildcard
    },
    {
        "on_remove_pair",
        Trigger_on_remove_pair
    },
    {
        "on_remove_pair_obj_wildcard",
        Trigger_on_remove_pair_obj_wildcard
    },
    {
        "on_remove_pair_pred_wildcard",
        Trigger_on_remove_pair_pred_wildcard
    },
    {
        "on_remove_pair_wildcard",
        Trigger_on_remove_pair_wildcard
    },
    {
        "wildcard_pair_w_pred_component",
        Trigger_wildcard_pair_w_pred_component
    },
    {
        "wildcard_pair_w_obj_component",
        Trigger_wildcard_pair_w_obj_component
    },
    {
        "on_add_remove",
        Trigger_on_add_remove
    },
    {
        "on_set_component",
        Trigger_on_set_component
    },
    {
        "on_set_wildcard",
        Trigger_on_set_wildcard
    },
    {
        "on_set_pair",
        Trigger_on_set_pair
    },
    {
        "on_set_pair_w_obj_wildcard",
        Trigger_on_set_pair_w_obj_wildcard
    },
    {
        "on_set_pair_pred_wildcard",
        Trigger_on_set_pair_pred_wildcard
    },
    {
        "on_set_pair_wildcard",
        Trigger_on_set_pair_wildcard
    },
    {
        "on_set_component_after_modified",
        Trigger_on_set_component_after_modified
    },
    {
        "on_add_not_tag",
        Trigger_on_add_not_tag
    },
    {
        "on_remove_not_tag",
        Trigger_on_remove_not_tag
    },
    {
        "on_add_superset",
        Trigger_on_add_superset
    },
    {
        "on_add_superset_2_levels",
        Trigger_on_add_superset_2_levels
    },
    {
        "on_remove_superset",
        Trigger_on_remove_superset
    },
    {
        "on_add_superset_childof",
        Trigger_on_add_superset_childof
    },
    {
        "on_remove_superset_childof",
        Trigger_on_remove_superset_childof
    },
    {
        "on_add_self_superset",
        Trigger_on_add_self_superset
    },
    {
        "on_remove_self_superset",
        Trigger_on_remove_self_superset
    },
    {
        "add_twice",
        Trigger_add_twice
    },
    {
        "remove_twice",
        Trigger_remove_twice
    },
    {
        "on_remove_w_clear",
        Trigger_on_remove_w_clear
    },
    {
        "on_remove_w_delete",
        Trigger_on_remove_w_delete
    },
    {
        "on_remove_w_world_fini",
        Trigger_on_remove_w_world_fini
    },
    {
        "on_add_w_clone",
        Trigger_on_add_w_clone
    },
    {
        "add_in_trigger",
        Trigger_add_in_trigger
    },
    {
        "remove_in_trigger",
        Trigger_remove_in_trigger
    },
    {
        "clear_in_trigger",
        Trigger_clear_in_trigger
    },
    {
        "delete_in_trigger",
        Trigger_delete_in_trigger
    },
    {
        "trigger_w_named_entity",
        Trigger_trigger_w_named_entity
    },
    {
        "on_remove_tree",
        Trigger_on_remove_tree
    },
    {
        "set_get_context",
        Trigger_set_get_context
    },
    {
        "set_get_binding_context",
        Trigger_set_get_binding_context
    },
    {
        "delete_trigger_w_delete_ctx",
        Trigger_delete_trigger_w_delete_ctx
    },
    {
        "trigger_w_index",
        Trigger_trigger_w_index
    },
    {
        "iter_type_set",
        Trigger_iter_type_set
    },
    {
        "readonly_term",
        Trigger_readonly_term
    },
    {
        "trigger_on_prefab",
        Trigger_trigger_on_prefab
    },
    {
        "trigger_on_disabled",
        Trigger_trigger_on_disabled
    },
    {
        "trigger_on_prefab_tag",
        Trigger_trigger_on_prefab_tag
    },
    {
        "trigger_on_disabled_tag",
        Trigger_trigger_on_disabled_tag
    },
    {
        "trigger_cleanup_2_w_self_super_id",
        Trigger_trigger_cleanup_2_w_self_super_id
    },
    {
        "on_add_yield_existing",
        Trigger_on_add_yield_existing
    },
    {
        "on_add_yield_existing_2_tables",
        Trigger_on_add_yield_existing_2_tables
    },
    {
        "on_add_yield_existing_wildcard_pair",
        Trigger_on_add_yield_existing_wildcard_pair
    },
    {
        "on_set_yield_existing",
        Trigger_on_set_yield_existing
    },
    {
        "filter_term",
        Trigger_filter_term
    },
    {
        "on_add_remove_after_exclusive_add",
        Trigger_on_add_remove_after_exclusive_add
    },
    {
        "on_add_base",
        Trigger_on_add_base
    },
    {
        "on_remove_base",
        Trigger_on_remove_base
    },
    {
        "on_set_base",
        Trigger_on_set_base
    },
    {
        "on_unset_base",
        Trigger_on_unset_base
    },
    {
        "on_add_base_superset_trigger",
        Trigger_on_add_base_superset_trigger
    },
    {
        "on_add_base_superset_trigger_2_lvls",
        Trigger_on_add_base_superset_trigger_2_lvls
    },
    {
        "on_add_base_2_entities",
        Trigger_on_add_base_2_entities
    },
    {
        "on_add_base_2_entities_filter",
        Trigger_on_add_base_2_entities_filter
    },
    {
        "on_set_base_w_value_2_entities_instanced",
        Trigger_on_set_base_w_value_2_entities_instanced
    },
    {
        "on_add_base_w_override",
        Trigger_on_add_base_w_override
    },
    {
        "on_set_base_w_override",
        Trigger_on_set_base_w_override
    },
    {
        "entity_source_1_trigger",
        Trigger_entity_source_1_trigger
    },
    {
        "entity_source_2_triggers",
        Trigger_entity_source_2_triggers
    },
    {
        "entity_source_base_set",
        Trigger_entity_source_base_set
    },
    {
        "not_from_superset",
        Trigger_not_from_superset
    },
    {
        "create_stresstest",
        Trigger_create_stresstest
    },
    {
        "add_non_existing_entity",
        Trigger_add_non_existing_entity
    },
    {
        "on_add_self_trigger_with_add_isa",
        Trigger_on_add_self_trigger_with_add_isa
    },
    {
        "on_set_self_trigger_with_add_isa",
        Trigger_on_set_self_trigger_with_add_isa
    },
    {
        "notify_propagated_twice",
        Trigger_notify_propagated_twice
    },
    {
        "trigger_superset_wildcard",
        Trigger_trigger_superset_wildcard
    },
    {
        "remove_wildcard_1_id",
        Trigger_remove_wildcard_1_id
    },
    {
        "remove_wildcard_2_ids",
        Trigger_remove_wildcard_2_ids
    },
    {
        "on_set_w_tag",
        Trigger_on_set_w_tag
    },
    {
        "create_triggers_in_trigger",
        Trigger_create_triggers_in_trigger
    },
    {
        "on_add_superset_w_component",
        Trigger_on_add_superset_w_component
    },
    {
        "on_set_superset_w_component",
        Trigger_on_set_superset_w_component
    },
    {
        "on_add_base_superset_w_owned",
        Trigger_on_add_base_superset_w_owned
    },
    {
        "on_add_base_self_superset_w_owned",
        Trigger_on_add_base_self_superset_w_owned
    },
    {
        "on_set_self_from_child_of_prefab",
        Trigger_on_set_self_from_child_of_prefab
    },
    {
        "on_set_self_superset_from_child_of_prefab",
        Trigger_on_set_self_superset_from_child_of_prefab
    },
    {
        "on_set_self_from_child_base_of_prefab",
        Trigger_on_set_self_from_child_base_of_prefab
    },
    {
        "on_set_self_superset_from_child_base_of_prefab",
        Trigger_on_set_self_superset_from_child_base_of_prefab
    },
    {
        "on_set_self_auto_override",
        Trigger_on_set_self_auto_override
    },
    {
        "on_set_self_superset_auto_override",
        Trigger_on_set_self_superset_auto_override
    },
    {
        "on_set_superset_auto_override",
        Trigger_on_set_superset_auto_override
    },
    {
        "on_set_self_on_instantiate_override",
        Trigger_on_set_self_on_instantiate_override
    },
    {
        "on_set_self_up_on_instantiate_override",
        Trigger_on_set_self_up_on_instantiate_override
    },
    {
        "on_set_up_on_instantiate_override",
        Trigger_on_set_up_on_instantiate_override
    },
    {
        "not_only",
        Trigger_not_only
    },
    {
        "not_only_w_base",
        Trigger_not_only_w_base
    },
    {
        "not_only_w_base_no_match",
        Trigger_not_only_w_base_no_match
    },
    {
        "on_set_superset_after_filter_observer",
        Trigger_on_set_superset_after_filter_observer
    },
    {
        "on_set_superset_after_filter_observer_w_on_add",
        Trigger_on_set_superset_after_filter_observer_w_on_add
    },
    {
        "on_set_superset_after_filter_observer_w_on_add_isa_after_set",
        Trigger_on_set_superset_after_filter_observer_w_on_add_isa_after_set
    },
    {
        "on_set_superset_after_filter_observer_w_on_add_2",
        Trigger_on_set_superset_after_filter_observer_w_on_add_2
    }
};

bake_test_case Observer_testcases[] = {
    {
        "on_set_observer_grow_table_w_stage",
        Observer_on_set_observer_grow_table_w_stage
    },
    {
        "on_set_observer_delete_other_create_new_w_stage",
        Observer_on_set_observer_delete_other_create_new_w_stage
    },
    {
        "on_set_observer_add_w_stage",
        Observer_on_set_observer_add_w_stage
    },
    {
        "on_set_observer_remove_w_stage",
        Observer_on_set_observer_remove_w_stage
    },
    {
        "on_set_observer_delete_w_stage",
        Observer_on_set_observer_delete_w_stage
    },
    {
        "on_set_multi_observer_add_w_stage",
        Observer_on_set_multi_observer_add_w_stage
    },
    {
        "on_set_observer_set_existing_w_world",
        Observer_on_set_observer_set_existing_w_world
    },
    {
        "on_set_observer_set_existing_w_world_change_detection",
        Observer_on_set_observer_set_existing_w_world_change_detection
    },
    {
        "on_set_observer_add_w_world",
        Observer_on_set_observer_add_w_world
    },
    {
        "on_set_observer_remove_w_world",
        Observer_on_set_observer_remove_w_world
    },
    {
        "on_set_observer_delete_w_world",
        Observer_on_set_observer_delete_w_world
    },
    {
        "on_set_observer_new_in_table_w_world",
        Observer_on_set_observer_new_in_table_w_world
    },
    {
        "on_set_multi_observer_add_w_world",
        Observer_on_set_multi_observer_add_w_world
    },
    {
        "multi_term_inheritable_component_owned",
        Observer_multi_term_inheritable_component_owned
    },
    {
        "multi_term_inheritable_component_w_not_term",
        Observer_multi_term_inheritable_component_w_not_term
    },
    {
        "multi_term_inheritable_component_w_prefab_term",
        Observer_multi_term_inheritable_component_w_prefab_term
    },
    {
        "multi_term_inheritable_component_from_base",
        Observer_multi_term_inheritable_component_from_base
    },
    {
        "multi_term_inheritable_component_not_matched",
        Observer_multi_term_inheritable_component_not_matched
    },
    {
        "on_add_before_edge",
        Observer_on_add_before_edge
    },
    {
        "on_add_after_edge",
        Observer_on_add_after_edge
    },
    {
        "on_add_wildcard_before_edge",
        Observer_on_add_wildcard_before_edge
    },
    {
        "on_add_wildcard_after_edge",
        Observer_on_add_wildcard_after_edge
    },
    {
        "on_add_R_wildcard_before_edge",
        Observer_on_add_R_wildcard_before_edge
    },
    {
        "on_add_R_wildcard_after_edge",
        Observer_on_add_R_wildcard_after_edge
    },
    {
        "on_add_wildcard_T_before_edge",
        Observer_on_add_wildcard_T_before_edge
    },
    {
        "on_add_wildcard_T_after_edge",
        Observer_on_add_wildcard_T_after_edge
    },
    {
        "on_add_wildcard_wildcard_before_edge",
        Observer_on_add_wildcard_wildcard_before_edge
    },
    {
        "on_add_wildcard_wildcard_after_edge",
        Observer_on_add_wildcard_wildcard_after_edge
    },
    {
        "on_add_any_before_edge",
        Observer_on_add_any_before_edge
    },
    {
        "on_add_any_after_edge",
        Observer_on_add_any_after_edge
    },
    {
        "on_remove_before_edge",
        Observer_on_remove_before_edge
    },
    {
        "on_remove_after_edge",
        Observer_on_remove_after_edge
    },
    {
        "on_remove_wildcard_before_edge",
        Observer_on_remove_wildcard_before_edge
    },
    {
        "on_remove_wildcard_after_edge",
        Observer_on_remove_wildcard_after_edge
    },
    {
        "on_remove_R_wildcard_before_edge",
        Observer_on_remove_R_wildcard_before_edge
    },
    {
        "on_remove_R_wildcard_after_edge",
        Observer_on_remove_R_wildcard_after_edge
    },
    {
        "on_remove_wildcard_T_before_edge",
        Observer_on_remove_wildcard_T_before_edge
    },
    {
        "on_remove_wildcard_T_after_edge",
        Observer_on_remove_wildcard_T_after_edge
    },
    {
        "on_remove_wildcard_wildcard_before_edge",
        Observer_on_remove_wildcard_wildcard_before_edge
    },
    {
        "on_remove_wildcard_wildcard_after_edge",
        Observer_on_remove_wildcard_wildcard_after_edge
    },
    {
        "on_remove_any_before_edge",
        Observer_on_remove_any_before_edge
    },
    {
        "on_remove_any_after_edge",
        Observer_on_remove_any_after_edge
    },
    {
        "2_terms_w_on_add",
        Observer_2_terms_w_on_add
    },
    {
        "2_terms_w_on_remove",
        Observer_2_terms_w_on_remove
    },
    {
        "2_terms_w_on_set_value",
        Observer_2_terms_w_on_set_value
    },
    {
        "2_terms_w_on_remove_value",
        Observer_2_terms_w_on_remove_value
    },
    {
        "2_terms_w_on_set_value_self_up",
        Observer_2_terms_w_on_set_value_self_up
    },
    {
        "2_terms_w_on_remove_value_self_up",
        Observer_2_terms_w_on_remove_value_self_up
    },
    {
        "2_terms_w_on_add_2nd",
        Observer_2_terms_w_on_add_2nd
    },
    {
        "2_terms_w_on_remove_2nd",
        Observer_2_terms_w_on_remove_2nd
    },
    {
        "2_pair_terms_w_on_add",
        Observer_2_pair_terms_w_on_add
    },
    {
        "2_pair_terms_w_on_remove",
        Observer_2_pair_terms_w_on_remove
    },
    {
        "2_wildcard_pair_terms_w_on_add",
        Observer_2_wildcard_pair_terms_w_on_add
    },
    {
        "2_wildcard_pair_terms_w_on_add_2_matching",
        Observer_2_wildcard_pair_terms_w_on_add_2_matching
    },
    {
        "2_wildcard_pair_terms_w_on_add_3_matching",
        Observer_2_wildcard_pair_terms_w_on_add_3_matching
    },
    {
        "2_wildcard_pair_terms_w_on_remove",
        Observer_2_wildcard_pair_terms_w_on_remove
    },
    {
        "on_set_n_entities",
        Observer_on_set_n_entities
    },
    {
        "on_set_n_entities_2_comp",
        Observer_on_set_n_entities_2_comp
    },
    {
        "wildcard_pair_w_pred_component",
        Observer_wildcard_pair_w_pred_component
    },
    {
        "wildcard_pair_w_obj_component",
        Observer_wildcard_pair_w_obj_component
    },
    {
        "2_terms_1_not_w_on_add",
        Observer_2_terms_1_not_w_on_add
    },
    {
        "2_terms_1_not_w_on_remove",
        Observer_2_terms_1_not_w_on_remove
    },
    {
        "2_terms_w_on_set",
        Observer_2_terms_w_on_set
    },
    {
        "2_terms_w_un_set",
        Observer_2_terms_w_un_set
    },
    {
        "3_terms_2_or_on_add",
        Observer_3_terms_2_or_on_add
    },
    {
        "3_terms_2_or_on_remove",
        Observer_3_terms_2_or_on_remove
    },
    {
        "2_terms_w_from_entity_on_add",
        Observer_2_terms_w_from_entity_on_add
    },
    {
        "2_terms_on_remove_on_clear",
        Observer_2_terms_on_remove_on_clear
    },
    {
        "2_terms_on_remove_on_delete",
        Observer_2_terms_on_remove_on_delete
    },
    {
        "add_after_delete_observer",
        Observer_add_after_delete_observer
    },
    {
        "remove_after_delete_observer",
        Observer_remove_after_delete_observer
    },
    {
        "delete_observer_w_ctx",
        Observer_delete_observer_w_ctx
    },
    {
        "update_ctx",
        Observer_update_ctx
    },
    {
        "init_failure_preserves_user_entity",
        Observer_init_failure_preserves_user_entity
    },
    {
        "partial_update_preserves_ctx",
        Observer_partial_update_preserves_ctx
    },
    {
        "filter_w_strings",
        Observer_filter_w_strings
    },
    {
        "iter_type_set",
        Observer_iter_type_set
    },
    {
        "readonly_term",
        Observer_readonly_term
    },
    {
        "trigger_on_prefab",
        Observer_trigger_on_prefab
    },
    {
        "trigger_on_disabled",
        Observer_trigger_on_disabled
    },
    {
        "unset_1_of_1",
        Observer_unset_1_of_1
    },
    {
        "unset_1_of_2",
        Observer_unset_1_of_2
    },
    {
        "unset_1_of_3",
        Observer_unset_1_of_3
    },
    {
        "unset_on_delete_1",
        Observer_unset_on_delete_1
    },
    {
        "unset_on_delete_2",
        Observer_unset_on_delete_2
    },
    {
        "unset_on_delete_3",
        Observer_unset_on_delete_3
    },
    {
        "unset_on_fini_1",
        Observer_unset_on_fini_1
    },
    {
        "unset_on_fini_2",
        Observer_unset_on_fini_2
    },
    {
        "unset_on_fini_3",
        Observer_unset_on_fini_3
    },
    {
        "overlapping_unset_systems",
        Observer_overlapping_unset_systems
    },
    {
        "unset_move_to_nonempty_table",
        Observer_unset_move_to_nonempty_table
    },
    {
        "write_in_unset",
        Observer_write_in_unset
    },
    {
        "filter_term",
        Observer_filter_term
    },
    {
        "2_terms_1_filter",
        Observer_2_terms_1_filter
    },
    {
        "3_terms_2_filter",
        Observer_3_terms_2_filter
    },
    {
        "and_from",
        Observer_and_from
    },
    {
        "or_from",
        Observer_or_from
    },
    {
        "and_from_empty",
        Observer_and_from_empty
    },
    {
        "or_from_empty",
        Observer_or_from_empty
    },
    {
        "and_from_empty_w_tag",
        Observer_and_from_empty_w_tag
    },
    {
        "or_from_empty_w_tag",
        Observer_or_from_empty_w_tag
    },
    {
        "or_from_child_init_error",
        Observer_or_from_child_init_error
    },
    {
        "notify_propagated_twice",
        Observer_notify_propagated_twice
    },
    {
        "on_add_yield_existing",
        Observer_on_add_yield_existing
    },
    {
        "on_add_yield_existing_2_tables",
        Observer_on_add_yield_existing_2_tables
    },
    {
        "on_add_yield_existing_2_terms",
        Observer_on_add_yield_existing_2_terms
    },
    {
        "on_add_yield_existing_wildcard",
        Observer_on_add_yield_existing_wildcard
    },
    {
        "on_add_yield_existing_wildcard_multi",
        Observer_on_add_yield_existing_wildcard_multi
    },
    {
        "on_add_yield_existing_wildcard_multi_w_wildcard_pivot",
        Observer_on_add_yield_existing_wildcard_multi_w_wildcard_pivot
    },
    {
        "on_remove_yield_existing",
        Observer_on_remove_yield_existing
    },
    {
        "on_remove_yield_existing_2_tables",
        Observer_on_remove_yield_existing_2_tables
    },
    {
        "on_remove_yield_existing_2_terms",
        Observer_on_remove_yield_existing_2_terms
    },
    {
        "on_remove_yield_existing_wildcard",
        Observer_on_remove_yield_existing_wildcard
    },
    {
        "on_remove_yield_existing_wildcard_multi",
        Observer_on_remove_yield_existing_wildcard_multi
    },
    {
        "on_remove_yield_existing_wildcard_multi_w_wildcard_pivot",
        Observer_on_remove_yield_existing_wildcard_multi_w_wildcard_pivot
    },
    {
        "on_add_remove_yield_existing",
        Observer_on_add_remove_yield_existing
    },
    {
        "on_add_remove_yield_existing_flags",
        Observer_on_add_remove_yield_existing_flags
    },
    {
        "on_add_remove_no_on_add_yield_existing",
        Observer_on_add_remove_no_on_add_yield_existing
    },
    {
        "on_add_remove_no_on_remove_yield_existing",
        Observer_on_add_remove_no_on_remove_yield_existing
    },
    {
        "yield_existing_flags_w_multi_observer",
        Observer_yield_existing_flags_w_multi_observer
    },
    {
        "yield_on_create_without_on_add",
        Observer_yield_on_create_without_on_add
    },
    {
        "yield_on_delete_without_on_remove",
        Observer_yield_on_delete_without_on_remove
    },
    {
        "yield_existing_w_not_first_term",
        Observer_yield_existing_w_not_first_term
    },
    {
        "on_add_yield_existing_skip_prefab",
        Observer_on_add_yield_existing_skip_prefab
    },
    {
        "on_add_yield_existing_skip_disabled",
        Observer_on_add_yield_existing_skip_disabled
    },
    {
        "on_remove_yield_existing_skip_prefab",
        Observer_on_remove_yield_existing_skip_prefab
    },
    {
        "on_remove_yield_existing_skip_disabled",
        Observer_on_remove_yield_existing_skip_disabled
    },
    {
        "on_add_yield_existing_match_prefab",
        Observer_on_add_yield_existing_match_prefab
    },
    {
        "observer_superset_wildcard",
        Observer_observer_superset_wildcard
    },
    {
        "observer_superset_wildcard_add_isa",
        Observer_observer_superset_wildcard_add_isa
    },
    {
        "observer_superset_wildcard_add_isa_at_offset",
        Observer_observer_superset_wildcard_add_isa_at_offset
    },
    {
        "on_set_w_tag",
        Observer_on_set_w_tag
    },
    {
        "mixed_on_set_w_tag",
        Observer_mixed_on_set_w_tag
    },
    {
        "mixed_un_set_w_tag",
        Observer_mixed_un_set_w_tag
    },
    {
        "match_base_w_id_at_offset",
        Observer_match_base_w_id_at_offset
    },
    {
        "custom_run_action",
        Observer_custom_run_action
    },
    {
        "custom_run_action_2_terms",
        Observer_custom_run_action_2_terms
    },
    {
        "custom_run_action_w_iter_next_2_terms",
        Observer_custom_run_action_w_iter_next_2_terms
    },
    {
        "custom_run_action_w_field",
        Observer_custom_run_action_w_field
    },
    {
        "custom_run_action_w_2_fields",
        Observer_custom_run_action_w_2_fields
    },
    {
        "custom_run_action_twice",
        Observer_custom_run_action_twice
    },
    {
        "custom_run_w_yield_existing",
        Observer_custom_run_w_yield_existing
    },
    {
        "custom_run_w_yield_existing_1_field",
        Observer_custom_run_w_yield_existing_1_field
    },
    {
        "custom_run_w_yield_existing_1_field_w_callback",
        Observer_custom_run_w_yield_existing_1_field_w_callback
    },
    {
        "custom_run_w_yield_existing_2_fields",
        Observer_custom_run_w_yield_existing_2_fields
    },
    {
        "custom_run_w_yield_existing_2_fields_w_callback",
        Observer_custom_run_w_yield_existing_2_fields_w_callback
    },
    {
        "read_in_on_remove_after_add_other_w_not",
        Observer_read_in_on_remove_after_add_other_w_not
    },
    {
        "observer_w_short_notation",
        Observer_observer_w_short_notation
    },
    {
        "observer_w_filter_term",
        Observer_observer_w_filter_term
    },
    {
        "multi_observer_w_ctx_free",
        Observer_multi_observer_w_ctx_free
    },
    {
        "propagate_after_on_delete_clear_action",
        Observer_propagate_after_on_delete_clear_action
    },
    {
        "on_add_after_batch_w_exclusive_adds",
        Observer_on_add_after_batch_w_exclusive_adds
    },
    {
        "propagate_match_relationship_w_self_up",
        Observer_propagate_match_relationship_w_self_up
    },
    {
        "propagate_match_relationship_w_up",
        Observer_propagate_match_relationship_w_up
    },
    {
        "propagate_isa_of_parent_add",
        Observer_propagate_isa_of_parent_add
    },
    {
        "propagate_isa_of_parent_remove",
        Observer_propagate_isa_of_parent_remove
    },
    {
        "propagate_isa_of_parent_set",
        Observer_propagate_isa_of_parent_set
    },
    {
        "propagate_add_childof_of_parent",
        Observer_propagate_add_childof_of_parent
    },
    {
        "propagate_add_childof_of_parent_w_siblings",
        Observer_propagate_add_childof_of_parent_w_siblings
    },
    {
        "propagate_add_childof_w_parent_w_base",
        Observer_propagate_add_childof_w_parent_w_base
    },
    {
        "propagate_remove_childof_w_parent_w_base",
        Observer_propagate_remove_childof_w_parent_w_base
    },
    {
        "propagate_remove_childof_of_parent",
        Observer_propagate_remove_childof_of_parent
    },
    {
        "propagate_add_isa_of_parent",
        Observer_propagate_add_isa_of_parent
    },
    {
        "propagate_remove_isa_of_parent",
        Observer_propagate_remove_isa_of_parent
    },
    {
        "propagate_add_childof_of_base",
        Observer_propagate_add_childof_of_base
    },
    {
        "propagate_remove_childof_of_base",
        Observer_propagate_remove_childof_of_base
    },
    {
        "emit_for_parent_w_prefab_child_and_instance",
        Observer_emit_for_parent_w_prefab_child_and_instance
    },
    {
        "query_eval_w_component_that_triggered_observer",
        Observer_query_eval_w_component_that_triggered_observer
    },
    {
        "query_eval_w_pair_first_var_that_triggered_observer",
        Observer_query_eval_w_pair_first_var_that_triggered_observer
    },
    {
        "query_eval_w_pair_second_var_that_triggered_observer",
        Observer_query_eval_w_pair_second_var_that_triggered_observer
    },
    {
        "query_eval_w_pair_both_vars_that_triggered_observer",
        Observer_query_eval_w_pair_both_vars_that_triggered_observer
    },
    {
        "observer_w_2_fixed_src",
        Observer_observer_w_2_fixed_src
    },
    {
        "1_term_wildcard_batched",
        Observer_1_term_wildcard_batched
    },
    {
        "2_terms_wildcard_batched",
        Observer_2_terms_wildcard_batched
    },
    {
        "1_term_var_batched",
        Observer_1_term_var_batched
    },
    {
        "2_terms_var_batched",
        Observer_2_terms_var_batched
    },
    {
        "2_terms_var_src_w_trait_batched",
        Observer_2_terms_var_src_w_trait_batched
    },
    {
        "emit_for_recreated_id_after_remove_all",
        Observer_emit_for_recreated_id_after_remove_all
    },
    {
        "emit_for_recreated_id_after_remove_all_wildcard",
        Observer_emit_for_recreated_id_after_remove_all_wildcard
    },
    {
        "emit_for_recreated_id_after_delete_with",
        Observer_emit_for_recreated_id_after_delete_with
    },
    {
        "emit_for_recreated_id_after_delete_with_wildcard",
        Observer_emit_for_recreated_id_after_delete_with_wildcard
    },
    {
        "delete_observed_id",
        Observer_delete_observed_id
    },
    {
        "delete_observed_rel",
        Observer_delete_observed_rel
    },
    {
        "delete_observed_tgt",
        Observer_delete_observed_tgt
    },
    {
        "on_add_2_pairs_w_uni_observer",
        Observer_on_add_2_pairs_w_uni_observer
    },
    {
        "on_add_2_pairs_w_multi_observer",
        Observer_on_add_2_pairs_w_multi_observer
    },
    {
        "on_set_2_pairs_w_uni_observer",
        Observer_on_set_2_pairs_w_uni_observer
    },
    {
        "on_set_2_pairs_w_multi_observer",
        Observer_on_set_2_pairs_w_multi_observer
    },
    {
        "on_remove_target_from_base_at_offset",
        Observer_on_remove_target_from_base_at_offset
    },
    {
        "on_remove_target_component_from_base_at_offset",
        Observer_on_remove_target_component_from_base_at_offset
    },
    {
        "filter_observer_after_observer",
        Observer_filter_observer_after_observer
    },
    {
        "notify_after_defer_batched",
        Observer_notify_after_defer_batched
    },
    {
        "notify_after_defer_batched_2_entities_in_table",
        Observer_notify_after_defer_batched_2_entities_in_table
    },
    {
        "notify_after_defer_batched_2_entities_in_table_w_tgt",
        Observer_notify_after_defer_batched_2_entities_in_table_w_tgt
    },
    {
        "wildcard_propagate_w_other_table",
        Observer_wildcard_propagate_w_other_table
    },
    {
        "add_in_on_add_yield_existing",
        Observer_add_in_on_add_yield_existing
    },
    {
        "add_in_on_add_yield_existing_multi",
        Observer_add_in_on_add_yield_existing_multi
    },
    {
        "add_in_on_remove_yield_existing",
        Observer_add_in_on_remove_yield_existing
    },
    {
        "add_in_on_remove_yield_existing_multi",
        Observer_add_in_on_remove_yield_existing_multi
    },
    {
        "prefab_observer_no_query",
        Observer_prefab_observer_no_query
    },
    {
        "disabled_observer_no_query",
        Observer_disabled_observer_no_query
    },
    {
        "disable_observer",
        Observer_disable_observer
    },
    {
        "disable_observer_before_create",
        Observer_disable_observer_before_create
    },
    {
        "disable_multi_observer_before_create",
        Observer_disable_multi_observer_before_create
    },
    {
        "disable_observer_module",
        Observer_disable_observer_module
    },
    {
        "disable_observer_module_nested",
        Observer_disable_observer_module_nested
    },
    {
        "disable_observer_and_module",
        Observer_disable_observer_and_module
    },
    {
        "disable_multi_observer",
        Observer_disable_multi_observer
    },
    {
        "disable_multi_observer_module",
        Observer_disable_multi_observer_module
    },
    {
        "disable_multi_observer_module_nested",
        Observer_disable_multi_observer_module_nested
    },
    {
        "disable_multi_observer_and_module",
        Observer_disable_multi_observer_and_module
    },
    {
        "disable_observer_deferred",
        Observer_disable_observer_deferred
    },
    {
        "disable_observer_module_deferred",
        Observer_disable_observer_module_deferred
    },
    {
        "enable_observer_w_remove_all",
        Observer_enable_observer_w_remove_all
    },
    {
        "enable_observer_module_w_remove_all",
        Observer_enable_observer_module_w_remove_all
    },
    {
        "tag_w_on_set_and_on_add",
        Observer_tag_w_on_set_and_on_add
    },
    {
        "tag_w_on_set_and_on_add_reverse",
        Observer_tag_w_on_set_and_on_add_reverse
    },
    {
        "on_add_pair_w_rel_any",
        Observer_on_add_pair_w_rel_any
    },
    {
        "on_remove_pair_w_rel_any",
        Observer_on_remove_pair_w_rel_any
    },
    {
        "on_add_pair_w_tgt_any",
        Observer_on_add_pair_w_tgt_any
    },
    {
        "on_remove_pair_w_tgt_any",
        Observer_on_remove_pair_w_tgt_any
    },
    {
        "on_add_pair_w_any_any",
        Observer_on_add_pair_w_any_any
    },
    {
        "on_remove_pair_w_any_any",
        Observer_on_remove_pair_w_any_any
    },
    {
        "on_add_any",
        Observer_on_add_any
    },
    {
        "on_remove_any",
        Observer_on_remove_any
    },
    {
        "get_filter",
        Observer_get_filter
    },
    {
        "multi_observer_eval_count",
        Observer_multi_observer_eval_count
    },
    {
        "yield_existing_uni_no_this",
        Observer_yield_existing_uni_no_this
    },
    {
        "yield_existing_multi_no_this",
        Observer_yield_existing_multi_no_this
    },
    {
        "observer_no_id_in_scope",
        Observer_observer_no_id_in_scope
    },
    {
        "register_comp_in_emit_named_entity",
        Observer_register_comp_in_emit_named_entity
    },
    {
        "register_comp_w_macro_in_emit_named_entity",
        Observer_register_comp_w_macro_in_emit_named_entity
    },
    {
        "add_to_self_in_emit_entity",
        Observer_add_to_self_in_emit_entity
    },
    {
        "on_set_w_not_tag",
        Observer_on_set_w_not_tag
    },
    {
        "on_set_w_not_component",
        Observer_on_set_w_not_component
    },
    {
        "wildcard_event",
        Observer_wildcard_event
    },
    {
        "register_callback_after_run",
        Observer_register_callback_after_run
    },
    {
        "register_run_after_callback",
        Observer_register_run_after_callback
    },
    {
        "register_callback_after_run_ctx",
        Observer_register_callback_after_run_ctx
    },
    {
        "register_run_after_callback_ctx",
        Observer_register_run_after_callback_ctx
    },
    {
        "on_add_after_new_w_table",
        Observer_on_add_after_new_w_table
    },
    {
        "ref_flag_term_1",
        Observer_ref_flag_term_1
    },
    {
        "ref_flag_term_2",
        Observer_ref_flag_term_2
    },
    {
        "forward_up_flag_term_1",
        Observer_forward_up_flag_term_1
    },
    {
        "forward_up_flag_term_2",
        Observer_forward_up_flag_term_2
    },
    {
        "propagate_up_flag_term_1",
        Observer_propagate_up_flag_term_1
    },
    {
        "propagate_up_flag_term_2",
        Observer_propagate_up_flag_term_2
    },
    {
        "row_flag_term_1",
        Observer_row_flag_term_1
    },
    {
        "row_flag_term_2",
        Observer_row_flag_term_2
    },
    {
        "not_term_w_cached_query",
        Observer_not_term_w_cached_query
    },
    {
        "ref_fields_after_observer_w_fixed_source",
        Observer_ref_fields_after_observer_w_fixed_source
    },
    {
        "on_add_optional",
        Observer_on_add_optional
    },
    {
        "on_remove_optional",
        Observer_on_remove_optional
    },
    {
        "on_add_multi_optional",
        Observer_on_add_multi_optional
    },
    {
        "on_remove_multi_optional",
        Observer_on_remove_multi_optional
    },
    {
        "on_add_multi_only_optional",
        Observer_on_add_multi_only_optional
    },
    {
        "on_add_only_optional_w_other_component",
        Observer_on_add_only_optional_w_other_component
    },
    {
        "on_add_only_optional_w_fixed_source_first",
        Observer_on_add_only_optional_w_fixed_source_first
    },
    {
        "on_remove_multi_only_optional",
        Observer_on_remove_multi_only_optional
    },
    {
        "on_add_multi_observers_w_prefab_instance",
        Observer_on_add_multi_observers_w_prefab_instance
    },
    {
        "on_add_overlapping_multi_observers_w_prefab_instance",
        Observer_on_add_overlapping_multi_observers_w_prefab_instance
    },
    {
        "mask_propagated_component_after_reparent",
        Observer_mask_propagated_component_after_reparent
    },
    {
        "2_up_terms_w_batched_add",
        Observer_2_up_terms_w_batched_add
    },
    {
        "on_table_create",
        Observer_on_table_create
    },
    {
        "on_table_create_is_deferred",
        Observer_on_table_create_is_deferred
    },
    {
        "on_table_create_is_deferred_batched",
        Observer_on_table_create_is_deferred_batched
    },
    {
        "2_children_w_deferred_set",
        Observer_2_children_w_deferred_set
    },
    {
        "on_add_on_set_w_not_term",
        Observer_on_add_on_set_w_not_term
    },
    {
        "on_add_on_set_w_not_2_terms",
        Observer_on_add_on_set_w_not_2_terms
    },
    {
        "observer_w_vars",
        Observer_observer_w_vars
    },
    {
        "observer_w_invalid_expr",
        Observer_observer_w_invalid_expr
    },
    {
        "create_observer_before_in_use_w_delete_component",
        Observer_create_observer_before_in_use_w_delete_component
    },
    {
        "create_observer_after_in_use_w_delete_component",
        Observer_create_observer_after_in_use_w_delete_component
    },
    {
        "create_trivial_component_observer_before_in_use_w_delete_component",
        Observer_create_trivial_component_observer_before_in_use_w_delete_component
    },
    {
        "create_trivial_component_observer_after_in_use_w_delete_component",
        Observer_create_trivial_component_observer_after_in_use_w_delete_component
    },
    {
        "create_trivial_pair_observer_before_in_use_w_delete_component",
        Observer_create_trivial_pair_observer_before_in_use_w_delete_component
    },
    {
        "create_trivial_pair_observer_after_in_use_w_delete_component",
        Observer_create_trivial_pair_observer_after_in_use_w_delete_component
    },
    {
        "create_multi_observer_before_in_use_w_delete_component",
        Observer_create_multi_observer_before_in_use_w_delete_component
    },
    {
        "create_multi_observer_after_in_use_w_delete_component",
        Observer_create_multi_observer_after_in_use_w_delete_component
    },
    {
        "on_set_override_after_on_add",
        Observer_on_set_override_after_on_add
    },
    {
        "on_set_two_overrides_after_on_add",
        Observer_on_set_two_overrides_after_on_add
    },
    {
        "1_term_on_add_is_set",
        Observer_1_term_on_add_is_set
    },
    {
        "1_term_on_remove_is_set",
        Observer_1_term_on_remove_is_set
    },
    {
        "1_term_on_set_is_set",
        Observer_1_term_on_set_is_set
    },
    {
        "1_term_on_add_is_set_component",
        Observer_1_term_on_add_is_set_component
    },
    {
        "1_term_on_remove_is_set_component",
        Observer_1_term_on_remove_is_set_component
    },
    {
        "2_terms_on_add_is_set",
        Observer_2_terms_on_add_is_set
    },
    {
        "2_terms_on_remove_is_set",
        Observer_2_terms_on_remove_is_set
    },
    {
        "2_terms_on_set_is_set",
        Observer_2_terms_on_set_is_set
    },
    {
        "2_terms_on_add_is_set_component",
        Observer_2_terms_on_add_is_set_component
    },
    {
        "2_terms_on_remove_is_set_component",
        Observer_2_terms_on_remove_is_set_component
    },
    {
        "1_term_on_add_yield_existing_is_set",
        Observer_1_term_on_add_yield_existing_is_set
    },
    {
        "1_term_on_add_yield_existing_is_set_component",
        Observer_1_term_on_add_yield_existing_is_set_component
    },
    {
        "1_term_on_set_yield_existing_is_set",
        Observer_1_term_on_set_yield_existing_is_set
    },
    {
        "2_terms_on_add_yield_existing_is_set",
        Observer_2_terms_on_add_yield_existing_is_set
    },
    {
        "2_terms_on_add_yield_existing_is_set_component",
        Observer_2_terms_on_add_yield_existing_is_set_component
    },
    {
        "2_terms_on_set_yield_existing_is_set",
        Observer_2_terms_on_set_yield_existing_is_set
    },
    {
        "2_singleton_terms_on_add",
        Observer_2_singleton_terms_on_add
    },
    {
        "2_singleton_terms_on_remove",
        Observer_2_singleton_terms_on_remove
    },
    {
        "2_singleton_terms_on_set",
        Observer_2_singleton_terms_on_set
    },
    {
        "yield_existing_on_remove",
        Observer_yield_existing_on_remove
    },
    {
        "yield_existing_on_remove_singleton",
        Observer_yield_existing_on_remove_singleton
    },
    {
        "yield_existing_on_remove_static_source",
        Observer_yield_existing_on_remove_static_source
    },
    {
        "yield_existing_on_remove_deleted_static_source",
        Observer_yield_existing_on_remove_deleted_static_source
    },
    {
        "on_set_singleton_set_component_named_entity",
        Observer_on_set_singleton_set_component_named_entity
    },
    {
        "on_add_this_w_singleton_set_after_this",
        Observer_on_add_this_w_singleton_set_after_this
    },
    {
        "on_add_this_w_singleton_set_before_this",
        Observer_on_add_this_w_singleton_set_before_this
    },
    {
        "on_add_this_w_fixed_src_set_after_this",
        Observer_on_add_this_w_fixed_src_set_after_this
    },
    {
        "on_add_this_w_fixed_src_batched",
        Observer_on_add_this_w_fixed_src_batched
    },
    {
        "on_set_this_w_singleton_set_after_2_entities",
        Observer_on_set_this_w_singleton_set_after_2_entities
    },
    {
        "on_remove_this_w_singleton_remove_singleton",
        Observer_on_remove_this_w_singleton_remove_singleton
    },
    {
        "1_term_field_size",
        Observer_1_term_field_size
    },
    {
        "2_terms_field_size",
        Observer_2_terms_field_size
    },
    {
        "1_up_term_field_size",
        Observer_1_up_term_field_size
    },
    {
        "2_up_terms_field_size",
        Observer_2_up_terms_field_size
    },
    {
        "1_fixed_src_term_field_size",
        Observer_1_fixed_src_term_field_size
    },
    {
        "2_fixed_src_terms_field_size",
        Observer_2_fixed_src_terms_field_size
    },
    {
        "1_singleton_term_field_size",
        Observer_1_singleton_term_field_size
    },
    {
        "2_singleton_terms_field_size",
        Observer_2_singleton_terms_field_size
    },
    {
        "1_on_set_overridden_term_field_size",
        Observer_1_on_set_overridden_term_field_size
    },
    {
        "2_on_set_overridden_terms_field_size",
        Observer_2_on_set_overridden_terms_field_size
    },
    {
        "1_on_set_after_remove_overridden_term_field_size",
        Observer_1_on_set_after_remove_overridden_term_field_size
    },
    {
        "2_on_set_after_remove_overridden_terms_field_size",
        Observer_2_on_set_after_remove_overridden_terms_field_size
    },
    {
        "1_on_set_after_remove_overridden_term_field_size_defer",
        Observer_1_on_set_after_remove_overridden_term_field_size_defer
    },
    {
        "2_on_set_after_remove_overridden_terms_field_size_defer",
        Observer_2_on_set_after_remove_overridden_terms_field_size_defer
    },
    {
        "1_term_field_size_w_tag",
        Observer_1_term_field_size_w_tag
    },
    {
        "2_terms_field_size_w_tag",
        Observer_2_terms_field_size_w_tag
    },
    {
        "1_up_term_field_size_w_tag",
        Observer_1_up_term_field_size_w_tag
    },
    {
        "2_up_terms_field_size_w_tag",
        Observer_2_up_terms_field_size_w_tag
    },
    {
        "1_fixed_src_term_field_size_w_tag",
        Observer_1_fixed_src_term_field_size_w_tag
    },
    {
        "2_fixed_src_terms_field_size_w_tag",
        Observer_2_fixed_src_terms_field_size_w_tag
    },
    {
        "1_singleton_term_field_size_w_tag",
        Observer_1_singleton_term_field_size_w_tag
    },
    {
        "2_singleton_terms_field_size_w_tag",
        Observer_2_singleton_terms_field_size_w_tag
    },
    {
        "1_on_set_overridden_term_field_size_w_tag",
        Observer_1_on_set_overridden_term_field_size_w_tag
    },
    {
        "2_on_set_overridden_terms_field_size_w_tag",
        Observer_2_on_set_overridden_terms_field_size_w_tag
    },
    {
        "create_observer_in_observer",
        Observer_create_observer_in_observer
    },
    {
        "on_add_childof_w_parent_component",
        Observer_on_add_childof_w_parent_component
    },
    {
        "on_add_childof_w_parent_component_observer_after_table",
        Observer_on_add_childof_w_parent_component_observer_after_table
    },
    {
        "on_add_childof_wildcard_w_parent_component",
        Observer_on_add_childof_wildcard_w_parent_component
    },
    {
        "on_add_childof_any_w_parent_component",
        Observer_on_add_childof_any_w_parent_component
    },
    {
        "on_remove_childof_w_parent_component",
        Observer_on_remove_childof_w_parent_component
    },
    {
        "on_add_childof_w_parent_component_multi_term",
        Observer_on_add_childof_w_parent_component_multi_term
    },
    {
        "on_add_childof_wildcard_w_parent_component_multi_term",
        Observer_on_add_childof_wildcard_w_parent_component_multi_term
    },
    {
        "on_add_childof_wildcard_w_parent_component_multi_term_after_shrink",
        Observer_on_add_childof_wildcard_w_parent_component_multi_term_after_shrink
    },
    {
        "on_add_childof_wildcard_w_parent_component_multi_term_delete_observer",
        Observer_on_add_childof_wildcard_w_parent_component_multi_term_delete_observer
    },
    {
        "on_add_childof_any_w_parent_component_multi_term",
        Observer_on_add_childof_any_w_parent_component_multi_term
    },
    {
        "on_remove_childof_w_parent_component_multi_term",
        Observer_on_remove_childof_w_parent_component_multi_term
    },
    {
        "up_forward_w_parent_component",
        Observer_up_forward_w_parent_component
    },
    {
        "up_propagate_w_parent_component",
        Observer_up_propagate_w_parent_component
    },
    {
        "up_forward_w_parent_component_2_levels",
        Observer_up_forward_w_parent_component_2_levels
    },
    {
        "up_forward_w_parent_component_2_levels_reverse",
        Observer_up_forward_w_parent_component_2_levels_reverse
    },
    {
        "up_propagate_w_parent_component_2_levels",
        Observer_up_propagate_w_parent_component_2_levels
    },
    {
        "up_forward_w_parent_component_2_levels_mixed_1",
        Observer_up_forward_w_parent_component_2_levels_mixed_1
    },
    {
        "up_forward_w_parent_component_2_levels_mixed_2",
        Observer_up_forward_w_parent_component_2_levels_mixed_2
    },
    {
        "up_propagate_w_parent_component_2_levels_mixed_1",
        Observer_up_propagate_w_parent_component_2_levels_mixed_1
    },
    {
        "up_propagate_w_parent_component_2_levels_mixed_2",
        Observer_up_propagate_w_parent_component_2_levels_mixed_2
    },
    {
        "self_up_forward_w_parent_component",
        Observer_self_up_forward_w_parent_component
    },
    {
        "self_up_propagate_w_parent_component",
        Observer_self_up_propagate_w_parent_component
    },
    {
        "self_up_forward_w_parent_component_2_levels",
        Observer_self_up_forward_w_parent_component_2_levels
    },
    {
        "self_up_forward_w_parent_component_2_levels_reverse",
        Observer_self_up_forward_w_parent_component_2_levels_reverse
    },
    {
        "self_up_propagate_w_parent_component_2_levels",
        Observer_self_up_propagate_w_parent_component_2_levels
    },
    {
        "self_up_forward_w_parent_component_2_levels_mixed_1",
        Observer_self_up_forward_w_parent_component_2_levels_mixed_1
    },
    {
        "self_up_forward_w_parent_component_2_levels_mixed_2",
        Observer_self_up_forward_w_parent_component_2_levels_mixed_2
    },
    {
        "self_up_propagate_w_parent_component_2_levels_mixed_1",
        Observer_self_up_propagate_w_parent_component_2_levels_mixed_1
    },
    {
        "self_up_propagate_w_parent_component_2_levels_mixed_2",
        Observer_self_up_propagate_w_parent_component_2_levels_mixed_2
    },
    {
        "up_forward_w_parent_component_reparent",
        Observer_up_forward_w_parent_component_reparent
    },
    {
        "self_up_forward_w_parent_component_reparent",
        Observer_self_up_forward_w_parent_component_reparent
    },
    {
        "up_propagate_w_parent_component_on_set",
        Observer_up_propagate_w_parent_component_on_set
    },
    {
        "self_up_propagate_w_parent_component_on_set",
        Observer_self_up_propagate_w_parent_component_on_set
    },
    {
        "up_forward_w_recycled_tag_generation_collision",
        Observer_up_forward_w_recycled_tag_generation_collision
    },
    {
        "on_add_w_recycled_component_generation_collision",
        Observer_on_add_w_recycled_component_generation_collision
    },
    {
        "forward_up_propagate_w_field",
        Observer_forward_up_propagate_w_field
    },
    {
        "parent_on_set_w_exclusive_pair",
        Observer_parent_on_set_w_exclusive_pair
    },
    {
        "cache_test_1",
        Observer_cache_test_1
    },
    {
        "cache_test_2",
        Observer_cache_test_2
    },
    {
        "cache_test_3",
        Observer_cache_test_3
    },
    {
        "cache_test_4",
        Observer_cache_test_4
    },
    {
        "cache_test_5",
        Observer_cache_test_5
    },
    {
        "cache_test_6",
        Observer_cache_test_6
    },
    {
        "cache_test_7",
        Observer_cache_test_7
    },
    {
        "cache_test_8",
        Observer_cache_test_8
    },
    {
        "cache_test_9",
        Observer_cache_test_9
    },
    {
        "cache_test_10",
        Observer_cache_test_10
    },
    {
        "cache_test_11",
        Observer_cache_test_11
    },
    {
        "cache_test_12",
        Observer_cache_test_12
    },
    {
        "cache_test_13",
        Observer_cache_test_13
    },
    {
        "cache_test_14",
        Observer_cache_test_14
    },
    {
        "cache_test_15",
        Observer_cache_test_15
    },
    {
        "cache_test_16",
        Observer_cache_test_16
    },
    {
        "cache_test_17",
        Observer_cache_test_17
    },
    {
        "multi_term_on_set_w_base_and_3_instances_in_different_tables",
        Observer_multi_term_on_set_w_base_and_3_instances_in_different_tables
    },
    {
        "propagate_isa_two_bases_dirty_reachable_cache",
        Observer_propagate_isa_two_bases_dirty_reachable_cache
    },
    {
        "propagate_on_set_2_lvls",
        Observer_propagate_on_set_2_lvls
    },
    {
        "propagate_on_set_2_lvls_2_terms",
        Observer_propagate_on_set_2_lvls_2_terms
    },
    {
        "propagate_masked_add_to_grandparent",
        Observer_propagate_masked_add_to_grandparent
    },
    {
        "propagate_masked_remove_from_grandparent",
        Observer_propagate_masked_remove_from_grandparent
    },
    {
        "propagate_add_to_grandparent_invoked_for_parent",
        Observer_propagate_add_to_grandparent_invoked_for_parent
    },
    {
        "propagate_up_add_to_parent_w_child_owned",
        Observer_propagate_up_add_to_parent_w_child_owned
    },
    {
        "propagate_self_up_add_to_parent_w_child_owned",
        Observer_propagate_self_up_add_to_parent_w_child_owned
    },
    {
        "propagate_up_remove_from_parent_w_child_owned",
        Observer_propagate_up_remove_from_parent_w_child_owned
    },
    {
        "propagate_self_up_remove_from_parent_w_child_owned",
        Observer_propagate_self_up_remove_from_parent_w_child_owned
    },
    {
        "propagate_remove_from_parent_w_grandparent_owned",
        Observer_propagate_remove_from_parent_w_grandparent_owned
    },
    {
        "propagate_add_to_parent_w_grandparent_owned",
        Observer_propagate_add_to_parent_w_grandparent_owned
    },
    {
        "propagate_add_to_grandparent",
        Observer_propagate_add_to_grandparent
    },
    {
        "propagate_remove_from_grandparent",
        Observer_propagate_remove_from_grandparent
    },
    {
        "propagate_add_to_parent_w_subtree",
        Observer_propagate_add_to_parent_w_subtree
    },
    {
        "propagate_add_stops_at_owned_table",
        Observer_propagate_add_stops_at_owned_table
    },
    {
        "propagate_reparent_w_both_parents_owned",
        Observer_propagate_reparent_w_both_parents_owned
    },
    {
        "propagate_reparent_from_owned_to_empty_parent",
        Observer_propagate_reparent_from_owned_to_empty_parent
    },
    {
        "propagate_reparent_from_empty_to_owned_parent",
        Observer_propagate_reparent_from_empty_to_owned_parent
    },
    {
        "propagate_reparent_parent_w_subtree",
        Observer_propagate_reparent_parent_w_subtree
    },
    {
        "propagate_unparent_w_parent_owned",
        Observer_propagate_unparent_w_parent_owned
    },
    {
        "propagate_remove_first_wildcard_pair",
        Observer_propagate_remove_first_wildcard_pair
    },
    {
        "propagate_add_second_wildcard_pair",
        Observer_propagate_add_second_wildcard_pair
    },
    {
        "propagate_isa_add_to_base",
        Observer_propagate_isa_add_to_base
    },
    {
        "propagate_isa_remove_from_base",
        Observer_propagate_isa_remove_from_base
    },
    {
        "propagate_isa_remove_from_base_w_second_base",
        Observer_propagate_isa_remove_from_base_w_second_base
    },
    {
        "propagate_isa_add_to_second_base",
        Observer_propagate_isa_add_to_second_base
    },
    {
        "propagate_isa_masked_add_to_base_of_base",
        Observer_propagate_isa_masked_add_to_base_of_base
    },
    {
        "propagate_isa_add_to_base_of_base",
        Observer_propagate_isa_add_to_base_of_base
    },
    {
        "propagate_custom_rel_add_to_target",
        Observer_propagate_custom_rel_add_to_target
    },
    {
        "propagate_custom_rel_remove_from_target",
        Observer_propagate_custom_rel_remove_from_target
    },
    {
        "propagate_custom_rel_masked_add",
        Observer_propagate_custom_rel_masked_add
    },
    {
        "propagate_add_to_grandparent_w_parent_inherited",
        Observer_propagate_add_to_grandparent_w_parent_inherited
    },
    {
        "single_term_observer_w_var_get_var_pair_second_on_add",
        Observer_single_term_observer_w_var_get_var_pair_second_on_add
    },
    {
        "single_term_observer_w_var_get_var_pair_second_on_remove",
        Observer_single_term_observer_w_var_get_var_pair_second_on_remove
    },
    {
        "single_term_observer_w_var_get_var_pair_first_on_add",
        Observer_single_term_observer_w_var_get_var_pair_first_on_add
    },
    {
        "single_term_observer_w_var_get_var_pair_both_vars_on_add",
        Observer_single_term_observer_w_var_get_var_pair_both_vars_on_add
    },
    {
        "single_term_observer_w_var_get_var_pair_second_on_set",
        Observer_single_term_observer_w_var_get_var_pair_second_on_set
    },
    {
        "single_term_observer_w_var_get_var_pair_second_w_generation",
        Observer_single_term_observer_w_var_get_var_pair_second_w_generation
    },
    {
        "single_term_observer_w_var_get_var_nested_invoke",
        Observer_single_term_observer_w_var_get_var_nested_invoke
    },
    {
        "single_term_observer_w_var_get_var_pair_second_on_delete_target",
        Observer_single_term_observer_w_var_get_var_pair_second_on_delete_target
    },
    {
        "single_term_observer_wo_var_invoked_once_per_event",
        Observer_single_term_observer_wo_var_invoked_once_per_event
    },
    {
        "on_set_up_then_parent_move_add_grandchild",
        Observer_on_set_up_then_parent_move_add_grandchild
    },
    {
        "not_term_on_remove_add_negated_id_in_populated_table",
        Observer_not_term_on_remove_add_negated_id_in_populated_table
    },
    {
        "not_term_on_add_remove_negated_id_in_populated_table",
        Observer_not_term_on_add_remove_negated_id_in_populated_table
    },
    {
        "not_term_on_remove_add_negated_id_in_populated_table_w_data",
        Observer_not_term_on_remove_add_negated_id_in_populated_table_w_data
    },
    {
        "not_term_on_add_remove_negated_id_in_populated_table_w_data",
        Observer_not_term_on_add_remove_negated_id_in_populated_table_w_data
    },
    {
        "on_remove_delete_other_in_same_table_on_delete",
        Observer_on_remove_delete_other_in_same_table_on_delete
    },
    {
        "on_remove_delete_other_in_same_table_on_remove",
        Observer_on_remove_delete_other_in_same_table_on_remove
    },
    {
        "no_terms_custom_event",
        Observer_no_terms_custom_event
    },
    {
        "no_terms_custom_event_w_src",
        Observer_no_terms_custom_event_w_src
    },
    {
        "no_terms_on_add",
        Observer_no_terms_on_add
    },
    {
        "not_term_on_remove_batched_w_remove",
        Observer_not_term_on_remove_batched_w_remove
    },
    {
        "not_term_on_add_batched_w_add",
        Observer_not_term_on_add_batched_w_add
    },
    {
        "not_term_on_remove_other_entity_matches_up_parent",
        Observer_not_term_on_remove_other_entity_matches_up_parent
    },
    {
        "not_term_on_remove_other_entity_matches_dont_fragment",
        Observer_not_term_on_remove_other_entity_matches_dont_fragment
    },
    {
        "on_add_dont_fragment_rel_w_var_target",
        Observer_on_add_dont_fragment_rel_w_var_target
    },
    {
        "up_observer_propagated_other_rel_restores_state",
        Observer_up_observer_propagated_other_rel_restores_state
    },
    {
        "emit_parent_component_whole_table",
        Observer_emit_parent_component_whole_table
    },
    {
        "global_observer_run_w_iter_next",
        Observer_global_observer_run_w_iter_next
    },
    {
        "on_add_up_isa_adds_to_base",
        Observer_on_add_up_isa_adds_to_base
    },
    {
        "on_add_up_isa_removes_from_base",
        Observer_on_add_up_isa_removes_from_base
    },
    {
        "on_add_up_isa_removes_from_base_propagate",
        Observer_on_add_up_isa_removes_from_base_propagate
    },
    {
        "on_add_up_isa_adds_to_base_propagate",
        Observer_on_add_up_isa_adds_to_base_propagate
    },
    {
        "yield_existing_deletes_other_observer",
        Observer_yield_existing_deletes_other_observer
    },
    {
        "on_remove_up_delete_grandparent_nonfragmenting",
        Observer_on_remove_up_delete_grandparent_nonfragmenting
    },
    {
        "multi_observer_event_id_past_int32_max",
        Observer_multi_observer_event_id_past_int32_max
    },
    {
        "on_remove_other_table_on_delete",
        Observer_on_remove_other_table_on_delete
    },
    {
        "on_remove_other_table_on_delete_with",
        Observer_on_remove_other_table_on_delete_with
    },
    {
        "on_remove_other_table_on_delete_w_parent",
        Observer_on_remove_other_table_on_delete_w_parent
    },
    {
        "wildcard_observer_w_dont_keep_alive_delete_relationship",
        Observer_wildcard_observer_w_dont_keep_alive_delete_relationship
    },
    {
        "on_add_new_table_after_delete_wildcard_event_observer",
        Observer_on_add_new_table_after_delete_wildcard_event_observer
    },
    {
        "on_remove_2_terms_up_delete_parent_by_dont_fragment_target",
        Observer_on_remove_2_terms_up_delete_parent_by_dont_fragment_target
    },
    {
        "on_add_observer_delete_entity_during_set",
        Observer_on_add_observer_delete_entity_during_set
    },
    {
        "field_is_writeonly_1_component",
        Observer_field_is_writeonly_1_component
    },
    {
        "or_w_childof_0_as_last_term",
        Observer_or_w_childof_0_as_last_term
    },
    {
        "or_w_childof_0_as_first_term",
        Observer_or_w_childof_0_as_first_term
    },
    {
        "run_iter_fini_w_other_observers",
        Observer_run_iter_fini_w_other_observers
    },
    {
        "on_remove_dont_fragment_pair_after_delete_target",
        Observer_on_remove_dont_fragment_pair_after_delete_target
    },
    {
        "get_this_var_1_term",
        Observer_get_this_var_1_term
    },
    {
        "get_this_var_2_terms",
        Observer_get_this_var_2_terms
    },
    {
        "childof_0_src_table_only",
        Observer_childof_0_src_table_only
    },
    {
        "on_table_create_add_to_entity_that_creates_table",
        Observer_on_table_create_add_to_entity_that_creates_table
    },
    {
        "on_remove_2_terms_childof_remove_all_from_multiple_children",
        Observer_on_remove_2_terms_childof_remove_all_from_multiple_children
    },
    {
        "on_remove_replaced_exclusive_pair_after_replacing",
        Observer_on_remove_replaced_exclusive_pair_after_replacing
    },
    {
        "on_remove_replaced_childof_after_replacing",
        Observer_on_remove_replaced_childof_after_replacing
    },
    {
        "run_iter_fini_2_terms",
        Observer_run_iter_fini_2_terms
    },
    {
        "on_add_up_childof_after_add_other_traversable_pair_to_parent",
        Observer_on_add_up_childof_after_add_other_traversable_pair_to_parent
    }
};

bake_test_case ObserverOnSet_testcases[] = {
    {
        "set_1_of_1",
        ObserverOnSet_set_1_of_1
    },
    {
        "set_1_of_2",
        ObserverOnSet_set_1_of_2
    },
    {
        "set_1_of_3",
        ObserverOnSet_set_1_of_3
    },
    {
        "set_1_of_2_1_from_base",
        ObserverOnSet_set_1_of_2_1_from_base
    },
    {
        "set_1_of_3_1_from_base",
        ObserverOnSet_set_1_of_3_1_from_base
    },
    {
        "add_base",
        ObserverOnSet_add_base
    },
    {
        "add_base_to_1_overridden",
        ObserverOnSet_add_base_to_1_overridden
    },
    {
        "add_base_to_2_overridden",
        ObserverOnSet_add_base_to_2_overridden
    },
    {
        "add_base_to_1_of_2_overridden",
        ObserverOnSet_add_base_to_1_of_2_overridden
    },
    {
        "on_set_after_remove_override",
        ObserverOnSet_on_set_after_remove_override
    },
    {
        "on_set_after_remove_override_isa_before_add",
        ObserverOnSet_on_set_after_remove_override_isa_before_add
    },
    {
        "on_set_w_override_after_delete",
        ObserverOnSet_on_set_w_override_after_delete
    },
    {
        "on_set_w_override_after_clear",
        ObserverOnSet_on_set_w_override_after_clear
    },
    {
        "on_set_w_override_after_delete_w_ecs_init",
        ObserverOnSet_on_set_w_override_after_delete_w_ecs_init
    },
    {
        "on_set_w_2_overrides",
        ObserverOnSet_on_set_w_2_overrides
    },
    {
        "no_set_after_remove_base",
        ObserverOnSet_no_set_after_remove_base
    },
    {
        "add_to_current_in_on_set",
        ObserverOnSet_add_to_current_in_on_set
    },
    {
        "remove_from_current_in_on_set",
        ObserverOnSet_remove_from_current_in_on_set
    },
    {
        "remove_set_component_in_on_set",
        ObserverOnSet_remove_set_component_in_on_set
    },
    {
        "match_table_created_w_add_in_on_set",
        ObserverOnSet_match_table_created_w_add_in_on_set
    },
    {
        "set_optional",
        ObserverOnSet_set_optional
    },
    {
        "set_optional_one_term",
        ObserverOnSet_set_optional_one_term
    },
    {
        "set_optional_one_term_16_bytes",
        ObserverOnSet_set_optional_one_term_16_bytes
    },
    {
        "set_from_nothing",
        ObserverOnSet_set_from_nothing
    },
    {
        "add_0_entity_in_on_set",
        ObserverOnSet_add_0_entity_in_on_set
    },
    {
        "on_set_prefab",
        ObserverOnSet_on_set_prefab
    },
    {
        "on_set_event_for_auto_override",
        ObserverOnSet_on_set_event_for_auto_override
    },
    {
        "on_set_event_for_auto_override_self_up",
        ObserverOnSet_on_set_event_for_auto_override_self_up
    },
    {
        "on_set_event_for_remove_override",
        ObserverOnSet_on_set_event_for_remove_override
    },
    {
        "on_set_event_for_remove_override_self_up",
        ObserverOnSet_on_set_event_for_remove_override_self_up
    }
};

bake_test_case TriggerOnAdd_testcases[] = {
    {
        "new_match_1_of_1",
        TriggerOnAdd_new_match_1_of_1
    },
    {
        "new_match_1_of_2",
        TriggerOnAdd_new_match_1_of_2
    },
    {
        "new_no_match_1",
        TriggerOnAdd_new_no_match_1
    },
    {
        "new_w_count_match_1_of_1",
        TriggerOnAdd_new_w_count_match_1_of_1
    },
    {
        "add_match_1_of_1",
        TriggerOnAdd_add_match_1_of_1
    },
    {
        "add_match_1_of_2",
        TriggerOnAdd_add_match_1_of_2
    },
    {
        "add_no_match_1",
        TriggerOnAdd_add_no_match_1
    },
    {
        "set_match_1_of_1",
        TriggerOnAdd_set_match_1_of_1
    },
    {
        "set_no_match_1",
        TriggerOnAdd_set_no_match_1
    },
    {
        "clone_match_1_of_1",
        TriggerOnAdd_clone_match_1_of_1
    },
    {
        "clone_match_1_of_2",
        TriggerOnAdd_clone_match_1_of_2
    },
    {
        "add_again_1",
        TriggerOnAdd_add_again_1
    },
    {
        "set_again_1",
        TriggerOnAdd_set_again_1
    },
    {
        "add_again_2",
        TriggerOnAdd_add_again_2
    },
    {
        "override_after_add_in_on_add",
        TriggerOnAdd_override_after_add_in_on_add
    },
    {
        "set_after_add_in_on_add",
        TriggerOnAdd_set_after_add_in_on_add
    },
    {
        "add_again_in_progress",
        TriggerOnAdd_add_again_in_progress
    },
    {
        "add_in_progress_before_system_def",
        TriggerOnAdd_add_in_progress_before_system_def
    },
    {
        "2_systems_w_table_creation",
        TriggerOnAdd_2_systems_w_table_creation
    },
    {
        "2_systems_w_table_creation_in_progress",
        TriggerOnAdd_2_systems_w_table_creation_in_progress
    },
    {
        "sys_context",
        TriggerOnAdd_sys_context
    },
    {
        "get_sys_context_from_param",
        TriggerOnAdd_get_sys_context_from_param
    },
    {
        "on_add_in_on_add",
        TriggerOnAdd_on_add_in_on_add
    },
    {
        "on_remove_in_on_add",
        TriggerOnAdd_on_remove_in_on_add
    },
    {
        "on_set_in_on_add",
        TriggerOnAdd_on_set_in_on_add
    },
    {
        "on_add_in_on_update",
        TriggerOnAdd_on_add_in_on_update
    },
    {
        "emplace",
        TriggerOnAdd_emplace
    },
    {
        "add_after_delete_trigger",
        TriggerOnAdd_add_after_delete_trigger
    },
    {
        "add_after_delete_wildcard_id_trigger",
        TriggerOnAdd_add_after_delete_wildcard_id_trigger
    }
};

bake_test_case TriggerOnRemove_testcases[] = {
    {
        "remove",
        TriggerOnRemove_remove
    },
    {
        "remove_no_match",
        TriggerOnRemove_remove_no_match
    },
    {
        "delete",
        TriggerOnRemove_delete
    },
    {
        "delete_no_match",
        TriggerOnRemove_delete_no_match
    },
    {
        "remove_watched",
        TriggerOnRemove_remove_watched
    },
    {
        "delete_watched",
        TriggerOnRemove_delete_watched
    },
    {
        "on_remove_in_on_update",
        TriggerOnRemove_on_remove_in_on_update
    },
    {
        "valid_entity_after_delete",
        TriggerOnRemove_valid_entity_after_delete
    },
    {
        "remove_after_delete_trigger",
        TriggerOnRemove_remove_after_delete_trigger
    },
    {
        "remove_after_delete_wildcard_id_trigger",
        TriggerOnRemove_remove_after_delete_wildcard_id_trigger
    },
    {
        "has_removed_tag_trigger_1_tag",
        TriggerOnRemove_has_removed_tag_trigger_1_tag
    },
    {
        "has_removed_tag_trigger_2_tags",
        TriggerOnRemove_has_removed_tag_trigger_2_tags
    }
};

bake_test_case TriggerOnSet_testcases[] = {
    {
        "set",
        TriggerOnSet_set
    },
    {
        "set_new",
        TriggerOnSet_set_new
    },
    {
        "set_again",
        TriggerOnSet_set_again
    },
    {
        "clone",
        TriggerOnSet_clone
    },
    {
        "clone_w_value",
        TriggerOnSet_clone_w_value
    },
    {
        "set_and_add_system",
        TriggerOnSet_set_and_add_system
    },
    {
        "on_set_after_override",
        TriggerOnSet_on_set_after_override
    },
    {
        "on_set_after_override_w_new",
        TriggerOnSet_on_set_after_override_w_new
    },
    {
        "on_set_after_override_w_new_w_count",
        TriggerOnSet_on_set_after_override_w_new_w_count
    },
    {
        "on_set_after_override_1_of_2_overridden",
        TriggerOnSet_on_set_after_override_1_of_2_overridden
    },
    {
        "on_set_after_remove_override",
        TriggerOnSet_on_set_after_remove_override
    },
    {
        "emplace",
        TriggerOnSet_emplace
    }
};

bake_test_case Monitor_testcases[] = {
    {
        "1_comp",
        Monitor_1_comp
    },
    {
        "2_comps",
        Monitor_2_comps
    },
    {
        "1_comp_1_not",
        Monitor_1_comp_1_not
    },
    {
        "1_parent",
        Monitor_1_parent
    },
    {
        "1_comp_1_parent",
        Monitor_1_comp_1_parent
    },
    {
        "1_comp_prefab_new",
        Monitor_1_comp_prefab_new
    },
    {
        "1_comp_prefab_add",
        Monitor_1_comp_prefab_add
    },
    {
        "monitor_w_and",
        Monitor_monitor_w_and
    },
    {
        "monitor_w_or",
        Monitor_monitor_w_or
    },
    {
        "monitor_w_not",
        Monitor_monitor_w_not
    },
    {
        "monitor_w_optional",
        Monitor_monitor_w_optional
    },
    {
        "monitor_w_superset",
        Monitor_monitor_w_superset
    },
    {
        "monitor_w_self_superset",
        Monitor_monitor_w_self_superset
    },
    {
        "monitor_w_wildcard",
        Monitor_monitor_w_wildcard
    },
    {
        "monitor_at_fini",
        Monitor_monitor_at_fini
    },
    {
        "monitor_other_table",
        Monitor_monitor_other_table
    },
    {
        "monitor_component",
        Monitor_monitor_component
    },
    {
        "yield_existing",
        Monitor_yield_existing
    },
    {
        "monitor_w_not_childof_wildcard",
        Monitor_monitor_w_not_childof_wildcard
    },
    {
        "monitor_w_neq_name",
        Monitor_monitor_w_neq_name
    },
    {
        "monitor_w_parent_nonfragmenting_reparent",
        Monitor_monitor_w_parent_nonfragmenting_reparent
    },
    {
        "not_only_new_empty",
        Monitor_not_only_new_empty
    },
    {
        "not_only_delete_empty",
        Monitor_not_only_delete_empty
    },
    {
        "not_only_delete_w_component",
        Monitor_not_only_delete_w_component
    },
    {
        "not_only_add_component",
        Monitor_not_only_add_component
    },
    {
        "not_only_new_child",
        Monitor_not_only_new_child
    },
    {
        "not_only_delete_child",
        Monitor_not_only_delete_child
    },
    {
        "optional_only_new_empty",
        Monitor_optional_only_new_empty
    },
    {
        "optional_only_delete_w_component",
        Monitor_optional_only_delete_w_component
    },
    {
        "on_add_any_not_invoked_for_new_empty",
        Monitor_on_add_any_not_invoked_for_new_empty
    },
    {
        "on_remove_any_not_invoked_for_delete_empty",
        Monitor_on_remove_any_not_invoked_for_delete_empty
    },
    {
        "delete_pair_target_in_use",
        Monitor_delete_pair_target_in_use
    },
    {
        "dont_keep_alive_delete_pair_target",
        Monitor_dont_keep_alive_delete_pair_target
    },
    {
        "dont_keep_alive_single_term_delete_target",
        Monitor_dont_keep_alive_single_term_delete_target
    },
    {
        "not_only_w_run_bypass_query",
        Monitor_not_only_w_run_bypass_query
    },
    {
        "childof_not_add_remove_not",
        Monitor_childof_not_add_remove_not
    },
    {
        "childof_not_add_remove_not_nonfragmenting",
        Monitor_childof_not_add_remove_not_nonfragmenting
    },
    {
        "childof_not_sibling_nonfragmenting",
        Monitor_childof_not_sibling_nonfragmenting
    },
    {
        "childof_not_reparent",
        Monitor_childof_not_reparent
    },
    {
        "childof_not_reparent_nonfragmenting",
        Monitor_childof_not_reparent_nonfragmenting
    },
    {
        "childof_not_new_w_not",
        Monitor_childof_not_new_w_not
    },
    {
        "childof_not_delete",
        Monitor_childof_not_delete
    },
    {
        "childof_not_delete_nonfragmenting",
        Monitor_childof_not_delete_nonfragmenting
    },
    {
        "childof_component_not_nonfragmenting",
        Monitor_childof_component_not_nonfragmenting
    },
    {
        "monitor_adds_to_entity_from_entity_init",
        Monitor_monitor_adds_to_entity_from_entity_init
    },
    {
        "childof_wildcard_delete_nonfragmenting",
        Monitor_childof_wildcard_delete_nonfragmenting
    },
    {
        "up_delete_grandparent_nonfragmenting",
        Monitor_up_delete_grandparent_nonfragmenting
    },
    {
        "or_chain_first_delete",
        Monitor_or_chain_first_delete
    },
    {
        "or_chain_first_clear",
        Monitor_or_chain_first_clear
    },
    {
        "new_entity_on_stage_in_monitor_w_not_term",
        Monitor_new_entity_on_stage_in_monitor_w_not_term
    }
};

bake_test_case Prefab_testcases[] = {
    {
        "disable_prefab_w_isa_variant",
        Prefab_disable_prefab_w_isa_variant
    },
    {
        "new_w_prefab",
        Prefab_new_w_prefab
    },
    {
        "new_w_count_prefab",
        Prefab_new_w_count_prefab
    },
    {
        "new_w_type_w_prefab",
        Prefab_new_w_type_w_prefab
    },
    {
        "add_prefab",
        Prefab_add_prefab
    },
    {
        "remove_prefab_after_new",
        Prefab_remove_prefab_after_new
    },
    {
        "remove_prefab_after_add",
        Prefab_remove_prefab_after_add
    },
    {
        "override_component",
        Prefab_override_component
    },
    {
        "override_remove_component",
        Prefab_override_remove_component
    },
    {
        "override_2_of_3_components_1_self",
        Prefab_override_2_of_3_components_1_self
    },
    {
        "new_type_w_1_override",
        Prefab_new_type_w_1_override
    },
    {
        "new_type_w_2_overrides",
        Prefab_new_type_w_2_overrides
    },
    {
        "get_ptr_prefab",
        Prefab_get_ptr_prefab
    },
    {
        "iterate_w_prefab_shared",
        Prefab_iterate_w_prefab_shared
    },
    {
        "match_entity_prefab_w_system_optional",
        Prefab_match_entity_prefab_w_system_optional
    },
    {
        "prefab_in_system_expr",
        Prefab_prefab_in_system_expr
    },
    {
        "dont_match_prefab",
        Prefab_dont_match_prefab
    },
    {
        "has_on_instantiate_override",
        Prefab_has_on_instantiate_override
    },
    {
        "has_on_instantiate_inherit",
        Prefab_has_on_instantiate_inherit
    },
    {
        "has_on_instantiate_dont_inherit",
        Prefab_has_on_instantiate_dont_inherit
    },
    {
        "new_w_count_w_override",
        Prefab_new_w_count_w_override
    },
    {
        "new_w_count_w_override_w_on_set_hook",
        Prefab_new_w_count_w_override_w_on_set_hook
    },
    {
        "override_2_components_different_size",
        Prefab_override_2_components_different_size
    },
    {
        "ignore_prefab_parent_component",
        Prefab_ignore_prefab_parent_component
    },
    {
        "match_table_created_in_progress",
        Prefab_match_table_created_in_progress
    },
    {
        "prefab_w_1_child",
        Prefab_prefab_w_1_child
    },
    {
        "prefab_w_2_children",
        Prefab_prefab_w_2_children
    },
    {
        "prefab_w_grandchild",
        Prefab_prefab_w_grandchild
    },
    {
        "prefab_tree_1_2_1",
        Prefab_prefab_tree_1_2_1
    },
    {
        "prefab_w_base_w_child",
        Prefab_prefab_w_base_w_child
    },
    {
        "prefab_w_child_w_base",
        Prefab_prefab_w_child_w_base
    },
    {
        "prefab_w_child_w_base_w_children",
        Prefab_prefab_w_child_w_base_w_children
    },
    {
        "prefab_w_child_new_w_count",
        Prefab_prefab_w_child_new_w_count
    },
    {
        "prefab_auto_override_child_component",
        Prefab_prefab_auto_override_child_component
    },
    {
        "ignore_on_add",
        Prefab_ignore_on_add
    },
    {
        "ignore_on_remove",
        Prefab_ignore_on_remove
    },
    {
        "ignore_on_set",
        Prefab_ignore_on_set
    },
    {
        "on_set_on_instance",
        Prefab_on_set_on_instance
    },
    {
        "instantiate_in_progress",
        Prefab_instantiate_in_progress
    },
    {
        "copy_from_prefab_in_progress",
        Prefab_copy_from_prefab_in_progress
    },
    {
        "copy_from_prefab_first_instance_in_progress",
        Prefab_copy_from_prefab_first_instance_in_progress
    },
    {
        "ref_after_realloc",
        Prefab_ref_after_realloc
    },
    {
        "revalidate_ref_w_mixed_table_refs",
        Prefab_revalidate_ref_w_mixed_table_refs
    },
    {
        "no_overwrite_on_2nd_add",
        Prefab_no_overwrite_on_2nd_add
    },
    {
        "no_overwrite_on_2nd_add_in_progress",
        Prefab_no_overwrite_on_2nd_add_in_progress
    },
    {
        "no_instantiate_on_2nd_add",
        Prefab_no_instantiate_on_2nd_add
    },
    {
        "no_instantiate_on_2nd_add_in_progress",
        Prefab_no_instantiate_on_2nd_add_in_progress
    },
    {
        "nested_prefab_in_progress_w_count",
        Prefab_nested_prefab_in_progress_w_count
    },
    {
        "nested_prefab_in_progress_w_count_set_after_override",
        Prefab_nested_prefab_in_progress_w_count_set_after_override
    },
    {
        "get_ptr_from_prefab_from_new_table_in_progress",
        Prefab_get_ptr_from_prefab_from_new_table_in_progress
    },
    {
        "match_base",
        Prefab_match_base
    },
    {
        "match_base_after_add_in_prev_phase",
        Prefab_match_base_after_add_in_prev_phase
    },
    {
        "override_watched_prefab",
        Prefab_override_watched_prefab
    },
    {
        "rematch_twice",
        Prefab_rematch_twice
    },
    {
        "add_to_empty_base_in_system",
        Prefab_add_to_empty_base_in_system
    },
    {
        "inherit_disabled",
        Prefab_inherit_disabled
    },
    {
        "clone_after_inherit_in_on_add",
        Prefab_clone_after_inherit_in_on_add
    },
    {
        "override_from_nested",
        Prefab_override_from_nested
    },
    {
        "create_multiple_nested_w_on_set",
        Prefab_create_multiple_nested_w_on_set
    },
    {
        "create_multiple_nested_w_on_set_in_progress",
        Prefab_create_multiple_nested_w_on_set_in_progress
    },
    {
        "single_on_set_on_child_w_override",
        Prefab_single_on_set_on_child_w_override
    },
    {
        "auto_override",
        Prefab_auto_override
    },
    {
        "auto_override_2",
        Prefab_auto_override_2
    },
    {
        "auto_override_nested",
        Prefab_auto_override_nested
    },
    {
        "auto_override_pair",
        Prefab_auto_override_pair
    },
    {
        "auto_override_pair_w_component",
        Prefab_auto_override_pair_w_component
    },
    {
        "auto_override_2_pairs",
        Prefab_auto_override_2_pairs
    },
    {
        "auto_override_2_pairs_w_component",
        Prefab_auto_override_2_pairs_w_component
    },
    {
        "auto_override_2_pairs_same_obj",
        Prefab_auto_override_2_pairs_same_obj
    },
    {
        "prefab_instanceof_hierarchy",
        Prefab_prefab_instanceof_hierarchy
    },
    {
        "override_tag",
        Prefab_override_tag
    },
    {
        "empty_prefab",
        Prefab_empty_prefab
    },
    {
        "instanceof_0",
        Prefab_instanceof_0
    },
    {
        "instantiate_empty_child_table",
        Prefab_instantiate_empty_child_table
    },
    {
        "instantiate_emptied_child_table",
        Prefab_instantiate_emptied_child_table
    },
    {
        "override_2_prefabs",
        Prefab_override_2_prefabs
    },
    {
        "rematch_after_add_instanceof_to_parent",
        Prefab_rematch_after_add_instanceof_to_parent
    },
    {
        "child_of_instance",
        Prefab_child_of_instance
    },
    {
        "rematch_after_prefab_delete",
        Prefab_rematch_after_prefab_delete
    },
    {
        "add_tag_w_low_id_to_instance",
        Prefab_add_tag_w_low_id_to_instance
    },
    {
        "get_type_after_base_add",
        Prefab_get_type_after_base_add
    },
    {
        "get_type_after_recycled_base_add",
        Prefab_get_type_after_recycled_base_add
    },
    {
        "new_w_recycled_base",
        Prefab_new_w_recycled_base
    },
    {
        "add_recycled_base",
        Prefab_add_recycled_base
    },
    {
        "remove_recycled_base",
        Prefab_remove_recycled_base
    },
    {
        "get_from_recycled_base",
        Prefab_get_from_recycled_base
    },
    {
        "override_from_recycled_base",
        Prefab_override_from_recycled_base
    },
    {
        "remove_override_from_recycled_base",
        Prefab_remove_override_from_recycled_base
    },
    {
        "instantiate_tree_from_recycled_base",
        Prefab_instantiate_tree_from_recycled_base
    },
    {
        "rematch_after_add_to_recycled_base",
        Prefab_rematch_after_add_to_recycled_base
    },
    {
        "get_tag_from_2nd_base",
        Prefab_get_tag_from_2nd_base
    },
    {
        "get_component_from_2nd_base",
        Prefab_get_component_from_2nd_base
    },
    {
        "get_component_from_1st_base",
        Prefab_get_component_from_1st_base
    },
    {
        "get_component_from_2nd_base_of_base",
        Prefab_get_component_from_2nd_base_of_base
    },
    {
        "get_component_from_1st_base_of_base",
        Prefab_get_component_from_1st_base_of_base
    },
    {
        "get_component_from_2nd_base_prefab_base",
        Prefab_get_component_from_2nd_base_prefab_base
    },
    {
        "get_component_from_1st_base_prefab_base",
        Prefab_get_component_from_1st_base_prefab_base
    },
    {
        "get_component_from_2nd_base_of_base_prefab_base",
        Prefab_get_component_from_2nd_base_of_base_prefab_base
    },
    {
        "get_component_from_1st_base_of_base_prefab_base",
        Prefab_get_component_from_1st_base_of_base_prefab_base
    },
    {
        "fail_on_override_final",
        Prefab_fail_on_override_final
    },
    {
        "instantiate_tree_once",
        Prefab_instantiate_tree_once
    },
    {
        "nested_prefab_w_named_children",
        Prefab_nested_prefab_w_named_children
    },
    {
        "dont_copy_children_for_non_prefab_base",
        Prefab_dont_copy_children_for_non_prefab_base
    },
    {
        "get_component_pair_from_base",
        Prefab_get_component_pair_from_base
    },
    {
        "get_component_pair_from_prefab_base",
        Prefab_get_component_pair_from_prefab_base
    },
    {
        "override_dont_inherit",
        Prefab_override_dont_inherit
    },
    {
        "prefab_child_w_dont_inherit_component",
        Prefab_prefab_child_w_dont_inherit_component
    },
    {
        "prefab_child_override",
        Prefab_prefab_child_override
    },
    {
        "prefab_child_override_w_exclusive_pair",
        Prefab_prefab_child_override_w_exclusive_pair
    },
    {
        "override_twice_w_add",
        Prefab_override_twice_w_add
    },
    {
        "override_twice_w_set",
        Prefab_override_twice_w_set
    },
    {
        "auto_override_copy_once",
        Prefab_auto_override_copy_once
    },
    {
        "always_override",
        Prefab_always_override
    },
    {
        "always_override_pair",
        Prefab_always_override_pair
    },
    {
        "child_of_prefab_is_prefab",
        Prefab_child_of_prefab_is_prefab
    },
    {
        "child_of_prefab_w_prefab_is_prefab",
        Prefab_child_of_prefab_w_prefab_is_prefab
    },
    {
        "child_of_prefab_w_prefab_is_prefab_w_component",
        Prefab_child_of_prefab_w_prefab_is_prefab_w_component
    },
    {
        "override_exclusive",
        Prefab_override_exclusive
    },
    {
        "override_exclusive_2_lvls",
        Prefab_override_exclusive_2_lvls
    },
    {
        "hierarchy_w_recycled_id",
        Prefab_hierarchy_w_recycled_id
    },
    {
        "disable_prefab",
        Prefab_disable_prefab
    },
    {
        "disable_nested_prefab",
        Prefab_disable_nested_prefab
    },
    {
        "prefab_w_children_w_isa_auto_override",
        Prefab_prefab_w_children_w_isa_auto_override
    },
    {
        "prefab_child_w_override",
        Prefab_prefab_child_w_override
    },
    {
        "prefab_child_w_override_and_higher_component",
        Prefab_prefab_child_w_override_and_higher_component
    },
    {
        "prefab_child_w_override_and_lower_component",
        Prefab_prefab_child_w_override_and_lower_component
    },
    {
        "prefab_1_child_offset_id",
        Prefab_prefab_1_child_offset_id
    },
    {
        "prefab_2_children_offset_id",
        Prefab_prefab_2_children_offset_id
    },
    {
        "prefab_3_children_offset_id",
        Prefab_prefab_3_children_offset_id
    },
    {
        "prefab_2_children_2_types_offset_id",
        Prefab_prefab_2_children_2_types_offset_id
    },
    {
        "prefab_3_children_3_types_offset_id",
        Prefab_prefab_3_children_3_types_offset_id
    },
    {
        "prefab_2_children_2_types_reverse_offset_id",
        Prefab_prefab_2_children_2_types_reverse_offset_id
    },
    {
        "prefab_3_children_3_types_reverse_offset_id",
        Prefab_prefab_3_children_3_types_reverse_offset_id
    },
    {
        "prefab_2_lvl_nested_children_offset_id",
        Prefab_prefab_2_lvl_nested_children_offset_id
    },
    {
        "prefab_3_lvl_nested_children_offset_id",
        Prefab_prefab_3_lvl_nested_children_offset_id
    },
    {
        "prefab_recycled_children_offset_id",
        Prefab_prefab_recycled_children_offset_id
    },
    {
        "prefab_recycled_instance_offset_id",
        Prefab_prefab_recycled_instance_offset_id
    },
    {
        "prefab_children_recycled_offset_id",
        Prefab_prefab_children_recycled_offset_id
    },
    {
        "prefab_recycled_children_recycled_offset_id",
        Prefab_prefab_recycled_children_recycled_offset_id
    },
    {
        "prefab_recycled_children_recycled_offset_id_different_generation",
        Prefab_prefab_recycled_children_recycled_offset_id_different_generation
    },
    {
        "prefab_1_child_offset_id_occupied",
        Prefab_prefab_1_child_offset_id_occupied
    },
    {
        "prefab_1_child_offset_id_recycled_occupied",
        Prefab_prefab_1_child_offset_id_recycled_occupied
    },
    {
        "prefab_child_offset_w_smaller_child_id",
        Prefab_prefab_child_offset_w_smaller_child_id
    },
    {
        "prefab_children_w_gap_id",
        Prefab_prefab_children_w_gap_id
    },
    {
        "prefab_ordered_children_1_child_offset_id",
        Prefab_prefab_ordered_children_1_child_offset_id
    },
    {
        "prefab_ordered_children_2_children_offset_id",
        Prefab_prefab_ordered_children_2_children_offset_id
    },
    {
        "prefab_ordered_children_3_children_offset_id",
        Prefab_prefab_ordered_children_3_children_offset_id
    },
    {
        "prefab_ordered_children_2_children_2_types_offset_id",
        Prefab_prefab_ordered_children_2_children_2_types_offset_id
    },
    {
        "prefab_ordered_children_3_children_3_types_offset_id",
        Prefab_prefab_ordered_children_3_children_3_types_offset_id
    },
    {
        "prefab_ordered_children_2_children_2_types_reverse_offset_id",
        Prefab_prefab_ordered_children_2_children_2_types_reverse_offset_id
    },
    {
        "prefab_ordered_children_3_children_3_types_reverse_offset_id",
        Prefab_prefab_ordered_children_3_children_3_types_reverse_offset_id
    },
    {
        "prefab_ordered_children_2_lvl_nested_children_offset_id",
        Prefab_prefab_ordered_children_2_lvl_nested_children_offset_id
    },
    {
        "prefab_ordered_children_3_lvl_nested_children_offset_id",
        Prefab_prefab_ordered_children_3_lvl_nested_children_offset_id
    },
    {
        "prefab_ordered_children_recycled_children_offset_id",
        Prefab_prefab_ordered_children_recycled_children_offset_id
    },
    {
        "prefab_ordered_children_recycled_instance_offset_id",
        Prefab_prefab_ordered_children_recycled_instance_offset_id
    },
    {
        "prefab_ordered_children_children_recycled_offset_id",
        Prefab_prefab_ordered_children_children_recycled_offset_id
    },
    {
        "prefab_ordered_children_recycled_children_recycled_offset_id",
        Prefab_prefab_ordered_children_recycled_children_recycled_offset_id
    },
    {
        "prefab_ordered_children_recycled_children_recycled_offset_id_different_generation",
        Prefab_prefab_ordered_children_recycled_children_recycled_offset_id_different_generation
    },
    {
        "prefab_ordered_children_1_child_offset_id_occupied",
        Prefab_prefab_ordered_children_1_child_offset_id_occupied
    },
    {
        "prefab_ordered_children_1_child_offset_id_recycled_occupied",
        Prefab_prefab_ordered_children_1_child_offset_id_recycled_occupied
    },
    {
        "prefab_ordered_children_child_offset_w_smaller_child_id",
        Prefab_prefab_ordered_children_child_offset_w_smaller_child_id
    },
    {
        "prefab_w_union",
        Prefab_prefab_w_union
    },
    {
        "prefab_child_w_union",
        Prefab_prefab_child_w_union
    },
    {
        "prefab_w_union_and_component",
        Prefab_prefab_w_union_and_component
    },
    {
        "defer_instantiate_and_set_inherit_and_override",
        Prefab_defer_instantiate_and_set_inherit_and_override
    },
    {
        "defer_instantiate_and_set_inherit_and_new",
        Prefab_defer_instantiate_and_set_inherit_and_new
    },
    {
        "instantiate_while_defer_suspended",
        Prefab_instantiate_while_defer_suspended
    },
    {
        "instantiate_w_union_while_defer_suspended",
        Prefab_instantiate_w_union_while_defer_suspended
    },
    {
        "instantiate_w_sparse_component_while_defer_suspended",
        Prefab_instantiate_w_sparse_component_while_defer_suspended
    },
    {
        "instantiate_w_sparse_tag_while_defer_suspended",
        Prefab_instantiate_w_sparse_tag_while_defer_suspended
    },
    {
        "instantiate_w_sparse_pair_while_defer_suspended",
        Prefab_instantiate_w_sparse_pair_while_defer_suspended
    },
    {
        "instantiate_w_sparse_pair_tag_while_defer_suspended",
        Prefab_instantiate_w_sparse_pair_tag_while_defer_suspended
    },
    {
        "instantiate_w_non_fragmenting_component_while_defer_suspended",
        Prefab_instantiate_w_non_fragmenting_component_while_defer_suspended
    },
    {
        "instantiate_w_non_fragmenting_tag_while_defer_suspended",
        Prefab_instantiate_w_non_fragmenting_tag_while_defer_suspended
    },
    {
        "instantiate_w_non_fragmenting_pair_while_defer_suspended",
        Prefab_instantiate_w_non_fragmenting_pair_while_defer_suspended
    },
    {
        "instantiate_w_non_fragmenting_pair_tag_while_defer_suspended",
        Prefab_instantiate_w_non_fragmenting_pair_tag_while_defer_suspended
    },
    {
        "create_instances_w_override_and_ctor",
        Prefab_create_instances_w_override_and_ctor
    },
    {
        "create_instances_w_override_and_copy_ctor",
        Prefab_create_instances_w_override_and_copy_ctor
    },
    {
        "create_instances_w_override_and_on_add",
        Prefab_create_instances_w_override_and_on_add
    },
    {
        "create_instances_w_override_and_on_set",
        Prefab_create_instances_w_override_and_on_set
    },
    {
        "remove_all",
        Prefab_remove_all
    },
    {
        "delete_with",
        Prefab_delete_with
    },
    {
        "prefab_children_after_adding_prefab",
        Prefab_prefab_children_after_adding_prefab
    },
    {
        "add_base_w_exclusive_override",
        Prefab_add_base_w_exclusive_override
    },
    {
        "add_base_w_exclusive_dont_fragment_override",
        Prefab_add_base_w_exclusive_dont_fragment_override
    },
    {
        "add_base_w_exclusive_dont_fragment_override_w_value",
        Prefab_add_base_w_exclusive_dont_fragment_override_w_value
    },
    {
        "fini_w_prefab_child_exclusive_pair_delete_with",
        Prefab_fini_w_prefab_child_exclusive_pair_delete_with
    },
    {
        "delete_with_component_used_by_prefab",
        Prefab_delete_with_component_used_by_prefab
    },
    {
        "delete_component_used_by_prefab",
        Prefab_delete_component_used_by_prefab
    },
    {
        "prefab_child_auto_override_pair_low_rel_id",
        Prefab_prefab_child_auto_override_pair_low_rel_id
    },
    {
        "reparent_to_prefab_is_prefab",
        Prefab_reparent_to_prefab_is_prefab
    },
    {
        "add_same_childof_to_prefab_parent_w_name",
        Prefab_add_same_childof_to_prefab_parent_w_name
    },
    {
        "override_exclusive_pair_w_value",
        Prefab_override_exclusive_pair_w_value
    },
    {
        "add_component_to_prefab_after_instantiate",
        Prefab_add_component_to_prefab_after_instantiate
    },
    {
        "add_tag_to_prefab_after_instantiate",
        Prefab_add_tag_to_prefab_after_instantiate
    },
    {
        "set_new_component_on_prefab_after_instantiate",
        Prefab_set_new_component_on_prefab_after_instantiate
    },
    {
        "remove_component_from_prefab_after_instantiate",
        Prefab_remove_component_from_prefab_after_instantiate
    },
    {
        "add_component_to_prefab_after_instantiate_from_non_empty_table",
        Prefab_add_component_to_prefab_after_instantiate_from_non_empty_table
    },
    {
        "add_component_to_nested_prefab_after_instantiate",
        Prefab_add_component_to_nested_prefab_after_instantiate
    },
    {
        "add_component_to_nested_prefab_child_after_instantiate",
        Prefab_add_component_to_nested_prefab_child_after_instantiate
    },
    {
        "add_component_to_prefab_after_instances_deleted",
        Prefab_add_component_to_prefab_after_instances_deleted
    },
    {
        "add_component_to_prefab_after_instances_deleted_and_table_cleanup",
        Prefab_add_component_to_prefab_after_instances_deleted_and_table_cleanup
    },
    {
        "set_existing_component_on_prefab_after_instantiate",
        Prefab_set_existing_component_on_prefab_after_instantiate
    },
    {
        "add_component_to_prefab_before_instantiate",
        Prefab_add_component_to_prefab_before_instantiate
    },
    {
        "fini_w_instantiated_prefab",
        Prefab_fini_w_instantiated_prefab
    },
    {
        "add_inherit_component_to_prefab_after_instantiate",
        Prefab_add_inherit_component_to_prefab_after_instantiate
    },
    {
        "remove_inherit_component_from_prefab_after_instantiate",
        Prefab_remove_inherit_component_from_prefab_after_instantiate
    },
    {
        "add_dont_inherit_component_to_prefab_after_instantiate",
        Prefab_add_dont_inherit_component_to_prefab_after_instantiate
    },
    {
        "add_override_trait_component_to_prefab_after_instantiate",
        Prefab_add_override_trait_component_to_prefab_after_instantiate
    },
    {
        "add_component_to_prefab_after_instantiate_new_instance_same_table",
        Prefab_add_component_to_prefab_after_instantiate_new_instance_same_table
    },
    {
        "add_component_to_prefab_after_instantiate_existing_dst_table",
        Prefab_add_component_to_prefab_after_instantiate_existing_dst_table
    },
    {
        "remove_component_from_prefab_after_instantiate_new_instance",
        Prefab_remove_component_from_prefab_after_instantiate_new_instance
    },
    {
        "add_component_to_nested_prefab_after_instantiate_new_instance",
        Prefab_add_component_to_nested_prefab_after_instantiate_new_instance
    },
    {
        "add_inherit_w_override_with_to_prefab_after_instantiate",
        Prefab_add_inherit_w_override_with_to_prefab_after_instantiate
    },
    {
        "add_component_to_prefab_during_instantiate",
        Prefab_add_component_to_prefab_during_instantiate
    },
    {
        "add_component_to_prefab_during_instantiate_w_parent",
        Prefab_add_component_to_prefab_during_instantiate_w_parent
    },
    {
        "dont_inherit_dont_fragment_component",
        Prefab_dont_inherit_dont_fragment_component
    },
    {
        "instantiate_children_copy",
        Prefab_instantiate_children_copy
    },
    {
        "instantiate_children_inherit",
        Prefab_instantiate_children_inherit
    },
    {
        "instantiate_children_inherit_w_inherited_component",
        Prefab_instantiate_children_inherit_w_inherited_component
    },
    {
        "instantiate_children_inherit_w_auto_override",
        Prefab_instantiate_children_inherit_w_auto_override
    },
    {
        "instantiate_children_inherit_w_on_set",
        Prefab_instantiate_children_inherit_w_on_set
    },
    {
        "instantiate_children_inherit_nested",
        Prefab_instantiate_children_inherit_nested
    },
    {
        "instantiate_children_inherit_nested_inherit",
        Prefab_instantiate_children_inherit_nested_inherit
    },
    {
        "instantiate_children_inherit_ordered_children",
        Prefab_instantiate_children_inherit_ordered_children
    },
    {
        "instantiate_children_inherit_unnamed",
        Prefab_instantiate_children_inherit_unnamed
    },
    {
        "instantiate_children_inherit_prefab_variant",
        Prefab_instantiate_children_inherit_prefab_variant
    },
    {
        "instantiate_children_dont_inherit",
        Prefab_instantiate_children_dont_inherit
    },
    {
        "instantiate_children_dont_inherit_nested",
        Prefab_instantiate_children_dont_inherit_nested
    },
    {
        "instantiate_children_dont_inherit_prefab_variant",
        Prefab_instantiate_children_dont_inherit_prefab_variant
    },
    {
        "instantiate_children_change_policy",
        Prefab_instantiate_children_change_policy
    },
    {
        "add_override_after_base_remove",
        Prefab_add_override_after_base_remove
    },
    {
        "instantiate_child_id_w_deleted_slot",
        Prefab_instantiate_child_id_w_deleted_slot
    },
    {
        "add_prefab_to_parent_w_children_in_multiple_tables",
        Prefab_add_prefab_to_parent_w_children_in_multiple_tables
    },
    {
        "child_w_auto_override_dont_fragment",
        Prefab_child_w_auto_override_dont_fragment
    },
    {
        "parent_child_w_auto_override_dont_fragment",
        Prefab_parent_child_w_auto_override_dont_fragment
    },
    {
        "delete_instance_in_on_add_observer_for_child",
        Prefab_delete_instance_in_on_add_observer_for_child
    },
    {
        "add_inheritable_component_w_base_w_derived_tag",
        Prefab_add_inheritable_component_w_base_w_derived_tag
    },
    {
        "auto_override_dont_fragment_prefab_variant",
        Prefab_auto_override_dont_fragment_prefab_variant
    },
    {
        "add_isa_w_existing_dont_fragment_component",
        Prefab_add_isa_w_existing_dont_fragment_component
    },
    {
        "change_base_of_variant_in_on_add_observer_for_child",
        Prefab_change_base_of_variant_in_on_add_observer_for_child
    },
    {
        "children_sparse_on_set_after_add_to_child",
        Prefab_children_sparse_on_set_after_add_to_child
    },
    {
        "clone_instance_w_child",
        Prefab_clone_instance_w_child
    }
};

bake_test_case World_testcases[] = {
    {
        "progress_w_0",
        World_progress_w_0
    },
    {
        "progress_w_t",
        World_progress_w_t
    },
    {
        "range_get",
        World_range_get
    },
    {
        "range_add_existing_staged",
        World_range_add_existing_staged
    },
    {
        "range_add_in_range_staged",
        World_range_add_in_range_staged
    },
    {
        "range_recycled_in_range",
        World_range_recycled_in_range
    },
    {
        "range_switch_preserves_recycled",
        World_range_switch_preserves_recycled
    },
    {
        "range_no_cross_recycle",
        World_range_no_cross_recycle
    },
    {
        "range_delete_outside_range",
        World_range_delete_outside_range
    },
    {
        "range_multiple_switches",
        World_range_multiple_switches
    },
    {
        "range_unbounded",
        World_range_unbounded
    },
    {
        "range_delete_outside_all_ranges",
        World_range_delete_outside_all_ranges
    },
    {
        "range_set_clears_pre_existing_not_alive",
        World_range_set_clears_pre_existing_not_alive
    },
    {
        "range_three_ranges_binary_search",
        World_range_three_ranges_binary_search
    },
    {
        "range_set_same_range",
        World_range_set_same_range
    },
    {
        "range_bulk_new",
        World_range_bulk_new
    },
    {
        "range_delete_w_components",
        World_range_delete_w_components
    },
    {
        "range_recycle_then_fresh",
        World_range_recycle_then_fresh
    },
    {
        "range_delete_recycled_same_range",
        World_range_delete_recycled_same_range
    },
    {
        "range_invalid_max_lt_min",
        World_range_invalid_max_lt_min
    },
    {
        "range_set_unknown_range",
        World_range_set_unknown_range
    },
    {
        "range_overlapping_assert",
        World_range_overlapping_assert
    },
    {
        "range_overlapping_at_boundary_assert",
        World_range_overlapping_at_boundary_assert
    },
    {
        "range_new_after_delete_assert",
        World_range_new_after_delete_assert
    },
    {
        "range_adjacent_no_overlap",
        World_range_adjacent_no_overlap
    },
    {
        "range_recycle_last_id_n_times",
        World_range_recycle_last_id_n_times
    },
    {
        "range_cascade_delete_across_ranges",
        World_range_cascade_delete_across_ranges
    },
    {
        "range_deferred_delete_across_ranges",
        World_range_deferred_delete_across_ranges
    },
    {
        "range_randomized_10_ranges",
        World_range_randomized_10_ranges
    },
    {
        "range_exhausted",
        World_range_exhausted
    },
    {
        "range_delete_recycled_to_correct_range",
        World_range_delete_recycled_to_correct_range
    },
    {
        "range_create_small_range_from_1",
        World_range_create_small_range_from_1
    },
    {
        "range_create_large_range_from_1",
        World_range_create_large_range_from_1
    },
    {
        "range_prefab_spawn_deferred_after_range_switch",
        World_range_prefab_spawn_deferred_after_range_switch
    },
    {
        "range_new_from_range",
        World_range_new_from_range
    },
    {
        "range_new_from_range_active",
        World_range_new_from_range_active
    },
    {
        "range_new_from_range_recycled",
        World_range_new_from_range_recycled
    },
    {
        "range_new_from_range_recycled_after_switch",
        World_range_new_from_range_recycled_after_switch
    },
    {
        "range_new_from_range_delete",
        World_range_new_from_range_delete
    },
    {
        "range_new_from_range_then_set",
        World_range_new_from_range_then_set
    },
    {
        "range_new_from_range_deferred",
        World_range_new_from_range_deferred
    },
    {
        "range_new_from_range_exhausted",
        World_range_new_from_range_exhausted
    },
    {
        "range_new_from_range_unknown_range",
        World_range_new_from_range_unknown_range
    },
    {
        "range_new_from_range_null",
        World_range_new_from_range_null
    },
    {
        "phases",
        World_phases
    },
    {
        "phases_w_merging",
        World_phases_w_merging
    },
    {
        "phases_match_in_create",
        World_phases_match_in_create
    },
    {
        "measure_time",
        World_measure_time
    },
    {
        "control_fps",
        World_control_fps
    },
    {
        "control_fps_random_system",
        World_control_fps_random_system
    },
    {
        "control_fps_random_app",
        World_control_fps_random_app
    },
    {
        "measure_fps_vs_actual",
        World_measure_fps_vs_actual
    },
    {
        "measure_delta_time_vs_actual",
        World_measure_delta_time_vs_actual
    },
    {
        "system_time_scale",
        World_system_time_scale
    },
    {
        "quit",
        World_quit
    },
    {
        "get_delta_time",
        World_get_delta_time
    },
    {
        "get_delta_time_auto",
        World_get_delta_time_auto
    },
    {
        "recreate_world",
        World_recreate_world
    },
    {
        "recreate_world_w_component",
        World_recreate_world_w_component
    },
    {
        "no_threading",
        World_no_threading
    },
    {
        "no_time",
        World_no_time
    },
    {
        "is_entity_enabled",
        World_is_entity_enabled
    },
    {
        "ensure_empty_root",
        World_ensure_empty_root
    },
    {
        "register_alias_twice_same_entity",
        World_register_alias_twice_same_entity
    },
    {
        "register_alias_twice_different_entity",
        World_register_alias_twice_different_entity
    },
    {
        "redefine_component",
        World_redefine_component
    },
    {
        "delete_empty_tables_after_mini",
        World_delete_empty_tables_after_mini
    },
    {
        "delete_empty_tables_after_init",
        World_delete_empty_tables_after_init
    },
    {
        "delete_empty_tables_w_add_hook_clear",
        World_delete_empty_tables_w_add_hook_clear
    },
    {
        "delete_empty_tables_w_add_hook_delete",
        World_delete_empty_tables_w_add_hook_delete
    },
    {
        "delete_empty_tables_w_add_hook_clear_delete",
        World_delete_empty_tables_w_add_hook_clear_delete
    },
    {
        "delete_empty_tables_w_add_hook_clear_before_delete",
        World_delete_empty_tables_w_add_hook_clear_before_delete
    },
    {
        "delete_empty_tables_w_remove_hook_clear",
        World_delete_empty_tables_w_remove_hook_clear
    },
    {
        "delete_empty_tables_w_remove_hook_delete",
        World_delete_empty_tables_w_remove_hook_delete
    },
    {
        "delete_empty_tables_w_remove_hook_clear_delete",
        World_delete_empty_tables_w_remove_hook_clear_delete
    },
    {
        "delete_empty_tables_w_remove_hook_clear_before_delete",
        World_delete_empty_tables_w_remove_hook_clear_before_delete
    },
    {
        "delete_empty_tables_w_set_hook_clear",
        World_delete_empty_tables_w_set_hook_clear
    },
    {
        "delete_empty_tables_w_set_hook_delete",
        World_delete_empty_tables_w_set_hook_delete
    },
    {
        "delete_empty_tables_w_set_hook_clear_delete",
        World_delete_empty_tables_w_set_hook_clear_delete
    },
    {
        "delete_empty_tables_w_set_hook_clear_before_delete",
        World_delete_empty_tables_w_set_hook_clear_before_delete
    },
    {
        "delete_empty_tables_w_add_hook_clear_empty_table",
        World_delete_empty_tables_w_add_hook_clear_empty_table
    },
    {
        "delete_empty_tables_w_remove_hook_clear_empty_table",
        World_delete_empty_tables_w_remove_hook_clear_empty_table
    },
    {
        "delete_empty_tables_w_set_hook_clear_empty_table",
        World_delete_empty_tables_w_set_hook_clear_empty_table
    },
    {
        "delete_empty_tables_w_add_hook_delete_empty_table",
        World_delete_empty_tables_w_add_hook_delete_empty_table
    },
    {
        "delete_empty_tables_w_remove_hook_delete_empty_table",
        World_delete_empty_tables_w_remove_hook_delete_empty_table
    },
    {
        "delete_empty_tables_w_set_hook_delete_empty_table",
        World_delete_empty_tables_w_set_hook_delete_empty_table
    },
    {
        "delete_1000_empty_tables",
        World_delete_1000_empty_tables
    },
    {
        "use_after_delete_empty",
        World_use_after_delete_empty
    },
    {
        "use_after_clear_empty",
        World_use_after_clear_empty
    },
    {
        "use_after_delete_empty_w_component",
        World_use_after_delete_empty_w_component
    },
    {
        "use_after_clear_empty_w_component",
        World_use_after_clear_empty_w_component
    },
    {
        "use_after_clear_empty_w_component_w_lifecycle",
        World_use_after_clear_empty_w_component_w_lifecycle
    },
    {
        "use_after_clear_unused",
        World_use_after_clear_unused
    },
    {
        "ensure_in_at_fini",
        World_ensure_in_at_fini
    },
    {
        "get_type_info",
        World_get_type_info
    },
    {
        "get_type_info_after_delete_with",
        World_get_type_info_after_delete_with
    },
    {
        "get_type_info_after_reuse",
        World_get_type_info_after_reuse
    },
    {
        "no_name_prefix_after_init",
        World_no_name_prefix_after_init
    },
    {
        "component_init_w_name_prefix",
        World_component_init_w_name_prefix
    },
    {
        "component_macro_w_name_prefix",
        World_component_macro_w_name_prefix
    },
    {
        "set_get_context",
        World_set_get_context
    },
    {
        "set_get_binding_context",
        World_set_get_binding_context
    },
    {
        "set_get_context_w_free",
        World_set_get_context_w_free
    },
    {
        "set_get_binding_context_w_free",
        World_set_get_binding_context_w_free
    },
    {
        "get_entities",
        World_get_entities
    },
    {
        "run_post_frame",
        World_run_post_frame
    },
    {
        "run_post_frame_outside_of_frame",
        World_run_post_frame_outside_of_frame
    },
    {
        "get_flags",
        World_get_flags
    },
    {
        "fini_queue_overflow",
        World_fini_queue_overflow
    },
    {
        "exclusive_on_delete",
        World_exclusive_on_delete
    },
    {
        "exclusive_on_delete_target",
        World_exclusive_on_delete_target
    },
    {
        "exclusive_on_instantiate",
        World_exclusive_on_instantiate
    },
    {
        "world_init_fini_log_all",
        World_world_init_fini_log_all
    },
    {
        "mini_shrink_fini",
        World_mini_shrink_fini
    },
    {
        "init_shrink_fini",
        World_init_shrink_fini
    },
    {
        "init_shrink_twice_fini",
        World_init_shrink_twice_fini
    },
    {
        "init_create_delete_entities_shrink_fini",
        World_init_create_delete_entities_shrink_fini
    },
    {
        "init_create_delete_random_1_entities_shrink_fini",
        World_init_create_delete_random_1_entities_shrink_fini
    },
    {
        "init_create_delete_random_2_entities_shrink_fini",
        World_init_create_delete_random_2_entities_shrink_fini
    },
    {
        "recreate_tables_after_shrink",
        World_recreate_tables_after_shrink
    },
    {
        "delete_empty_component_record_w_shrink",
        World_delete_empty_component_record_w_shrink
    },
    {
        "delete_empty_hi_component_record_w_shrink",
        World_delete_empty_hi_component_record_w_shrink
    },
    {
        "delete_empty_queried_for_component_record_w_shrink",
        World_delete_empty_queried_for_component_record_w_shrink
    },
    {
        "delete_empty_sparse_component_record_w_shrink",
        World_delete_empty_sparse_component_record_w_shrink
    },
    {
        "delete_empty_dont_fragment_component_record_w_shrink",
        World_delete_empty_dont_fragment_component_record_w_shrink
    },
    {
        "dont_delete_non_empty_component_record_w_shrink",
        World_dont_delete_non_empty_component_record_w_shrink
    },
    {
        "dont_delete_non_empty_queried_for_component_record_w_shrink",
        World_dont_delete_non_empty_queried_for_component_record_w_shrink
    },
    {
        "dont_delete_non_empty_sparse_component_record_w_shrink",
        World_dont_delete_non_empty_sparse_component_record_w_shrink
    },
    {
        "dont_delete_non_empty_dont_fragment_component_record_w_shrink",
        World_dont_delete_non_empty_dont_fragment_component_record_w_shrink
    },
    {
        "remove_from_traversable_after_shrink",
        World_remove_from_traversable_after_shrink
    },
    {
        "shrink_non_fragmenting_childof",
        World_shrink_non_fragmenting_childof
    },
    {
        "mini_all_tables_builtin",
        World_mini_all_tables_builtin
    },
    {
        "mini_all_tables_builtin_after_add",
        World_mini_all_tables_builtin_after_add
    },
    {
        "user_component_not_builtin",
        World_user_component_not_builtin
    },
    {
        "remove_builtin_from_builtin",
        World_remove_builtin_from_builtin
    },
    {
        "remove_from_builtin",
        World_remove_from_builtin
    },
    {
        "reparent_builtin",
        World_reparent_builtin
    },
    {
        "clear_builtin",
        World_clear_builtin
    },
    {
        "delete_builtin",
        World_delete_builtin
    },
    {
        "rename_builtin",
        World_rename_builtin
    },
    {
        "remove_name_builtin",
        World_remove_name_builtin
    },
    {
        "fini_w_scoped_component_added_to_builtin",
        World_fini_w_scoped_component_added_to_builtin
    },
    {
        "fini_w_root_component_added_to_builtin",
        World_fini_w_root_component_added_to_builtin
    },
    {
        "fini_w_scoped_tag_added_to_builtin",
        World_fini_w_scoped_tag_added_to_builtin
    },
    {
        "fini_w_scoped_component_set_on_builtin",
        World_fini_w_scoped_component_set_on_builtin
    },
    {
        "delete_scoped_component_added_to_builtin",
        World_delete_scoped_component_added_to_builtin
    },
    {
        "delete_scope_of_component_added_to_builtin",
        World_delete_scope_of_component_added_to_builtin
    },
    {
        "delete_flecs",
        World_delete_flecs
    },
    {
        "delete_flecs_core",
        World_delete_flecs_core
    },
    {
        "remove_name_from_flecs",
        World_remove_name_from_flecs
    },
    {
        "reparent_flecs",
        World_reparent_flecs
    },
    {
        "rename_flecs",
        World_rename_flecs
    },
    {
        "reparent_flecs_core",
        World_reparent_flecs_core
    },
    {
        "rename_flecs_core",
        World_rename_flecs_core
    },
    {
        "user_entity_w_flecs_parent",
        World_user_entity_w_flecs_parent
    },
    {
        "add_exclusive_after_query",
        World_add_exclusive_after_query
    },
    {
        "add_with_after_query",
        World_add_with_after_query
    },
    {
        "add_oneof_after_query",
        World_add_oneof_after_query
    },
    {
        "add_oneof_pair_after_query",
        World_add_oneof_pair_after_query
    },
    {
        "add_final_after_query",
        World_add_final_after_query
    },
    {
        "add_isa_after_query",
        World_add_isa_after_query
    },
    {
        "add_isa_after_query_tgt",
        World_add_isa_after_query_tgt
    },
    {
        "add_inheritable_after_query",
        World_add_inheritable_after_query
    },
    {
        "add_isa_after_query_after_inheritable",
        World_add_isa_after_query_after_inheritable
    },
    {
        "add_isa_after_query_after_isa",
        World_add_isa_after_query_after_isa
    },
    {
        "add_on_instantiate_inherit_after_query",
        World_add_on_instantiate_inherit_after_query
    },
    {
        "add_sparse_after_query",
        World_add_sparse_after_query
    },
    {
        "add_dont_fragment_after_query",
        World_add_dont_fragment_after_query
    },
    {
        "add_can_toggle_after_query",
        World_add_can_toggle_after_query
    },
    {
        "add_traversable_after_query",
        World_add_traversable_after_query
    },
    {
        "add_exclusive_after_pair_query",
        World_add_exclusive_after_pair_query
    },
    {
        "add_with_after_pair_query",
        World_add_with_after_pair_query
    },
    {
        "add_oneof_after_pair_query",
        World_add_oneof_after_pair_query
    },
    {
        "add_oneof_pair_after_pair_query",
        World_add_oneof_pair_after_pair_query
    },
    {
        "add_final_after_pair_query",
        World_add_final_after_pair_query
    },
    {
        "add_isa_after_pair_query",
        World_add_isa_after_pair_query
    },
    {
        "add_isa_after_pair_query_tgt",
        World_add_isa_after_pair_query_tgt
    },
    {
        "add_inheritable_after_pair_query",
        World_add_inheritable_after_pair_query
    },
    {
        "add_isa_after_pair_query_after_inheritable",
        World_add_isa_after_pair_query_after_inheritable
    },
    {
        "add_isa_after_pair_query_after_isa",
        World_add_isa_after_pair_query_after_isa
    },
    {
        "add_on_instantiate_inherit_after_pair_query",
        World_add_on_instantiate_inherit_after_pair_query
    },
    {
        "add_sparse_after_pair_query",
        World_add_sparse_after_pair_query
    },
    {
        "add_dont_fragment_after_pair_query",
        World_add_dont_fragment_after_pair_query
    },
    {
        "add_can_toggle_after_pair_query",
        World_add_can_toggle_after_pair_query
    },
    {
        "add_traversable_after_pair_query",
        World_add_traversable_after_pair_query
    },
    {
        "set_component_after_in_use",
        World_set_component_after_in_use
    },
    {
        "delete_empty_tables_w_offset",
        World_delete_empty_tables_w_offset
    },
    {
        "delete_empty_tables_w_offset_out_of_range",
        World_delete_empty_tables_w_offset_out_of_range
    },
    {
        "delete_empty_tables_w_offset_wrap_around",
        World_delete_empty_tables_w_offset_wrap_around
    },
    {
        "delete_empty_tables_return_value",
        World_delete_empty_tables_return_value
    },
    {
        "delete_empty_tables_stop_at_end",
        World_delete_empty_tables_stop_at_end
    },
    {
        "delete_empty_tables_stop_at_end_offset_past_end",
        World_delete_empty_tables_stop_at_end_offset_past_end
    },
    {
        "delete_empty_tables_stop_at_end_time_budget",
        World_delete_empty_tables_stop_at_end_time_budget
    },
    {
        "delete_empty_tables_max_edges",
        World_delete_empty_tables_max_edges
    },
    {
        "delete_empty_tables_max_edges_saturate_generation",
        World_delete_empty_tables_max_edges_saturate_generation
    },
    {
        "set_stage_count_0",
        World_set_stage_count_0
    },
    {
        "add_to_world_while_readonly",
        World_add_to_world_while_readonly
    },
    {
        "bulk_init_while_readonly",
        World_bulk_init_while_readonly
    },
    {
        "new_w_table_while_readonly",
        World_new_w_table_while_readonly
    },
    {
        "delete_empty_tables_while_readonly",
        World_delete_empty_tables_while_readonly
    },
    {
        "range_make_alive_recycled_id_of_inactive_range",
        World_range_make_alive_recycled_id_of_inactive_range
    },
    {
        "range_make_alive_one_of_multiple_recycled_ids_of_inactive_range",
        World_range_make_alive_one_of_multiple_recycled_ids_of_inactive_range
    },
    {
        "set_invalid_frame_settings",
        World_set_invalid_frame_settings
    },
    {
        "copy_map_type_in_storage_order",
        World_copy_map_type_in_storage_order
    },
    {
        "range_new_from_range_after_make_alive_recycled_id_from_before_range",
        World_range_new_from_range_after_make_alive_recycled_id_from_before_range
    }
};

bake_test_case ExclusiveAccess_testcases[] = {
    {
        "self",
        ExclusiveAccess_self
    },
    {
        "self_world_fini",
        ExclusiveAccess_self_world_fini
    },
    {
        "begin_twice",
        ExclusiveAccess_begin_twice
    },
    {
        "end_without_begin",
        ExclusiveAccess_end_without_begin
    },
    {
        "mismatching_begin",
        ExclusiveAccess_mismatching_begin
    },
    {
        "mismatching_end",
        ExclusiveAccess_mismatching_end
    },
    {
        "lock_world",
        ExclusiveAccess_lock_world
    },
    {
        "fini_while_locked_world",
        ExclusiveAccess_fini_while_locked_world
    },
    {
        "fini_while_locked_world_unlocked",
        ExclusiveAccess_fini_while_locked_world_unlocked
    },
    {
        "shrink_while_locked_world",
        ExclusiveAccess_shrink_while_locked_world
    },
    {
        "other_new",
        ExclusiveAccess_other_new
    },
    {
        "other_world_new_low_id",
        ExclusiveAccess_other_world_new_low_id
    },
    {
        "other_delete",
        ExclusiveAccess_other_delete
    },
    {
        "other_clear",
        ExclusiveAccess_other_clear
    },
    {
        "other_add",
        ExclusiveAccess_other_add
    },
    {
        "other_add_existing",
        ExclusiveAccess_other_add_existing
    },
    {
        "other_remove",
        ExclusiveAccess_other_remove
    },
    {
        "other_remove_non_existing",
        ExclusiveAccess_other_remove_non_existing
    },
    {
        "other_set",
        ExclusiveAccess_other_set
    },
    {
        "other_set_existing",
        ExclusiveAccess_other_set_existing
    },
    {
        "other_ensure",
        ExclusiveAccess_other_ensure
    },
    {
        "other_ensure_existing",
        ExclusiveAccess_other_ensure_existing
    },
    {
        "other_emplace",
        ExclusiveAccess_other_emplace
    },
    {
        "other_emplace_existing",
        ExclusiveAccess_other_emplace_existing
    },
    {
        "other_defer_begin",
        ExclusiveAccess_other_defer_begin
    },
    {
        "other_defer_end",
        ExclusiveAccess_other_defer_end
    },
    {
        "other_create_query",
        ExclusiveAccess_other_create_query
    },
    {
        "other_create_mut_query",
        ExclusiveAccess_other_create_mut_query
    },
    {
        "other_create_cached_query",
        ExclusiveAccess_other_create_cached_query
    },
    {
        "other_create_table",
        ExclusiveAccess_other_create_table
    },
    {
        "other_register_component",
        ExclusiveAccess_other_register_component
    },
    {
        "other_each",
        ExclusiveAccess_other_each
    },
    {
        "other_iter_query",
        ExclusiveAccess_other_iter_query
    },
    {
        "other_iter_mut_query",
        ExclusiveAccess_other_iter_mut_query
    },
    {
        "other_iter_cached_query",
        ExclusiveAccess_other_iter_cached_query
    },
    {
        "other_iter_mut_cached_query",
        ExclusiveAccess_other_iter_mut_cached_query
    },
    {
        "other_iter_children",
        ExclusiveAccess_other_iter_children
    },
    {
        "other_world_fini",
        ExclusiveAccess_other_world_fini
    },
    {
        "other_world_bulk_init",
        ExclusiveAccess_other_world_bulk_init
    },
    {
        "other_world_get",
        ExclusiveAccess_other_world_get
    },
    {
        "other_world_get_mut",
        ExclusiveAccess_other_world_get_mut
    },
    {
        "other_world_get_target",
        ExclusiveAccess_other_world_get_target
    },
    {
        "other_world_get_target_for",
        ExclusiveAccess_other_world_get_target_for
    },
    {
        "other_world_get_parent",
        ExclusiveAccess_other_world_get_parent
    },
    {
        "other_world_ref_init",
        ExclusiveAccess_other_world_ref_init
    },
    {
        "other_world_ref_get",
        ExclusiveAccess_other_world_ref_get
    },
    {
        "other_world_has",
        ExclusiveAccess_other_world_has
    },
    {
        "other_world_owns",
        ExclusiveAccess_other_world_owns
    },
    {
        "other_disable_component",
        ExclusiveAccess_other_disable_component
    },
    {
        "other_is_component_enabled",
        ExclusiveAccess_other_is_component_enabled
    },
    {
        "other_set_child_order",
        ExclusiveAccess_other_set_child_order
    },
    {
        "other_get_depth",
        ExclusiveAccess_other_get_depth
    },
    {
        "other_is_valid",
        ExclusiveAccess_other_is_valid
    },
    {
        "other_is_alive",
        ExclusiveAccess_other_is_alive
    },
    {
        "other_get_alive",
        ExclusiveAccess_other_get_alive
    },
    {
        "other_make_alive",
        ExclusiveAccess_other_make_alive
    },
    {
        "other_exists",
        ExclusiveAccess_other_exists
    },
    {
        "other_set_version",
        ExclusiveAccess_other_set_version
    },
    {
        "other_get_table",
        ExclusiveAccess_other_get_table
    },
    {
        "other_get_type",
        ExclusiveAccess_other_get_type
    },
    {
        "other_get_name",
        ExclusiveAccess_other_get_name
    },
    {
        "other_get_path",
        ExclusiveAccess_other_get_path
    },
    {
        "locked_new",
        ExclusiveAccess_locked_new
    },
    {
        "locked_world_new_low_id",
        ExclusiveAccess_locked_world_new_low_id
    },
    {
        "locked_delete",
        ExclusiveAccess_locked_delete
    },
    {
        "locked_clear",
        ExclusiveAccess_locked_clear
    },
    {
        "locked_add",
        ExclusiveAccess_locked_add
    },
    {
        "locked_add_existing",
        ExclusiveAccess_locked_add_existing
    },
    {
        "locked_remove",
        ExclusiveAccess_locked_remove
    },
    {
        "locked_remove_non_existing",
        ExclusiveAccess_locked_remove_non_existing
    },
    {
        "locked_set",
        ExclusiveAccess_locked_set
    },
    {
        "locked_set_existing",
        ExclusiveAccess_locked_set_existing
    },
    {
        "locked_ensure",
        ExclusiveAccess_locked_ensure
    },
    {
        "locked_ensure_existing",
        ExclusiveAccess_locked_ensure_existing
    },
    {
        "locked_emplace",
        ExclusiveAccess_locked_emplace
    },
    {
        "locked_emplace_existing",
        ExclusiveAccess_locked_emplace_existing
    },
    {
        "locked_defer_begin",
        ExclusiveAccess_locked_defer_begin
    },
    {
        "locked_defer_end",
        ExclusiveAccess_locked_defer_end
    },
    {
        "locked_create_query",
        ExclusiveAccess_locked_create_query
    },
    {
        "locked_create_mut_query",
        ExclusiveAccess_locked_create_mut_query
    },
    {
        "locked_create_cached_query",
        ExclusiveAccess_locked_create_cached_query
    },
    {
        "locked_create_table",
        ExclusiveAccess_locked_create_table
    },
    {
        "locked_register_component",
        ExclusiveAccess_locked_register_component
    },
    {
        "locked_each",
        ExclusiveAccess_locked_each
    },
    {
        "locked_iter_query",
        ExclusiveAccess_locked_iter_query
    },
    {
        "locked_iter_mut_query",
        ExclusiveAccess_locked_iter_mut_query
    },
    {
        "locked_iter_cached_query",
        ExclusiveAccess_locked_iter_cached_query
    },
    {
        "locked_iter_mut_cached_query",
        ExclusiveAccess_locked_iter_mut_cached_query
    },
    {
        "locked_iter_children",
        ExclusiveAccess_locked_iter_children
    },
    {
        "locked_iter_children_w_children",
        ExclusiveAccess_locked_iter_children_w_children
    },
    {
        "locked_count_id",
        ExclusiveAccess_locked_count_id
    },
    {
        "locked_world_fini",
        ExclusiveAccess_locked_world_fini
    },
    {
        "locked_world_bulk_init",
        ExclusiveAccess_locked_world_bulk_init
    },
    {
        "locked_world_get",
        ExclusiveAccess_locked_world_get
    },
    {
        "locked_world_get_mut",
        ExclusiveAccess_locked_world_get_mut
    },
    {
        "locked_world_get_target",
        ExclusiveAccess_locked_world_get_target
    },
    {
        "locked_world_get_target_for",
        ExclusiveAccess_locked_world_get_target_for
    },
    {
        "locked_world_get_parent",
        ExclusiveAccess_locked_world_get_parent
    },
    {
        "locked_world_ref_init",
        ExclusiveAccess_locked_world_ref_init
    },
    {
        "locked_world_ref_get",
        ExclusiveAccess_locked_world_ref_get
    },
    {
        "locked_world_has",
        ExclusiveAccess_locked_world_has
    },
    {
        "locked_world_owns",
        ExclusiveAccess_locked_world_owns
    },
    {
        "locked_disable_component",
        ExclusiveAccess_locked_disable_component
    },
    {
        "locked_is_component_enabled",
        ExclusiveAccess_locked_is_component_enabled
    },
    {
        "locked_set_child_order",
        ExclusiveAccess_locked_set_child_order
    },
    {
        "locked_get_depth",
        ExclusiveAccess_locked_get_depth
    },
    {
        "locked_is_valid",
        ExclusiveAccess_locked_is_valid
    },
    {
        "locked_is_alive",
        ExclusiveAccess_locked_is_alive
    },
    {
        "locked_get_alive",
        ExclusiveAccess_locked_get_alive
    },
    {
        "locked_make_alive",
        ExclusiveAccess_locked_make_alive
    },
    {
        "locked_exists",
        ExclusiveAccess_locked_exists
    },
    {
        "locked_set_version",
        ExclusiveAccess_locked_set_version
    },
    {
        "locked_get_table",
        ExclusiveAccess_locked_get_table
    },
    {
        "locked_get_type",
        ExclusiveAccess_locked_get_type
    },
    {
        "locked_get_name",
        ExclusiveAccess_locked_get_name
    },
    {
        "locked_get_path",
        ExclusiveAccess_locked_get_path
    },
    {
        "other_w_name_read",
        ExclusiveAccess_other_w_name_read
    },
    {
        "other_w_name_write",
        ExclusiveAccess_other_w_name_write
    }
};

bake_test_case WorldInfo_testcases[] = {
    {
        "get_tick",
        WorldInfo_get_tick
    },
    {
        "table_count",
        WorldInfo_table_count
    },
    {
        "table_create_count",
        WorldInfo_table_create_count
    },
    {
        "table_delete_count",
        WorldInfo_table_delete_count
    },
    {
        "id_tag_component_count",
        WorldInfo_id_tag_component_count
    },
    {
        "id_pair_count",
        WorldInfo_id_pair_count
    }
};

bake_test_case Type_testcases[] = {
    {
        "type_of_1_tostr",
        Type_type_of_1_tostr
    },
    {
        "type_of_2_tostr",
        Type_type_of_2_tostr
    },
    {
        "type_of_2_tostr_no_id",
        Type_type_of_2_tostr_no_id
    },
    {
        "get_type",
        Type_get_type
    },
    {
        "get_type_from_empty",
        Type_get_type_from_empty
    },
    {
        "get_type_from_0",
        Type_get_type_from_0
    },
    {
        "type_to_expr_pair",
        Type_type_to_expr_pair
    },
    {
        "type_to_expr_pair_w_comp",
        Type_type_to_expr_pair_w_comp
    },
    {
        "type_to_expr_scope",
        Type_type_to_expr_scope
    },
    {
        "type_to_expr_pair_w_override",
        Type_type_to_expr_pair_w_override
    },
    {
        "entity_str",
        Type_entity_str
    },
    {
        "entity_path_str",
        Type_entity_path_str
    },
    {
        "entity_instanceof_str",
        Type_entity_instanceof_str
    },
    {
        "entity_childof_str",
        Type_entity_childof_str
    },
    {
        "entity_pair_str",
        Type_entity_pair_str
    },
    {
        "role_pair_str",
        Type_role_pair_str
    },
    {
        "role_owned_str",
        Type_role_owned_str
    },
    {
        "role_disabled_str",
        Type_role_disabled_str
    }
};

bake_test_case Commands_testcases[] = {
    {
        "observer_commands_before_next_command",
        Commands_observer_commands_before_next_command
    },
    {
        "nested_observer_command_queues",
        Commands_nested_observer_command_queues
    },
    {
        "defer_ensure_dont_fragment_w_set",
        Commands_defer_ensure_dont_fragment_w_set
    },
    {
        "is_deferred",
        Commands_is_deferred
    },
    {
        "stage_always_deferred",
        Commands_stage_always_deferred
    },
    {
        "defer_new",
        Commands_defer_new
    },
    {
        "defer_bulk_new",
        Commands_defer_bulk_new
    },
    {
        "defer_add",
        Commands_defer_add
    },
    {
        "defer_add_two",
        Commands_defer_add_two
    },
    {
        "defer_remove",
        Commands_defer_remove
    },
    {
        "defer_remove_two",
        Commands_defer_remove_two
    },
    {
        "defer_set",
        Commands_defer_set
    },
    {
        "defer_set_large",
        Commands_defer_set_large
    },
    {
        "defer_set_large_non_trivial",
        Commands_defer_set_large_non_trivial
    },
    {
        "defer_set_non_trivial",
        Commands_defer_set_non_trivial
    },
    {
        "defer_batched_set_large",
        Commands_defer_batched_set_large
    },
    {
        "defer_batched_set_large_non_trivial",
        Commands_defer_batched_set_large_non_trivial
    },
    {
        "defer_batched_set_non_trivial",
        Commands_defer_batched_set_non_trivial
    },
    {
        "defer_delete",
        Commands_defer_delete
    },
    {
        "defer_twice",
        Commands_defer_twice
    },
    {
        "defer_twice_in_progress",
        Commands_defer_twice_in_progress
    },
    {
        "run_w_defer",
        Commands_run_w_defer
    },
    {
        "system_in_progress_w_defer",
        Commands_system_in_progress_w_defer
    },
    {
        "defer_ensure",
        Commands_defer_ensure
    },
    {
        "defer_ensure_twice",
        Commands_defer_ensure_twice
    },
    {
        "defer_ensure_twice_w_remove",
        Commands_defer_ensure_twice_w_remove
    },
    {
        "defer_ensure_after_set",
        Commands_defer_ensure_after_set
    },
    {
        "defer_ensure_3x_vector_append",
        Commands_defer_ensure_3x_vector_append
    },
    {
        "defer_ensure_3x_vector_append_existing",
        Commands_defer_ensure_3x_vector_append_existing
    },
    {
        "defer_ensure_no_modify",
        Commands_defer_ensure_no_modify
    },
    {
        "defer_ensure_w_modify",
        Commands_defer_ensure_w_modify
    },
    {
        "defer_modify",
        Commands_defer_modify
    },
    {
        "defer_set_pair",
        Commands_defer_set_pair
    },
    {
        "defer_clear",
        Commands_defer_clear
    },
    {
        "defer_add_after_delete",
        Commands_defer_add_after_delete
    },
    {
        "defer_set_after_delete",
        Commands_defer_set_after_delete
    },
    {
        "defer_ensure_after_delete",
        Commands_defer_ensure_after_delete
    },
    {
        "defer_ensure_after_delete_2nd_to_last",
        Commands_defer_ensure_after_delete_2nd_to_last
    },
    {
        "defer_add_child_to_deleted_parent",
        Commands_defer_add_child_to_deleted_parent
    },
    {
        "recreate_deleted_entity_while_deferred",
        Commands_recreate_deleted_entity_while_deferred
    },
    {
        "defer_add_to_recycled_id",
        Commands_defer_add_to_recycled_id
    },
    {
        "defer_add_to_recycled_id_w_role",
        Commands_defer_add_to_recycled_id_w_role
    },
    {
        "defer_add_to_recycled_relation",
        Commands_defer_add_to_recycled_relation
    },
    {
        "defer_add_to_recycled_object",
        Commands_defer_add_to_recycled_object
    },
    {
        "defer_add_to_recycled_object_childof",
        Commands_defer_add_to_recycled_object_childof
    },
    {
        "defer_add_to_deleted_id",
        Commands_defer_add_to_deleted_id
    },
    {
        "defer_add_to_deleted_id_w_role",
        Commands_defer_add_to_deleted_id_w_role
    },
    {
        "defer_add_to_deleted_relation",
        Commands_defer_add_to_deleted_relation
    },
    {
        "defer_add_to_deleted_object",
        Commands_defer_add_to_deleted_object
    },
    {
        "defer_add_to_deleted_object_childof",
        Commands_defer_add_to_deleted_object_childof
    },
    {
        "defer_delete_added_id",
        Commands_defer_delete_added_id
    },
    {
        "defer_delete_added_id_w_role",
        Commands_defer_delete_added_id_w_role
    },
    {
        "defer_delete_added_relation",
        Commands_defer_delete_added_relation
    },
    {
        "defer_delete_added_object",
        Commands_defer_delete_added_object
    },
    {
        "discard_add",
        Commands_discard_add
    },
    {
        "discard_remove",
        Commands_discard_remove
    },
    {
        "discard_add_two",
        Commands_discard_add_two
    },
    {
        "discard_remove_two",
        Commands_discard_remove_two
    },
    {
        "discard_child",
        Commands_discard_child
    },
    {
        "discard_child_w_add",
        Commands_discard_child_w_add
    },
    {
        "world_operations_with_pending_stage",
        Commands_world_operations_with_pending_stage
    },
    {
        "defer_ensure_pair",
        Commands_defer_ensure_pair
    },
    {
        "async_stage_add",
        Commands_async_stage_add
    },
    {
        "async_stage_add_twice",
        Commands_async_stage_add_twice
    },
    {
        "async_stage_remove",
        Commands_async_stage_remove
    },
    {
        "async_stage_clear",
        Commands_async_stage_clear
    },
    {
        "async_stage_delete",
        Commands_async_stage_delete
    },
    {
        "async_stage_new",
        Commands_async_stage_new
    },
    {
        "async_stage_readonly",
        Commands_async_stage_readonly
    },
    {
        "register_component_while_in_progress",
        Commands_register_component_while_in_progress
    },
    {
        "register_component_while_staged",
        Commands_register_component_while_staged
    },
    {
        "register_component_while_deferred",
        Commands_register_component_while_deferred
    },
    {
        "defer_enable",
        Commands_defer_enable
    },
    {
        "defer_disable",
        Commands_defer_disable
    },
    {
        "defer_enable_from_stage",
        Commands_defer_enable_from_stage
    },
    {
        "defer_toggle",
        Commands_defer_toggle
    },
    {
        "defer_toggle_from_stage",
        Commands_defer_toggle_from_stage
    },
    {
        "defer_delete_with",
        Commands_defer_delete_with
    },
    {
        "defer_remove_all",
        Commands_defer_remove_all
    },
    {
        "deferred_modified_after_remove",
        Commands_deferred_modified_after_remove
    },
    {
        "merge_cleanup_ops_before_delete",
        Commands_merge_cleanup_ops_before_delete
    },
    {
        "merge_nested_cleanup_ops_before_delete",
        Commands_merge_nested_cleanup_ops_before_delete
    },
    {
        "defer_suspend_resume",
        Commands_defer_suspend_resume
    },
    {
        "create_observer_while_deferred",
        Commands_create_observer_while_deferred
    },
    {
        "create_query_while_deferred",
        Commands_create_query_while_deferred
    },
    {
        "update_observer_while_deferred",
        Commands_update_observer_while_deferred
    },
    {
        "defer_set_large_component",
        Commands_defer_set_large_component
    },
    {
        "defer_while_suspend_readonly",
        Commands_defer_while_suspend_readonly
    },
    {
        "defer_while_suspend_readonly_w_existing_commands",
        Commands_defer_while_suspend_readonly_w_existing_commands
    },
    {
        "defer_remove_after_set",
        Commands_defer_remove_after_set
    },
    {
        "defer_remove_after_set_w_observer",
        Commands_defer_remove_after_set_w_observer
    },
    {
        "defer_override_after_remove",
        Commands_defer_override_after_remove
    },
    {
        "defer_override_after_remove_3_ops",
        Commands_defer_override_after_remove_3_ops
    },
    {
        "defer_override_after_remove_63_commands",
        Commands_defer_override_after_remove_63_commands
    },
    {
        "defer_override_after_remove_64_commands",
        Commands_defer_override_after_remove_64_commands
    },
    {
        "defer_override_after_remove_65_commands",
        Commands_defer_override_after_remove_65_commands
    },
    {
        "defer_override_after_remove_96_commands",
        Commands_defer_override_after_remove_96_commands
    },
    {
        "defer_override_after_remove_255_commands",
        Commands_defer_override_after_remove_255_commands
    },
    {
        "flush_stage_to_deferred_world",
        Commands_flush_stage_to_deferred_world
    },
    {
        "add_in_observer_during_merge",
        Commands_add_in_observer_during_merge
    },
    {
        "add_in_observer_during_merge_2_commands",
        Commands_add_in_observer_during_merge_2_commands
    },
    {
        "add_2_in_observer_while_on_remove_for_delete",
        Commands_add_2_in_observer_while_on_remove_for_delete
    },
    {
        "add_2_in_observer_while_on_remove_for_delete_child",
        Commands_add_2_in_observer_while_on_remove_for_delete_child
    },
    {
        "add_2_in_observer_while_on_remove_for_delete_recycled_id",
        Commands_add_2_in_observer_while_on_remove_for_delete_recycled_id
    },
    {
        "add_2_in_observer_while_on_remove_for_deferred_delete_recycled_id",
        Commands_add_2_in_observer_while_on_remove_for_deferred_delete_recycled_id
    },
    {
        "defer_add_after_clear",
        Commands_defer_add_after_clear
    },
    {
        "defer_cmd_after_modified",
        Commands_defer_cmd_after_modified
    },
    {
        "defer_remove_after_emplace_different_id",
        Commands_defer_remove_after_emplace_different_id
    },
    {
        "defer_remove_after_set_and_emplace_different_id",
        Commands_defer_remove_after_set_and_emplace_different_id
    },
    {
        "clear_after_add_to_nonempty",
        Commands_clear_after_add_to_nonempty
    },
    {
        "remove_after_add_to_nonempty",
        Commands_remove_after_add_to_nonempty
    },
    {
        "register_while_deferred_with_n_stages",
        Commands_register_while_deferred_with_n_stages
    },
    {
        "defer_2_sets_w_multi_observer",
        Commands_defer_2_sets_w_multi_observer
    },
    {
        "defer_2_ensures_w_multi_observer",
        Commands_defer_2_ensures_w_multi_observer
    },
    {
        "defer_2_ensures_no_modified_w_multi_observer",
        Commands_defer_2_ensures_no_modified_w_multi_observer
    },
    {
        "exists_remove_set",
        Commands_exists_remove_set
    },
    {
        "absent_remove_set",
        Commands_absent_remove_set
    },
    {
        "exists_set_remove",
        Commands_exists_set_remove
    },
    {
        "absent_set_remove",
        Commands_absent_set_remove
    },
    {
        "exists_remove_ensure",
        Commands_exists_remove_ensure
    },
    {
        "absent_remove_ensure",
        Commands_absent_remove_ensure
    },
    {
        "exists_ensure_remove",
        Commands_exists_ensure_remove
    },
    {
        "absent_ensure_remove",
        Commands_absent_ensure_remove
    },
    {
        "exists_set_w_ensure",
        Commands_exists_set_w_ensure
    },
    {
        "absent_set_invoke_on_set",
        Commands_absent_set_invoke_on_set
    },
    {
        "exists_set_invoke_on_set",
        Commands_exists_set_invoke_on_set
    },
    {
        "defer_ensure_no_on_set",
        Commands_defer_ensure_no_on_set
    },
    {
        "defer_existing_ensure_no_on_set",
        Commands_defer_existing_ensure_no_on_set
    },
    {
        "ensure_override",
        Commands_ensure_override
    },
    {
        "set_override",
        Commands_set_override
    },
    {
        "absent_ensure_for_entity_w_tag",
        Commands_absent_ensure_for_entity_w_tag
    },
    {
        "defer_2_sets_w_observer_same_component",
        Commands_defer_2_sets_w_observer_same_component
    },
    {
        "defer_2_sets_w_observer_other_component",
        Commands_defer_2_sets_w_observer_other_component
    },
    {
        "on_remove_after_deferred_clear_and_add",
        Commands_on_remove_after_deferred_clear_and_add
    },
    {
        "defer_delete_recycle_same_id",
        Commands_defer_delete_recycle_same_id
    },
    {
        "observer_while_defer_suspended",
        Commands_observer_while_defer_suspended
    },
    {
        "on_add_hook_while_defer_suspended",
        Commands_on_add_hook_while_defer_suspended
    },
    {
        "on_set_hook_while_defer_suspended",
        Commands_on_set_hook_while_defer_suspended
    },
    {
        "on_remove_hook_while_defer_suspended",
        Commands_on_remove_hook_while_defer_suspended
    },
    {
        "on_set_hook_batched_is_deferred",
        Commands_on_set_hook_batched_is_deferred
    },
    {
        "add_path",
        Commands_add_path
    },
    {
        "add_path_to_deleted_parent",
        Commands_add_path_to_deleted_parent
    },
    {
        "add_path_nested",
        Commands_add_path_nested
    },
    {
        "add_path_nested_to_deleted_parent",
        Commands_add_path_nested_to_deleted_parent
    },
    {
        "add_path_nested_to_created_deleted_parent",
        Commands_add_path_nested_to_created_deleted_parent
    },
    {
        "add_path_w_stage",
        Commands_add_path_w_stage
    },
    {
        "add_path_to_deleted_parent_w_stage",
        Commands_add_path_to_deleted_parent_w_stage
    },
    {
        "add_path_nested_w_stage",
        Commands_add_path_nested_w_stage
    },
    {
        "add_path_nested_to_deleted_parent_w_stage",
        Commands_add_path_nested_to_deleted_parent_w_stage
    },
    {
        "add_path_nested_to_created_deleted_parent_w_stage",
        Commands_add_path_nested_to_created_deleted_parent_w_stage
    },
    {
        "defer_emplace_w_arg",
        Commands_defer_emplace_w_arg
    },
    {
        "defer_emplace_existing_w_arg",
        Commands_defer_emplace_existing_w_arg
    },
    {
        "mixed_on_add_on_set_w_set_w_batching",
        Commands_mixed_on_add_on_set_w_set_w_batching
    },
    {
        "mixed_on_add_on_set_w_emplace",
        Commands_mixed_on_add_on_set_w_emplace
    },
    {
        "add_isa_set_w_override_batched",
        Commands_add_isa_set_w_override_batched
    },
    {
        "add_set_isa_w_override_batched",
        Commands_add_set_isa_w_override_batched
    },
    {
        "add_batched_set_with",
        Commands_add_batched_set_with
    },
    {
        "defer_emplace_after_remove",
        Commands_defer_emplace_after_remove
    },
    {
        "defer_emplace_2nd",
        Commands_defer_emplace_2nd
    },
    {
        "batched_w_table_change_in_observer",
        Commands_batched_w_table_change_in_observer
    },
    {
        "redefine_named_in_threaded_app",
        Commands_redefine_named_in_threaded_app
    },
    {
        "batched_cmd_w_component_init",
        Commands_batched_cmd_w_component_init
    },
    {
        "deep_command_nesting",
        Commands_deep_command_nesting
    },
    {
        "ensure_from_2_stages",
        Commands_ensure_from_2_stages
    },
    {
        "batch_w_old_and_recycled_id",
        Commands_batch_w_old_and_recycled_id
    },
    {
        "batch_w_two_named_entities_one_reparent",
        Commands_batch_w_two_named_entities_one_reparent
    },
    {
        "batch_w_two_named_entities_one_reparent_w_remove",
        Commands_batch_w_two_named_entities_one_reparent_w_remove
    },
    {
        "batch_new_w_parent_w_name",
        Commands_batch_new_w_parent_w_name
    },
    {
        "enable_component_from_stage",
        Commands_enable_component_from_stage
    },
    {
        "on_replace_w_set",
        Commands_on_replace_w_set
    },
    {
        "on_replace_w_set_twice",
        Commands_on_replace_w_set_twice
    },
    {
        "on_replace_w_set_existing",
        Commands_on_replace_w_set_existing
    },
    {
        "on_replace_w_set_existing_twice",
        Commands_on_replace_w_set_existing_twice
    },
    {
        "on_replace_w_set_batched",
        Commands_on_replace_w_set_batched
    },
    {
        "on_replace_w_set_batched_twice",
        Commands_on_replace_w_set_batched_twice
    },
    {
        "on_replace_w_set_batched_existing",
        Commands_on_replace_w_set_batched_existing
    },
    {
        "on_replace_w_set_batched_existing_twice",
        Commands_on_replace_w_set_batched_existing_twice
    },
    {
        "set_existing_after_remove",
        Commands_set_existing_after_remove
    },
    {
        "set_existing_after_remove_move_table",
        Commands_set_existing_after_remove_move_table
    },
    {
        "set_existing_after_remove_w_is_a",
        Commands_set_existing_after_remove_w_is_a
    },
    {
        "set_existing_after_remove_w_is_a_move_table",
        Commands_set_existing_after_remove_w_is_a_move_table
    },
    {
        "set_existing_after_remove_2_stages",
        Commands_set_existing_after_remove_2_stages
    },
    {
        "on_replace_w_set_batched_grow_table_in_hook",
        Commands_on_replace_w_set_batched_grow_table_in_hook
    },
    {
        "defer_batched_add_after_delete",
        Commands_defer_batched_add_after_delete
    },
    {
        "defer_add_remove_childof_w_dont_fragment",
        Commands_defer_add_remove_childof_w_dont_fragment
    },
    {
        "defer_remove_dont_fragment_on_cascade_deleted_child",
        Commands_defer_remove_dont_fragment_on_cascade_deleted_child
    },
    {
        "defer_remove_override_on_remove_value",
        Commands_defer_remove_override_on_remove_value
    },
    {
        "defer_remove_add_on_remove_on_add",
        Commands_defer_remove_add_on_remove_on_add
    },
    {
        "defer_remove_add_remove_on_remove_count",
        Commands_defer_remove_add_remove_on_remove_count
    },
    {
        "defer_remove_set_other",
        Commands_defer_remove_set_other
    },
    {
        "defer_remove_two_set_removed",
        Commands_defer_remove_two_set_removed
    },
    {
        "defer_remove_two_set_other",
        Commands_defer_remove_two_set_other
    },
    {
        "defer_remove_ensure_other",
        Commands_defer_remove_ensure_other
    },
    {
        "defer_remove_two_ensure_other",
        Commands_defer_remove_two_ensure_other
    },
    {
        "defer_remove_two_ensure_removed_override",
        Commands_defer_remove_two_ensure_removed_override
    },
    {
        "defer_remove_ensure_removed_override",
        Commands_defer_remove_ensure_removed_override
    },
    {
        "defer_remove_wildcard_set_pair",
        Commands_defer_remove_wildcard_set_pair
    },
    {
        "defer_set_interleaved_entities",
        Commands_defer_set_interleaved_entities
    },
    {
        "defer_ensure_remove_wildcard_ensure_pair",
        Commands_defer_ensure_remove_wildcard_ensure_pair
    },
    {
        "defer_remove_two_set_other_get_before_merge",
        Commands_defer_remove_two_set_other_get_before_merge
    },
    {
        "stage_free_w_pending_commands",
        Commands_stage_free_w_pending_commands
    },
    {
        "discard_set_name_cmd_during_fini",
        Commands_discard_set_name_cmd_during_fini
    },
    {
        "merge_cmds_for_deleted_component",
        Commands_merge_cmds_for_deleted_component
    },
    {
        "merge_event_cmd_for_deleted_event_type",
        Commands_merge_event_cmd_for_deleted_event_type
    },
    {
        "discard_event_cmd_for_deleted_event_type",
        Commands_discard_event_cmd_for_deleted_event_type
    },
    {
        "merge_cmds_for_deleted_component_w_dtor",
        Commands_merge_cmds_for_deleted_component_w_dtor
    },
    {
        "set_in_on_remove_during_clear",
        Commands_set_in_on_remove_during_clear
    },
    {
        "set_in_on_remove_during_deferred_clear",
        Commands_set_in_on_remove_during_deferred_clear
    },
    {
        "set_in_on_remove_during_clear_w_override",
        Commands_set_in_on_remove_during_clear_w_override
    },
    {
        "set_sparse_in_on_remove_during_clear",
        Commands_set_sparse_in_on_remove_during_clear
    },
    {
        "set_dont_fragment_in_on_remove_during_remove",
        Commands_set_dont_fragment_in_on_remove_during_remove
    },
    {
        "ensure_in_on_remove_during_clear",
        Commands_ensure_in_on_remove_during_clear
    },
    {
        "set_dont_fragment_in_on_remove_during_clear",
        Commands_set_dont_fragment_in_on_remove_during_clear
    },
    {
        "set_from_multiple_stages_in_threads",
        Commands_set_from_multiple_stages_in_threads
    },
    {
        "defer_set_pair_w_deleted_target",
        Commands_defer_set_pair_w_deleted_target
    },
    {
        "defer_ensure_pair_w_deleted_target",
        Commands_defer_ensure_pair_w_deleted_target
    },
    {
        "defer_set_pair_w_deleted_target_delete_policy",
        Commands_defer_set_pair_w_deleted_target_delete_policy
    },
    {
        "defer_set_dont_fragment_clear",
        Commands_defer_set_dont_fragment_clear
    },
    {
        "defer_ensure_dont_fragment_clear",
        Commands_defer_ensure_dont_fragment_clear
    },
    {
        "defer_add_dont_fragment_clear",
        Commands_defer_add_dont_fragment_clear
    },
    {
        "defer_add_new_dont_fragment_tag_clear",
        Commands_defer_add_new_dont_fragment_tag_clear
    },
    {
        "defer_clear_existing_dont_fragment",
        Commands_defer_clear_existing_dont_fragment
    },
    {
        "defer_emplace_clear",
        Commands_defer_emplace_clear
    },
    {
        "defer_add_after_remove_all",
        Commands_defer_add_after_remove_all
    },
    {
        "defer_add_after_delete_with",
        Commands_defer_add_after_delete_with
    },
    {
        "defer_reparent_after_delete_parent",
        Commands_defer_reparent_after_delete_parent
    },
    {
        "defer_add_after_remove_all_private_stage",
        Commands_defer_add_after_remove_all_private_stage
    },
    {
        "defer_set_after_remove_all",
        Commands_defer_set_after_remove_all
    },
    {
        "shrink_releases_command_stack",
        Commands_shrink_releases_command_stack
    },
    {
        "shrink_releases_command_entries",
        Commands_shrink_releases_command_entries
    },
    {
        "bulk_new_on_stage_delete_entity_before_merge",
        Commands_bulk_new_on_stage_delete_entity_before_merge
    },
    {
        "add_child_to_deleted_parent_w_id_recycled_during_merge",
        Commands_add_child_to_deleted_parent_w_id_recycled_during_merge
    },
    {
        "new_w_parent_named_w_on_add_observer_that_deletes_child",
        Commands_new_w_parent_named_w_on_add_observer_that_deletes_child
    },
    {
        "defer_bulk_new_count_0",
        Commands_defer_bulk_new_count_0
    }
};

bake_test_case SingleThreadStaging_testcases[] = {
    {
        "new_empty",
        SingleThreadStaging_new_empty
    },
    {
        "new_w_component",
        SingleThreadStaging_new_w_component
    },
    {
        "new_empty_w_count",
        SingleThreadStaging_new_empty_w_count
    },
    {
        "new_component_w_count",
        SingleThreadStaging_new_component_w_count
    },
    {
        "add_to_new_empty",
        SingleThreadStaging_add_to_new_empty
    },
    {
        "2_add_to_new_empty",
        SingleThreadStaging_2_add_to_new_empty
    },
    {
        "add_remove_same_to_new_empty",
        SingleThreadStaging_add_remove_same_to_new_empty
    },
    {
        "add_remove_2_same_to_new_empty",
        SingleThreadStaging_add_remove_2_same_to_new_empty
    },
    {
        "add_remove_same_to_new_w_component",
        SingleThreadStaging_add_remove_same_to_new_w_component
    },
    {
        "2_add_1_remove_to_new_empty",
        SingleThreadStaging_2_add_1_remove_to_new_empty
    },
    {
        "2_add_1_remove_same_to_new_empty",
        SingleThreadStaging_2_add_1_remove_same_to_new_empty
    },
    {
        "clone",
        SingleThreadStaging_clone
    },
    {
        "clone_w_value",
        SingleThreadStaging_clone_w_value
    },
    {
        "add_to_current",
        SingleThreadStaging_add_to_current
    },
    {
        "2_add_to_current",
        SingleThreadStaging_2_add_to_current
    },
    {
        "remove_from_current",
        SingleThreadStaging_remove_from_current
    },
    {
        "remove_2_from_current",
        SingleThreadStaging_remove_2_from_current
    },
    {
        "add_remove_same_to_current",
        SingleThreadStaging_add_remove_same_to_current
    },
    {
        "add_remove_same_existing_to_current",
        SingleThreadStaging_add_remove_same_existing_to_current
    },
    {
        "remove_add_same_to_current",
        SingleThreadStaging_remove_add_same_to_current
    },
    {
        "remove_add_same_existing_to_current",
        SingleThreadStaging_remove_add_same_existing_to_current
    },
    {
        "add_remove_2_same_to_current",
        SingleThreadStaging_add_remove_2_same_to_current
    },
    {
        "add_remove_2_same_existing_to_current",
        SingleThreadStaging_add_remove_2_same_existing_to_current
    },
    {
        "remove_add_2_same_to_current",
        SingleThreadStaging_remove_add_2_same_to_current
    },
    {
        "remove_add_2_same_existing_to_current",
        SingleThreadStaging_remove_add_2_same_existing_to_current
    },
    {
        "add_remove_different_to_current",
        SingleThreadStaging_add_remove_different_to_current
    },
    {
        "add_remove_add_same_to_current",
        SingleThreadStaging_add_remove_add_same_to_current
    },
    {
        "2_add_1_remove_to_current",
        SingleThreadStaging_2_add_1_remove_to_current
    },
    {
        "1_add_2_remove_to_current",
        SingleThreadStaging_1_add_2_remove_to_current
    },
    {
        "delete_current",
        SingleThreadStaging_delete_current
    },
    {
        "delete_even",
        SingleThreadStaging_delete_even
    },
    {
        "delete_new_empty",
        SingleThreadStaging_delete_new_empty
    },
    {
        "delete_new_w_component",
        SingleThreadStaging_delete_new_w_component
    },
    {
        "set_current",
        SingleThreadStaging_set_current
    },
    {
        "set_new_empty",
        SingleThreadStaging_set_new_empty
    },
    {
        "set_new_w_component",
        SingleThreadStaging_set_new_w_component
    },
    {
        "set_existing_new_w_component",
        SingleThreadStaging_set_existing_new_w_component
    },
    {
        "set_new_after_add",
        SingleThreadStaging_set_new_after_add
    },
    {
        "remove_after_set",
        SingleThreadStaging_remove_after_set
    },
    {
        "delete_after_set",
        SingleThreadStaging_delete_after_set
    },
    {
        "add_to_current_in_on_add",
        SingleThreadStaging_add_to_current_in_on_add
    },
    {
        "remove_from_current_in_on_add",
        SingleThreadStaging_remove_from_current_in_on_add
    },
    {
        "match_table_created_in_progress",
        SingleThreadStaging_match_table_created_in_progress
    },
    {
        "match_table_created_w_new_in_progress",
        SingleThreadStaging_match_table_created_w_new_in_progress
    },
    {
        "match_table_created_w_new_in_on_set",
        SingleThreadStaging_match_table_created_w_new_in_on_set
    },
    {
        "merge_table_w_container_added_in_progress",
        SingleThreadStaging_merge_table_w_container_added_in_progress
    },
    {
        "merge_table_w_container_added_on_set",
        SingleThreadStaging_merge_table_w_container_added_on_set
    },
    {
        "merge_table_w_container_added_on_set_reverse",
        SingleThreadStaging_merge_table_w_container_added_on_set_reverse
    },
    {
        "merge_after_tasks",
        SingleThreadStaging_merge_after_tasks
    },
    {
        "override_after_remove_in_progress",
        SingleThreadStaging_override_after_remove_in_progress
    },
    {
        "get_parent_in_progress",
        SingleThreadStaging_get_parent_in_progress
    },
    {
        "merge_once",
        SingleThreadStaging_merge_once
    },
    {
        "clear_stage_after_merge",
        SingleThreadStaging_clear_stage_after_merge
    },
    {
        "ensureable",
        SingleThreadStaging_ensureable
    },
    {
        "ensureable_from_main",
        SingleThreadStaging_ensureable_from_main
    },
    {
        "ensureable_w_add",
        SingleThreadStaging_ensureable_w_add
    },
    {
        "on_add_after_new_type_in_progress",
        SingleThreadStaging_on_add_after_new_type_in_progress
    },
    {
        "lock_table",
        SingleThreadStaging_lock_table
    },
    {
        "recursive_lock_table",
        SingleThreadStaging_recursive_lock_table
    },
    {
        "modify_after_lock",
        SingleThreadStaging_modify_after_lock
    },
    {
        "table_is_locked",
        SingleThreadStaging_table_is_locked
    },
    {
        "get_object_from_stage",
        SingleThreadStaging_get_object_from_stage
    },
    {
        "add_to_world_while_readonly",
        SingleThreadStaging_add_to_world_while_readonly
    },
    {
        "add_to_world_and_stage_while_readonly",
        SingleThreadStaging_add_to_world_and_stage_while_readonly
    },
    {
        "lookup_after_stage_count_change",
        SingleThreadStaging_lookup_after_stage_count_change
    },
    {
        "lookup_w_scope_after_stage_count_change",
        SingleThreadStaging_lookup_w_scope_after_stage_count_change
    },
    {
        "delete_stage_entity_after_progress",
        SingleThreadStaging_delete_stage_entity_after_progress
    }
};

bake_test_case Stresstests_testcases[] = {
    {
        "create_1m_set_two_components",
        Stresstests_create_1m_set_two_components
    },
    {
        "create_delete_entity_random_components",
        Stresstests_create_delete_entity_random_components
    },
    {
        "set_entity_random_components",
        Stresstests_set_entity_random_components
    },
    {
        "create_delete_entity_random_components_staged",
        Stresstests_create_delete_entity_random_components_staged
    },
    {
        "set_entity_random_components_staged",
        Stresstests_set_entity_random_components_staged
    },
    {
        "create_delete_entity_random_components_2_threads",
        Stresstests_create_delete_entity_random_components_2_threads
    },
    {
        "set_entity_random_components_2_threads",
        Stresstests_set_entity_random_components_2_threads
    },
    {
        "create_delete_entity_random_components_6_threads",
        Stresstests_create_delete_entity_random_components_6_threads
    },
    {
        "set_entity_random_components_6_threads",
        Stresstests_set_entity_random_components_6_threads
    },
    {
        "create_delete_entity_random_components_12_threads",
        Stresstests_create_delete_entity_random_components_12_threads
    },
    {
        "set_entity_random_components_12_threads",
        Stresstests_set_entity_random_components_12_threads
    },
    {
        "create_2m_entities_1_comp",
        Stresstests_create_2m_entities_1_comp
    },
    {
        "create_2m_entities_bulk_1_comp",
        Stresstests_create_2m_entities_bulk_1_comp
    },
    {
        "add_1k_tags",
        Stresstests_add_1k_tags
    }
};

bake_test_case Table_testcases[] = {
    {
        "get_index",
        Table_get_index
    },
    {
        "get_index_after_tag",
        Table_get_index_after_tag
    },
    {
        "get_index_not_in_table",
        Table_get_index_not_in_table
    },
    {
        "get_index_tag",
        Table_get_index_tag
    },
    {
        "get_index_pair",
        Table_get_index_pair
    },
    {
        "get_index_pair_tag",
        Table_get_index_pair_tag
    },
    {
        "get_column",
        Table_get_column
    },
    {
        "get_column_for_tag",
        Table_get_column_for_tag
    },
    {
        "get_column_for_low_tag",
        Table_get_column_for_low_tag
    },
    {
        "get_column_for_high_component",
        Table_get_column_for_high_component
    },
    {
        "get_column_for_component_after_tag",
        Table_get_column_for_component_after_tag
    },
    {
        "get_column_w_offset",
        Table_get_column_w_offset
    },
    {
        "get_id",
        Table_get_id
    },
    {
        "get_component",
        Table_get_component
    },
    {
        "get_pair",
        Table_get_pair
    },
    {
        "get_from_stage",
        Table_get_from_stage
    },
    {
        "get_depth",
        Table_get_depth
    },
    {
        "get_depth_non_acyclic",
        Table_get_depth_non_acyclic
    },
    {
        "get_depth_2_paths",
        Table_get_depth_2_paths
    },
    {
        "get_column_size",
        Table_get_column_size
    },
    {
        "has_id",
        Table_has_id
    },
    {
        "has_pair",
        Table_has_pair
    },
    {
        "has_wildcard_pair",
        Table_has_wildcard_pair
    },
    {
        "has_any_pair",
        Table_has_any_pair
    },
    {
        "get_target_out_of_range",
        Table_get_target_out_of_range
    },
    {
        "clear_table_kills_entities",
        Table_clear_table_kills_entities
    },
    {
        "clear_table_cleans_up_targets",
        Table_clear_table_cleans_up_targets
    },
    {
        "clear_table_recycled_id_inherits_nothing",
        Table_clear_table_recycled_id_inherits_nothing
    },
    {
        "clear_table_pair_on_own_entity",
        Table_clear_table_pair_on_own_entity
    },
    {
        "clear_table_non_fragmenting_child",
        Table_clear_table_non_fragmenting_child
    },
    {
        "clear_table_on_remove_target_alive",
        Table_clear_table_on_remove_target_alive
    },
    {
        "clear_table_entity_moved_in_survives",
        Table_clear_table_entity_moved_in_survives
    },
    {
        "clear_table_delete_in_on_remove",
        Table_clear_table_delete_in_on_remove
    },
    {
        "clear_table_flush_observer_commands",
        Table_clear_table_flush_observer_commands
    },
    {
        "clear_table_on_delete_panic",
        Table_clear_table_on_delete_panic
    },
    {
        "clear_table_add_new",
        Table_clear_table_add_new
    },
    {
        "clear_table_check_size",
        Table_clear_table_check_size
    },
    {
        "clear_table_twice_check_size",
        Table_clear_table_twice_check_size
    },
    {
        "clear_table_on_remove_hooks",
        Table_clear_table_on_remove_hooks
    },
    {
        "clear_table_on_remove_observer",
        Table_clear_table_on_remove_observer
    },
    {
        "65_records_w_tgt",
        Table_65_records_w_tgt
    },
    {
        "find_w_dont_fragment",
        Table_find_w_dont_fragment
    },
    {
        "clear_table_toggle_reset",
        Table_clear_table_toggle_reset
    },
    {
        "empty_flag_new",
        Table_empty_flag_new
    },
    {
        "empty_flag_new_w_id",
        Table_empty_flag_new_w_id
    },
    {
        "empty_flag_delete",
        Table_empty_flag_delete
    },
    {
        "empty_flag_clear",
        Table_empty_flag_clear
    },
    {
        "empty_flag_bulk_init",
        Table_empty_flag_bulk_init
    },
    {
        "empty_flag_table_clear",
        Table_empty_flag_table_clear
    },
    {
        "empty_flag_on_delete_delete_children",
        Table_empty_flag_on_delete_delete_children
    },
    {
        "add_id_readonly",
        Table_add_id_readonly
    },
    {
        "remove_id_readonly",
        Table_remove_id_readonly
    },
    {
        "find_readonly",
        Table_find_readonly
    },
    {
        "swap_rows_out_of_range",
        Table_swap_rows_out_of_range
    },
    {
        "delete_table_w_sparse_edges",
        Table_delete_table_w_sparse_edges
    },
    {
        "column_size_overflow",
        Table_column_size_overflow
    }
};

bake_test_case Poly_testcases[] = {
    {
        "on_set_poly_observer",
        Poly_on_set_poly_observer
    },
    {
        "on_set_poly_query",
        Poly_on_set_poly_query
    },
    {
        "on_set_poly_system",
        Poly_on_set_poly_system
    },
    {
        "free_query_entity",
        Poly_free_query_entity
    },
    {
        "poly_copy_illegal",
        Poly_poly_copy_illegal
    }
};

bake_test_case Internals_testcases[] = {
    {
        "noinline_attribute_on_gnu_and_msvc",
        Internals_noinline_attribute_on_gnu_and_msvc
    },
    {
        "always_inline_attribute_on_clang_only",
        Internals_always_inline_attribute_on_clang_only
    },
    {
        "os_memset_n_w_expression_count",
        Internals_os_memset_n_w_expression_count
    },
    {
        "deactivate_table",
        Internals_deactivate_table
    },
    {
        "activate_table",
        Internals_activate_table
    },
    {
        "activate_deactivate_table",
        Internals_activate_deactivate_table
    },
    {
        "activate_deactivate_reactive",
        Internals_activate_deactivate_reactive
    },
    {
        "activate_deactivate_activate_other",
        Internals_activate_deactivate_activate_other
    },
    {
        "no_double_system_table_after_merge",
        Internals_no_double_system_table_after_merge
    },
    {
        "recreate_deleted_table",
        Internals_recreate_deleted_table
    },
    {
        "no_duplicate_root_table_id",
        Internals_no_duplicate_root_table_id
    },
    {
        "override_os_api_w_addon",
        Internals_override_os_api_w_addon
    },
    {
        "override_os_api_strdup_not_called_w_null",
        Internals_override_os_api_strdup_not_called_w_null
    },
    {
        "records_resize_on_override",
        Internals_records_resize_on_override
    },
    {
        "table_observed_after_add",
        Internals_table_observed_after_add
    },
    {
        "table_observed_after_remove",
        Internals_table_observed_after_remove
    },
    {
        "table_observed_after_clear",
        Internals_table_observed_after_clear
    },
    {
        "table_observed_after_delete",
        Internals_table_observed_after_delete
    },
    {
        "table_observed_after_on_remove",
        Internals_table_observed_after_on_remove
    },
    {
        "table_observed_after_entity_flag",
        Internals_table_observed_after_entity_flag
    },
    {
        "table_create_leak_check",
        Internals_table_create_leak_check
    },
    {
        "component_record_has_table",
        Internals_component_record_has_table
    },
    {
        "component_record_iter_tables",
        Internals_component_record_iter_tables
    },
    {
        "table_get_records",
        Internals_table_get_records
    },
    {
        "childof_tgt_exists_after_query",
        Internals_childof_tgt_exists_after_query
    },
    {
        "component_record_depth_root",
        Internals_component_record_depth_root
    },
    {
        "component_record_depth_parent",
        Internals_component_record_depth_parent
    },
    {
        "component_record_depth_nested_parent",
        Internals_component_record_depth_nested_parent
    },
    {
        "component_record_depth_after_reparent",
        Internals_component_record_depth_after_reparent
    },
    {
        "component_record_depth_after_reparent_different_depth",
        Internals_component_record_depth_after_reparent_different_depth
    },
    {
        "component_record_depth_nested_after_reparent",
        Internals_component_record_depth_nested_after_reparent
    },
    {
        "component_record_depth_nested_after_reparent_different_depth",
        Internals_component_record_depth_nested_after_reparent_different_depth
    },
    {
        "component_record_depth_after_parent_remove",
        Internals_component_record_depth_after_parent_remove
    },
    {
        "component_record_depth_nested_after_parent_remove",
        Internals_component_record_depth_nested_after_parent_remove
    },
    {
        "component_record_depth_after_parent_add",
        Internals_component_record_depth_after_parent_add
    },
    {
        "component_record_depth_nested_after_parent_add",
        Internals_component_record_depth_nested_after_parent_add
    },
    {
        "component_record_depth_after_clear",
        Internals_component_record_depth_after_clear
    },
    {
        "component_record_depth_nested_after_clear",
        Internals_component_record_depth_nested_after_clear
    },
    {
        "component_record_depth_after_batched_clear",
        Internals_component_record_depth_after_batched_clear
    },
    {
        "non_fragmenting_component_record_depth_parent",
        Internals_non_fragmenting_component_record_depth_parent
    },
    {
        "non_fragmenting_component_record_depth_nested_parent",
        Internals_non_fragmenting_component_record_depth_nested_parent
    },
    {
        "non_fragmenting_component_record_depth_after_reparent",
        Internals_non_fragmenting_component_record_depth_after_reparent
    },
    {
        "non_fragmenting_component_record_depth_after_reparent_different_depth",
        Internals_non_fragmenting_component_record_depth_after_reparent_different_depth
    },
    {
        "non_fragmenting_component_record_depth_nested_after_reparent",
        Internals_non_fragmenting_component_record_depth_nested_after_reparent
    },
    {
        "non_fragmenting_component_record_depth_nested_after_reparent_different_depth",
        Internals_non_fragmenting_component_record_depth_nested_after_reparent_different_depth
    },
    {
        "non_fragmenting_component_record_depth_after_parent_remove",
        Internals_non_fragmenting_component_record_depth_after_parent_remove
    },
    {
        "non_fragmenting_component_record_depth_nested_after_parent_remove",
        Internals_non_fragmenting_component_record_depth_nested_after_parent_remove
    },
    {
        "non_fragmenting_component_record_depth_after_parent_add",
        Internals_non_fragmenting_component_record_depth_after_parent_add
    },
    {
        "non_fragmenting_component_record_depth_nested_after_parent_add",
        Internals_non_fragmenting_component_record_depth_nested_after_parent_add
    },
    {
        "component_record_for_value_pair",
        Internals_component_record_for_value_pair
    },
    {
        "create_65k_tables",
        Internals_create_65k_tables
    },
    {
        "cond_timedwait_timeout",
        Internals_cond_timedwait_timeout
    },
    {
        "cond_timedwait_zero_timeout",
        Internals_cond_timedwait_zero_timeout
    },
    {
        "cond_timedwait_signal",
        Internals_cond_timedwait_signal
    },
    {
        "cond_timedwait_broadcast",
        Internals_cond_timedwait_broadcast
    },
    {
        "thread_join_returns_result",
        Internals_thread_join_returns_result
    },
    {
        "task_join_returns_result",
        Internals_task_join_returns_result
    }
};

bake_test_case Error_testcases[] = {
    {
        "abort",
        Error_abort
    },
    {
        "abort_w_param",
        Error_abort_w_param
    },
    {
        "override_abort",
        Error_override_abort
    },
    {
        "assert_true",
        Error_assert_true
    },
    {
        "assert_false",
        Error_assert_false
    },
    {
        "assert_false_w_param",
        Error_assert_false_w_param
    },
    {
        "error_codes",
        Error_error_codes
    },
    {
        "log_dbg",
        Error_log_dbg
    },
    {
        "log_log",
        Error_log_log
    },
    {
        "log_warning",
        Error_log_warning
    },
    {
        "log_error",
        Error_log_error
    },
    {
        "last_error",
        Error_last_error
    },
    {
        "set_log_level_return",
        Error_set_log_level_return
    },
    {
        "print_backtrace",
        Error_print_backtrace
    },
    {
        "log_capture_nested_recursion",
        Error_log_capture_nested_recursion
    },
    {
        "log_collect_errors",
        Error_log_collect_errors
    },
    {
        "log_collect_errors_nested_capture",
        Error_log_collect_errors_nested_capture
    },
    {
        "log_collect_errors_nested",
        Error_log_collect_errors_nested
    },
    {
        "log_collect_errors_restores_level",
        Error_log_collect_errors_restores_level
    },
    {
        "log_collect_errors_nested_forwards_log",
        Error_log_collect_errors_nested_forwards_log
    },
    {
        "log_pop_after_level_change",
        Error_log_pop_after_level_change
    },
    {
        "log_capture_ignores_os_err_from_other_thread",
        Error_log_capture_ignores_os_err_from_other_thread
    }
};

bake_test_case StackAlloc_testcases[] = {
    {
        "init_fini",
        StackAlloc_init_fini
    },
    {
        "multiple_overlapping_cursors",
        StackAlloc_multiple_overlapping_cursors
    }
};

const char* Sparse_fragment_param[] = {"yes", "no"};
bake_test_param Sparse_params[] = {
    {"fragment", (char**)Sparse_fragment_param, 2}
};

static bake_test_suite suites[] = {
    {
        "Id",
        NULL,
        NULL,
        85,
        Id_testcases
    },
    {
        "Entity",
        NULL,
        NULL,
        126,
        Entity_testcases
    },
    {
        "Each",
        NULL,
        NULL,
        22,
        Each_testcases
    },
    {
        "Iter",
        NULL,
        NULL,
        68,
        Iter_testcases
    },
    {
        "ComponentInheritance",
        NULL,
        NULL,
        75,
        ComponentInheritance_testcases
    },
    {
        "Search",
        NULL,
        NULL,
        20,
        Search_testcases
    },
    {
        "Event",
        NULL,
        NULL,
        40,
        Event_testcases
    },
    {
        "New",
        New_setup,
        NULL,
        19,
        New_testcases
    },
    {
        "New_w_Count",
        NULL,
        NULL,
        37,
        New_w_Count_testcases
    },
    {
        "Add",
        NULL,
        NULL,
        44,
        Add_testcases
    },
    {
        "Remove",
        NULL,
        NULL,
        22,
        Remove_testcases
    },
    {
        "GlobalComponentIds",
        NULL,
        NULL,
        7,
        GlobalComponentIds_testcases
    },
    {
        "Sparse",
        Sparse_setup,
        NULL,
        262,
        Sparse_testcases,
        1,
        Sparse_params
    },
    {
        "NonFragmentingChildOf",
        NULL,
        NULL,
        366,
        NonFragmentingChildOf_testcases
    },
    {
        "Hierarchies",
        Hierarchies_setup,
        NULL,
        124,
        Hierarchies_testcases
    },
    {
        "OrderedChildren",
        NULL,
        NULL,
        61,
        OrderedChildren_testcases
    },
    {
        "Has",
        NULL,
        NULL,
        27,
        Has_testcases
    },
    {
        "Count",
        NULL,
        NULL,
        11,
        Count_testcases
    },
    {
        "Get_component",
        Get_component_setup,
        NULL,
        20,
        Get_component_testcases
    },
    {
        "Reference",
        Reference_setup,
        NULL,
        48,
        Reference_testcases
    },
    {
        "Delete",
        Delete_setup,
        NULL,
        41,
        Delete_testcases
    },
    {
        "OnDelete",
        NULL,
        NULL,
        144,
        OnDelete_testcases
    },
    {
        "Set",
        NULL,
        NULL,
        46,
        Set_testcases
    },
    {
        "Lookup",
        Lookup_setup,
        NULL,
        91,
        Lookup_testcases
    },
    {
        "Singleton",
        NULL,
        NULL,
        24,
        Singleton_testcases
    },
    {
        "Clone",
        NULL,
        NULL,
        30,
        Clone_testcases
    },
    {
        "ComponentLifecycle",
        ComponentLifecycle_setup,
        NULL,
        220,
        ComponentLifecycle_testcases
    },
    {
        "Pairs",
        NULL,
        NULL,
        184,
        Pairs_testcases
    },
    {
        "Trigger",
        NULL,
        NULL,
        114,
        Trigger_testcases
    },
    {
        "Observer",
        NULL,
        NULL,
        479,
        Observer_testcases
    },
    {
        "ObserverOnSet",
        NULL,
        NULL,
        30,
        ObserverOnSet_testcases
    },
    {
        "TriggerOnAdd",
        TriggerOnAdd_setup,
        NULL,
        29,
        TriggerOnAdd_testcases
    },
    {
        "TriggerOnRemove",
        NULL,
        NULL,
        12,
        TriggerOnRemove_testcases
    },
    {
        "TriggerOnSet",
        NULL,
        NULL,
        12,
        TriggerOnSet_testcases
    },
    {
        "Monitor",
        NULL,
        NULL,
        50,
        Monitor_testcases
    },
    {
        "Prefab",
        Prefab_setup,
        NULL,
        243,
        Prefab_testcases
    },
    {
        "World",
        World_setup,
        NULL,
        205,
        World_testcases
    },
    {
        "ExclusiveAccess",
        NULL,
        NULL,
        118,
        ExclusiveAccess_testcases
    },
    {
        "WorldInfo",
        NULL,
        NULL,
        6,
        WorldInfo_testcases
    },
    {
        "Type",
        Type_setup,
        NULL,
        18,
        Type_testcases
    },
    {
        "Commands",
        NULL,
        NULL,
        234,
        Commands_testcases
    },
    {
        "SingleThreadStaging",
        SingleThreadStaging_setup,
        NULL,
        67,
        SingleThreadStaging_testcases
    },
    {
        "Stresstests",
        Stresstests_setup,
        NULL,
        14,
        Stresstests_testcases
    },
    {
        "Table",
        NULL,
        NULL,
        56,
        Table_testcases
    },
    {
        "Poly",
        NULL,
        NULL,
        5,
        Poly_testcases
    },
    {
        "Internals",
        Internals_setup,
        NULL,
        57,
        Internals_testcases
    },
    {
        "Error",
        Error_setup,
        NULL,
        22,
        Error_testcases
    },
    {
        "StackAlloc",
        NULL,
        NULL,
        2,
        StackAlloc_testcases
    }
};

int main(int argc, char *argv[]) {
    return bake_test_run("core", argc, argv, suites, 48);
}
