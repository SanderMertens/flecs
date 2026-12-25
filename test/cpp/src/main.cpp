
/* A friendly warning from bake.test
 * ----------------------------------------------------------------------------
 * This file is generated. To add/remove testcases modify the 'project.json' of
 * the test project. ANY CHANGE TO THIS FILE IS LOST AFTER (RE)BUILDING!
 * ----------------------------------------------------------------------------
 */

#include <cpp.h>

// Testsuite 'Script'
void Script_function(void);
void Script_function_scope_and_ctx(void);
void Script_method(void);
void Script_vector_function(void);
void Script_const_var(void);
void Script_vars_scope(void);
void Script_mut_var_reactive(void);
void Script_set_mut_var_invalid(void);
void Script_parse_eval(void);
void Script_parse_error(void);
void Script_eval_error(void);
void Script_parse_move(void);
void Script_update(void);
void Script_template_set_mut(void);

// Testsuite 'PrettyFunction'
void PrettyFunction_component(void);
void PrettyFunction_enum(void);

// Testsuite 'Entity'
void Entity_new(void);
void Entity_new_named(void);
void Entity_new_named_from_scope(void);
void Entity_new_nested_named_from_scope(void);
void Entity_new_nested_named_from_nested_scope(void);
void Entity_new_named_from_scope_with_custom_separator(void);
void Entity_new_add(void);
void Entity_new_add_2(void);
void Entity_new_set(void);
void Entity_new_set_2(void);
void Entity_add(void);
void Entity_add_2(void);
void Entity_add_entity(void);
void Entity_add_childof(void);
void Entity_add_instanceof(void);
void Entity_remove(void);
void Entity_remove_2(void);
void Entity_remove_entity(void);
void Entity_remove_childof(void);
void Entity_remove_instanceof(void);
void Entity_set(void);
void Entity_set_2(void);
void Entity_emplace(void);
void Entity_emplace_2(void);
void Entity_emplace_after_add(void);
void Entity_emplace_after_add_pair(void);
void Entity_emplace_pair(void);
void Entity_emplace_pair_w_entity(void);
void Entity_emplace_pair_type(void);
void Entity_emplace_pair_second(void);
void Entity_get_generic(void);
void Entity_ensure_generic(void);
void Entity_get_generic_w_id(void);
void Entity_get_generic_w_id_t(void);
void Entity_ensure_generic_w_id(void);
void Entity_ensure_generic_w_id_t(void);
void Entity_get_w_id(void);
void Entity_get_T(void);
void Entity_get_n_T(void);
void Entity_get_r_t(void);
void Entity_get_R_t(void);
void Entity_get_R_T(void);
void Entity_get_r_T(void);
void Entity_get_w_id_not_found(void);
void Entity_get_T_not_found(void);
void Entity_get_r_t_not_found(void);
void Entity_get_R_t_not_found(void);
void Entity_get_R_T_not_found(void);
void Entity_get_r_T_not_found(void);
void Entity_try_get_w_id(void);
void Entity_try_get_T(void);
void Entity_try_get_n_T(void);
void Entity_try_get_r_t(void);
void Entity_try_get_R_t(void);
void Entity_try_get_R_T(void);
void Entity_try_get_r_T(void);
void Entity_get_mut_w_id(void);
void Entity_get_mut_T(void);
void Entity_get_mut_n_T(void);
void Entity_get_mut_r_t(void);
void Entity_get_mut_R_t(void);
void Entity_get_mut_R_T(void);
void Entity_get_mut_r_T(void);
void Entity_get_mut_pair_second_type(void);
void Entity_get_mut_w_id_not_found(void);
void Entity_get_mut_T_not_found(void);
void Entity_get_mut_r_t_not_found(void);
void Entity_get_mut_R_t_not_found(void);
void Entity_get_mut_R_T_not_found(void);
void Entity_get_mut_r_T_not_found(void);
void Entity_try_get_mut_w_id(void);
void Entity_try_get_mut_T(void);
void Entity_try_get_mut_n_T(void);
void Entity_try_get_mut_r_t(void);
void Entity_try_get_mut_R_t(void);
void Entity_try_get_mut_R_T(void);
void Entity_try_get_mut_enum_constant(void);
void Entity_try_get_mut_r_T(void);
void Entity_try_get_mut_pair_second_type(void);
void Entity_set_generic(void);
void Entity_set_generic_w_id(void);
void Entity_set_generic_w_id_t(void);
void Entity_set_generic_no_size(void);
void Entity_set_generic_no_size_w_id(void);
void Entity_set_generic_no_size_w_id_t(void);
void Entity_set_T(void);
void Entity_set_R_t(void);
void Entity_set_R_T(void);
void Entity_set_r_T(void);
void Entity_set_r_t_generic_no_size(void);
void Entity_assign_T(void);
void Entity_assign_R_t(void);
void Entity_assign_R_T(void);
void Entity_assign_r_T(void);
void Entity_assign_T_not_found(void);
void Entity_assign_R_t_not_found(void);
void Entity_assign_R_T_not_found(void);
void Entity_assign_r_T_not_found(void);
void Entity_assign_w_on_set_hook(void);
void Entity_assign_w_on_set_observer(void);
void Entity_assign_w_change_detect(void);
void Entity_defer_assign_w_on_set_hook(void);
void Entity_defer_assign_w_on_set_observer(void);
void Entity_defer_assign_w_change_detect(void);
void Entity_add_role(void);
void Entity_remove_role(void);
void Entity_has_role(void);
void Entity_pair_role(void);
void Entity_equals(void);
void Entity_compare_0(void);
void Entity_compare_id_t(void);
void Entity_compare_id(void);
void Entity_compare_literal(void);
void Entity_greater_than(void);
void Entity_less_than(void);
void Entity_not_0_or_1(void);
void Entity_not_true_or_false(void);
void Entity_has_childof(void);
void Entity_has_instanceof(void);
void Entity_has_instanceof_indirect(void);
void Entity_null_string(void);
void Entity_set_name(void);
void Entity_change_name(void);
void Entity_delete(void);
void Entity_clear(void);
void Entity_foce_owned(void);
void Entity_force_owned_2(void);
void Entity_force_owned_nested(void);
void Entity_tag_has_size_zero(void);
void Entity_get_null_name(void);
void Entity_get_target(void);
void Entity_get_parent(void);
void Entity_is_component_enabled(void);
void Entity_is_enabled_component_enabled(void);
void Entity_is_disabled_component_enabled(void);
void Entity_is_pair_enabled(void);
void Entity_is_enabled_pair_enabled(void);
void Entity_is_disabled_pair_enabled(void);
void Entity_is_pair_enabled_w_ids(void);
void Entity_is_enabled_pair_enabled_w_ids(void);
void Entity_is_disabled_pair_enabled_w_ids(void);
void Entity_is_pair_enabled_w_tgt_id(void);
void Entity_is_enabled_pair_enabled_w_tgt_id(void);
void Entity_is_disabled_pair_enabled_w_tgt_id(void);
void Entity_get_type(void);
void Entity_get_nonempty_type(void);
void Entity_set_no_copy(void);
void Entity_set_copy(void);
void Entity_set_deduced(void);
void Entity_override(void);
void Entity_override_id(void);
void Entity_override_pair(void);
void Entity_override_pair_second(void);
void Entity_override_pair_w_tgt_id(void);
void Entity_override_pair_w_rel_id(void);
void Entity_override_pair_w_ids(void);
void Entity_set_override(void);
void Entity_set_override_lvalue(void);
void Entity_set_override_pair(void);
void Entity_set_override_pair_w_tgt_id(void);
void Entity_set_override_pair_w_rel_tag(void);
void Entity_emplace_override(void);
void Entity_emplace_override_pair(void);
void Entity_path(void);
void Entity_path_from(void);
void Entity_path_from_type(void);
void Entity_path_custom_sep(void);
void Entity_path_from_custom_sep(void);
void Entity_path_from_type_custom_sep(void);
void Entity_implicit_name_to_char(void);
void Entity_implicit_path_to_char(void);
void Entity_implicit_type_str_to_char(void);
void Entity_entity_to_entity_view(void);
void Entity_entity_view_to_entity_world(void);
void Entity_entity_view_to_entity_stage(void);
void Entity_entity_view_to_entity_default_stage(void);
void Entity_entity_to_entity_default_stage(void);
void Entity_entity_to_entity_non_default_stage(void);
void Entity_create_entity_view_from_stage(void);
void Entity_set_template(void);
void Entity_get_1_component_w_callback(void);
void Entity_get_2_components_w_callback(void);
void Entity_set_1_component_w_callback(void);
void Entity_set_2_components_w_callback(void);
void Entity_set_3_components_w_callback(void);
void Entity_ensure_1_component_w_callback(void);
void Entity_ensure_2_components_w_callback(void);
void Entity_get_component_w_callback_nested(void);
void Entity_ensure_component_w_callback_nested(void);
void Entity_defer_set_1_component(void);
void Entity_defer_set_2_components(void);
void Entity_defer_set_3_components(void);
void Entity_set_2_w_on_set(void);
void Entity_defer_set_2_w_on_set(void);
void Entity_set_2_after_fluent(void);
void Entity_set_2_before_fluent(void);
void Entity_set_2_after_set_1(void);
void Entity_set_2_after_set_2(void);
void Entity_with_scope(void);
void Entity_with_scope_nested(void);
void Entity_with_scope_nested_same_name_as_parent(void);
void Entity_scope_after_builder_method(void);
void Entity_scope_before_builder_method(void);
void Entity_no_recursive_lookup(void);
void Entity_defer_new_w_name(void);
void Entity_defer_new_w_nested_name(void);
void Entity_defer_new_w_scope_name(void);
void Entity_defer_new_w_scope_nested_name(void);
void Entity_defer_new_w_deferred_scope_nested_name(void);
void Entity_defer_new_w_scope(void);
void Entity_defer_suspend_resume(void);
void Entity_defer_ensure(void);
void Entity_entity_id_str(void);
void Entity_pair_id_str(void);
void Entity_role_id_str(void);
void Entity_id_str_from_entity_view(void);
void Entity_id_str_from_entity(void);
void Entity_null_entity(void);
void Entity_null_entity_w_world(void);
void Entity_null_entity_w_0(void);
void Entity_null_entity_w_world_w_0(void);
void Entity_entity_view_null_entity(void);
void Entity_entity_view_null_entity_w_world(void);
void Entity_entity_view_null_entity_w_0(void);
void Entity_entity_view_null_entity_w_world_w_0(void);
void Entity_is_wildcard(void);
void Entity_has_id_t(void);
void Entity_has_pair_id_t(void);
void Entity_has_pair_id_t_w_type(void);
void Entity_has_id(void);
void Entity_has_pair_id(void);
void Entity_has_pair_id_w_type(void);
void Entity_has_wildcard_id(void);
void Entity_has_wildcard_pair_id(void);
void Entity_owns_id_t(void);
void Entity_owns_pair_id_t(void);
void Entity_owns_pair_id_t_w_type(void);
void Entity_owns_id(void);
void Entity_owns_pair_id(void);
void Entity_owns_pair_id_w_type(void);
void Entity_owns_wildcard_id(void);
void Entity_owns_wildcard_pair(void);
void Entity_id_from_world(void);
void Entity_id_pair_from_world(void);
void Entity_id_value_pair_is_pair(void);
void Entity_id_value_pair_is_pair_no_world(void);
void Entity_id_value_pair_from_world(void);
void Entity_id_default_from_world(void);
void Entity_is_a(void);
void Entity_is_a_w_type(void);
void Entity_child_of(void);
void Entity_child_of_w_type(void);
void Entity_child(void);
void Entity_child_custom_rel(void);
void Entity_child_custom_type(void);
void Entity_id_get_entity(void);
void Entity_id_get_invalid_entity(void);
void Entity_each_in_stage(void);
void Entity_each_w_dont_fragment_component(void);
void Entity_each_w_dont_fragment_tag(void);
void Entity_each_w_dont_fragment_pair(void);
void Entity_each_w_only_dont_fragment(void);
void Entity_each_w_only_dont_fragment_tag(void);
void Entity_each_w_only_dont_fragment_pair(void);
void Entity_each_pair_w_dont_fragment_mixed(void);
void Entity_each_rel_w_dont_fragment_mixed(void);
void Entity_each_pair_w_dont_fragment(void);
void Entity_each_rel_w_dont_fragment(void);
void Entity_each_rel_w_dont_fragment_exclusive(void);
void Entity_each_rel_w_dont_fragment_many_records(void);
void Entity_each_pair_w_dont_fragment_concrete(void);
void Entity_each_rel_w_dont_fragment_target(void);
void Entity_each_rel_w_dont_fragment_target_no_duplicates(void);
void Entity_each_rel_w_dont_fragment_after_remove(void);
void Entity_each_rel_w_dont_fragment_deleted_rel(void);
void Entity_each_w_dont_fragment_target_no_duplicates(void);
void Entity_each_wildcard_rel_w_dont_fragment_target_no_duplicates(void);
void Entity_each_dont_fragment_rel_w_component_target(void);
void Entity_iter_recycled_parent(void);
void Entity_get_lambda_from_stage(void);
void Entity_default_ctor(void);
void Entity_get_obj_by_template(void);
void Entity_create_named_twice_deferred(void);
void Entity_clone(void);
void Entity_clone_w_value(void);
void Entity_clone_to_existing(void);
void Entity_clone_to_existing_overlap(void);
void Entity_set_doc_name(void);
void Entity_set_doc_brief(void);
void Entity_set_doc_detail(void);
void Entity_set_doc_link(void);
void Entity_entity_w_root_name(void);
void Entity_entity_w_root_name_from_scope(void);
void Entity_entity_w_type(void);
void Entity_entity_w_nested_type(void);
void Entity_entity_w_type_defer(void);
void Entity_prefab_w_type(void);
void Entity_prefab_hierarchy_w_types(void);
void Entity_prefab_hierarchy_w_root_types(void);
void Entity_prefab_hierarchy_w_child_override(void);
void Entity_entity_array(void);
void Entity_add_if_true_T(void);
void Entity_add_if_false_T(void);
void Entity_add_if_true_id(void);
void Entity_add_if_false_id(void);
void Entity_add_if_true_R_O(void);
void Entity_add_if_false_R_O(void);
void Entity_add_if_true_R_o(void);
void Entity_add_if_false_R_o(void);
void Entity_add_if_true_r_o(void);
void Entity_add_if_exclusive_r_o(void);
void Entity_add_if_exclusive_R_o(void);
void Entity_add_if_exclusive_R_O(void);
void Entity_add_if_pair_w_0_object(void);
void Entity_children_w_custom_relation(void);
void Entity_children_w_custom_relation_type(void);
void Entity_children_w_this(void);
void Entity_children_w_wildcard(void);
void Entity_children_w_any(void);
void Entity_children_from_root(void);
void Entity_children_from_root_world(void);
void Entity_get_depth(void);
void Entity_get_depth_w_type(void);
void Entity_to_view(void);
void Entity_to_view_from_stage(void);
void Entity_set_alias(void);
void Entity_emplace_w_observer(void);
void Entity_scoped_world(void);
void Entity_entity_lookup_not_recursive(void);
void Entity_world_lookup_not_recursive(void);
void Entity_world_lookup_custom_sep(void);
void Entity_world_lookup_custom_root_sep(void);
void Entity_depends_on(void);
void Entity_depends_on_type(void);
void Entity_const_entity_add_remove(void);
void Entity_const_entity_set(void);
void Entity_const_entity_get_mut(void);
void Entity_const_entity_ensure(void);
void Entity_const_entity_destruct(void);
void Entity_const_entity_emit_after_build(void);
void Entity_const_entity_set_doc(void);
void Entity_set_sparse(void);
void Entity_insert_1_sparse(void);
void Entity_insert_2_w_1_sparse(void);
void Entity_insert_1_dont_fragment(void);
void Entity_insert_2_w_1_dont_fragment(void);
void Entity_emplace_sparse(void);
void Entity_override_sparse(void);
void Entity_delete_w_override_sparse(void);
void Entity_get_pair_second_invalid_type(void);
void Entity_get_mut_pair_second_invalid_type(void);
void Entity_ensure_pair_second_invalid_type(void);
void Entity_set_pair_second_invalid_type(void);
void Entity_get_ref_pair_second_invalid_type(void);
void Entity_iter_type(void);
void Entity_iter_empty_type(void);
void Entity_untyped_component_use_low_id(void);
void Entity_add_remove_enum_component(void);
void Entity_on_replace_w_get_mut(void);
void Entity_on_replace_w_ensure(void);
void Entity_on_replace_w_emplace(void);
void Entity_on_replace_w_set(void);
void Entity_on_replace_w_set_existing(void);
void Entity_on_replace_w_assign(void);
void Entity_on_replace_w_assign_existing(void);
void Entity_defer_on_replace_w_set(void);
void Entity_defer_on_replace_w_set_twice(void);
void Entity_defer_on_replace_w_set_existing(void);
void Entity_defer_on_replace_w_set_existing_twice(void);
void Entity_defer_on_replace_w_set_batched(void);
void Entity_defer_on_replace_w_set_batched_twice(void);
void Entity_defer_on_replace_w_set_batched_existing(void);
void Entity_defer_on_replace_w_set_batched_existing_twice(void);
void Entity_defer_on_replace_w_assign(void);
void Entity_defer_on_replace_w_assign_existing(void);
void Entity_defer_on_replace_w_assign_existing_twice(void);
void Entity_defer_on_replace_w_assign_batched_existing(void);
void Entity_defer_on_replace_w_assign_batched_existing_twice(void);
void Entity_set_lvalue_to_mutable(void);
void Entity_set_lvalue_to_const(void);
void Entity_set_rvalue(void);
void Entity_assign_rvalue(void);
void Entity_set_non_copy_assignable(void);
void Entity_set_non_copy_assignable_w_move_assign(void);
void Entity_assign_non_copy_assignable(void);
void Entity_assign_non_copy_assignable_w_move_assign(void);
void Entity_set_parent(void);
void Entity_defer_set_parent(void);
void Entity_set_change_parent(void);
void Entity_defer_set_change_parent(void);
void Entity_assign_parent(void);
void Entity_defer_assign_parent(void);
void Entity_set_parent_on_stage(void);
void Entity_assign_parent_on_stage(void);
void Entity_entity_w_childof(void);
void Entity_entity_w_childof_w_name(void);
void Entity_entity_w_childof_w_name_existing_w_name(void);
void Entity_entity_w_parent(void);
void Entity_entity_w_parent_w_name(void);
void Entity_entity_w_parent_w_name_existing_w_name(void);
void Entity_prefab_w_childof(void);
void Entity_prefab_w_childof_w_name(void);
void Entity_prefab_w_childof_w_name_existing_w_name(void);
void Entity_prefab_w_parent(void);
void Entity_prefab_w_parent_w_name(void);
void Entity_prefab_w_parent_w_name_existing_w_name(void);
void Entity_defer_set_parent_to_deleted(void);
void Entity_defer_set_parent_to_deleted_batched(void);
void Entity_defer_set_existing_parent_to_deleted(void);
void Entity_defer_set_existing_parent_to_deleted_batched(void);
void Entity_defer_assign_parent_to_deleted(void);
void Entity_defer_assign_parent_to_deleted_batched(void);
void Entity_set_w_implicit_conversion(void);
void Entity_set_unique_ptr_w_derived(void);
void Entity_assign_w_implicit_conversion(void);
void Entity_set_auto_override_w_implicit_conversion(void);
void Entity_children_w_captured_vector_2_tables(void);
void Entity_children_w_lvalue_functor_2_tables(void);
void Entity_children_w_rel_lvalue_functor_2_tables(void);
void Entity_insert_w_observer_that_removes(void);
void Entity_insert_w_observer_that_deletes(void);
void Entity_entity_type_w_invalid_id_name(void);

// Testsuite 'OrderedChildren'
void OrderedChildren_iter_no_children(void);
void OrderedChildren_children_1_table(void);
void OrderedChildren_children_2_tables(void);
void OrderedChildren_set_child_order(void);

// Testsuite 'Pairs'
void Pairs_add_component_pair(void);
void Pairs_add_tag_pair(void);
void Pairs_add_tag_pair_to_tag(void);
void Pairs_remove_component_pair(void);
void Pairs_remove_tag_pair(void);
void Pairs_remove_tag_pair_to_tag(void);
void Pairs_set_component_pair(void);
void Pairs_set_tag_pair(void);
void Pairs_system_1_pair_instance(void);
void Pairs_system_2_pair_instances(void);
void Pairs_override_pair(void);
void Pairs_override_tag_pair(void);
void Pairs_ensure_pair(void);
void Pairs_ensure_pair_existing(void);
void Pairs_ensure_pair_tag(void);
void Pairs_ensure_pair_tag_existing(void);
void Pairs_ensure_R_tag_O(void);
void Pairs_get_relation_from_id(void);
void Pairs_get_second_from_id(void);
void Pairs_get_recycled_relation_from_id(void);
void Pairs_get_recycled_object_from_id(void);
void Pairs_get_rel_obj(void);
void Pairs_get_rel_obj_id(void);
void Pairs_get_rel_obj_id_t(void);
void Pairs_get_R_obj(void);
void Pairs_get_R_obj_id(void);
void Pairs_get_R_obj_id_t(void);
void Pairs_get_R_O(void);
void Pairs_get_R_tag_O(void);
void Pairs_get_second(void);
void Pairs_get_second_id(void);
void Pairs_get_second_id_t(void);
void Pairs_each(void);
void Pairs_each_pair(void);
void Pairs_each_pair_by_type(void);
void Pairs_each_pair_w_isa(void);
void Pairs_each_pair_w_recycled_rel(void);
void Pairs_each_pair_w_recycled_obj(void);
void Pairs_match_pair(void);
void Pairs_match_pair_obj_wildcard(void);
void Pairs_match_pair_rel_wildcard(void);
void Pairs_match_pair_both_wildcard(void);
void Pairs_has_tag_w_object(void);
void Pairs_has_second_tag(void);
void Pairs_add_pair_type(void);
void Pairs_remove_pair_type(void);
void Pairs_set_pair_type(void);
void Pairs_has_pair_type(void);
void Pairs_get_1_pair_arg(void);
void Pairs_get_2_pair_arg(void);
void Pairs_set_1_pair_arg(void);
void Pairs_set_2_pair_arg(void);
void Pairs_get_inline_pair_type(void);
void Pairs_set_inline_pair_type(void);
void Pairs_get_pair_type_object(void);
void Pairs_set_pair_type_object(void);
void Pairs_set_get_second_variants(void);
void Pairs_get_object_for_type_self(void);
void Pairs_get_object_for_type_base(void);
void Pairs_get_object_for_id_self(void);
void Pairs_get_object_for_id_base(void);
void Pairs_get_object_for_id_not_found(void);
void Pairs_deref_pair(void);
void Pairs_deref_const_pair(void);
void Pairs_deref_pair_obj(void);
void Pairs_deref_const_pair_obj(void);
void Pairs_set_R_existing_value(void);
void Pairs_symmetric_w_childof(void);
void Pairs_modified_tag_second(void);
void Pairs_modified_tag_first(void);
void Pairs_childof_and_traversable_rel_in_opposite_directions(void);
void Pairs_2_traversable_rels_in_opposite_directions(void);

// Testsuite 'Enum'
void Enum_standard_enum_reflection(void);
void Enum_sparse_enum_reflection(void);
void Enum_bitmask_enum_reflection(void);
void Enum_bitmask_enum_with_type_reflection(void);
void Enum_enum_with_mixed_constants_and_bitmask(void);
void Enum_enum_class_reflection(void);
void Enum_prefixed_enum_reflection(void);
void Enum_constant_with_num_reflection(void);
void Enum_get_constant_id(void);
void Enum_add_enum_constant(void);
void Enum_add_enum_constant_explicit(void);
void Enum_add_enum_class_constant(void);
void Enum_add_singleton_enum_constant(void);
void Enum_replace_enum_constants(void);
void Enum_has_enum(void);
void Enum_has_enum_wildcard(void);
void Enum_get_constant(void);
void Enum_remove_enum(void);
void Enum_remove_wildcard(void);
void Enum_enum_as_component(void);
void Enum_query_enum_wildcard(void);
void Enum_query_enum_constant(void);
void Enum_query_singleton_enum_constant(void);
void Enum_query_singleton_enum_constant_or(void);
void Enum_enum_type_from_stage(void);
void Enum_add_enum_from_stage(void);
void Enum_enum_w_2_worlds(void);
void Enum_add_enum_constant_w_tag(void);
void Enum_remove_enum_constant_w_tag(void);
void Enum_set_enum_constant_w_tag(void);
void Enum_add_union_enum(void);
void Enum_add_2_union_enums(void);
void Enum_add_2_union_enums_reverse(void);
void Enum_constant_from_entity(void);
void Enum_add_if(void);
void Enum_add_if_other(void);
void Enum_query_union_enum(void);
void Enum_component_registered_as_enum(void);
void Enum_mixed_auto_manual_constants(void);
void Enum_enum_class_mixed_auto_manual_constants(void);
void Enum_enum_child_count(void);
void Enum_multi_world_constant_ids(void);
void Enum_empty_enum(void);
void Enum_enum_w_one_constant_index_of(void);
void Enum_enum_i8(void);
void Enum_enum_i16(void);
void Enum_enum_i32(void);
void Enum_enum_i64(void);
void Enum_enum_u8(void);
void Enum_enum_u16(void);
void Enum_enum_u32(void);
void Enum_enum_u64(void);
void Enum_runtime_type_constant_u8_template(void);
void Enum_multithreaded_enum_registration(void);

// Testsuite 'Union'
void Union_add_case(void);
void Union_get_case(void);
void Union_add_switch_w_type(void);
void Union_add_remove_switch_w_type(void);
void Union_switch_enum_type(void);

// Testsuite 'Paths'
void Paths_name(void);
void Paths_path_depth_1(void);
void Paths_path_depth_2(void);
void Paths_entity_lookup_name(void);
void Paths_entity_lookup_depth_1(void);
void Paths_entity_lookup_depth_2(void);
void Paths_entity_lookup_from_0(void);
void Paths_entity_lookup_from_0_w_world(void);
void Paths_alias_component(void);
void Paths_alias_scoped_component(void);
void Paths_alias_scoped_component_w_name(void);
void Paths_alias_entity(void);
void Paths_alias_entity_by_name(void);
void Paths_alias_entity_by_scoped_name(void);
void Paths_alias_entity_empty(void);
void Paths_id_from_str_0_entity(void);
void Paths_id_from_str_entity_from_str(void);
void Paths_id_from_str_unresolved_entity_from_str(void);
void Paths_id_from_str_scoped_entity_from_str(void);
void Paths_id_from_str_template_entity_from_str(void);
void Paths_id_from_str_pair_from_str(void);
void Paths_id_from_str_unresolved_pair_from_str(void);
void Paths_id_from_str_wildcard_pair_from_str(void);
void Paths_id_from_str_any_pair_from_str(void);
void Paths_id_from_str_invalid_pair(void);

// Testsuite 'System'
void System_iter(void);
void System_iter_const(void);
void System_iter_shared(void);
void System_iter_optional(void);
void System_each(void);
void System_each_const(void);
void System_each_shared(void);
void System_each_optional(void);
void System_signature(void);
void System_signature_const(void);
void System_signature_shared(void);
void System_signature_optional(void);
void System_copy_name_on_create(void);
void System_nested_system(void);
void System_empty_signature(void);
void System_iter_tag(void);
void System_each_tag(void);
void System_set_interval(void);
void System_order_by_type(void);
void System_order_by_id(void);
void System_get_query(void);
void System_add_from_each(void);
void System_delete_from_each(void);
void System_add_from_each_world_handle(void);
void System_new_from_each(void);
void System_add_from_iter(void);
void System_delete_from_iter(void);
void System_add_from_iter_world_handle(void);
void System_new_from_iter(void);
void System_each_w_mut_children_it(void);
void System_readonly_children_iter(void);
void System_rate_filter(void);
void System_self_rate_filter(void);
void System_update_rate_filter(void);
void System_default_ctor(void);
void System_test_auto_defer_each(void);
void System_test_auto_defer_iter(void);
void System_custom_pipeline(void);
void System_custom_pipeline_w_kind(void);
void System_custom_pipeline_w_name(void);
void System_instanced_query_w_singleton_each(void);
void System_instanced_query_w_base_each(void);
void System_instanced_query_w_singleton_iter(void);
void System_instanced_query_w_base_iter(void);
void System_create_w_no_template_args(void);
void System_system_w_type_kind_type_pipeline(void);
void System_default_ctor(void);
void System_entity_ctor(void);
void System_ensure_instanced_w_each(void);
void System_multithread_system_w_query_each(void);
void System_multithread_system_w_query_each_w_iter(void);
void System_multithread_system_w_query_each_w_world(void);
void System_multithread_system_w_query_iter(void);
void System_multithread_system_w_query_iter_w_iter(void);
void System_multithread_system_w_query_iter_w_world(void);
void System_multithread_system_w_get_var(void);
void System_run_callback(void);
void System_startup_system(void);
void System_interval_tick_source(void);
void System_rate_tick_source(void);
void System_nested_rate_tick_source(void);
void System_table_get(void);
void System_range_get(void);
void System_randomize_timers(void);
void System_optional_pair_term(void);
void System_singleton_tick_source(void);
void System_pipeline_step_with_kind_enum(void);
void System_pipeline_step_depends_on_pipeline_step_with_enum(void);
void System_register_twice_w_each(void);
void System_register_twice_w_run(void);
void System_register_twice_w_run_each(void);
void System_register_twice_w_each_run(void);
void System_lookup_and_update_each(void);
void System_lookup_and_update_run(void);
void System_lookup_and_update_ctx(void);
void System_set_group(void);
void System_run_w_0_src_query(void);
void System_multithread_system_frame_offset(void);
void System_each_w_std_bind_entity(void);
void System_each_w_std_bind_front_entity(void);
void System_each_w_std_bind_back_entity(void);

// Testsuite 'Event'
void Event_evt_1_id_entity(void);
void Event_evt_2_ids_entity(void);
void Event_evt_1_id_table(void);
void Event_evt_2_ids_table(void);
void Event_evt_type(void);
void Event_evt_1_component(void);
void Event_evt_2_components(void);
void Event_evt_void_ctx(void);
void Event_evt_typed_ctx(void);
void Event_evt_implicit_typed_ctx(void);
void Event_evt_1_id_pair_rel_id_obj_id_entity(void);
void Event_evt_1_id_pair_rel_obj_id_entity(void);
void Event_evt_1_id_pair_rel_obj_entity(void);
void Event_emit_staged_from_world(void);
void Event_emit_staged_from_stage(void);
void Event_emit_custom_for_any(void);
void Event_entity_emit_event_id(void);
void Event_entity_emit_event_type(void);
void Event_entity_emit_event_w_payload(void);
void Event_entity_emit_event_id_no_src(void);
void Event_entity_emit_event_type_no_src(void);
void Event_entity_emit_event_w_payload_no_src(void);
void Event_entity_emit_event_w_payload_derived_event_type(void);
void Event_entity_emit_event_w_payload_derived_event_type_no_src(void);
void Event_enqueue_event(void);
void Event_enqueue_entity_event(void);
void Event_enqueue_event_w_payload(void);
void Event_enqueue_entity_event_w_payload(void);
void Event_enqueue_entity_from_readonly_world(void);
void Event_enqueue_entity_w_payload_from_readonly_world(void);
void Event_enum_event(void);
void Event_entity_observe_from_observer(void);
void Event_entity_observe_from_immediate_system(void);

// Testsuite 'Iterable'
void Iterable_page_each(void);
void Iterable_page_iter(void);
void Iterable_worker_each(void);
void Iterable_worker_iter(void);
void Iterable_frame_offset(void);
void Iterable_worker_frame_offset(void);

// Testsuite 'Query'
void Query_term_each_component(void);
void Query_term_each_tag(void);
void Query_term_each_id(void);
void Query_term_each_pair_type(void);
void Query_term_each_pair_id(void);
void Query_term_each_pair_relation_wildcard(void);
void Query_term_each_pair_object_wildcard(void);
void Query_term_each_sparse_component(void);
void Query_term_each_dont_fragment_component(void);
void Query_term_each_dont_fragment_pair_object_wildcard(void);
void Query_term_get_id(void);
void Query_term_get_subj(void);
void Query_term_get_pred(void);
void Query_term_get_obj(void);
void Query_set_this_var(void);
void Query_run(void);
void Query_run_const(void);
void Query_run_shared(void);
void Query_run_optional(void);
void Query_run_sparse(void);
void Query_run_sparse_w_with(void);
void Query_run_dont_fragment(void);
void Query_run_dont_fragment_w_with(void);
void Query_run_dont_fragment_add(void);
void Query_run_dont_fragment_add_remove(void);
void Query_run_dont_fragment_set(void);
void Query_each(void);
void Query_each_const(void);
void Query_each_shared(void);
void Query_each_optional(void);
void Query_each_sparse(void);
void Query_each_sparse_w_with(void);
void Query_each_sparse_many(void);
void Query_each_dont_fragment(void);
void Query_each_dont_fragment_w_with(void);
void Query_each_dont_fragment_many(void);
void Query_each_dont_fragment_add(void);
void Query_each_dont_fragment_add_remove(void);
void Query_each_dont_fragment_set(void);
void Query_signature(void);
void Query_signature_const(void);
void Query_signature_shared(void);
void Query_signature_optional(void);
void Query_query_single_pair(void);
void Query_tag_w_each(void);
void Query_shared_tag_w_each(void);
void Query_sort_by(void);
void Query_changed(void);
void Query_default_ctor(void);
void Query_default_ctor_no_assign(void);
void Query_expr_w_template(void);
void Query_query_type_w_template(void);
void Query_compare_term_id(void);
void Query_test_no_defer_each(void);
void Query_test_no_defer_iter(void);
void Query_inspect_terms(void);
void Query_inspect_terms_w_each(void);
void Query_inspect_terms_w_expr(void);
void Query_comp_to_str(void);
void Query_pair_to_str(void);
void Query_oper_not_to_str(void);
void Query_oper_optional_to_str(void);
void Query_oper_or_to_str(void);
void Query_each_pair_type(void);
void Query_iter_pair_type(void);
void Query_term_pair_type(void);
void Query_each_no_entity_1_comp(void);
void Query_each_no_entity_2_comps(void);
void Query_iter_no_comps_1_comp(void);
void Query_iter_no_comps_2_comps(void);
void Query_iter_no_comps_no_comps(void);
void Query_each_pair_object(void);
void Query_iter_pair_object(void);
void Query_iter_query_in_system(void);
void Query_iter_type(void);
void Query_instanced_query_w_singleton_each(void);
void Query_instanced_query_w_base_each(void);
void Query_instanced_query_w_singleton_iter(void);
void Query_instanced_query_w_base_iter(void);
void Query_query_each_from_component(void);
void Query_query_iter_from_component(void);
void Query_query_each_w_func_ptr(void);
void Query_query_iter_w_func_ptr(void);
void Query_query_each_w_func_no_ptr(void);
void Query_query_iter_w_func_no_ptr(void);
void Query_query_each_w_iter(void);
void Query_each_w_iter_no_this(void);
void Query_invalid_field_from_each_w_iter(void);
void Query_invalid_field_T_from_each_w_iter(void);
void Query_invalid_field_const_T_from_each_w_iter(void);
void Query_field_at_from_each_w_iter(void);
void Query_field_at_T_from_each_w_iter(void);
void Query_field_at_const_T_from_each_w_iter(void);
void Query_field_at_from_each_w_iter_w_base_type(void);
void Query_change_tracking(void);
void Query_not_w_write(void);
void Query_get_first(void);
void Query_get_count_direct(void);
void Query_get_is_true_direct(void);
void Query_get_first_direct(void);
void Query_get_first_w_non_this_src(void);
void Query_get_first_direct_w_non_this_src(void);
void Query_get_first_skips_empty_results(void);
void Query_each_w_no_this(void);
void Query_invalid_each_w_no_this(void);
void Query_named_query(void);
void Query_named_scoped_query(void);
void Query_instanced_nested_query_w_iter(void);
void Query_instanced_nested_query_w_entity(void);
void Query_instanced_nested_query_w_world(void);
void Query_captured_query(void);
void Query_page_iter_captured_query(void);
void Query_worker_iter_captured_query(void);
void Query_set_group_captured_query(void);
void Query_set_var_captured_query(void);
void Query_set_var_id_captured_query(void);
void Query_iter_entities(void);
void Query_iter_get_pair_w_id(void);
void Query_find(void);
void Query_find_not_found(void);
void Query_find_w_entity(void);
void Query_find_w_match_empty_tables(void);
void Query_find_w_entity_w_match_empty_tables(void);
void Query_optional_pair_term(void);
void Query_empty_tables_each(void);
void Query_empty_tables_each_w_entity(void);
void Query_empty_tables_each_w_iter(void);
void Query_query_from_entity(void);
void Query_query_from_entity_name(void);
void Query_run_w_iter_fini(void);
void Query_run_w_iter_fini_interrupt(void);
void Query_run_w_iter_fini_empty(void);
void Query_run_w_iter_fini_no_query(void);
void Query_add_to_match_from_staged_query(void);
void Query_add_to_match_from_staged_query_readonly_threaded(void);
void Query_pair_with_variable_src(void);
void Query_pair_with_variable_src_no_row_fields(void);
void Query_iter_targets(void);
void Query_iter_targets_2nd_field(void);
void Query_iter_targets_field_out_of_range(void);
void Query_iter_targets_field_not_a_pair(void);
void Query_iter_targets_field_not_set(void);
void Query_copy_operators(void);
void Query_move_assign(void);
void Query_optional_singleton(void);
void Query_optional_module(void);
void Query_has_entity(void);
void Query_has_table(void);
void Query_has_range(void);
void Query_dont_fragment_trait_registered(void);
void Query_dont_fragment_trait_specialized_registered(void);
void Query_each_dont_fragment_trait(void);
void Query_each_dont_fragment_trait_mixed(void);
void Query_each_dont_fragment_trait_shared(void);
void Query_each_optional_sparse(void);
void Query_sparse_query_type(void);
void Query_sparse_query_each(void);
void Query_sparse_query_empty(void);
void Query_sparse_query_recycled_entity(void);
void Query_sparse_query_skip_prefab_disabled(void);
void Query_sparse_query_type_on_instantiate(void);
void Query_sparse_query_type_no_on_instantiate(void);
void Query_sparse_query_each_on_instantiate_override(void);
void Query_sparse_query_each_on_instantiate_dont_inherit(void);
void Query_sparse_query_each_on_instantiate_mixed_terms(void);
void Query_sparse_query_dynamic_inherit_1_term(void);
void Query_sparse_query_dynamic_inherit_3_terms(void);
void Query_sparse_query_dynamic_inherit_assert(void);
void Query_sparse_query_dynamic_dont_inherit(void);
void Query_sparse_query_convert_to_query_1_term(void);
void Query_sparse_query_convert_to_query_3_terms(void);
void Query_world_each_sparse(void);
void Query_world_each_sparse_w_entity(void);
void Query_component_inheritance_each(void);
void Query_component_inheritance_each_multiple_derived(void);
void Query_component_inheritance_each_entity(void);
void Query_component_inheritance_base_field(void);
void Query_component_inheritance_field_asserts(void);
void Query_component_inheritance_virtual(void);
void Query_each_cached_up_w_this_table_constrained(void);
void Query_each_w_stateful_functor_2_tables(void);
void Query_find_w_stateful_functor_2_tables(void);
void Query_each_optional_dont_fragment_pair_not_in_use(void);
void Query_each_optional_sparse_wildcard_pair(void);

// Testsuite 'QueryBuilder'
void QueryBuilder_setup(void);
void QueryBuilder_builder_assign_from_empty(void);
void QueryBuilder_builder_assign_to_empty(void);
void QueryBuilder_builder_build(void);
void QueryBuilder_builder_build_to_auto(void);
void QueryBuilder_builder_build_n_statements(void);
void QueryBuilder_builder_force_assign_operator(void);
void QueryBuilder_1_type(void);
void QueryBuilder_2_types(void);
void QueryBuilder_id_term(void);
void QueryBuilder_type_term(void);
void QueryBuilder_id_pair_term(void);
void QueryBuilder_id_pair_wildcard_term(void);
void QueryBuilder_type_pair_term(void);
void QueryBuilder_pair_term_w_var(void);
void QueryBuilder_2_pair_terms_w_var(void);
void QueryBuilder_set_var(void);
void QueryBuilder_set_2_vars(void);
void QueryBuilder_set_var_by_name(void);
void QueryBuilder_set_2_vars_by_name(void);
void QueryBuilder_expr_w_var(void);
void QueryBuilder_set_var_on_query(void);
void QueryBuilder_set_var_by_name_on_query(void);
void QueryBuilder_set_table_var(void);
void QueryBuilder_set_range_var(void);
void QueryBuilder_set_table_var_chained(void);
void QueryBuilder_set_range_var_chained(void);
void QueryBuilder_add_1_type(void);
void QueryBuilder_add_2_types(void);
void QueryBuilder_add_1_type_w_1_type(void);
void QueryBuilder_add_2_types_w_1_type(void);
void QueryBuilder_add_pair(void);
void QueryBuilder_add_not(void);
void QueryBuilder_add_or(void);
void QueryBuilder_add_optional(void);
void QueryBuilder_ptr_type(void);
void QueryBuilder_const_type(void);
void QueryBuilder_string_term(void);
void QueryBuilder_singleton_term(void);
void QueryBuilder_isa_superset_term(void);
void QueryBuilder_isa_self_superset_term(void);
void QueryBuilder_childof_superset_term(void);
void QueryBuilder_childof_self_superset_term(void);
void QueryBuilder_isa_superset_term_w_each(void);
void QueryBuilder_isa_self_superset_term_w_each(void);
void QueryBuilder_childof_superset_term_w_each(void);
void QueryBuilder_childof_self_superset_term_w_each(void);
void QueryBuilder_isa_superset_shortcut(void);
void QueryBuilder_isa_superset_shortcut_w_self(void);
void QueryBuilder_childof_superset_shortcut(void);
void QueryBuilder_childof_superset_shortcut_w_self(void);
void QueryBuilder_relation(void);
void QueryBuilder_relation_w_object_wildcard(void);
void QueryBuilder_relation_w_predicate_wildcard(void);
void QueryBuilder_add_pair_w_rel_type(void);
void QueryBuilder_template_term(void);
void QueryBuilder_typed_term_at(void);
void QueryBuilder_typed_term_at_indexed(void);
void QueryBuilder_explicit_subject_w_id(void);
void QueryBuilder_explicit_subject_w_type(void);
void QueryBuilder_explicit_object_w_id(void);
void QueryBuilder_explicit_object_w_type(void);
void QueryBuilder_explicit_term(void);
void QueryBuilder_explicit_term_w_type(void);
void QueryBuilder_explicit_term_w_pair_type(void);
void QueryBuilder_explicit_term_w_id(void);
void QueryBuilder_explicit_term_w_pair_id(void);
void QueryBuilder_1_term_to_empty(void);
void QueryBuilder_2_subsequent_args(void);
void QueryBuilder_query_as_arg(void);
void QueryBuilder_filter_as_move_arg(void);
void QueryBuilder_filter_as_return(void);
void QueryBuilder_filter_copy(void);
void QueryBuilder_world_each_filter_1_component(void);
void QueryBuilder_world_each_filter_2_components(void);
void QueryBuilder_world_each_filter_1_component_no_entity(void);
void QueryBuilder_world_each_filter_2_components_no_entity(void);
void QueryBuilder_world_each_entity(void);
void QueryBuilder_10_terms(void);
void QueryBuilder_16_terms(void);
void QueryBuilder_32_terms(void);
void QueryBuilder_33_terms(void);
void QueryBuilder_term_after_arg(void);
void QueryBuilder_name_arg(void);
void QueryBuilder_const_in_term(void);
void QueryBuilder_const_optional(void);
void QueryBuilder_create_w_no_template_args(void);
void QueryBuilder_2_terms_w_expr(void);
void QueryBuilder_assert_on_uninitialized_term(void);
void QueryBuilder_operator_shortcuts(void);
void QueryBuilder_inout_shortcuts(void);
void QueryBuilder_iter_column_w_const_as_array(void);
void QueryBuilder_iter_column_w_const_as_ptr(void);
void QueryBuilder_iter_column_w_const_deref(void);
void QueryBuilder_with_id(void);
void QueryBuilder_with_name(void);
void QueryBuilder_with_component(void);
void QueryBuilder_with_pair_id(void);
void QueryBuilder_with_pair_name(void);
void QueryBuilder_with_pair_components(void);
void QueryBuilder_with_pair_component_id(void);
void QueryBuilder_with_pair_component_name(void);
void QueryBuilder_with_pair_name_component_id(void);
void QueryBuilder_with_enum(void);
void QueryBuilder_without_id(void);
void QueryBuilder_without_name(void);
void QueryBuilder_without_component(void);
void QueryBuilder_without_pair_id(void);
void QueryBuilder_without_pair_name(void);
void QueryBuilder_without_pair_components(void);
void QueryBuilder_without_pair_component_id(void);
void QueryBuilder_without_pair_component_name(void);
void QueryBuilder_without_pair_name_component_id(void);
void QueryBuilder_without_enum(void);
void QueryBuilder_write_id(void);
void QueryBuilder_write_name(void);
void QueryBuilder_write_component(void);
void QueryBuilder_write_pair_id(void);
void QueryBuilder_write_pair_name(void);
void QueryBuilder_write_pair_components(void);
void QueryBuilder_write_pair_component_id(void);
void QueryBuilder_write_pair_component_name(void);
void QueryBuilder_write_enum(void);
void QueryBuilder_read_id(void);
void QueryBuilder_read_name(void);
void QueryBuilder_read_component(void);
void QueryBuilder_read_pair_id(void);
void QueryBuilder_read_pair_name(void);
void QueryBuilder_read_pair_components(void);
void QueryBuilder_read_pair_component_id(void);
void QueryBuilder_read_pair_component_name(void);
void QueryBuilder_read_enum(void);
void QueryBuilder_assign_after_init(void);
void QueryBuilder_iter_w_stage(void);
void QueryBuilder_with_t_inout(void);
void QueryBuilder_with_T_inout(void);
void QueryBuilder_with_R_T_inout(void);
void QueryBuilder_with_R_t_inout(void);
void QueryBuilder_with_r_t_inout(void);
void QueryBuilder_optional_tag_is_set(void);
void QueryBuilder_group_by_raw(void);
void QueryBuilder_group_by_raw_ordered(void);
void QueryBuilder_group_by_template(void);
void QueryBuilder_group_by_template_ordered(void);
void QueryBuilder_group_by_iter_one(void);
void QueryBuilder_group_by_iter_one_template(void);
void QueryBuilder_group_by_iter_one_all_groups(void);
void QueryBuilder_group_by_default_func_w_id(void);
void QueryBuilder_group_by_default_func_w_id_ordered(void);
void QueryBuilder_group_by_default_func_w_type(void);
void QueryBuilder_group_by_default_func_w_type_ordered(void);
void QueryBuilder_group_by_callbacks(void);
void QueryBuilder_group_by_callbacks_ordered(void);
void QueryBuilder_set_group_on_query(void);
void QueryBuilder_set_group_type_on_query(void);
void QueryBuilder_iterate_groups(void);
void QueryBuilder_iterate_groups_empty(void);
void QueryBuilder_iterate_groups_w_isa(void);
void QueryBuilder_create_w_no_template_args(void);
void QueryBuilder_any_wildcard(void);
void QueryBuilder_cascade(void);
void QueryBuilder_cascade_w_relationship(void);
void QueryBuilder_cascade_w_set_var(void);
void QueryBuilder_up_w_type(void);
void QueryBuilder_cascade_w_type(void);
void QueryBuilder_cascade_desc(void);
void QueryBuilder_named_query(void);
void QueryBuilder_term_w_write(void);
void QueryBuilder_term_w_read(void);
void QueryBuilder_var_src_w_prefixed_name(void);
void QueryBuilder_var_first_w_prefixed_name(void);
void QueryBuilder_var_second_w_prefixed_name(void);
void QueryBuilder_term_w_second_var_string(void);
void QueryBuilder_term_type_w_second_var_string(void);
void QueryBuilder_named_rule(void);
void QueryBuilder_named_scoped_rule(void);
void QueryBuilder_is_valid(void);
void QueryBuilder_unresolved_by_name(void);
void QueryBuilder_scope(void);
void QueryBuilder_each_w_const_field_w_fixed_src(void);
void QueryBuilder_each_w_const_field_at_w_fixed_src(void);
void QueryBuilder_each_w_untyped_field_w_fixed_src(void);
void QueryBuilder_each_w_untyped_field_at_w_fixed_src(void);
void QueryBuilder_singleton_pair(void);
void QueryBuilder_query_w_this_second(void);
void QueryBuilder_pred_eq(void);
void QueryBuilder_pred_eq_name(void);
void QueryBuilder_pred_match(void);
void QueryBuilder_value_pair_w_0_value(void);
void QueryBuilder_term_ref_flags_preserve_id(void);
void QueryBuilder_term_copy_no_alias(void);
void QueryBuilder_term_copy_assign_no_alias(void);
void QueryBuilder_term_move_assign(void);
void QueryBuilder_term_copy_preserves_current_ref(void);
void QueryBuilder_copy_builder_preserves_current_term(void);
void QueryBuilder_copy_builder_expr_twice(void);
void QueryBuilder_copy_alert_builder_w_severity_filter(void);

// Testsuite 'SystemBuilder'
void SystemBuilder_builder_assign_same_type(void);
void SystemBuilder_builder_build_to_auto(void);
void SystemBuilder_builder_build_n_statements(void);
void SystemBuilder_1_type(void);
void SystemBuilder_add_1_type(void);
void SystemBuilder_add_2_types(void);
void SystemBuilder_add_1_type_w_1_type(void);
void SystemBuilder_add_2_types_w_1_type(void);
void SystemBuilder_add_pair(void);
void SystemBuilder_add_not(void);
void SystemBuilder_add_or(void);
void SystemBuilder_add_optional(void);
void SystemBuilder_ptr_type(void);
void SystemBuilder_const_type(void);
void SystemBuilder_string_term(void);
void SystemBuilder_singleton_term(void);
void SystemBuilder_10_terms(void);
void SystemBuilder_16_terms(void);
void SystemBuilder_name_arg(void);
void SystemBuilder_create_w_no_template_args(void);
void SystemBuilder_deduce_terms_from_each_callback(void);
void SystemBuilder_deduce_optional_terms_from_each_callback(void);
void SystemBuilder_deduce_pair_term_from_each_callback(void);
void SystemBuilder_deduce_singleton_term_from_each_callback(void);
void SystemBuilder_deduce_singleton_and_component_terms_from_each_callback(void);
void SystemBuilder_with_terms_after_deduced_terms(void);
void SystemBuilder_write_annotation(void);
void SystemBuilder_name_from_root(void);
void SystemBuilder_reuse_system_builder(void);
void SystemBuilder_kind_on_shared_builder(void);

// Testsuite 'Observer'
void Observer_2_terms_on_add(void);
void Observer_2_terms_on_remove(void);
void Observer_2_terms_on_set(void);
void Observer_10_terms(void);
void Observer_16_terms(void);
void Observer_2_entities_iter(void);
void Observer_2_entities_table_column(void);
void Observer_2_entities_each(void);
void Observer_create_w_no_template_args(void);
void Observer_yield_existing(void);
void Observer_yield_existing_2_terms(void);
void Observer_yield_existing_on_create_flag(void);
void Observer_yield_existing_on_delete_flag(void);
void Observer_yield_existing_on_create_delete_flag(void);
void Observer_default_ctor(void);
void Observer_entity_ctor(void);
void Observer_on_add(void);
void Observer_on_remove(void);
void Observer_on_add_tag_iter(void);
void Observer_on_add_tag_each(void);
void Observer_on_add_expr(void);
void Observer_observer_w_filter_term(void);
void Observer_run_callback(void);
void Observer_run_callback_w_1_field(void);
void Observer_run_callback_w_2_fields(void);
void Observer_run_callback_w_yield_existing_1_field(void);
void Observer_run_callback_w_yield_existing_2_fields(void);
void Observer_get_query(void);
void Observer_get_query_w_mutable_component(void);
void Observer_on_set_w_set(void);
void Observer_on_set_w_defer_set(void);
void Observer_on_set_w_set_sparse(void);
void Observer_on_add_singleton(void);
void Observer_on_add_pair_singleton(void);
void Observer_on_add_pair_wildcard_singleton(void);
void Observer_on_add_with_pair_singleton(void);
void Observer_on_set_singleton_set_component_named_entity(void);
void Observer_add_in_yield_existing(void);
void Observer_add_in_yield_existing_multi(void);
void Observer_name_from_root(void);
void Observer_term_index(void);
void Observer_implicit_register_in_emit_for_named_entity(void);
void Observer_add_to_named_in_emit_for_named_entity(void);
void Observer_implicit_register_in_emit_for_named_entity_w_defer(void);
void Observer_add_to_named_in_emit_for_named_entity_w_defer(void);
void Observer_register_twice_w_each(void);
void Observer_register_twice_w_run(void);
void Observer_register_twice_w_run_each(void);
void Observer_register_twice_w_each_run(void);
void Observer_lookup_and_update_each(void);
void Observer_lookup_and_update_run(void);
void Observer_lookup_and_update_ctx(void);
void Observer_other_table(void);
void Observer_other_table_w_pair(void);
void Observer_other_table_w_pair_wildcard(void);
void Observer_on_add_inherited(void);
void Observer_on_set_inherited(void);
void Observer_on_remove_inherited(void);
void Observer_on_set_after_remove_override(void);
void Observer_on_set_after_remove_override_create_observer_before(void);
void Observer_on_set_w_override_after_delete(void);
void Observer_on_set_w_override_after_clear(void);
void Observer_trigger_on_set_in_on_add_implicit_registration(void);
void Observer_trigger_on_set_in_on_add_implicit_registration_namespaced(void);
void Observer_query_eval_w_component_that_triggered_observer(void);
void Observer_query_eval_w_pair_first_var_that_triggered_observer(void);
void Observer_query_eval_w_pair_second_var_that_triggered_observer(void);
void Observer_query_eval_w_pair_both_vars_that_triggered_observer(void);
void Observer_fixed_src_w_each(void);
void Observer_fixed_src_w_run(void);
void Observer_untyped_field(void);
void Observer_reuse_observer_builder(void);
void Observer_single_term_observer_w_var_get_var_pair_second(void);
void Observer_single_term_observer_w_var_get_var_pair_first(void);
void Observer_component_inheritance_each_multi_entity(void);
void Observer_delete_w_on_remove_removing_other_w_world(void);
void Observer_delete_w_on_remove_removing_other_w_stage(void);
void Observer_clear_w_on_remove_removing_other_w_world(void);
void Observer_clear_w_on_remove_removing_other_w_stage(void);
void Observer_delete_with_w_on_remove_removing_other_w_world(void);
void Observer_delete_with_w_on_remove_removing_other_w_stage(void);
void Observer_remove_all_w_on_remove_removing_other_w_world(void);
void Observer_remove_all_w_on_remove_removing_other_w_stage(void);
void Observer_delete_parent_w_on_remove_removing_other_from_child_w_world(void);
void Observer_delete_parent_w_on_remove_removing_other_from_child_w_stage(void);
void Observer_remove_w_on_remove_removing_other_w_world(void);
void Observer_remove_w_on_remove_removing_other_w_stage(void);
void Observer_set_w_on_add_adding_other_w_world(void);
void Observer_set_w_on_add_adding_other_w_stage(void);
void Observer_no_terms_custom_event(void);
void Observer_no_terms_on_add(void);
void Observer_each_w_std_bind_entity(void);
void Observer_each_w_std_bind_front_entity(void);
void Observer_copy_builder_w_events(void);

// Testsuite 'ComponentLifecycle'
void ComponentLifecycle_ctor_on_add(void);
void ComponentLifecycle_dtor_on_remove(void);
void ComponentLifecycle_move_on_add(void);
void ComponentLifecycle_move_on_remove(void);
void ComponentLifecycle_copy_on_set(void);
void ComponentLifecycle_copy_on_override(void);
void ComponentLifecycle_struct_w_string_add(void);
void ComponentLifecycle_struct_w_string_remove(void);
void ComponentLifecycle_struct_w_string_set(void);
void ComponentLifecycle_struct_w_string_override(void);
void ComponentLifecycle_struct_w_string_add_2_remove(void);
void ComponentLifecycle_struct_w_string_set_2_remove(void);
void ComponentLifecycle_struct_w_string_add_2_remove_w_tag(void);
void ComponentLifecycle_struct_w_string_set_2_remove_w_tag(void);
void ComponentLifecycle_struct_w_vector_add(void);
void ComponentLifecycle_struct_w_vector_remove(void);
void ComponentLifecycle_struct_w_vector_set(void);
void ComponentLifecycle_struct_w_vector_override(void);
void ComponentLifecycle_struct_w_vector_add_2_remove(void);
void ComponentLifecycle_struct_w_vector_set_2_remove(void);
void ComponentLifecycle_struct_w_vector_add_2_remove_w_tag(void);
void ComponentLifecycle_struct_w_vector_set_2_remove_w_tag(void);
void ComponentLifecycle_ensure_new(void);
void ComponentLifecycle_ensure_existing(void);
void ComponentLifecycle_implicit_component(void);
void ComponentLifecycle_implicit_after_query(void);
void ComponentLifecycle_no_default_ctor_emplace(void);
void ComponentLifecycle_default_init(void);
void ComponentLifecycle_no_default_ctor_add(void);
void ComponentLifecycle_no_default_ctor_add_relation(void);
void ComponentLifecycle_no_default_ctor_add_second(void);
void ComponentLifecycle_no_default_ctor_set(void);
void ComponentLifecycle_no_copy_ctor(void);
void ComponentLifecycle_no_move_ctor(void);
void ComponentLifecycle_no_copy_assign(void);
void ComponentLifecycle_no_move_assign(void);
void ComponentLifecycle_no_copy(void);
void ComponentLifecycle_no_move(void);
void ComponentLifecycle_no_dtor(void);
void ComponentLifecycle_default_ctor_w_value_ctor(void);
void ComponentLifecycle_no_default_ctor_move_ctor_on_set(void);
void ComponentLifecycle_emplace_w_ctor(void);
void ComponentLifecycle_emplace_no_default_ctor(void);
void ComponentLifecycle_emplace_defer_use_move_ctor(void);
void ComponentLifecycle_emplace_existing(void);
void ComponentLifecycle_emplace_singleton(void);
void ComponentLifecycle_dtor_w_non_trivial_implicit_move(void);
void ComponentLifecycle_dtor_w_non_trivial_explicit_move(void);
void ComponentLifecycle_grow_no_default_ctor(void);
void ComponentLifecycle_grow_no_default_ctor_move(void);
void ComponentLifecycle_grow_no_default_ctor_move_w_component(void);
void ComponentLifecycle_delete_no_default_ctor(void);
void ComponentLifecycle_on_add_hook(void);
void ComponentLifecycle_on_remove_hook(void);
void ComponentLifecycle_on_set_hook(void);
void ComponentLifecycle_on_add_hook_w_entity(void);
void ComponentLifecycle_on_remove_hook_w_entity(void);
void ComponentLifecycle_on_set_hook_w_entity(void);
void ComponentLifecycle_on_add_hook_sparse(void);
void ComponentLifecycle_on_remove_hook_sparse(void);
void ComponentLifecycle_on_set_hook_sparse(void);
void ComponentLifecycle_on_add_hook_sparse_w_entity(void);
void ComponentLifecycle_on_remove_hook_sparse_w_entity(void);
void ComponentLifecycle_on_set_hook_sparse_w_entity(void);
void ComponentLifecycle_on_add_hook_sparse_w_iter(void);
void ComponentLifecycle_on_remove_hook_sparse_w_iter(void);
void ComponentLifecycle_on_set_hook_sparse_w_iter(void);
void ComponentLifecycle_chained_hooks(void);
void ComponentLifecycle_ctor_w_2_worlds(void);
void ComponentLifecycle_ctor_w_2_worlds_explicit_registration(void);
void ComponentLifecycle_defer_emplace(void);
void ComponentLifecycle_emplace_w_on_add(void);
void ComponentLifecycle_emplace_w_on_add_existing(void);
void ComponentLifecycle_set_pair_no_copy(void);
void ComponentLifecycle_set_pair_w_entity_no_copy(void);
void ComponentLifecycle_set_pair_second_no_copy(void);
void ComponentLifecycle_set_override_no_copy(void);
void ComponentLifecycle_set_override_pair_no_copy(void);
void ComponentLifecycle_set_override_pair_w_entity_no_copy(void);
void ComponentLifecycle_dtor_after_defer_set(void);
void ComponentLifecycle_dtor_with_relation(void);
void ComponentLifecycle_dtor_relation_target(void);
void ComponentLifecycle_register_parent_after_child_w_hooks(void);
void ComponentLifecycle_register_parent_after_child_w_hooks_implicit(void);
void ComponentLifecycle_sparse_component(void);
void ComponentLifecycle_count_in_add_hook(void);
void ComponentLifecycle_count_in_remove_hook(void);
void ComponentLifecycle_set_multiple_hooks(void);
void ComponentLifecycle_compare_WithGreaterThan(void);
void ComponentLifecycle_compare_WithLessThan(void);
void ComponentLifecycle_compare_WithLessAndGreaterThan(void);
void ComponentLifecycle_compare_WithEqualsAndGreaterThan(void);
void ComponentLifecycle_compare_WithEqualsAndLessThan(void);
void ComponentLifecycle_compare_WithEqualsOnly(void);
void ComponentLifecycle_compare_WithoutOperators(void);
void ComponentLifecycle_compare_uint8_Enum(void);
void ComponentLifecycle_compare_uint16_Enum(void);
void ComponentLifecycle_compare_uint32_Enum(void);
void ComponentLifecycle_compare_uint64_Enum(void);
void ComponentLifecycle_compare_int8_Enum(void);
void ComponentLifecycle_compare_int16_Enum(void);
void ComponentLifecycle_compare_int32_Enum(void);
void ComponentLifecycle_compare_int64_Enum(void);
void ComponentLifecycle_move_ctor_no_default_ctor(void);
void ComponentLifecycle_on_validate_hook(void);
void ComponentLifecycle_on_validate_hook_blocks_on_set(void);
void ComponentLifecycle_on_validate_hook_blocks_observer(void);
void ComponentLifecycle_delete_w_on_remove_hook_removing_other_w_world(void);
void ComponentLifecycle_delete_w_on_remove_hook_removing_other_w_stage(void);

// Testsuite 'Refs'
void Refs_get_ref_by_ptr(void);
void Refs_get_ref_by_method(void);
void Refs_ref_after_add(void);
void Refs_ref_after_remove(void);
void Refs_ref_after_set(void);
void Refs_ref_before_set(void);
void Refs_non_const_ref(void);
void Refs_pair_ref(void);
void Refs_pair_ref_w_pair_type(void);
void Refs_pair_ref_w_pair_type_second(void);
void Refs_pair_ref_w_entity(void);
void Refs_pair_ref_second(void);
void Refs_from_stage(void);
void Refs_default_ctor(void);
void Refs_ctor_from_entity(void);
void Refs_implicit_operator_bool(void);
void Refs_try_get(void);
void Refs_try_get_after_delete(void);
void Refs_has(void);
void Refs_bool_operator(void);
void Refs_base_type(void);
void Refs_empty_base_type(void);
void Refs_get_component(void);
void Refs_untyped_get_ref_by_method(void);
void Refs_untyped_pair_ref(void);
void Refs_untyped_runtime_component_ref(void);
void Refs_ref_world(void);
void Refs_ref_modified(void);
void Refs_ref_modified_stage(void);
void Refs_untyped_ref_modified(void);
void Refs_try_get_const(void);
void Refs_try_get_const_after_add(void);
void Refs_try_get_const_empty(void);
void Refs_untyped_try_get_const(void);

// Testsuite 'Module'
void Module_import(void);
void Module_lookup_from_scope(void);
void Module_nested_module(void);
void Module_nested_type_module(void);
void Module_component_redefinition_outside_module(void);
void Module_module_tag_on_namespace(void);
void Module_dtor_on_fini(void);
void Module_implicit_module(void);
void Module_module_in_namespace_w_root_name(void);
void Module_module_as_entity(void);
void Module_module_as_component(void);
void Module_module_with_core_name(void);
void Module_import_addons_two_worlds(void);
void Module_lookup_module_after_reparent(void);
void Module_reparent_module_in_ctor(void);
void Module_component_scopes_do_not_become_modules(void);
void Module_entity_scopes_do_not_become_modules(void);
void Module_rename_namespace_shorter(void);
void Module_rename_namespace_longer(void);
void Module_rename_namespace_nested(void);
void Module_rename_reparent_root_module(void);
void Module_no_recycle_after_rename_reparent(void);
void Module_reimport_after_delete(void);
void Module_component_name_w_module_name(void);
void Module_delete_module_w_implicit_component_and_system(void);
void Module_delete_module_w_explicit_component_and_system(void);
void Module_module_has_singleton(void);
void Module_rename_w_existing_entity_in_old_parent(void);
void Module_rename_to_ancestor_w_existing_entity_in_old_parent(void);
void Module_nested_import_changes_scope_before_module_rename(void);
void Module_nested_import_changes_scope_after_module_rename(void);
void Module_scope_restored_after_import_w_nested_scope_change(void);
void Module_nested_import_changes_scope_no_rename(void);
void Module_rename_w_existing_component_in_old_parent(void);

// Testsuite 'ImplicitComponents'
void ImplicitComponents_add(void);
void ImplicitComponents_remove(void);
void ImplicitComponents_has(void);
void ImplicitComponents_set(void);
void ImplicitComponents_get(void);
void ImplicitComponents_add_pair(void);
void ImplicitComponents_remove_pair(void);
void ImplicitComponents_module(void);
void ImplicitComponents_system(void);
void ImplicitComponents_system_optional(void);
void ImplicitComponents_system_const(void);
void ImplicitComponents_query(void);
void ImplicitComponents_implicit_name(void);
void ImplicitComponents_reinit(void);
void ImplicitComponents_reinit_scoped(void);
void ImplicitComponents_reinit_w_lifecycle(void);
void ImplicitComponents_first_use_in_system(void);
void ImplicitComponents_first_use_tag_in_system(void);
void ImplicitComponents_first_use_enum_in_system(void);
void ImplicitComponents_use_const(void);
void ImplicitComponents_use_const_w_stage(void);
void ImplicitComponents_use_const_w_threads(void);
void ImplicitComponents_implicit_base(void);
void ImplicitComponents_implicit_const(void);
void ImplicitComponents_implicit_ref(void);
void ImplicitComponents_implicit_const_ref(void);
void ImplicitComponents_vector_elem_type(void);
void ImplicitComponents_tag_has_component(void);
void ImplicitComponents_component_has_component(void);

// Testsuite 'WorldFactory'
void WorldFactory_entity(void);
void WorldFactory_entity_w_name(void);
void WorldFactory_entity_w_id(void);
void WorldFactory_prefab(void);
void WorldFactory_prefab_w_name(void);
void WorldFactory_system(void);
void WorldFactory_system_w_name(void);
void WorldFactory_system_w_expr(void);
void WorldFactory_query(void);
void WorldFactory_query_w_expr(void);
void WorldFactory_module(void);

// Testsuite 'World'
void World_builtin_components(void);
void World_multi_world_empty(void);
void World_multi_world_component(void);
void World_multi_world_component_namespace(void);
void World_multi_world_module(void);
void World_multi_world_recycled_component_different_generation(void);
void World_type_id(void);
void World_different_comp_same_name(void);
void World_reregister_after_reset(void);
void World_reregister_after_reset_w_namespace(void);
void World_reregister_namespace(void);
void World_reregister_after_delete(void);
void World_implicit_reregister_after_reset(void);
void World_register_short_template(void);
void World_reimport(void);
void World_reimport_module_after_reset(void);
void World_reimport_module_new_world(void);
void World_reimport_namespaced_module(void);
void World_c_interop_module(void);
void World_c_interop_after_reset(void);
void World_c_interop_module_no_names(void);
void World_implicit_register_w_new_world(void);
void World_implicit_register_after_reset_register_w_custom_name(void);
void World_register_after_reset_register_w_custom_name(void);
void World_register_builtin_after_reset(void);
void World_register_meta_after_reset(void);
void World_reregister_after_reset_w_hooks_and_in_use(void);
void World_reregister_after_reset_w_hooks_and_in_use_implicit(void);
void World_register_component_w_core_name(void);
void World_register_nested_component_in_module(void);
void World_count(void);
void World_count_id(void);
void World_count_pair(void);
void World_count_pair_type_id(void);
void World_count_pair_id(void);
void World_staged_count(void);
void World_async_stage_add(void);
void World_with_scope(void);
void World_with_scope_nested(void);
void World_with_scope_type(void);
void World_with_scope_type_staged(void);
void World_with_scope_no_lambda(void);
void World_with_scope_type_no_lambda(void);
void World_recursive_lookup(void);
void World_type_w_tag_name(void);
void World_entity_w_tag_name(void);
void World_template_component_name(void);
void World_template_component_w_namespace_name(void);
void World_template_component_w_same_namespace_name(void);
void World_template_component_w_namespace_name_and_namespaced_arg(void);
void World_template_component_w_same_namespace_name_and_namespaced_arg(void);
void World_template_component_from_module_2_args(void);
void World_entity_as_tag(void);
void World_entity_w_name_as_tag(void);
void World_entity_as_component(void);
void World_entity_w_name_as_component(void);
void World_entity_as_component_2_worlds(void);
void World_entity_as_namespaced_component_2_worlds(void);
void World_entity_as_component_2_worlds_implicit_namespaced(void);
void World_delete_with_id(void);
void World_delete_with_type(void);
void World_delete_with_pair(void);
void World_delete_with_pair_type(void);
void World_delete_with_implicit(void);
void World_delete_with_pair_implicit(void);
void World_remove_all_id(void);
void World_remove_all_type(void);
void World_remove_all_pair(void);
void World_remove_all_pair_type(void);
void World_remove_all_implicit(void);
void World_remove_all_pair_implicit(void);
void World_get_scope(void);
void World_get_scope_type(void);
void World_register_namespace_after_component(void);
void World_is_alive(void);
void World_is_valid(void);
void World_exists(void);
void World_get_alive(void);
void World_make_alive(void);
void World_get_tick(void);
void World_register_from_scope(void);
void World_register_nested_from_scope(void);
void World_register_w_root_name(void);
void World_register_nested_w_root_name(void);
void World_set_lookup_path(void);
void World_run_post_frame(void);
void World_component_w_low_id(void);
void World_get_set_log_level(void);
void World_log_warn_caller_file_line(void);
void World_log_err_caller_file_line(void);
void World_log_trace_caller_file_line(void);
void World_log_dbg_caller_file_line(void);
void World_log_push_caller_file_line(void);
void World_log_w_std_string_fmt(void);
void World_reset_world(void);
void World_reset_set_rest_after_reset(void);
void World_id_from_pair_type(void);
void World_scope_w_name(void);
void World_set_get_context(void);
void World_set_get_binding_context(void);
void World_set_get_context_w_free(void);
void World_set_get_binding_context_w_free(void);
void World_make_pair(void);
void World_make_pair_of_pair_id(void);
void World_make_pair_of_pair_id_tgt(void);
void World_make_pair_of_pair_type(void);
void World_delta_time(void);
void World_atfini(void);
void World_atfini_w_ctx(void);
void World_world_mini(void);
void World_copy_world(void);
void World_fini_reentrancy(void);
void World_fini_copy_move_assign(void);
void World_world_init_fini_log_all(void);
void World_exclusive_access_self_mutate(void);
void World_exclusive_access_other_mutate(void);
void World_id_if_registered(void);
void World_get_type_info_t(void);
void World_get_type_info_T(void);
void World_get_type_info_r_t(void);
void World_get_type_info_R_t(void);
void World_get_type_info_R_T(void);
void World_get_type_info_t_tag(void);
void World_get_type_info_T_tag(void);
void World_get_type_info_r_t_tag(void);
void World_get_type_info_R_t_tag(void);
void World_get_type_info_R_T_tag(void);
void World_fini_w_scoped_component_added_to_builtin(void);
void World_fini_w_scoped_tag_added_to_builtin(void);
void World_each_w_std_bind_entity(void);
void World_each_w_std_bind_front_entity(void);
void World_each_w_stateful_functor_2_tables(void);
void World_each_id_w_stateful_functor_2_tables(void);

// Testsuite 'Singleton'
void Singleton_set_get_singleton(void);
void Singleton_ensure_singleton(void);
void Singleton_emplace_singleton(void);
void Singleton_modified_singleton(void);
void Singleton_add_singleton(void);
void Singleton_remove_singleton(void);
void Singleton_has_singleton(void);
void Singleton_singleton_system(void);
void Singleton_get_singleton(void);
void Singleton_type_id_from_world(void);
void Singleton_set_lambda(void);
void Singleton_get_lambda(void);
void Singleton_get_write_lambda(void);
void Singleton_get_set_singleton_pair_R_T(void);
void Singleton_get_set_singleton_pair_R_t(void);
void Singleton_add_remove_singleton_pair_R_T(void);
void Singleton_add_remove_singleton_pair_R_t(void);
void Singleton_add_remove_singleton_pair_r_t(void);
void Singleton_get_target(void);
void Singleton_singleton_enum(void);
void Singleton_get_w_id(void);
void Singleton_get_T(void);
void Singleton_get_r_t(void);
void Singleton_get_R_t(void);
void Singleton_get_R_T(void);
void Singleton_get_w_id_not_found(void);
void Singleton_get_T_not_found(void);
void Singleton_get_r_t_not_found(void);
void Singleton_get_R_t_not_found(void);
void Singleton_get_R_T_not_found(void);
void Singleton_try_get_w_id(void);
void Singleton_try_get_T(void);
void Singleton_try_get_r_t(void);
void Singleton_try_get_R_t(void);
void Singleton_try_get_R_T(void);
void Singleton_get_mut_w_id(void);
void Singleton_get_mut_T(void);
void Singleton_get_mut_r_t(void);
void Singleton_get_mut_R_t(void);
void Singleton_get_mut_R_T(void);
void Singleton_get_mut_w_id_not_found(void);
void Singleton_get_mut_T_not_found(void);
void Singleton_get_mut_r_t_not_found(void);
void Singleton_get_mut_R_t_not_found(void);
void Singleton_get_mut_R_T_not_found(void);
void Singleton_try_get_mut_w_id(void);
void Singleton_try_get_mut_T(void);
void Singleton_try_get_mut_r_t(void);
void Singleton_try_get_mut_R_t(void);
void Singleton_try_get_mut_R_T(void);
void Singleton_set_singleton_w_implicit_conversion(void);
void Singleton_set_singleton_unique_ptr_w_derived(void);
void Singleton_set_singleton_pair_unique_ptr(void);

// Testsuite 'Meta'
void Meta_struct(void);
void Meta_nested_struct(void);
void Meta_struct_w_portable_type(void);
void Meta_partial_struct(void);
void Meta_partial_struct_custom_offset(void);
void Meta_units(void);
void Meta_unit_w_quantity(void);
void Meta_unit_w_prefix(void);
void Meta_unit_w_over(void);
void Meta_bitmask(void);
void Meta_bitmask_w_zero_constant(void);
void Meta_custom_i32_to_json(void);
void Meta_custom_std_string_to_json(void);
void Meta_custom_std_vector_i32_to_json(void);
void Meta_custom_std_vector_std_string_to_json(void);
void Meta_type_w_std_vector(void);
void Meta_type_w_std_string(void);
void Meta_type_w_std_vector_std_string(void);
void Meta_type_w_std_string_std_vector(void);
void Meta_type_w_std_string_std_string(void);
void Meta_type_w_std_vector_std_vector(void);
void Meta_type_w_std_vector_std_string_std_vector(void);
void Meta_type_w_std_vector_std_vector_std_string(void);
void Meta_primitive_type(void);
void Meta_array_type(void);
void Meta_vector_type(void);
void Meta_i32_from_json(void);
void Meta_struct_from_json(void);
void Meta_void_from_json(void);
void Meta_entity_from_json_empty(void);
void Meta_entity_from_json_w_path(void);
void Meta_entity_from_json_w_ids(void);
void Meta_entity_from_json_w_values(void);
void Meta_set_type_json(void);
void Meta_set_pair_R_T_json(void);
void Meta_set_pair_R_t_json(void);
void Meta_set_pair_r_T_json(void);
void Meta_set_pair_r_t_json(void);
void Meta_set_id_json(void);
void Meta_ser_deser_std_string(void);
void Meta_ser_deser_std_vector_int(void);
void Meta_ser_deser_std_vector_std_string(void);
void Meta_ser_deser_type_w_std_string_std_vector_std_string(void);
void Meta_ser_deser_std_optional_int(void);
void Meta_ser_deser_std_optional_std_vector_int(void);
void Meta_ser_deser_std_optional_std_string(void);
void Meta_std_vector_random_access(void);
void Meta_struct_random_access(void);
void Meta_ser_deser_flecs_entity(void);
void Meta_world_ser_deser_flecs_entity(void);
void Meta_new_world_ser_deser_flecs_entity(void);
void Meta_new_world_ser_deser_empty_flecs_entity(void);
void Meta_opaque_vector_w_builder(void);
void Meta_deser_entity_w_path(void);
void Meta_enum_w_bits(void);
void Meta_value_range(void);
void Meta_warning_range(void);
void Meta_error_range(void);
void Meta_struct_member_ptr(void);
void Meta_struct_member_ptr_packed_struct(void);
void Meta_component_as_array(void);
void Meta_out_of_order_member_declaration(void);
void Meta_entity_to_json(void);
void Meta_iter_to_json(void);
void Meta_query_to_json(void);
void Meta_entity_to_json_w_default_desc(void);
void Meta_query_to_json_w_default_desc(void);
void Meta_script_to_std_vector_int(void);
void Meta_script_to_std_vector_std_string(void);
void Meta_ser_deser_alias(void);
void Meta_ecs_struct_macro(void);
void Meta_ecs_struct_macro_nested(void);
void Meta_ecs_struct_macro_idempotent(void);
void Meta_ecs_enum_macro(void);
void Meta_ecs_bitmask_macro(void);
void Meta_ecs_struct_macro_no_reflection_for_plain_struct(void);
void Meta_entity_to_json_w_pretty(void);
void Meta_query_to_json_w_pretty(void);
void Meta_string_null_neq_empty(void);
void Meta_untyped_constant_w_invalid_id_name(void);

// Testsuite 'Table'
void Table_each(void);
void Table_each_locked(void);
void Table_each_without_entity(void);
void Table_each_without_entity_locked(void);
void Table_iter(void);
void Table_iter_locked(void);
void Table_multi_get(void);
void Table_multi_get_locked(void);
void Table_multi_set(void);
void Table_multi_set_locked(void);
void Table_count(void);
void Table_has_id(void);
void Table_has_T(void);
void Table_has_pair_r_t(void);
void Table_has_pair_R_t(void);
void Table_has_pair_R_T(void);
void Table_get_id(void);
void Table_get_T(void);
void Table_get_T_enum(void);
void Table_get_pair_r_t(void);
void Table_get_pair_R_t(void);
void Table_get_pair_R_T(void);
void Table_range_get_id(void);
void Table_range_get_T(void);
void Table_range_get_pair_r_t(void);
void Table_range_get_pair_R_t(void);
void Table_range_get_pair_R_T(void);
void Table_get_depth(void);
void Table_get_depth_w_type(void);
void Table_iter_type(void);
void Table_get_size(void);
void Table_get_entities(void);
void Table_get_records(void);
void Table_get_id(void);
void Table_lock(void);
void Table_unlock(void);
void Table_has_flags(void);
void Table_clear_entities(void);
void Table_get_T_missing(void);
void Table_get_id_missing(void);
void Table_try_get_T_missing(void);
void Table_range_count_through_table_ref(void);
void Table_range_get_entities(void);

// Testsuite 'ComponentTraits'
void ComponentTraits_dont_fragment_explicit(void);
void ComponentTraits_dont_fragment_implicit(void);
void ComponentTraits_on_instantiate_override_explicit(void);
void ComponentTraits_on_instantiate_override_implicit(void);
void ComponentTraits_on_instantiate_inherit_explicit(void);
void ComponentTraits_on_instantiate_inherit_implicit(void);
void ComponentTraits_on_instantiate_dont_inherit_explicit(void);
void ComponentTraits_on_instantiate_dont_inherit_implicit(void);
void ComponentTraits_on_instantiate_specialized_explicit(void);
void ComponentTraits_on_instantiate_specialized_implicit(void);
void ComponentTraits_dont_fragment_dont_inherit_explicit(void);
void ComponentTraits_dont_fragment_dont_inherit_implicit(void);
void ComponentTraits_no_traits_explicit(void);
void ComponentTraits_no_traits_implicit(void);
void ComponentTraits_sparse_explicit(void);
void ComponentTraits_sparse_implicit(void);
void ComponentTraits_sparse_specialized(void);
void ComponentTraits_sparse_get_get_mut(void);
void ComponentTraits_sparse_try_get_not_found(void);
void ComponentTraits_dont_fragment_get_get_mut(void);
void ComponentTraits_on_instantiate_override_get_get_mut(void);
void ComponentTraits_on_instantiate_dont_inherit_get_get_mut(void);
void ComponentTraits_get_dispatch(void);
void ComponentTraits_dynamic_inherit_dense_owned(void);
void ComponentTraits_dynamic_inherit_dense_inherited(void);
void ComponentTraits_dynamic_inherit_sparse_owned(void);
void ComponentTraits_dynamic_inherit_sparse_owned_get_mut(void);
void ComponentTraits_dynamic_inherit_sparse_inherited(void);
void ComponentTraits_dynamic_inherit_dont_fragment_owned(void);
void ComponentTraits_dynamic_inherit_dont_fragment_owned_get_mut(void);
void ComponentTraits_dynamic_inherit_dont_fragment_inherited(void);
void ComponentTraits_static_inherit_dense_owned(void);
void ComponentTraits_static_inherit_dense_inherited(void);
void ComponentTraits_static_inherit_sparse_owned(void);
void ComponentTraits_static_inherit_sparse_inherited(void);
void ComponentTraits_static_inherit_dont_fragment_owned(void);
void ComponentTraits_static_inherit_dont_fragment_inherited(void);
void ComponentTraits_on_instantiate_children_inherit(void);
void ComponentTraits_on_instantiate_children_dont_inherit(void);
void ComponentTraits_target_kind(void);

bake_test_case Script_testcases[] = {
    {
        "function",
        Script_function
    },
    {
        "function_scope_and_ctx",
        Script_function_scope_and_ctx
    },
    {
        "method",
        Script_method
    },
    {
        "vector_function",
        Script_vector_function
    },
    {
        "const_var",
        Script_const_var
    },
    {
        "vars_scope",
        Script_vars_scope
    },
    {
        "mut_var_reactive",
        Script_mut_var_reactive
    },
    {
        "set_mut_var_invalid",
        Script_set_mut_var_invalid
    },
    {
        "parse_eval",
        Script_parse_eval
    },
    {
        "parse_error",
        Script_parse_error
    },
    {
        "eval_error",
        Script_eval_error
    },
    {
        "parse_move",
        Script_parse_move
    },
    {
        "update",
        Script_update
    },
    {
        "template_set_mut",
        Script_template_set_mut
    }
};

bake_test_case PrettyFunction_testcases[] = {
    {
        "component",
        PrettyFunction_component
    },
    {
        "enum",
        PrettyFunction_enum
    }
};

bake_test_case Entity_testcases[] = {
    {
        "new",
        Entity_new
    },
    {
        "new_named",
        Entity_new_named
    },
    {
        "new_named_from_scope",
        Entity_new_named_from_scope
    },
    {
        "new_nested_named_from_scope",
        Entity_new_nested_named_from_scope
    },
    {
        "new_nested_named_from_nested_scope",
        Entity_new_nested_named_from_nested_scope
    },
    {
        "new_named_from_scope_with_custom_separator",
        Entity_new_named_from_scope_with_custom_separator
    },
    {
        "new_add",
        Entity_new_add
    },
    {
        "new_add_2",
        Entity_new_add_2
    },
    {
        "new_set",
        Entity_new_set
    },
    {
        "new_set_2",
        Entity_new_set_2
    },
    {
        "add",
        Entity_add
    },
    {
        "add_2",
        Entity_add_2
    },
    {
        "add_entity",
        Entity_add_entity
    },
    {
        "add_childof",
        Entity_add_childof
    },
    {
        "add_instanceof",
        Entity_add_instanceof
    },
    {
        "remove",
        Entity_remove
    },
    {
        "remove_2",
        Entity_remove_2
    },
    {
        "remove_entity",
        Entity_remove_entity
    },
    {
        "remove_childof",
        Entity_remove_childof
    },
    {
        "remove_instanceof",
        Entity_remove_instanceof
    },
    {
        "set",
        Entity_set
    },
    {
        "set_2",
        Entity_set_2
    },
    {
        "emplace",
        Entity_emplace
    },
    {
        "emplace_2",
        Entity_emplace_2
    },
    {
        "emplace_after_add",
        Entity_emplace_after_add
    },
    {
        "emplace_after_add_pair",
        Entity_emplace_after_add_pair
    },
    {
        "emplace_pair",
        Entity_emplace_pair
    },
    {
        "emplace_pair_w_entity",
        Entity_emplace_pair_w_entity
    },
    {
        "emplace_pair_type",
        Entity_emplace_pair_type
    },
    {
        "emplace_pair_second",
        Entity_emplace_pair_second
    },
    {
        "get_generic",
        Entity_get_generic
    },
    {
        "ensure_generic",
        Entity_ensure_generic
    },
    {
        "get_generic_w_id",
        Entity_get_generic_w_id
    },
    {
        "get_generic_w_id_t",
        Entity_get_generic_w_id_t
    },
    {
        "ensure_generic_w_id",
        Entity_ensure_generic_w_id
    },
    {
        "ensure_generic_w_id_t",
        Entity_ensure_generic_w_id_t
    },
    {
        "get_w_id",
        Entity_get_w_id
    },
    {
        "get_T",
        Entity_get_T
    },
    {
        "get_n_T",
        Entity_get_n_T
    },
    {
        "get_r_t",
        Entity_get_r_t
    },
    {
        "get_R_t",
        Entity_get_R_t
    },
    {
        "get_R_T",
        Entity_get_R_T
    },
    {
        "get_r_T",
        Entity_get_r_T
    },
    {
        "get_w_id_not_found",
        Entity_get_w_id_not_found
    },
    {
        "get_T_not_found",
        Entity_get_T_not_found
    },
    {
        "get_r_t_not_found",
        Entity_get_r_t_not_found
    },
    {
        "get_R_t_not_found",
        Entity_get_R_t_not_found
    },
    {
        "get_R_T_not_found",
        Entity_get_R_T_not_found
    },
    {
        "get_r_T_not_found",
        Entity_get_r_T_not_found
    },
    {
        "try_get_w_id",
        Entity_try_get_w_id
    },
    {
        "try_get_T",
        Entity_try_get_T
    },
    {
        "try_get_n_T",
        Entity_try_get_n_T
    },
    {
        "try_get_r_t",
        Entity_try_get_r_t
    },
    {
        "try_get_R_t",
        Entity_try_get_R_t
    },
    {
        "try_get_R_T",
        Entity_try_get_R_T
    },
    {
        "try_get_r_T",
        Entity_try_get_r_T
    },
    {
        "get_mut_w_id",
        Entity_get_mut_w_id
    },
    {
        "get_mut_T",
        Entity_get_mut_T
    },
    {
        "get_mut_n_T",
        Entity_get_mut_n_T
    },
    {
        "get_mut_r_t",
        Entity_get_mut_r_t
    },
    {
        "get_mut_R_t",
        Entity_get_mut_R_t
    },
    {
        "get_mut_R_T",
        Entity_get_mut_R_T
    },
    {
        "get_mut_r_T",
        Entity_get_mut_r_T
    },
    {
        "get_mut_pair_second_type",
        Entity_get_mut_pair_second_type
    },
    {
        "get_mut_w_id_not_found",
        Entity_get_mut_w_id_not_found
    },
    {
        "get_mut_T_not_found",
        Entity_get_mut_T_not_found
    },
    {
        "get_mut_r_t_not_found",
        Entity_get_mut_r_t_not_found
    },
    {
        "get_mut_R_t_not_found",
        Entity_get_mut_R_t_not_found
    },
    {
        "get_mut_R_T_not_found",
        Entity_get_mut_R_T_not_found
    },
    {
        "get_mut_r_T_not_found",
        Entity_get_mut_r_T_not_found
    },
    {
        "try_get_mut_w_id",
        Entity_try_get_mut_w_id
    },
    {
        "try_get_mut_T",
        Entity_try_get_mut_T
    },
    {
        "try_get_mut_n_T",
        Entity_try_get_mut_n_T
    },
    {
        "try_get_mut_r_t",
        Entity_try_get_mut_r_t
    },
    {
        "try_get_mut_R_t",
        Entity_try_get_mut_R_t
    },
    {
        "try_get_mut_R_T",
        Entity_try_get_mut_R_T
    },
    {
        "try_get_mut_enum_constant",
        Entity_try_get_mut_enum_constant
    },
    {
        "try_get_mut_r_T",
        Entity_try_get_mut_r_T
    },
    {
        "try_get_mut_pair_second_type",
        Entity_try_get_mut_pair_second_type
    },
    {
        "set_generic",
        Entity_set_generic
    },
    {
        "set_generic_w_id",
        Entity_set_generic_w_id
    },
    {
        "set_generic_w_id_t",
        Entity_set_generic_w_id_t
    },
    {
        "set_generic_no_size",
        Entity_set_generic_no_size
    },
    {
        "set_generic_no_size_w_id",
        Entity_set_generic_no_size_w_id
    },
    {
        "set_generic_no_size_w_id_t",
        Entity_set_generic_no_size_w_id_t
    },
    {
        "set_T",
        Entity_set_T
    },
    {
        "set_R_t",
        Entity_set_R_t
    },
    {
        "set_R_T",
        Entity_set_R_T
    },
    {
        "set_r_T",
        Entity_set_r_T
    },
    {
        "set_r_t_generic_no_size",
        Entity_set_r_t_generic_no_size
    },
    {
        "assign_T",
        Entity_assign_T
    },
    {
        "assign_R_t",
        Entity_assign_R_t
    },
    {
        "assign_R_T",
        Entity_assign_R_T
    },
    {
        "assign_r_T",
        Entity_assign_r_T
    },
    {
        "assign_T_not_found",
        Entity_assign_T_not_found
    },
    {
        "assign_R_t_not_found",
        Entity_assign_R_t_not_found
    },
    {
        "assign_R_T_not_found",
        Entity_assign_R_T_not_found
    },
    {
        "assign_r_T_not_found",
        Entity_assign_r_T_not_found
    },
    {
        "assign_w_on_set_hook",
        Entity_assign_w_on_set_hook
    },
    {
        "assign_w_on_set_observer",
        Entity_assign_w_on_set_observer
    },
    {
        "assign_w_change_detect",
        Entity_assign_w_change_detect
    },
    {
        "defer_assign_w_on_set_hook",
        Entity_defer_assign_w_on_set_hook
    },
    {
        "defer_assign_w_on_set_observer",
        Entity_defer_assign_w_on_set_observer
    },
    {
        "defer_assign_w_change_detect",
        Entity_defer_assign_w_change_detect
    },
    {
        "add_role",
        Entity_add_role
    },
    {
        "remove_role",
        Entity_remove_role
    },
    {
        "has_role",
        Entity_has_role
    },
    {
        "pair_role",
        Entity_pair_role
    },
    {
        "equals",
        Entity_equals
    },
    {
        "compare_0",
        Entity_compare_0
    },
    {
        "compare_id_t",
        Entity_compare_id_t
    },
    {
        "compare_id",
        Entity_compare_id
    },
    {
        "compare_literal",
        Entity_compare_literal
    },
    {
        "greater_than",
        Entity_greater_than
    },
    {
        "less_than",
        Entity_less_than
    },
    {
        "not_0_or_1",
        Entity_not_0_or_1
    },
    {
        "not_true_or_false",
        Entity_not_true_or_false
    },
    {
        "has_childof",
        Entity_has_childof
    },
    {
        "has_instanceof",
        Entity_has_instanceof
    },
    {
        "has_instanceof_indirect",
        Entity_has_instanceof_indirect
    },
    {
        "null_string",
        Entity_null_string
    },
    {
        "set_name",
        Entity_set_name
    },
    {
        "change_name",
        Entity_change_name
    },
    {
        "delete",
        Entity_delete
    },
    {
        "clear",
        Entity_clear
    },
    {
        "foce_owned",
        Entity_foce_owned
    },
    {
        "force_owned_2",
        Entity_force_owned_2
    },
    {
        "force_owned_nested",
        Entity_force_owned_nested
    },
    {
        "tag_has_size_zero",
        Entity_tag_has_size_zero
    },
    {
        "get_null_name",
        Entity_get_null_name
    },
    {
        "get_target",
        Entity_get_target
    },
    {
        "get_parent",
        Entity_get_parent
    },
    {
        "is_component_enabled",
        Entity_is_component_enabled
    },
    {
        "is_enabled_component_enabled",
        Entity_is_enabled_component_enabled
    },
    {
        "is_disabled_component_enabled",
        Entity_is_disabled_component_enabled
    },
    {
        "is_pair_enabled",
        Entity_is_pair_enabled
    },
    {
        "is_enabled_pair_enabled",
        Entity_is_enabled_pair_enabled
    },
    {
        "is_disabled_pair_enabled",
        Entity_is_disabled_pair_enabled
    },
    {
        "is_pair_enabled_w_ids",
        Entity_is_pair_enabled_w_ids
    },
    {
        "is_enabled_pair_enabled_w_ids",
        Entity_is_enabled_pair_enabled_w_ids
    },
    {
        "is_disabled_pair_enabled_w_ids",
        Entity_is_disabled_pair_enabled_w_ids
    },
    {
        "is_pair_enabled_w_tgt_id",
        Entity_is_pair_enabled_w_tgt_id
    },
    {
        "is_enabled_pair_enabled_w_tgt_id",
        Entity_is_enabled_pair_enabled_w_tgt_id
    },
    {
        "is_disabled_pair_enabled_w_tgt_id",
        Entity_is_disabled_pair_enabled_w_tgt_id
    },
    {
        "get_type",
        Entity_get_type
    },
    {
        "get_nonempty_type",
        Entity_get_nonempty_type
    },
    {
        "set_no_copy",
        Entity_set_no_copy
    },
    {
        "set_copy",
        Entity_set_copy
    },
    {
        "set_deduced",
        Entity_set_deduced
    },
    {
        "override",
        Entity_override
    },
    {
        "override_id",
        Entity_override_id
    },
    {
        "override_pair",
        Entity_override_pair
    },
    {
        "override_pair_second",
        Entity_override_pair_second
    },
    {
        "override_pair_w_tgt_id",
        Entity_override_pair_w_tgt_id
    },
    {
        "override_pair_w_rel_id",
        Entity_override_pair_w_rel_id
    },
    {
        "override_pair_w_ids",
        Entity_override_pair_w_ids
    },
    {
        "set_override",
        Entity_set_override
    },
    {
        "set_override_lvalue",
        Entity_set_override_lvalue
    },
    {
        "set_override_pair",
        Entity_set_override_pair
    },
    {
        "set_override_pair_w_tgt_id",
        Entity_set_override_pair_w_tgt_id
    },
    {
        "set_override_pair_w_rel_tag",
        Entity_set_override_pair_w_rel_tag
    },
    {
        "emplace_override",
        Entity_emplace_override
    },
    {
        "emplace_override_pair",
        Entity_emplace_override_pair
    },
    {
        "path",
        Entity_path
    },
    {
        "path_from",
        Entity_path_from
    },
    {
        "path_from_type",
        Entity_path_from_type
    },
    {
        "path_custom_sep",
        Entity_path_custom_sep
    },
    {
        "path_from_custom_sep",
        Entity_path_from_custom_sep
    },
    {
        "path_from_type_custom_sep",
        Entity_path_from_type_custom_sep
    },
    {
        "implicit_name_to_char",
        Entity_implicit_name_to_char
    },
    {
        "implicit_path_to_char",
        Entity_implicit_path_to_char
    },
    {
        "implicit_type_str_to_char",
        Entity_implicit_type_str_to_char
    },
    {
        "entity_to_entity_view",
        Entity_entity_to_entity_view
    },
    {
        "entity_view_to_entity_world",
        Entity_entity_view_to_entity_world
    },
    {
        "entity_view_to_entity_stage",
        Entity_entity_view_to_entity_stage
    },
    {
        "entity_view_to_entity_default_stage",
        Entity_entity_view_to_entity_default_stage
    },
    {
        "entity_to_entity_default_stage",
        Entity_entity_to_entity_default_stage
    },
    {
        "entity_to_entity_non_default_stage",
        Entity_entity_to_entity_non_default_stage
    },
    {
        "create_entity_view_from_stage",
        Entity_create_entity_view_from_stage
    },
    {
        "set_template",
        Entity_set_template
    },
    {
        "get_1_component_w_callback",
        Entity_get_1_component_w_callback
    },
    {
        "get_2_components_w_callback",
        Entity_get_2_components_w_callback
    },
    {
        "set_1_component_w_callback",
        Entity_set_1_component_w_callback
    },
    {
        "set_2_components_w_callback",
        Entity_set_2_components_w_callback
    },
    {
        "set_3_components_w_callback",
        Entity_set_3_components_w_callback
    },
    {
        "ensure_1_component_w_callback",
        Entity_ensure_1_component_w_callback
    },
    {
        "ensure_2_components_w_callback",
        Entity_ensure_2_components_w_callback
    },
    {
        "get_component_w_callback_nested",
        Entity_get_component_w_callback_nested
    },
    {
        "ensure_component_w_callback_nested",
        Entity_ensure_component_w_callback_nested
    },
    {
        "defer_set_1_component",
        Entity_defer_set_1_component
    },
    {
        "defer_set_2_components",
        Entity_defer_set_2_components
    },
    {
        "defer_set_3_components",
        Entity_defer_set_3_components
    },
    {
        "set_2_w_on_set",
        Entity_set_2_w_on_set
    },
    {
        "defer_set_2_w_on_set",
        Entity_defer_set_2_w_on_set
    },
    {
        "set_2_after_fluent",
        Entity_set_2_after_fluent
    },
    {
        "set_2_before_fluent",
        Entity_set_2_before_fluent
    },
    {
        "set_2_after_set_1",
        Entity_set_2_after_set_1
    },
    {
        "set_2_after_set_2",
        Entity_set_2_after_set_2
    },
    {
        "with_scope",
        Entity_with_scope
    },
    {
        "with_scope_nested",
        Entity_with_scope_nested
    },
    {
        "with_scope_nested_same_name_as_parent",
        Entity_with_scope_nested_same_name_as_parent
    },
    {
        "scope_after_builder_method",
        Entity_scope_after_builder_method
    },
    {
        "scope_before_builder_method",
        Entity_scope_before_builder_method
    },
    {
        "no_recursive_lookup",
        Entity_no_recursive_lookup
    },
    {
        "defer_new_w_name",
        Entity_defer_new_w_name
    },
    {
        "defer_new_w_nested_name",
        Entity_defer_new_w_nested_name
    },
    {
        "defer_new_w_scope_name",
        Entity_defer_new_w_scope_name
    },
    {
        "defer_new_w_scope_nested_name",
        Entity_defer_new_w_scope_nested_name
    },
    {
        "defer_new_w_deferred_scope_nested_name",
        Entity_defer_new_w_deferred_scope_nested_name
    },
    {
        "defer_new_w_scope",
        Entity_defer_new_w_scope
    },
    {
        "defer_suspend_resume",
        Entity_defer_suspend_resume
    },
    {
        "defer_ensure",
        Entity_defer_ensure
    },
    {
        "entity_id_str",
        Entity_entity_id_str
    },
    {
        "pair_id_str",
        Entity_pair_id_str
    },
    {
        "role_id_str",
        Entity_role_id_str
    },
    {
        "id_str_from_entity_view",
        Entity_id_str_from_entity_view
    },
    {
        "id_str_from_entity",
        Entity_id_str_from_entity
    },
    {
        "null_entity",
        Entity_null_entity
    },
    {
        "null_entity_w_world",
        Entity_null_entity_w_world
    },
    {
        "null_entity_w_0",
        Entity_null_entity_w_0
    },
    {
        "null_entity_w_world_w_0",
        Entity_null_entity_w_world_w_0
    },
    {
        "entity_view_null_entity",
        Entity_entity_view_null_entity
    },
    {
        "entity_view_null_entity_w_world",
        Entity_entity_view_null_entity_w_world
    },
    {
        "entity_view_null_entity_w_0",
        Entity_entity_view_null_entity_w_0
    },
    {
        "entity_view_null_entity_w_world_w_0",
        Entity_entity_view_null_entity_w_world_w_0
    },
    {
        "is_wildcard",
        Entity_is_wildcard
    },
    {
        "has_id_t",
        Entity_has_id_t
    },
    {
        "has_pair_id_t",
        Entity_has_pair_id_t
    },
    {
        "has_pair_id_t_w_type",
        Entity_has_pair_id_t_w_type
    },
    {
        "has_id",
        Entity_has_id
    },
    {
        "has_pair_id",
        Entity_has_pair_id
    },
    {
        "has_pair_id_w_type",
        Entity_has_pair_id_w_type
    },
    {
        "has_wildcard_id",
        Entity_has_wildcard_id
    },
    {
        "has_wildcard_pair_id",
        Entity_has_wildcard_pair_id
    },
    {
        "owns_id_t",
        Entity_owns_id_t
    },
    {
        "owns_pair_id_t",
        Entity_owns_pair_id_t
    },
    {
        "owns_pair_id_t_w_type",
        Entity_owns_pair_id_t_w_type
    },
    {
        "owns_id",
        Entity_owns_id
    },
    {
        "owns_pair_id",
        Entity_owns_pair_id
    },
    {
        "owns_pair_id_w_type",
        Entity_owns_pair_id_w_type
    },
    {
        "owns_wildcard_id",
        Entity_owns_wildcard_id
    },
    {
        "owns_wildcard_pair",
        Entity_owns_wildcard_pair
    },
    {
        "id_from_world",
        Entity_id_from_world
    },
    {
        "id_pair_from_world",
        Entity_id_pair_from_world
    },
    {
        "id_value_pair_is_pair",
        Entity_id_value_pair_is_pair
    },
    {
        "id_value_pair_is_pair_no_world",
        Entity_id_value_pair_is_pair_no_world
    },
    {
        "id_value_pair_from_world",
        Entity_id_value_pair_from_world
    },
    {
        "id_default_from_world",
        Entity_id_default_from_world
    },
    {
        "is_a",
        Entity_is_a
    },
    {
        "is_a_w_type",
        Entity_is_a_w_type
    },
    {
        "child_of",
        Entity_child_of
    },
    {
        "child_of_w_type",
        Entity_child_of_w_type
    },
    {
        "child",
        Entity_child
    },
    {
        "child_custom_rel",
        Entity_child_custom_rel
    },
    {
        "child_custom_type",
        Entity_child_custom_type
    },
    {
        "id_get_entity",
        Entity_id_get_entity
    },
    {
        "id_get_invalid_entity",
        Entity_id_get_invalid_entity
    },
    {
        "each_in_stage",
        Entity_each_in_stage
    },
    {
        "each_w_dont_fragment_component",
        Entity_each_w_dont_fragment_component
    },
    {
        "each_w_dont_fragment_tag",
        Entity_each_w_dont_fragment_tag
    },
    {
        "each_w_dont_fragment_pair",
        Entity_each_w_dont_fragment_pair
    },
    {
        "each_w_only_dont_fragment",
        Entity_each_w_only_dont_fragment
    },
    {
        "each_w_only_dont_fragment_tag",
        Entity_each_w_only_dont_fragment_tag
    },
    {
        "each_w_only_dont_fragment_pair",
        Entity_each_w_only_dont_fragment_pair
    },
    {
        "each_pair_w_dont_fragment_mixed",
        Entity_each_pair_w_dont_fragment_mixed
    },
    {
        "each_rel_w_dont_fragment_mixed",
        Entity_each_rel_w_dont_fragment_mixed
    },
    {
        "each_pair_w_dont_fragment",
        Entity_each_pair_w_dont_fragment
    },
    {
        "each_rel_w_dont_fragment",
        Entity_each_rel_w_dont_fragment
    },
    {
        "each_rel_w_dont_fragment_exclusive",
        Entity_each_rel_w_dont_fragment_exclusive
    },
    {
        "each_rel_w_dont_fragment_many_records",
        Entity_each_rel_w_dont_fragment_many_records
    },
    {
        "each_pair_w_dont_fragment_concrete",
        Entity_each_pair_w_dont_fragment_concrete
    },
    {
        "each_rel_w_dont_fragment_target",
        Entity_each_rel_w_dont_fragment_target
    },
    {
        "each_rel_w_dont_fragment_target_no_duplicates",
        Entity_each_rel_w_dont_fragment_target_no_duplicates
    },
    {
        "each_rel_w_dont_fragment_after_remove",
        Entity_each_rel_w_dont_fragment_after_remove
    },
    {
        "each_rel_w_dont_fragment_deleted_rel",
        Entity_each_rel_w_dont_fragment_deleted_rel
    },
    {
        "each_w_dont_fragment_target_no_duplicates",
        Entity_each_w_dont_fragment_target_no_duplicates
    },
    {
        "each_wildcard_rel_w_dont_fragment_target_no_duplicates",
        Entity_each_wildcard_rel_w_dont_fragment_target_no_duplicates
    },
    {
        "each_dont_fragment_rel_w_component_target",
        Entity_each_dont_fragment_rel_w_component_target
    },
    {
        "iter_recycled_parent",
        Entity_iter_recycled_parent
    },
    {
        "get_lambda_from_stage",
        Entity_get_lambda_from_stage
    },
    {
        "default_ctor",
        Entity_default_ctor
    },
    {
        "get_obj_by_template",
        Entity_get_obj_by_template
    },
    {
        "create_named_twice_deferred",
        Entity_create_named_twice_deferred
    },
    {
        "clone",
        Entity_clone
    },
    {
        "clone_w_value",
        Entity_clone_w_value
    },
    {
        "clone_to_existing",
        Entity_clone_to_existing
    },
    {
        "clone_to_existing_overlap",
        Entity_clone_to_existing_overlap
    },
    {
        "set_doc_name",
        Entity_set_doc_name
    },
    {
        "set_doc_brief",
        Entity_set_doc_brief
    },
    {
        "set_doc_detail",
        Entity_set_doc_detail
    },
    {
        "set_doc_link",
        Entity_set_doc_link
    },
    {
        "entity_w_root_name",
        Entity_entity_w_root_name
    },
    {
        "entity_w_root_name_from_scope",
        Entity_entity_w_root_name_from_scope
    },
    {
        "entity_w_type",
        Entity_entity_w_type
    },
    {
        "entity_w_nested_type",
        Entity_entity_w_nested_type
    },
    {
        "entity_w_type_defer",
        Entity_entity_w_type_defer
    },
    {
        "prefab_w_type",
        Entity_prefab_w_type
    },
    {
        "prefab_hierarchy_w_types",
        Entity_prefab_hierarchy_w_types
    },
    {
        "prefab_hierarchy_w_root_types",
        Entity_prefab_hierarchy_w_root_types
    },
    {
        "prefab_hierarchy_w_child_override",
        Entity_prefab_hierarchy_w_child_override
    },
    {
        "entity_array",
        Entity_entity_array
    },
    {
        "add_if_true_T",
        Entity_add_if_true_T
    },
    {
        "add_if_false_T",
        Entity_add_if_false_T
    },
    {
        "add_if_true_id",
        Entity_add_if_true_id
    },
    {
        "add_if_false_id",
        Entity_add_if_false_id
    },
    {
        "add_if_true_R_O",
        Entity_add_if_true_R_O
    },
    {
        "add_if_false_R_O",
        Entity_add_if_false_R_O
    },
    {
        "add_if_true_R_o",
        Entity_add_if_true_R_o
    },
    {
        "add_if_false_R_o",
        Entity_add_if_false_R_o
    },
    {
        "add_if_true_r_o",
        Entity_add_if_true_r_o
    },
    {
        "add_if_exclusive_r_o",
        Entity_add_if_exclusive_r_o
    },
    {
        "add_if_exclusive_R_o",
        Entity_add_if_exclusive_R_o
    },
    {
        "add_if_exclusive_R_O",
        Entity_add_if_exclusive_R_O
    },
    {
        "add_if_pair_w_0_object",
        Entity_add_if_pair_w_0_object
    },
    {
        "children_w_custom_relation",
        Entity_children_w_custom_relation
    },
    {
        "children_w_custom_relation_type",
        Entity_children_w_custom_relation_type
    },
    {
        "children_w_this",
        Entity_children_w_this
    },
    {
        "children_w_wildcard",
        Entity_children_w_wildcard
    },
    {
        "children_w_any",
        Entity_children_w_any
    },
    {
        "children_from_root",
        Entity_children_from_root
    },
    {
        "children_from_root_world",
        Entity_children_from_root_world
    },
    {
        "get_depth",
        Entity_get_depth
    },
    {
        "get_depth_w_type",
        Entity_get_depth_w_type
    },
    {
        "to_view",
        Entity_to_view
    },
    {
        "to_view_from_stage",
        Entity_to_view_from_stage
    },
    {
        "set_alias",
        Entity_set_alias
    },
    {
        "emplace_w_observer",
        Entity_emplace_w_observer
    },
    {
        "scoped_world",
        Entity_scoped_world
    },
    {
        "entity_lookup_not_recursive",
        Entity_entity_lookup_not_recursive
    },
    {
        "world_lookup_not_recursive",
        Entity_world_lookup_not_recursive
    },
    {
        "world_lookup_custom_sep",
        Entity_world_lookup_custom_sep
    },
    {
        "world_lookup_custom_root_sep",
        Entity_world_lookup_custom_root_sep
    },
    {
        "depends_on",
        Entity_depends_on
    },
    {
        "depends_on_type",
        Entity_depends_on_type
    },
    {
        "const_entity_add_remove",
        Entity_const_entity_add_remove
    },
    {
        "const_entity_set",
        Entity_const_entity_set
    },
    {
        "const_entity_get_mut",
        Entity_const_entity_get_mut
    },
    {
        "const_entity_ensure",
        Entity_const_entity_ensure
    },
    {
        "const_entity_destruct",
        Entity_const_entity_destruct
    },
    {
        "const_entity_emit_after_build",
        Entity_const_entity_emit_after_build
    },
    {
        "const_entity_set_doc",
        Entity_const_entity_set_doc
    },
    {
        "set_sparse",
        Entity_set_sparse
    },
    {
        "insert_1_sparse",
        Entity_insert_1_sparse
    },
    {
        "insert_2_w_1_sparse",
        Entity_insert_2_w_1_sparse
    },
    {
        "insert_1_dont_fragment",
        Entity_insert_1_dont_fragment
    },
    {
        "insert_2_w_1_dont_fragment",
        Entity_insert_2_w_1_dont_fragment
    },
    {
        "emplace_sparse",
        Entity_emplace_sparse
    },
    {
        "override_sparse",
        Entity_override_sparse
    },
    {
        "delete_w_override_sparse",
        Entity_delete_w_override_sparse
    },
    {
        "get_pair_second_invalid_type",
        Entity_get_pair_second_invalid_type
    },
    {
        "get_mut_pair_second_invalid_type",
        Entity_get_mut_pair_second_invalid_type
    },
    {
        "ensure_pair_second_invalid_type",
        Entity_ensure_pair_second_invalid_type
    },
    {
        "set_pair_second_invalid_type",
        Entity_set_pair_second_invalid_type
    },
    {
        "get_ref_pair_second_invalid_type",
        Entity_get_ref_pair_second_invalid_type
    },
    {
        "iter_type",
        Entity_iter_type
    },
    {
        "iter_empty_type",
        Entity_iter_empty_type
    },
    {
        "untyped_component_use_low_id",
        Entity_untyped_component_use_low_id
    },
    {
        "add_remove_enum_component",
        Entity_add_remove_enum_component
    },
    {
        "on_replace_w_get_mut",
        Entity_on_replace_w_get_mut
    },
    {
        "on_replace_w_ensure",
        Entity_on_replace_w_ensure
    },
    {
        "on_replace_w_emplace",
        Entity_on_replace_w_emplace
    },
    {
        "on_replace_w_set",
        Entity_on_replace_w_set
    },
    {
        "on_replace_w_set_existing",
        Entity_on_replace_w_set_existing
    },
    {
        "on_replace_w_assign",
        Entity_on_replace_w_assign
    },
    {
        "on_replace_w_assign_existing",
        Entity_on_replace_w_assign_existing
    },
    {
        "defer_on_replace_w_set",
        Entity_defer_on_replace_w_set
    },
    {
        "defer_on_replace_w_set_twice",
        Entity_defer_on_replace_w_set_twice
    },
    {
        "defer_on_replace_w_set_existing",
        Entity_defer_on_replace_w_set_existing
    },
    {
        "defer_on_replace_w_set_existing_twice",
        Entity_defer_on_replace_w_set_existing_twice
    },
    {
        "defer_on_replace_w_set_batched",
        Entity_defer_on_replace_w_set_batched
    },
    {
        "defer_on_replace_w_set_batched_twice",
        Entity_defer_on_replace_w_set_batched_twice
    },
    {
        "defer_on_replace_w_set_batched_existing",
        Entity_defer_on_replace_w_set_batched_existing
    },
    {
        "defer_on_replace_w_set_batched_existing_twice",
        Entity_defer_on_replace_w_set_batched_existing_twice
    },
    {
        "defer_on_replace_w_assign",
        Entity_defer_on_replace_w_assign
    },
    {
        "defer_on_replace_w_assign_existing",
        Entity_defer_on_replace_w_assign_existing
    },
    {
        "defer_on_replace_w_assign_existing_twice",
        Entity_defer_on_replace_w_assign_existing_twice
    },
    {
        "defer_on_replace_w_assign_batched_existing",
        Entity_defer_on_replace_w_assign_batched_existing
    },
    {
        "defer_on_replace_w_assign_batched_existing_twice",
        Entity_defer_on_replace_w_assign_batched_existing_twice
    },
    {
        "set_lvalue_to_mutable",
        Entity_set_lvalue_to_mutable
    },
    {
        "set_lvalue_to_const",
        Entity_set_lvalue_to_const
    },
    {
        "set_rvalue",
        Entity_set_rvalue
    },
    {
        "assign_rvalue",
        Entity_assign_rvalue
    },
    {
        "set_non_copy_assignable",
        Entity_set_non_copy_assignable
    },
    {
        "set_non_copy_assignable_w_move_assign",
        Entity_set_non_copy_assignable_w_move_assign
    },
    {
        "assign_non_copy_assignable",
        Entity_assign_non_copy_assignable
    },
    {
        "assign_non_copy_assignable_w_move_assign",
        Entity_assign_non_copy_assignable_w_move_assign
    },
    {
        "set_parent",
        Entity_set_parent
    },
    {
        "defer_set_parent",
        Entity_defer_set_parent
    },
    {
        "set_change_parent",
        Entity_set_change_parent
    },
    {
        "defer_set_change_parent",
        Entity_defer_set_change_parent
    },
    {
        "assign_parent",
        Entity_assign_parent
    },
    {
        "defer_assign_parent",
        Entity_defer_assign_parent
    },
    {
        "set_parent_on_stage",
        Entity_set_parent_on_stage
    },
    {
        "assign_parent_on_stage",
        Entity_assign_parent_on_stage
    },
    {
        "entity_w_childof",
        Entity_entity_w_childof
    },
    {
        "entity_w_childof_w_name",
        Entity_entity_w_childof_w_name
    },
    {
        "entity_w_childof_w_name_existing_w_name",
        Entity_entity_w_childof_w_name_existing_w_name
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
        "entity_w_parent_w_name_existing_w_name",
        Entity_entity_w_parent_w_name_existing_w_name
    },
    {
        "prefab_w_childof",
        Entity_prefab_w_childof
    },
    {
        "prefab_w_childof_w_name",
        Entity_prefab_w_childof_w_name
    },
    {
        "prefab_w_childof_w_name_existing_w_name",
        Entity_prefab_w_childof_w_name_existing_w_name
    },
    {
        "prefab_w_parent",
        Entity_prefab_w_parent
    },
    {
        "prefab_w_parent_w_name",
        Entity_prefab_w_parent_w_name
    },
    {
        "prefab_w_parent_w_name_existing_w_name",
        Entity_prefab_w_parent_w_name_existing_w_name
    },
    {
        "defer_set_parent_to_deleted",
        Entity_defer_set_parent_to_deleted
    },
    {
        "defer_set_parent_to_deleted_batched",
        Entity_defer_set_parent_to_deleted_batched
    },
    {
        "defer_set_existing_parent_to_deleted",
        Entity_defer_set_existing_parent_to_deleted
    },
    {
        "defer_set_existing_parent_to_deleted_batched",
        Entity_defer_set_existing_parent_to_deleted_batched
    },
    {
        "defer_assign_parent_to_deleted",
        Entity_defer_assign_parent_to_deleted
    },
    {
        "defer_assign_parent_to_deleted_batched",
        Entity_defer_assign_parent_to_deleted_batched
    },
    {
        "set_w_implicit_conversion",
        Entity_set_w_implicit_conversion
    },
    {
        "set_unique_ptr_w_derived",
        Entity_set_unique_ptr_w_derived
    },
    {
        "assign_w_implicit_conversion",
        Entity_assign_w_implicit_conversion
    },
    {
        "set_auto_override_w_implicit_conversion",
        Entity_set_auto_override_w_implicit_conversion
    },
    {
        "children_w_captured_vector_2_tables",
        Entity_children_w_captured_vector_2_tables
    },
    {
        "children_w_lvalue_functor_2_tables",
        Entity_children_w_lvalue_functor_2_tables
    },
    {
        "children_w_rel_lvalue_functor_2_tables",
        Entity_children_w_rel_lvalue_functor_2_tables
    },
    {
        "insert_w_observer_that_removes",
        Entity_insert_w_observer_that_removes
    },
    {
        "insert_w_observer_that_deletes",
        Entity_insert_w_observer_that_deletes
    },
    {
        "entity_type_w_invalid_id_name",
        Entity_entity_type_w_invalid_id_name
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
        "set_child_order",
        OrderedChildren_set_child_order
    }
};

bake_test_case Pairs_testcases[] = {
    {
        "add_component_pair",
        Pairs_add_component_pair
    },
    {
        "add_tag_pair",
        Pairs_add_tag_pair
    },
    {
        "add_tag_pair_to_tag",
        Pairs_add_tag_pair_to_tag
    },
    {
        "remove_component_pair",
        Pairs_remove_component_pair
    },
    {
        "remove_tag_pair",
        Pairs_remove_tag_pair
    },
    {
        "remove_tag_pair_to_tag",
        Pairs_remove_tag_pair_to_tag
    },
    {
        "set_component_pair",
        Pairs_set_component_pair
    },
    {
        "set_tag_pair",
        Pairs_set_tag_pair
    },
    {
        "system_1_pair_instance",
        Pairs_system_1_pair_instance
    },
    {
        "system_2_pair_instances",
        Pairs_system_2_pair_instances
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
        "ensure_pair",
        Pairs_ensure_pair
    },
    {
        "ensure_pair_existing",
        Pairs_ensure_pair_existing
    },
    {
        "ensure_pair_tag",
        Pairs_ensure_pair_tag
    },
    {
        "ensure_pair_tag_existing",
        Pairs_ensure_pair_tag_existing
    },
    {
        "ensure_R_tag_O",
        Pairs_ensure_R_tag_O
    },
    {
        "get_relation_from_id",
        Pairs_get_relation_from_id
    },
    {
        "get_second_from_id",
        Pairs_get_second_from_id
    },
    {
        "get_recycled_relation_from_id",
        Pairs_get_recycled_relation_from_id
    },
    {
        "get_recycled_object_from_id",
        Pairs_get_recycled_object_from_id
    },
    {
        "get_rel_obj",
        Pairs_get_rel_obj
    },
    {
        "get_rel_obj_id",
        Pairs_get_rel_obj_id
    },
    {
        "get_rel_obj_id_t",
        Pairs_get_rel_obj_id_t
    },
    {
        "get_R_obj",
        Pairs_get_R_obj
    },
    {
        "get_R_obj_id",
        Pairs_get_R_obj_id
    },
    {
        "get_R_obj_id_t",
        Pairs_get_R_obj_id_t
    },
    {
        "get_R_O",
        Pairs_get_R_O
    },
    {
        "get_R_tag_O",
        Pairs_get_R_tag_O
    },
    {
        "get_second",
        Pairs_get_second
    },
    {
        "get_second_id",
        Pairs_get_second_id
    },
    {
        "get_second_id_t",
        Pairs_get_second_id_t
    },
    {
        "each",
        Pairs_each
    },
    {
        "each_pair",
        Pairs_each_pair
    },
    {
        "each_pair_by_type",
        Pairs_each_pair_by_type
    },
    {
        "each_pair_w_isa",
        Pairs_each_pair_w_isa
    },
    {
        "each_pair_w_recycled_rel",
        Pairs_each_pair_w_recycled_rel
    },
    {
        "each_pair_w_recycled_obj",
        Pairs_each_pair_w_recycled_obj
    },
    {
        "match_pair",
        Pairs_match_pair
    },
    {
        "match_pair_obj_wildcard",
        Pairs_match_pair_obj_wildcard
    },
    {
        "match_pair_rel_wildcard",
        Pairs_match_pair_rel_wildcard
    },
    {
        "match_pair_both_wildcard",
        Pairs_match_pair_both_wildcard
    },
    {
        "has_tag_w_object",
        Pairs_has_tag_w_object
    },
    {
        "has_second_tag",
        Pairs_has_second_tag
    },
    {
        "add_pair_type",
        Pairs_add_pair_type
    },
    {
        "remove_pair_type",
        Pairs_remove_pair_type
    },
    {
        "set_pair_type",
        Pairs_set_pair_type
    },
    {
        "has_pair_type",
        Pairs_has_pair_type
    },
    {
        "get_1_pair_arg",
        Pairs_get_1_pair_arg
    },
    {
        "get_2_pair_arg",
        Pairs_get_2_pair_arg
    },
    {
        "set_1_pair_arg",
        Pairs_set_1_pair_arg
    },
    {
        "set_2_pair_arg",
        Pairs_set_2_pair_arg
    },
    {
        "get_inline_pair_type",
        Pairs_get_inline_pair_type
    },
    {
        "set_inline_pair_type",
        Pairs_set_inline_pair_type
    },
    {
        "get_pair_type_object",
        Pairs_get_pair_type_object
    },
    {
        "set_pair_type_object",
        Pairs_set_pair_type_object
    },
    {
        "set_get_second_variants",
        Pairs_set_get_second_variants
    },
    {
        "get_object_for_type_self",
        Pairs_get_object_for_type_self
    },
    {
        "get_object_for_type_base",
        Pairs_get_object_for_type_base
    },
    {
        "get_object_for_id_self",
        Pairs_get_object_for_id_self
    },
    {
        "get_object_for_id_base",
        Pairs_get_object_for_id_base
    },
    {
        "get_object_for_id_not_found",
        Pairs_get_object_for_id_not_found
    },
    {
        "deref_pair",
        Pairs_deref_pair
    },
    {
        "deref_const_pair",
        Pairs_deref_const_pair
    },
    {
        "deref_pair_obj",
        Pairs_deref_pair_obj
    },
    {
        "deref_const_pair_obj",
        Pairs_deref_const_pair_obj
    },
    {
        "set_R_existing_value",
        Pairs_set_R_existing_value
    },
    {
        "symmetric_w_childof",
        Pairs_symmetric_w_childof
    },
    {
        "modified_tag_second",
        Pairs_modified_tag_second
    },
    {
        "modified_tag_first",
        Pairs_modified_tag_first
    },
    {
        "childof_and_traversable_rel_in_opposite_directions",
        Pairs_childof_and_traversable_rel_in_opposite_directions
    },
    {
        "2_traversable_rels_in_opposite_directions",
        Pairs_2_traversable_rels_in_opposite_directions
    }
};

bake_test_case Enum_testcases[] = {
    {
        "standard_enum_reflection",
        Enum_standard_enum_reflection
    },
    {
        "sparse_enum_reflection",
        Enum_sparse_enum_reflection
    },
    {
        "bitmask_enum_reflection",
        Enum_bitmask_enum_reflection
    },
    {
        "bitmask_enum_with_type_reflection",
        Enum_bitmask_enum_with_type_reflection
    },
    {
        "enum_with_mixed_constants_and_bitmask",
        Enum_enum_with_mixed_constants_and_bitmask
    },
    {
        "enum_class_reflection",
        Enum_enum_class_reflection
    },
    {
        "prefixed_enum_reflection",
        Enum_prefixed_enum_reflection
    },
    {
        "constant_with_num_reflection",
        Enum_constant_with_num_reflection
    },
    {
        "get_constant_id",
        Enum_get_constant_id
    },
    {
        "add_enum_constant",
        Enum_add_enum_constant
    },
    {
        "add_enum_constant_explicit",
        Enum_add_enum_constant_explicit
    },
    {
        "add_enum_class_constant",
        Enum_add_enum_class_constant
    },
    {
        "add_singleton_enum_constant",
        Enum_add_singleton_enum_constant
    },
    {
        "replace_enum_constants",
        Enum_replace_enum_constants
    },
    {
        "has_enum",
        Enum_has_enum
    },
    {
        "has_enum_wildcard",
        Enum_has_enum_wildcard
    },
    {
        "get_constant",
        Enum_get_constant
    },
    {
        "remove_enum",
        Enum_remove_enum
    },
    {
        "remove_wildcard",
        Enum_remove_wildcard
    },
    {
        "enum_as_component",
        Enum_enum_as_component
    },
    {
        "query_enum_wildcard",
        Enum_query_enum_wildcard
    },
    {
        "query_enum_constant",
        Enum_query_enum_constant
    },
    {
        "query_singleton_enum_constant",
        Enum_query_singleton_enum_constant
    },
    {
        "query_singleton_enum_constant_or",
        Enum_query_singleton_enum_constant_or
    },
    {
        "enum_type_from_stage",
        Enum_enum_type_from_stage
    },
    {
        "add_enum_from_stage",
        Enum_add_enum_from_stage
    },
    {
        "enum_w_2_worlds",
        Enum_enum_w_2_worlds
    },
    {
        "add_enum_constant_w_tag",
        Enum_add_enum_constant_w_tag
    },
    {
        "remove_enum_constant_w_tag",
        Enum_remove_enum_constant_w_tag
    },
    {
        "set_enum_constant_w_tag",
        Enum_set_enum_constant_w_tag
    },
    {
        "add_union_enum",
        Enum_add_union_enum
    },
    {
        "add_2_union_enums",
        Enum_add_2_union_enums
    },
    {
        "add_2_union_enums_reverse",
        Enum_add_2_union_enums_reverse
    },
    {
        "constant_from_entity",
        Enum_constant_from_entity
    },
    {
        "add_if",
        Enum_add_if
    },
    {
        "add_if_other",
        Enum_add_if_other
    },
    {
        "query_union_enum",
        Enum_query_union_enum
    },
    {
        "component_registered_as_enum",
        Enum_component_registered_as_enum
    },
    {
        "mixed_auto_manual_constants",
        Enum_mixed_auto_manual_constants
    },
    {
        "enum_class_mixed_auto_manual_constants",
        Enum_enum_class_mixed_auto_manual_constants
    },
    {
        "enum_child_count",
        Enum_enum_child_count
    },
    {
        "multi_world_constant_ids",
        Enum_multi_world_constant_ids
    },
    {
        "empty_enum",
        Enum_empty_enum
    },
    {
        "enum_w_one_constant_index_of",
        Enum_enum_w_one_constant_index_of
    },
    {
        "enum_i8",
        Enum_enum_i8
    },
    {
        "enum_i16",
        Enum_enum_i16
    },
    {
        "enum_i32",
        Enum_enum_i32
    },
    {
        "enum_i64",
        Enum_enum_i64
    },
    {
        "enum_u8",
        Enum_enum_u8
    },
    {
        "enum_u16",
        Enum_enum_u16
    },
    {
        "enum_u32",
        Enum_enum_u32
    },
    {
        "enum_u64",
        Enum_enum_u64
    },
    {
        "runtime_type_constant_u8_template",
        Enum_runtime_type_constant_u8_template
    },
    {
        "multithreaded_enum_registration",
        Enum_multithreaded_enum_registration
    }
};

bake_test_case Union_testcases[] = {
    {
        "add_case",
        Union_add_case
    },
    {
        "get_case",
        Union_get_case
    },
    {
        "add_switch_w_type",
        Union_add_switch_w_type
    },
    {
        "add_remove_switch_w_type",
        Union_add_remove_switch_w_type
    },
    {
        "switch_enum_type",
        Union_switch_enum_type
    }
};

bake_test_case Paths_testcases[] = {
    {
        "name",
        Paths_name
    },
    {
        "path_depth_1",
        Paths_path_depth_1
    },
    {
        "path_depth_2",
        Paths_path_depth_2
    },
    {
        "entity_lookup_name",
        Paths_entity_lookup_name
    },
    {
        "entity_lookup_depth_1",
        Paths_entity_lookup_depth_1
    },
    {
        "entity_lookup_depth_2",
        Paths_entity_lookup_depth_2
    },
    {
        "entity_lookup_from_0",
        Paths_entity_lookup_from_0
    },
    {
        "entity_lookup_from_0_w_world",
        Paths_entity_lookup_from_0_w_world
    },
    {
        "alias_component",
        Paths_alias_component
    },
    {
        "alias_scoped_component",
        Paths_alias_scoped_component
    },
    {
        "alias_scoped_component_w_name",
        Paths_alias_scoped_component_w_name
    },
    {
        "alias_entity",
        Paths_alias_entity
    },
    {
        "alias_entity_by_name",
        Paths_alias_entity_by_name
    },
    {
        "alias_entity_by_scoped_name",
        Paths_alias_entity_by_scoped_name
    },
    {
        "alias_entity_empty",
        Paths_alias_entity_empty
    },
    {
        "id_from_str_0_entity",
        Paths_id_from_str_0_entity
    },
    {
        "id_from_str_entity_from_str",
        Paths_id_from_str_entity_from_str
    },
    {
        "id_from_str_unresolved_entity_from_str",
        Paths_id_from_str_unresolved_entity_from_str
    },
    {
        "id_from_str_scoped_entity_from_str",
        Paths_id_from_str_scoped_entity_from_str
    },
    {
        "id_from_str_template_entity_from_str",
        Paths_id_from_str_template_entity_from_str
    },
    {
        "id_from_str_pair_from_str",
        Paths_id_from_str_pair_from_str
    },
    {
        "id_from_str_unresolved_pair_from_str",
        Paths_id_from_str_unresolved_pair_from_str
    },
    {
        "id_from_str_wildcard_pair_from_str",
        Paths_id_from_str_wildcard_pair_from_str
    },
    {
        "id_from_str_any_pair_from_str",
        Paths_id_from_str_any_pair_from_str
    },
    {
        "id_from_str_invalid_pair",
        Paths_id_from_str_invalid_pair
    }
};

bake_test_case System_testcases[] = {
    {
        "iter",
        System_iter
    },
    {
        "iter_const",
        System_iter_const
    },
    {
        "iter_shared",
        System_iter_shared
    },
    {
        "iter_optional",
        System_iter_optional
    },
    {
        "each",
        System_each
    },
    {
        "each_const",
        System_each_const
    },
    {
        "each_shared",
        System_each_shared
    },
    {
        "each_optional",
        System_each_optional
    },
    {
        "signature",
        System_signature
    },
    {
        "signature_const",
        System_signature_const
    },
    {
        "signature_shared",
        System_signature_shared
    },
    {
        "signature_optional",
        System_signature_optional
    },
    {
        "copy_name_on_create",
        System_copy_name_on_create
    },
    {
        "nested_system",
        System_nested_system
    },
    {
        "empty_signature",
        System_empty_signature
    },
    {
        "iter_tag",
        System_iter_tag
    },
    {
        "each_tag",
        System_each_tag
    },
    {
        "set_interval",
        System_set_interval
    },
    {
        "order_by_type",
        System_order_by_type
    },
    {
        "order_by_id",
        System_order_by_id
    },
    {
        "get_query",
        System_get_query
    },
    {
        "add_from_each",
        System_add_from_each
    },
    {
        "delete_from_each",
        System_delete_from_each
    },
    {
        "add_from_each_world_handle",
        System_add_from_each_world_handle
    },
    {
        "new_from_each",
        System_new_from_each
    },
    {
        "add_from_iter",
        System_add_from_iter
    },
    {
        "delete_from_iter",
        System_delete_from_iter
    },
    {
        "add_from_iter_world_handle",
        System_add_from_iter_world_handle
    },
    {
        "new_from_iter",
        System_new_from_iter
    },
    {
        "each_w_mut_children_it",
        System_each_w_mut_children_it
    },
    {
        "readonly_children_iter",
        System_readonly_children_iter
    },
    {
        "rate_filter",
        System_rate_filter
    },
    {
        "self_rate_filter",
        System_self_rate_filter
    },
    {
        "update_rate_filter",
        System_update_rate_filter
    },
    {
        "default_ctor",
        System_default_ctor
    },
    {
        "test_auto_defer_each",
        System_test_auto_defer_each
    },
    {
        "test_auto_defer_iter",
        System_test_auto_defer_iter
    },
    {
        "custom_pipeline",
        System_custom_pipeline
    },
    {
        "custom_pipeline_w_kind",
        System_custom_pipeline_w_kind
    },
    {
        "custom_pipeline_w_name",
        System_custom_pipeline_w_name
    },
    {
        "instanced_query_w_singleton_each",
        System_instanced_query_w_singleton_each
    },
    {
        "instanced_query_w_base_each",
        System_instanced_query_w_base_each
    },
    {
        "instanced_query_w_singleton_iter",
        System_instanced_query_w_singleton_iter
    },
    {
        "instanced_query_w_base_iter",
        System_instanced_query_w_base_iter
    },
    {
        "create_w_no_template_args",
        System_create_w_no_template_args
    },
    {
        "system_w_type_kind_type_pipeline",
        System_system_w_type_kind_type_pipeline
    },
    {
        "default_ctor",
        System_default_ctor
    },
    {
        "entity_ctor",
        System_entity_ctor
    },
    {
        "ensure_instanced_w_each",
        System_ensure_instanced_w_each
    },
    {
        "multithread_system_w_query_each",
        System_multithread_system_w_query_each
    },
    {
        "multithread_system_w_query_each_w_iter",
        System_multithread_system_w_query_each_w_iter
    },
    {
        "multithread_system_w_query_each_w_world",
        System_multithread_system_w_query_each_w_world
    },
    {
        "multithread_system_w_query_iter",
        System_multithread_system_w_query_iter
    },
    {
        "multithread_system_w_query_iter_w_iter",
        System_multithread_system_w_query_iter_w_iter
    },
    {
        "multithread_system_w_query_iter_w_world",
        System_multithread_system_w_query_iter_w_world
    },
    {
        "multithread_system_w_get_var",
        System_multithread_system_w_get_var
    },
    {
        "run_callback",
        System_run_callback
    },
    {
        "startup_system",
        System_startup_system
    },
    {
        "interval_tick_source",
        System_interval_tick_source
    },
    {
        "rate_tick_source",
        System_rate_tick_source
    },
    {
        "nested_rate_tick_source",
        System_nested_rate_tick_source
    },
    {
        "table_get",
        System_table_get
    },
    {
        "range_get",
        System_range_get
    },
    {
        "randomize_timers",
        System_randomize_timers
    },
    {
        "optional_pair_term",
        System_optional_pair_term
    },
    {
        "singleton_tick_source",
        System_singleton_tick_source
    },
    {
        "pipeline_step_with_kind_enum",
        System_pipeline_step_with_kind_enum
    },
    {
        "pipeline_step_depends_on_pipeline_step_with_enum",
        System_pipeline_step_depends_on_pipeline_step_with_enum
    },
    {
        "register_twice_w_each",
        System_register_twice_w_each
    },
    {
        "register_twice_w_run",
        System_register_twice_w_run
    },
    {
        "register_twice_w_run_each",
        System_register_twice_w_run_each
    },
    {
        "register_twice_w_each_run",
        System_register_twice_w_each_run
    },
    {
        "lookup_and_update_each",
        System_lookup_and_update_each
    },
    {
        "lookup_and_update_run",
        System_lookup_and_update_run
    },
    {
        "lookup_and_update_ctx",
        System_lookup_and_update_ctx
    },
    {
        "set_group",
        System_set_group
    },
    {
        "run_w_0_src_query",
        System_run_w_0_src_query
    },
    {
        "multithread_system_frame_offset",
        System_multithread_system_frame_offset
    },
    {
        "each_w_std_bind_entity",
        System_each_w_std_bind_entity
    },
    {
        "each_w_std_bind_front_entity",
        System_each_w_std_bind_front_entity
    },
    {
        "each_w_std_bind_back_entity",
        System_each_w_std_bind_back_entity
    }
};

bake_test_case Event_testcases[] = {
    {
        "evt_1_id_entity",
        Event_evt_1_id_entity
    },
    {
        "evt_2_ids_entity",
        Event_evt_2_ids_entity
    },
    {
        "evt_1_id_table",
        Event_evt_1_id_table
    },
    {
        "evt_2_ids_table",
        Event_evt_2_ids_table
    },
    {
        "evt_type",
        Event_evt_type
    },
    {
        "evt_1_component",
        Event_evt_1_component
    },
    {
        "evt_2_components",
        Event_evt_2_components
    },
    {
        "evt_void_ctx",
        Event_evt_void_ctx
    },
    {
        "evt_typed_ctx",
        Event_evt_typed_ctx
    },
    {
        "evt_implicit_typed_ctx",
        Event_evt_implicit_typed_ctx
    },
    {
        "evt_1_id_pair_rel_id_obj_id_entity",
        Event_evt_1_id_pair_rel_id_obj_id_entity
    },
    {
        "evt_1_id_pair_rel_obj_id_entity",
        Event_evt_1_id_pair_rel_obj_id_entity
    },
    {
        "evt_1_id_pair_rel_obj_entity",
        Event_evt_1_id_pair_rel_obj_entity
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
        "emit_custom_for_any",
        Event_emit_custom_for_any
    },
    {
        "entity_emit_event_id",
        Event_entity_emit_event_id
    },
    {
        "entity_emit_event_type",
        Event_entity_emit_event_type
    },
    {
        "entity_emit_event_w_payload",
        Event_entity_emit_event_w_payload
    },
    {
        "entity_emit_event_id_no_src",
        Event_entity_emit_event_id_no_src
    },
    {
        "entity_emit_event_type_no_src",
        Event_entity_emit_event_type_no_src
    },
    {
        "entity_emit_event_w_payload_no_src",
        Event_entity_emit_event_w_payload_no_src
    },
    {
        "entity_emit_event_w_payload_derived_event_type",
        Event_entity_emit_event_w_payload_derived_event_type
    },
    {
        "entity_emit_event_w_payload_derived_event_type_no_src",
        Event_entity_emit_event_w_payload_derived_event_type_no_src
    },
    {
        "enqueue_event",
        Event_enqueue_event
    },
    {
        "enqueue_entity_event",
        Event_enqueue_entity_event
    },
    {
        "enqueue_event_w_payload",
        Event_enqueue_event_w_payload
    },
    {
        "enqueue_entity_event_w_payload",
        Event_enqueue_entity_event_w_payload
    },
    {
        "enqueue_entity_from_readonly_world",
        Event_enqueue_entity_from_readonly_world
    },
    {
        "enqueue_entity_w_payload_from_readonly_world",
        Event_enqueue_entity_w_payload_from_readonly_world
    },
    {
        "enum_event",
        Event_enum_event
    },
    {
        "entity_observe_from_observer",
        Event_entity_observe_from_observer
    },
    {
        "entity_observe_from_immediate_system",
        Event_entity_observe_from_immediate_system
    }
};

bake_test_case Iterable_testcases[] = {
    {
        "page_each",
        Iterable_page_each
    },
    {
        "page_iter",
        Iterable_page_iter
    },
    {
        "worker_each",
        Iterable_worker_each
    },
    {
        "worker_iter",
        Iterable_worker_iter
    },
    {
        "frame_offset",
        Iterable_frame_offset
    },
    {
        "worker_frame_offset",
        Iterable_worker_frame_offset
    }
};

bake_test_case Query_testcases[] = {
    {
        "term_each_component",
        Query_term_each_component
    },
    {
        "term_each_tag",
        Query_term_each_tag
    },
    {
        "term_each_id",
        Query_term_each_id
    },
    {
        "term_each_pair_type",
        Query_term_each_pair_type
    },
    {
        "term_each_pair_id",
        Query_term_each_pair_id
    },
    {
        "term_each_pair_relation_wildcard",
        Query_term_each_pair_relation_wildcard
    },
    {
        "term_each_pair_object_wildcard",
        Query_term_each_pair_object_wildcard
    },
    {
        "term_each_sparse_component",
        Query_term_each_sparse_component
    },
    {
        "term_each_dont_fragment_component",
        Query_term_each_dont_fragment_component
    },
    {
        "term_each_dont_fragment_pair_object_wildcard",
        Query_term_each_dont_fragment_pair_object_wildcard
    },
    {
        "term_get_id",
        Query_term_get_id
    },
    {
        "term_get_subj",
        Query_term_get_subj
    },
    {
        "term_get_pred",
        Query_term_get_pred
    },
    {
        "term_get_obj",
        Query_term_get_obj
    },
    {
        "set_this_var",
        Query_set_this_var
    },
    {
        "run",
        Query_run
    },
    {
        "run_const",
        Query_run_const
    },
    {
        "run_shared",
        Query_run_shared
    },
    {
        "run_optional",
        Query_run_optional
    },
    {
        "run_sparse",
        Query_run_sparse
    },
    {
        "run_sparse_w_with",
        Query_run_sparse_w_with
    },
    {
        "run_dont_fragment",
        Query_run_dont_fragment
    },
    {
        "run_dont_fragment_w_with",
        Query_run_dont_fragment_w_with
    },
    {
        "run_dont_fragment_add",
        Query_run_dont_fragment_add
    },
    {
        "run_dont_fragment_add_remove",
        Query_run_dont_fragment_add_remove
    },
    {
        "run_dont_fragment_set",
        Query_run_dont_fragment_set
    },
    {
        "each",
        Query_each
    },
    {
        "each_const",
        Query_each_const
    },
    {
        "each_shared",
        Query_each_shared
    },
    {
        "each_optional",
        Query_each_optional
    },
    {
        "each_sparse",
        Query_each_sparse
    },
    {
        "each_sparse_w_with",
        Query_each_sparse_w_with
    },
    {
        "each_sparse_many",
        Query_each_sparse_many
    },
    {
        "each_dont_fragment",
        Query_each_dont_fragment
    },
    {
        "each_dont_fragment_w_with",
        Query_each_dont_fragment_w_with
    },
    {
        "each_dont_fragment_many",
        Query_each_dont_fragment_many
    },
    {
        "each_dont_fragment_add",
        Query_each_dont_fragment_add
    },
    {
        "each_dont_fragment_add_remove",
        Query_each_dont_fragment_add_remove
    },
    {
        "each_dont_fragment_set",
        Query_each_dont_fragment_set
    },
    {
        "signature",
        Query_signature
    },
    {
        "signature_const",
        Query_signature_const
    },
    {
        "signature_shared",
        Query_signature_shared
    },
    {
        "signature_optional",
        Query_signature_optional
    },
    {
        "query_single_pair",
        Query_query_single_pair
    },
    {
        "tag_w_each",
        Query_tag_w_each
    },
    {
        "shared_tag_w_each",
        Query_shared_tag_w_each
    },
    {
        "sort_by",
        Query_sort_by
    },
    {
        "changed",
        Query_changed
    },
    {
        "default_ctor",
        Query_default_ctor
    },
    {
        "default_ctor_no_assign",
        Query_default_ctor_no_assign
    },
    {
        "expr_w_template",
        Query_expr_w_template
    },
    {
        "query_type_w_template",
        Query_query_type_w_template
    },
    {
        "compare_term_id",
        Query_compare_term_id
    },
    {
        "test_no_defer_each",
        Query_test_no_defer_each
    },
    {
        "test_no_defer_iter",
        Query_test_no_defer_iter
    },
    {
        "inspect_terms",
        Query_inspect_terms
    },
    {
        "inspect_terms_w_each",
        Query_inspect_terms_w_each
    },
    {
        "inspect_terms_w_expr",
        Query_inspect_terms_w_expr
    },
    {
        "comp_to_str",
        Query_comp_to_str
    },
    {
        "pair_to_str",
        Query_pair_to_str
    },
    {
        "oper_not_to_str",
        Query_oper_not_to_str
    },
    {
        "oper_optional_to_str",
        Query_oper_optional_to_str
    },
    {
        "oper_or_to_str",
        Query_oper_or_to_str
    },
    {
        "each_pair_type",
        Query_each_pair_type
    },
    {
        "iter_pair_type",
        Query_iter_pair_type
    },
    {
        "term_pair_type",
        Query_term_pair_type
    },
    {
        "each_no_entity_1_comp",
        Query_each_no_entity_1_comp
    },
    {
        "each_no_entity_2_comps",
        Query_each_no_entity_2_comps
    },
    {
        "iter_no_comps_1_comp",
        Query_iter_no_comps_1_comp
    },
    {
        "iter_no_comps_2_comps",
        Query_iter_no_comps_2_comps
    },
    {
        "iter_no_comps_no_comps",
        Query_iter_no_comps_no_comps
    },
    {
        "each_pair_object",
        Query_each_pair_object
    },
    {
        "iter_pair_object",
        Query_iter_pair_object
    },
    {
        "iter_query_in_system",
        Query_iter_query_in_system
    },
    {
        "iter_type",
        Query_iter_type
    },
    {
        "instanced_query_w_singleton_each",
        Query_instanced_query_w_singleton_each
    },
    {
        "instanced_query_w_base_each",
        Query_instanced_query_w_base_each
    },
    {
        "instanced_query_w_singleton_iter",
        Query_instanced_query_w_singleton_iter
    },
    {
        "instanced_query_w_base_iter",
        Query_instanced_query_w_base_iter
    },
    {
        "query_each_from_component",
        Query_query_each_from_component
    },
    {
        "query_iter_from_component",
        Query_query_iter_from_component
    },
    {
        "query_each_w_func_ptr",
        Query_query_each_w_func_ptr
    },
    {
        "query_iter_w_func_ptr",
        Query_query_iter_w_func_ptr
    },
    {
        "query_each_w_func_no_ptr",
        Query_query_each_w_func_no_ptr
    },
    {
        "query_iter_w_func_no_ptr",
        Query_query_iter_w_func_no_ptr
    },
    {
        "query_each_w_iter",
        Query_query_each_w_iter
    },
    {
        "each_w_iter_no_this",
        Query_each_w_iter_no_this
    },
    {
        "invalid_field_from_each_w_iter",
        Query_invalid_field_from_each_w_iter
    },
    {
        "invalid_field_T_from_each_w_iter",
        Query_invalid_field_T_from_each_w_iter
    },
    {
        "invalid_field_const_T_from_each_w_iter",
        Query_invalid_field_const_T_from_each_w_iter
    },
    {
        "field_at_from_each_w_iter",
        Query_field_at_from_each_w_iter
    },
    {
        "field_at_T_from_each_w_iter",
        Query_field_at_T_from_each_w_iter
    },
    {
        "field_at_const_T_from_each_w_iter",
        Query_field_at_const_T_from_each_w_iter
    },
    {
        "field_at_from_each_w_iter_w_base_type",
        Query_field_at_from_each_w_iter_w_base_type
    },
    {
        "change_tracking",
        Query_change_tracking
    },
    {
        "not_w_write",
        Query_not_w_write
    },
    {
        "get_first",
        Query_get_first
    },
    {
        "get_count_direct",
        Query_get_count_direct
    },
    {
        "get_is_true_direct",
        Query_get_is_true_direct
    },
    {
        "get_first_direct",
        Query_get_first_direct
    },
    {
        "get_first_w_non_this_src",
        Query_get_first_w_non_this_src
    },
    {
        "get_first_direct_w_non_this_src",
        Query_get_first_direct_w_non_this_src
    },
    {
        "get_first_skips_empty_results",
        Query_get_first_skips_empty_results
    },
    {
        "each_w_no_this",
        Query_each_w_no_this
    },
    {
        "invalid_each_w_no_this",
        Query_invalid_each_w_no_this
    },
    {
        "named_query",
        Query_named_query
    },
    {
        "named_scoped_query",
        Query_named_scoped_query
    },
    {
        "instanced_nested_query_w_iter",
        Query_instanced_nested_query_w_iter
    },
    {
        "instanced_nested_query_w_entity",
        Query_instanced_nested_query_w_entity
    },
    {
        "instanced_nested_query_w_world",
        Query_instanced_nested_query_w_world
    },
    {
        "captured_query",
        Query_captured_query
    },
    {
        "page_iter_captured_query",
        Query_page_iter_captured_query
    },
    {
        "worker_iter_captured_query",
        Query_worker_iter_captured_query
    },
    {
        "set_group_captured_query",
        Query_set_group_captured_query
    },
    {
        "set_var_captured_query",
        Query_set_var_captured_query
    },
    {
        "set_var_id_captured_query",
        Query_set_var_id_captured_query
    },
    {
        "iter_entities",
        Query_iter_entities
    },
    {
        "iter_get_pair_w_id",
        Query_iter_get_pair_w_id
    },
    {
        "find",
        Query_find
    },
    {
        "find_not_found",
        Query_find_not_found
    },
    {
        "find_w_entity",
        Query_find_w_entity
    },
    {
        "find_w_match_empty_tables",
        Query_find_w_match_empty_tables
    },
    {
        "find_w_entity_w_match_empty_tables",
        Query_find_w_entity_w_match_empty_tables
    },
    {
        "optional_pair_term",
        Query_optional_pair_term
    },
    {
        "empty_tables_each",
        Query_empty_tables_each
    },
    {
        "empty_tables_each_w_entity",
        Query_empty_tables_each_w_entity
    },
    {
        "empty_tables_each_w_iter",
        Query_empty_tables_each_w_iter
    },
    {
        "query_from_entity",
        Query_query_from_entity
    },
    {
        "query_from_entity_name",
        Query_query_from_entity_name
    },
    {
        "run_w_iter_fini",
        Query_run_w_iter_fini
    },
    {
        "run_w_iter_fini_interrupt",
        Query_run_w_iter_fini_interrupt
    },
    {
        "run_w_iter_fini_empty",
        Query_run_w_iter_fini_empty
    },
    {
        "run_w_iter_fini_no_query",
        Query_run_w_iter_fini_no_query
    },
    {
        "add_to_match_from_staged_query",
        Query_add_to_match_from_staged_query
    },
    {
        "add_to_match_from_staged_query_readonly_threaded",
        Query_add_to_match_from_staged_query_readonly_threaded
    },
    {
        "pair_with_variable_src",
        Query_pair_with_variable_src
    },
    {
        "pair_with_variable_src_no_row_fields",
        Query_pair_with_variable_src_no_row_fields
    },
    {
        "iter_targets",
        Query_iter_targets
    },
    {
        "iter_targets_2nd_field",
        Query_iter_targets_2nd_field
    },
    {
        "iter_targets_field_out_of_range",
        Query_iter_targets_field_out_of_range
    },
    {
        "iter_targets_field_not_a_pair",
        Query_iter_targets_field_not_a_pair
    },
    {
        "iter_targets_field_not_set",
        Query_iter_targets_field_not_set
    },
    {
        "copy_operators",
        Query_copy_operators
    },
    {
        "move_assign",
        Query_move_assign
    },
    {
        "optional_singleton",
        Query_optional_singleton
    },
    {
        "optional_module",
        Query_optional_module
    },
    {
        "has_entity",
        Query_has_entity
    },
    {
        "has_table",
        Query_has_table
    },
    {
        "has_range",
        Query_has_range
    },
    {
        "dont_fragment_trait_registered",
        Query_dont_fragment_trait_registered
    },
    {
        "dont_fragment_trait_specialized_registered",
        Query_dont_fragment_trait_specialized_registered
    },
    {
        "each_dont_fragment_trait",
        Query_each_dont_fragment_trait
    },
    {
        "each_dont_fragment_trait_mixed",
        Query_each_dont_fragment_trait_mixed
    },
    {
        "each_dont_fragment_trait_shared",
        Query_each_dont_fragment_trait_shared
    },
    {
        "each_optional_sparse",
        Query_each_optional_sparse
    },
    {
        "sparse_query_type",
        Query_sparse_query_type
    },
    {
        "sparse_query_each",
        Query_sparse_query_each
    },
    {
        "sparse_query_empty",
        Query_sparse_query_empty
    },
    {
        "sparse_query_recycled_entity",
        Query_sparse_query_recycled_entity
    },
    {
        "sparse_query_skip_prefab_disabled",
        Query_sparse_query_skip_prefab_disabled
    },
    {
        "sparse_query_type_on_instantiate",
        Query_sparse_query_type_on_instantiate
    },
    {
        "sparse_query_type_no_on_instantiate",
        Query_sparse_query_type_no_on_instantiate
    },
    {
        "sparse_query_each_on_instantiate_override",
        Query_sparse_query_each_on_instantiate_override
    },
    {
        "sparse_query_each_on_instantiate_dont_inherit",
        Query_sparse_query_each_on_instantiate_dont_inherit
    },
    {
        "sparse_query_each_on_instantiate_mixed_terms",
        Query_sparse_query_each_on_instantiate_mixed_terms
    },
    {
        "sparse_query_dynamic_inherit_1_term",
        Query_sparse_query_dynamic_inherit_1_term
    },
    {
        "sparse_query_dynamic_inherit_3_terms",
        Query_sparse_query_dynamic_inherit_3_terms
    },
    {
        "sparse_query_dynamic_inherit_assert",
        Query_sparse_query_dynamic_inherit_assert
    },
    {
        "sparse_query_dynamic_dont_inherit",
        Query_sparse_query_dynamic_dont_inherit
    },
    {
        "sparse_query_convert_to_query_1_term",
        Query_sparse_query_convert_to_query_1_term
    },
    {
        "sparse_query_convert_to_query_3_terms",
        Query_sparse_query_convert_to_query_3_terms
    },
    {
        "world_each_sparse",
        Query_world_each_sparse
    },
    {
        "world_each_sparse_w_entity",
        Query_world_each_sparse_w_entity
    },
    {
        "component_inheritance_each",
        Query_component_inheritance_each
    },
    {
        "component_inheritance_each_multiple_derived",
        Query_component_inheritance_each_multiple_derived
    },
    {
        "component_inheritance_each_entity",
        Query_component_inheritance_each_entity
    },
    {
        "component_inheritance_base_field",
        Query_component_inheritance_base_field
    },
    {
        "component_inheritance_field_asserts",
        Query_component_inheritance_field_asserts
    },
    {
        "component_inheritance_virtual",
        Query_component_inheritance_virtual
    },
    {
        "each_cached_up_w_this_table_constrained",
        Query_each_cached_up_w_this_table_constrained
    },
    {
        "each_w_stateful_functor_2_tables",
        Query_each_w_stateful_functor_2_tables
    },
    {
        "find_w_stateful_functor_2_tables",
        Query_find_w_stateful_functor_2_tables
    },
    {
        "each_optional_dont_fragment_pair_not_in_use",
        Query_each_optional_dont_fragment_pair_not_in_use
    },
    {
        "each_optional_sparse_wildcard_pair",
        Query_each_optional_sparse_wildcard_pair
    }
};

bake_test_case QueryBuilder_testcases[] = {
    {
        "builder_assign_from_empty",
        QueryBuilder_builder_assign_from_empty
    },
    {
        "builder_assign_to_empty",
        QueryBuilder_builder_assign_to_empty
    },
    {
        "builder_build",
        QueryBuilder_builder_build
    },
    {
        "builder_build_to_auto",
        QueryBuilder_builder_build_to_auto
    },
    {
        "builder_build_n_statements",
        QueryBuilder_builder_build_n_statements
    },
    {
        "builder_force_assign_operator",
        QueryBuilder_builder_force_assign_operator
    },
    {
        "1_type",
        QueryBuilder_1_type
    },
    {
        "2_types",
        QueryBuilder_2_types
    },
    {
        "id_term",
        QueryBuilder_id_term
    },
    {
        "type_term",
        QueryBuilder_type_term
    },
    {
        "id_pair_term",
        QueryBuilder_id_pair_term
    },
    {
        "id_pair_wildcard_term",
        QueryBuilder_id_pair_wildcard_term
    },
    {
        "type_pair_term",
        QueryBuilder_type_pair_term
    },
    {
        "pair_term_w_var",
        QueryBuilder_pair_term_w_var
    },
    {
        "2_pair_terms_w_var",
        QueryBuilder_2_pair_terms_w_var
    },
    {
        "set_var",
        QueryBuilder_set_var
    },
    {
        "set_2_vars",
        QueryBuilder_set_2_vars
    },
    {
        "set_var_by_name",
        QueryBuilder_set_var_by_name
    },
    {
        "set_2_vars_by_name",
        QueryBuilder_set_2_vars_by_name
    },
    {
        "expr_w_var",
        QueryBuilder_expr_w_var
    },
    {
        "set_var_on_query",
        QueryBuilder_set_var_on_query
    },
    {
        "set_var_by_name_on_query",
        QueryBuilder_set_var_by_name_on_query
    },
    {
        "set_table_var",
        QueryBuilder_set_table_var
    },
    {
        "set_range_var",
        QueryBuilder_set_range_var
    },
    {
        "set_table_var_chained",
        QueryBuilder_set_table_var_chained
    },
    {
        "set_range_var_chained",
        QueryBuilder_set_range_var_chained
    },
    {
        "add_1_type",
        QueryBuilder_add_1_type
    },
    {
        "add_2_types",
        QueryBuilder_add_2_types
    },
    {
        "add_1_type_w_1_type",
        QueryBuilder_add_1_type_w_1_type
    },
    {
        "add_2_types_w_1_type",
        QueryBuilder_add_2_types_w_1_type
    },
    {
        "add_pair",
        QueryBuilder_add_pair
    },
    {
        "add_not",
        QueryBuilder_add_not
    },
    {
        "add_or",
        QueryBuilder_add_or
    },
    {
        "add_optional",
        QueryBuilder_add_optional
    },
    {
        "ptr_type",
        QueryBuilder_ptr_type
    },
    {
        "const_type",
        QueryBuilder_const_type
    },
    {
        "string_term",
        QueryBuilder_string_term
    },
    {
        "singleton_term",
        QueryBuilder_singleton_term
    },
    {
        "isa_superset_term",
        QueryBuilder_isa_superset_term
    },
    {
        "isa_self_superset_term",
        QueryBuilder_isa_self_superset_term
    },
    {
        "childof_superset_term",
        QueryBuilder_childof_superset_term
    },
    {
        "childof_self_superset_term",
        QueryBuilder_childof_self_superset_term
    },
    {
        "isa_superset_term_w_each",
        QueryBuilder_isa_superset_term_w_each
    },
    {
        "isa_self_superset_term_w_each",
        QueryBuilder_isa_self_superset_term_w_each
    },
    {
        "childof_superset_term_w_each",
        QueryBuilder_childof_superset_term_w_each
    },
    {
        "childof_self_superset_term_w_each",
        QueryBuilder_childof_self_superset_term_w_each
    },
    {
        "isa_superset_shortcut",
        QueryBuilder_isa_superset_shortcut
    },
    {
        "isa_superset_shortcut_w_self",
        QueryBuilder_isa_superset_shortcut_w_self
    },
    {
        "childof_superset_shortcut",
        QueryBuilder_childof_superset_shortcut
    },
    {
        "childof_superset_shortcut_w_self",
        QueryBuilder_childof_superset_shortcut_w_self
    },
    {
        "relation",
        QueryBuilder_relation
    },
    {
        "relation_w_object_wildcard",
        QueryBuilder_relation_w_object_wildcard
    },
    {
        "relation_w_predicate_wildcard",
        QueryBuilder_relation_w_predicate_wildcard
    },
    {
        "add_pair_w_rel_type",
        QueryBuilder_add_pair_w_rel_type
    },
    {
        "template_term",
        QueryBuilder_template_term
    },
    {
        "typed_term_at",
        QueryBuilder_typed_term_at
    },
    {
        "typed_term_at_indexed",
        QueryBuilder_typed_term_at_indexed
    },
    {
        "explicit_subject_w_id",
        QueryBuilder_explicit_subject_w_id
    },
    {
        "explicit_subject_w_type",
        QueryBuilder_explicit_subject_w_type
    },
    {
        "explicit_object_w_id",
        QueryBuilder_explicit_object_w_id
    },
    {
        "explicit_object_w_type",
        QueryBuilder_explicit_object_w_type
    },
    {
        "explicit_term",
        QueryBuilder_explicit_term
    },
    {
        "explicit_term_w_type",
        QueryBuilder_explicit_term_w_type
    },
    {
        "explicit_term_w_pair_type",
        QueryBuilder_explicit_term_w_pair_type
    },
    {
        "explicit_term_w_id",
        QueryBuilder_explicit_term_w_id
    },
    {
        "explicit_term_w_pair_id",
        QueryBuilder_explicit_term_w_pair_id
    },
    {
        "1_term_to_empty",
        QueryBuilder_1_term_to_empty
    },
    {
        "2_subsequent_args",
        QueryBuilder_2_subsequent_args
    },
    {
        "query_as_arg",
        QueryBuilder_query_as_arg
    },
    {
        "filter_as_move_arg",
        QueryBuilder_filter_as_move_arg
    },
    {
        "filter_as_return",
        QueryBuilder_filter_as_return
    },
    {
        "filter_copy",
        QueryBuilder_filter_copy
    },
    {
        "world_each_filter_1_component",
        QueryBuilder_world_each_filter_1_component
    },
    {
        "world_each_filter_2_components",
        QueryBuilder_world_each_filter_2_components
    },
    {
        "world_each_filter_1_component_no_entity",
        QueryBuilder_world_each_filter_1_component_no_entity
    },
    {
        "world_each_filter_2_components_no_entity",
        QueryBuilder_world_each_filter_2_components_no_entity
    },
    {
        "world_each_entity",
        QueryBuilder_world_each_entity
    },
    {
        "10_terms",
        QueryBuilder_10_terms
    },
    {
        "16_terms",
        QueryBuilder_16_terms
    },
    {
        "32_terms",
        QueryBuilder_32_terms
    },
    {
        "33_terms",
        QueryBuilder_33_terms
    },
    {
        "term_after_arg",
        QueryBuilder_term_after_arg
    },
    {
        "name_arg",
        QueryBuilder_name_arg
    },
    {
        "const_in_term",
        QueryBuilder_const_in_term
    },
    {
        "const_optional",
        QueryBuilder_const_optional
    },
    {
        "create_w_no_template_args",
        QueryBuilder_create_w_no_template_args
    },
    {
        "2_terms_w_expr",
        QueryBuilder_2_terms_w_expr
    },
    {
        "assert_on_uninitialized_term",
        QueryBuilder_assert_on_uninitialized_term
    },
    {
        "operator_shortcuts",
        QueryBuilder_operator_shortcuts
    },
    {
        "inout_shortcuts",
        QueryBuilder_inout_shortcuts
    },
    {
        "iter_column_w_const_as_array",
        QueryBuilder_iter_column_w_const_as_array
    },
    {
        "iter_column_w_const_as_ptr",
        QueryBuilder_iter_column_w_const_as_ptr
    },
    {
        "iter_column_w_const_deref",
        QueryBuilder_iter_column_w_const_deref
    },
    {
        "with_id",
        QueryBuilder_with_id
    },
    {
        "with_name",
        QueryBuilder_with_name
    },
    {
        "with_component",
        QueryBuilder_with_component
    },
    {
        "with_pair_id",
        QueryBuilder_with_pair_id
    },
    {
        "with_pair_name",
        QueryBuilder_with_pair_name
    },
    {
        "with_pair_components",
        QueryBuilder_with_pair_components
    },
    {
        "with_pair_component_id",
        QueryBuilder_with_pair_component_id
    },
    {
        "with_pair_component_name",
        QueryBuilder_with_pair_component_name
    },
    {
        "with_pair_name_component_id",
        QueryBuilder_with_pair_name_component_id
    },
    {
        "with_enum",
        QueryBuilder_with_enum
    },
    {
        "without_id",
        QueryBuilder_without_id
    },
    {
        "without_name",
        QueryBuilder_without_name
    },
    {
        "without_component",
        QueryBuilder_without_component
    },
    {
        "without_pair_id",
        QueryBuilder_without_pair_id
    },
    {
        "without_pair_name",
        QueryBuilder_without_pair_name
    },
    {
        "without_pair_components",
        QueryBuilder_without_pair_components
    },
    {
        "without_pair_component_id",
        QueryBuilder_without_pair_component_id
    },
    {
        "without_pair_component_name",
        QueryBuilder_without_pair_component_name
    },
    {
        "without_pair_name_component_id",
        QueryBuilder_without_pair_name_component_id
    },
    {
        "without_enum",
        QueryBuilder_without_enum
    },
    {
        "write_id",
        QueryBuilder_write_id
    },
    {
        "write_name",
        QueryBuilder_write_name
    },
    {
        "write_component",
        QueryBuilder_write_component
    },
    {
        "write_pair_id",
        QueryBuilder_write_pair_id
    },
    {
        "write_pair_name",
        QueryBuilder_write_pair_name
    },
    {
        "write_pair_components",
        QueryBuilder_write_pair_components
    },
    {
        "write_pair_component_id",
        QueryBuilder_write_pair_component_id
    },
    {
        "write_pair_component_name",
        QueryBuilder_write_pair_component_name
    },
    {
        "write_enum",
        QueryBuilder_write_enum
    },
    {
        "read_id",
        QueryBuilder_read_id
    },
    {
        "read_name",
        QueryBuilder_read_name
    },
    {
        "read_component",
        QueryBuilder_read_component
    },
    {
        "read_pair_id",
        QueryBuilder_read_pair_id
    },
    {
        "read_pair_name",
        QueryBuilder_read_pair_name
    },
    {
        "read_pair_components",
        QueryBuilder_read_pair_components
    },
    {
        "read_pair_component_id",
        QueryBuilder_read_pair_component_id
    },
    {
        "read_pair_component_name",
        QueryBuilder_read_pair_component_name
    },
    {
        "read_enum",
        QueryBuilder_read_enum
    },
    {
        "assign_after_init",
        QueryBuilder_assign_after_init
    },
    {
        "iter_w_stage",
        QueryBuilder_iter_w_stage
    },
    {
        "with_t_inout",
        QueryBuilder_with_t_inout
    },
    {
        "with_T_inout",
        QueryBuilder_with_T_inout
    },
    {
        "with_R_T_inout",
        QueryBuilder_with_R_T_inout
    },
    {
        "with_R_t_inout",
        QueryBuilder_with_R_t_inout
    },
    {
        "with_r_t_inout",
        QueryBuilder_with_r_t_inout
    },
    {
        "optional_tag_is_set",
        QueryBuilder_optional_tag_is_set
    },
    {
        "group_by_raw",
        QueryBuilder_group_by_raw
    },
    {
        "group_by_raw_ordered",
        QueryBuilder_group_by_raw_ordered
    },
    {
        "group_by_template",
        QueryBuilder_group_by_template
    },
    {
        "group_by_template_ordered",
        QueryBuilder_group_by_template_ordered
    },
    {
        "group_by_iter_one",
        QueryBuilder_group_by_iter_one
    },
    {
        "group_by_iter_one_template",
        QueryBuilder_group_by_iter_one_template
    },
    {
        "group_by_iter_one_all_groups",
        QueryBuilder_group_by_iter_one_all_groups
    },
    {
        "group_by_default_func_w_id",
        QueryBuilder_group_by_default_func_w_id
    },
    {
        "group_by_default_func_w_id_ordered",
        QueryBuilder_group_by_default_func_w_id_ordered
    },
    {
        "group_by_default_func_w_type",
        QueryBuilder_group_by_default_func_w_type
    },
    {
        "group_by_default_func_w_type_ordered",
        QueryBuilder_group_by_default_func_w_type_ordered
    },
    {
        "group_by_callbacks",
        QueryBuilder_group_by_callbacks
    },
    {
        "group_by_callbacks_ordered",
        QueryBuilder_group_by_callbacks_ordered
    },
    {
        "set_group_on_query",
        QueryBuilder_set_group_on_query
    },
    {
        "set_group_type_on_query",
        QueryBuilder_set_group_type_on_query
    },
    {
        "iterate_groups",
        QueryBuilder_iterate_groups
    },
    {
        "iterate_groups_empty",
        QueryBuilder_iterate_groups_empty
    },
    {
        "iterate_groups_w_isa",
        QueryBuilder_iterate_groups_w_isa
    },
    {
        "create_w_no_template_args",
        QueryBuilder_create_w_no_template_args
    },
    {
        "any_wildcard",
        QueryBuilder_any_wildcard
    },
    {
        "cascade",
        QueryBuilder_cascade
    },
    {
        "cascade_w_relationship",
        QueryBuilder_cascade_w_relationship
    },
    {
        "cascade_w_set_var",
        QueryBuilder_cascade_w_set_var
    },
    {
        "up_w_type",
        QueryBuilder_up_w_type
    },
    {
        "cascade_w_type",
        QueryBuilder_cascade_w_type
    },
    {
        "cascade_desc",
        QueryBuilder_cascade_desc
    },
    {
        "named_query",
        QueryBuilder_named_query
    },
    {
        "term_w_write",
        QueryBuilder_term_w_write
    },
    {
        "term_w_read",
        QueryBuilder_term_w_read
    },
    {
        "var_src_w_prefixed_name",
        QueryBuilder_var_src_w_prefixed_name
    },
    {
        "var_first_w_prefixed_name",
        QueryBuilder_var_first_w_prefixed_name
    },
    {
        "var_second_w_prefixed_name",
        QueryBuilder_var_second_w_prefixed_name
    },
    {
        "term_w_second_var_string",
        QueryBuilder_term_w_second_var_string
    },
    {
        "term_type_w_second_var_string",
        QueryBuilder_term_type_w_second_var_string
    },
    {
        "named_rule",
        QueryBuilder_named_rule
    },
    {
        "named_scoped_rule",
        QueryBuilder_named_scoped_rule
    },
    {
        "is_valid",
        QueryBuilder_is_valid
    },
    {
        "unresolved_by_name",
        QueryBuilder_unresolved_by_name
    },
    {
        "scope",
        QueryBuilder_scope
    },
    {
        "each_w_const_field_w_fixed_src",
        QueryBuilder_each_w_const_field_w_fixed_src
    },
    {
        "each_w_const_field_at_w_fixed_src",
        QueryBuilder_each_w_const_field_at_w_fixed_src
    },
    {
        "each_w_untyped_field_w_fixed_src",
        QueryBuilder_each_w_untyped_field_w_fixed_src
    },
    {
        "each_w_untyped_field_at_w_fixed_src",
        QueryBuilder_each_w_untyped_field_at_w_fixed_src
    },
    {
        "singleton_pair",
        QueryBuilder_singleton_pair
    },
    {
        "query_w_this_second",
        QueryBuilder_query_w_this_second
    },
    {
        "pred_eq",
        QueryBuilder_pred_eq
    },
    {
        "pred_eq_name",
        QueryBuilder_pred_eq_name
    },
    {
        "pred_match",
        QueryBuilder_pred_match
    },
    {
        "value_pair_w_0_value",
        QueryBuilder_value_pair_w_0_value
    },
    {
        "term_ref_flags_preserve_id",
        QueryBuilder_term_ref_flags_preserve_id
    },
    {
        "term_copy_no_alias",
        QueryBuilder_term_copy_no_alias
    },
    {
        "term_copy_assign_no_alias",
        QueryBuilder_term_copy_assign_no_alias
    },
    {
        "term_move_assign",
        QueryBuilder_term_move_assign
    },
    {
        "term_copy_preserves_current_ref",
        QueryBuilder_term_copy_preserves_current_ref
    },
    {
        "copy_builder_preserves_current_term",
        QueryBuilder_copy_builder_preserves_current_term
    },
    {
        "copy_builder_expr_twice",
        QueryBuilder_copy_builder_expr_twice
    },
    {
        "copy_alert_builder_w_severity_filter",
        QueryBuilder_copy_alert_builder_w_severity_filter
    }
};

bake_test_case SystemBuilder_testcases[] = {
    {
        "builder_assign_same_type",
        SystemBuilder_builder_assign_same_type
    },
    {
        "builder_build_to_auto",
        SystemBuilder_builder_build_to_auto
    },
    {
        "builder_build_n_statements",
        SystemBuilder_builder_build_n_statements
    },
    {
        "1_type",
        SystemBuilder_1_type
    },
    {
        "add_1_type",
        SystemBuilder_add_1_type
    },
    {
        "add_2_types",
        SystemBuilder_add_2_types
    },
    {
        "add_1_type_w_1_type",
        SystemBuilder_add_1_type_w_1_type
    },
    {
        "add_2_types_w_1_type",
        SystemBuilder_add_2_types_w_1_type
    },
    {
        "add_pair",
        SystemBuilder_add_pair
    },
    {
        "add_not",
        SystemBuilder_add_not
    },
    {
        "add_or",
        SystemBuilder_add_or
    },
    {
        "add_optional",
        SystemBuilder_add_optional
    },
    {
        "ptr_type",
        SystemBuilder_ptr_type
    },
    {
        "const_type",
        SystemBuilder_const_type
    },
    {
        "string_term",
        SystemBuilder_string_term
    },
    {
        "singleton_term",
        SystemBuilder_singleton_term
    },
    {
        "10_terms",
        SystemBuilder_10_terms
    },
    {
        "16_terms",
        SystemBuilder_16_terms
    },
    {
        "name_arg",
        SystemBuilder_name_arg
    },
    {
        "create_w_no_template_args",
        SystemBuilder_create_w_no_template_args
    },
    {
        "deduce_terms_from_each_callback",
        SystemBuilder_deduce_terms_from_each_callback
    },
    {
        "deduce_optional_terms_from_each_callback",
        SystemBuilder_deduce_optional_terms_from_each_callback
    },
    {
        "deduce_pair_term_from_each_callback",
        SystemBuilder_deduce_pair_term_from_each_callback
    },
    {
        "deduce_singleton_term_from_each_callback",
        SystemBuilder_deduce_singleton_term_from_each_callback
    },
    {
        "deduce_singleton_and_component_terms_from_each_callback",
        SystemBuilder_deduce_singleton_and_component_terms_from_each_callback
    },
    {
        "with_terms_after_deduced_terms",
        SystemBuilder_with_terms_after_deduced_terms
    },
    {
        "write_annotation",
        SystemBuilder_write_annotation
    },
    {
        "name_from_root",
        SystemBuilder_name_from_root
    },
    {
        "reuse_system_builder",
        SystemBuilder_reuse_system_builder
    },
    {
        "kind_on_shared_builder",
        SystemBuilder_kind_on_shared_builder
    }
};

bake_test_case Observer_testcases[] = {
    {
        "2_terms_on_add",
        Observer_2_terms_on_add
    },
    {
        "2_terms_on_remove",
        Observer_2_terms_on_remove
    },
    {
        "2_terms_on_set",
        Observer_2_terms_on_set
    },
    {
        "10_terms",
        Observer_10_terms
    },
    {
        "16_terms",
        Observer_16_terms
    },
    {
        "2_entities_iter",
        Observer_2_entities_iter
    },
    {
        "2_entities_table_column",
        Observer_2_entities_table_column
    },
    {
        "2_entities_each",
        Observer_2_entities_each
    },
    {
        "create_w_no_template_args",
        Observer_create_w_no_template_args
    },
    {
        "yield_existing",
        Observer_yield_existing
    },
    {
        "yield_existing_2_terms",
        Observer_yield_existing_2_terms
    },
    {
        "yield_existing_on_create_flag",
        Observer_yield_existing_on_create_flag
    },
    {
        "yield_existing_on_delete_flag",
        Observer_yield_existing_on_delete_flag
    },
    {
        "yield_existing_on_create_delete_flag",
        Observer_yield_existing_on_create_delete_flag
    },
    {
        "default_ctor",
        Observer_default_ctor
    },
    {
        "entity_ctor",
        Observer_entity_ctor
    },
    {
        "on_add",
        Observer_on_add
    },
    {
        "on_remove",
        Observer_on_remove
    },
    {
        "on_add_tag_iter",
        Observer_on_add_tag_iter
    },
    {
        "on_add_tag_each",
        Observer_on_add_tag_each
    },
    {
        "on_add_expr",
        Observer_on_add_expr
    },
    {
        "observer_w_filter_term",
        Observer_observer_w_filter_term
    },
    {
        "run_callback",
        Observer_run_callback
    },
    {
        "run_callback_w_1_field",
        Observer_run_callback_w_1_field
    },
    {
        "run_callback_w_2_fields",
        Observer_run_callback_w_2_fields
    },
    {
        "run_callback_w_yield_existing_1_field",
        Observer_run_callback_w_yield_existing_1_field
    },
    {
        "run_callback_w_yield_existing_2_fields",
        Observer_run_callback_w_yield_existing_2_fields
    },
    {
        "get_query",
        Observer_get_query
    },
    {
        "get_query_w_mutable_component",
        Observer_get_query_w_mutable_component
    },
    {
        "on_set_w_set",
        Observer_on_set_w_set
    },
    {
        "on_set_w_defer_set",
        Observer_on_set_w_defer_set
    },
    {
        "on_set_w_set_sparse",
        Observer_on_set_w_set_sparse
    },
    {
        "on_add_singleton",
        Observer_on_add_singleton
    },
    {
        "on_add_pair_singleton",
        Observer_on_add_pair_singleton
    },
    {
        "on_add_pair_wildcard_singleton",
        Observer_on_add_pair_wildcard_singleton
    },
    {
        "on_add_with_pair_singleton",
        Observer_on_add_with_pair_singleton
    },
    {
        "on_set_singleton_set_component_named_entity",
        Observer_on_set_singleton_set_component_named_entity
    },
    {
        "add_in_yield_existing",
        Observer_add_in_yield_existing
    },
    {
        "add_in_yield_existing_multi",
        Observer_add_in_yield_existing_multi
    },
    {
        "name_from_root",
        Observer_name_from_root
    },
    {
        "term_index",
        Observer_term_index
    },
    {
        "implicit_register_in_emit_for_named_entity",
        Observer_implicit_register_in_emit_for_named_entity
    },
    {
        "add_to_named_in_emit_for_named_entity",
        Observer_add_to_named_in_emit_for_named_entity
    },
    {
        "implicit_register_in_emit_for_named_entity_w_defer",
        Observer_implicit_register_in_emit_for_named_entity_w_defer
    },
    {
        "add_to_named_in_emit_for_named_entity_w_defer",
        Observer_add_to_named_in_emit_for_named_entity_w_defer
    },
    {
        "register_twice_w_each",
        Observer_register_twice_w_each
    },
    {
        "register_twice_w_run",
        Observer_register_twice_w_run
    },
    {
        "register_twice_w_run_each",
        Observer_register_twice_w_run_each
    },
    {
        "register_twice_w_each_run",
        Observer_register_twice_w_each_run
    },
    {
        "lookup_and_update_each",
        Observer_lookup_and_update_each
    },
    {
        "lookup_and_update_run",
        Observer_lookup_and_update_run
    },
    {
        "lookup_and_update_ctx",
        Observer_lookup_and_update_ctx
    },
    {
        "other_table",
        Observer_other_table
    },
    {
        "other_table_w_pair",
        Observer_other_table_w_pair
    },
    {
        "other_table_w_pair_wildcard",
        Observer_other_table_w_pair_wildcard
    },
    {
        "on_add_inherited",
        Observer_on_add_inherited
    },
    {
        "on_set_inherited",
        Observer_on_set_inherited
    },
    {
        "on_remove_inherited",
        Observer_on_remove_inherited
    },
    {
        "on_set_after_remove_override",
        Observer_on_set_after_remove_override
    },
    {
        "on_set_after_remove_override_create_observer_before",
        Observer_on_set_after_remove_override_create_observer_before
    },
    {
        "on_set_w_override_after_delete",
        Observer_on_set_w_override_after_delete
    },
    {
        "on_set_w_override_after_clear",
        Observer_on_set_w_override_after_clear
    },
    {
        "trigger_on_set_in_on_add_implicit_registration",
        Observer_trigger_on_set_in_on_add_implicit_registration
    },
    {
        "trigger_on_set_in_on_add_implicit_registration_namespaced",
        Observer_trigger_on_set_in_on_add_implicit_registration_namespaced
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
        "fixed_src_w_each",
        Observer_fixed_src_w_each
    },
    {
        "fixed_src_w_run",
        Observer_fixed_src_w_run
    },
    {
        "untyped_field",
        Observer_untyped_field
    },
    {
        "reuse_observer_builder",
        Observer_reuse_observer_builder
    },
    {
        "single_term_observer_w_var_get_var_pair_second",
        Observer_single_term_observer_w_var_get_var_pair_second
    },
    {
        "single_term_observer_w_var_get_var_pair_first",
        Observer_single_term_observer_w_var_get_var_pair_first
    },
    {
        "component_inheritance_each_multi_entity",
        Observer_component_inheritance_each_multi_entity
    },
    {
        "delete_w_on_remove_removing_other_w_world",
        Observer_delete_w_on_remove_removing_other_w_world
    },
    {
        "delete_w_on_remove_removing_other_w_stage",
        Observer_delete_w_on_remove_removing_other_w_stage
    },
    {
        "clear_w_on_remove_removing_other_w_world",
        Observer_clear_w_on_remove_removing_other_w_world
    },
    {
        "clear_w_on_remove_removing_other_w_stage",
        Observer_clear_w_on_remove_removing_other_w_stage
    },
    {
        "delete_with_w_on_remove_removing_other_w_world",
        Observer_delete_with_w_on_remove_removing_other_w_world
    },
    {
        "delete_with_w_on_remove_removing_other_w_stage",
        Observer_delete_with_w_on_remove_removing_other_w_stage
    },
    {
        "remove_all_w_on_remove_removing_other_w_world",
        Observer_remove_all_w_on_remove_removing_other_w_world
    },
    {
        "remove_all_w_on_remove_removing_other_w_stage",
        Observer_remove_all_w_on_remove_removing_other_w_stage
    },
    {
        "delete_parent_w_on_remove_removing_other_from_child_w_world",
        Observer_delete_parent_w_on_remove_removing_other_from_child_w_world
    },
    {
        "delete_parent_w_on_remove_removing_other_from_child_w_stage",
        Observer_delete_parent_w_on_remove_removing_other_from_child_w_stage
    },
    {
        "remove_w_on_remove_removing_other_w_world",
        Observer_remove_w_on_remove_removing_other_w_world
    },
    {
        "remove_w_on_remove_removing_other_w_stage",
        Observer_remove_w_on_remove_removing_other_w_stage
    },
    {
        "set_w_on_add_adding_other_w_world",
        Observer_set_w_on_add_adding_other_w_world
    },
    {
        "set_w_on_add_adding_other_w_stage",
        Observer_set_w_on_add_adding_other_w_stage
    },
    {
        "no_terms_custom_event",
        Observer_no_terms_custom_event
    },
    {
        "no_terms_on_add",
        Observer_no_terms_on_add
    },
    {
        "each_w_std_bind_entity",
        Observer_each_w_std_bind_entity
    },
    {
        "each_w_std_bind_front_entity",
        Observer_each_w_std_bind_front_entity
    },
    {
        "copy_builder_w_events",
        Observer_copy_builder_w_events
    }
};

bake_test_case ComponentLifecycle_testcases[] = {
    {
        "ctor_on_add",
        ComponentLifecycle_ctor_on_add
    },
    {
        "dtor_on_remove",
        ComponentLifecycle_dtor_on_remove
    },
    {
        "move_on_add",
        ComponentLifecycle_move_on_add
    },
    {
        "move_on_remove",
        ComponentLifecycle_move_on_remove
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
        "struct_w_string_add",
        ComponentLifecycle_struct_w_string_add
    },
    {
        "struct_w_string_remove",
        ComponentLifecycle_struct_w_string_remove
    },
    {
        "struct_w_string_set",
        ComponentLifecycle_struct_w_string_set
    },
    {
        "struct_w_string_override",
        ComponentLifecycle_struct_w_string_override
    },
    {
        "struct_w_string_add_2_remove",
        ComponentLifecycle_struct_w_string_add_2_remove
    },
    {
        "struct_w_string_set_2_remove",
        ComponentLifecycle_struct_w_string_set_2_remove
    },
    {
        "struct_w_string_add_2_remove_w_tag",
        ComponentLifecycle_struct_w_string_add_2_remove_w_tag
    },
    {
        "struct_w_string_set_2_remove_w_tag",
        ComponentLifecycle_struct_w_string_set_2_remove_w_tag
    },
    {
        "struct_w_vector_add",
        ComponentLifecycle_struct_w_vector_add
    },
    {
        "struct_w_vector_remove",
        ComponentLifecycle_struct_w_vector_remove
    },
    {
        "struct_w_vector_set",
        ComponentLifecycle_struct_w_vector_set
    },
    {
        "struct_w_vector_override",
        ComponentLifecycle_struct_w_vector_override
    },
    {
        "struct_w_vector_add_2_remove",
        ComponentLifecycle_struct_w_vector_add_2_remove
    },
    {
        "struct_w_vector_set_2_remove",
        ComponentLifecycle_struct_w_vector_set_2_remove
    },
    {
        "struct_w_vector_add_2_remove_w_tag",
        ComponentLifecycle_struct_w_vector_add_2_remove_w_tag
    },
    {
        "struct_w_vector_set_2_remove_w_tag",
        ComponentLifecycle_struct_w_vector_set_2_remove_w_tag
    },
    {
        "ensure_new",
        ComponentLifecycle_ensure_new
    },
    {
        "ensure_existing",
        ComponentLifecycle_ensure_existing
    },
    {
        "implicit_component",
        ComponentLifecycle_implicit_component
    },
    {
        "implicit_after_query",
        ComponentLifecycle_implicit_after_query
    },
    {
        "no_default_ctor_emplace",
        ComponentLifecycle_no_default_ctor_emplace
    },
    {
        "default_init",
        ComponentLifecycle_default_init
    },
    {
        "no_default_ctor_add",
        ComponentLifecycle_no_default_ctor_add
    },
    {
        "no_default_ctor_add_relation",
        ComponentLifecycle_no_default_ctor_add_relation
    },
    {
        "no_default_ctor_add_second",
        ComponentLifecycle_no_default_ctor_add_second
    },
    {
        "no_default_ctor_set",
        ComponentLifecycle_no_default_ctor_set
    },
    {
        "no_copy_ctor",
        ComponentLifecycle_no_copy_ctor
    },
    {
        "no_move_ctor",
        ComponentLifecycle_no_move_ctor
    },
    {
        "no_copy_assign",
        ComponentLifecycle_no_copy_assign
    },
    {
        "no_move_assign",
        ComponentLifecycle_no_move_assign
    },
    {
        "no_copy",
        ComponentLifecycle_no_copy
    },
    {
        "no_move",
        ComponentLifecycle_no_move
    },
    {
        "no_dtor",
        ComponentLifecycle_no_dtor
    },
    {
        "default_ctor_w_value_ctor",
        ComponentLifecycle_default_ctor_w_value_ctor
    },
    {
        "no_default_ctor_move_ctor_on_set",
        ComponentLifecycle_no_default_ctor_move_ctor_on_set
    },
    {
        "emplace_w_ctor",
        ComponentLifecycle_emplace_w_ctor
    },
    {
        "emplace_no_default_ctor",
        ComponentLifecycle_emplace_no_default_ctor
    },
    {
        "emplace_defer_use_move_ctor",
        ComponentLifecycle_emplace_defer_use_move_ctor
    },
    {
        "emplace_existing",
        ComponentLifecycle_emplace_existing
    },
    {
        "emplace_singleton",
        ComponentLifecycle_emplace_singleton
    },
    {
        "dtor_w_non_trivial_implicit_move",
        ComponentLifecycle_dtor_w_non_trivial_implicit_move
    },
    {
        "dtor_w_non_trivial_explicit_move",
        ComponentLifecycle_dtor_w_non_trivial_explicit_move
    },
    {
        "grow_no_default_ctor",
        ComponentLifecycle_grow_no_default_ctor
    },
    {
        "grow_no_default_ctor_move",
        ComponentLifecycle_grow_no_default_ctor_move
    },
    {
        "grow_no_default_ctor_move_w_component",
        ComponentLifecycle_grow_no_default_ctor_move_w_component
    },
    {
        "delete_no_default_ctor",
        ComponentLifecycle_delete_no_default_ctor
    },
    {
        "on_add_hook",
        ComponentLifecycle_on_add_hook
    },
    {
        "on_remove_hook",
        ComponentLifecycle_on_remove_hook
    },
    {
        "on_set_hook",
        ComponentLifecycle_on_set_hook
    },
    {
        "on_add_hook_w_entity",
        ComponentLifecycle_on_add_hook_w_entity
    },
    {
        "on_remove_hook_w_entity",
        ComponentLifecycle_on_remove_hook_w_entity
    },
    {
        "on_set_hook_w_entity",
        ComponentLifecycle_on_set_hook_w_entity
    },
    {
        "on_add_hook_sparse",
        ComponentLifecycle_on_add_hook_sparse
    },
    {
        "on_remove_hook_sparse",
        ComponentLifecycle_on_remove_hook_sparse
    },
    {
        "on_set_hook_sparse",
        ComponentLifecycle_on_set_hook_sparse
    },
    {
        "on_add_hook_sparse_w_entity",
        ComponentLifecycle_on_add_hook_sparse_w_entity
    },
    {
        "on_remove_hook_sparse_w_entity",
        ComponentLifecycle_on_remove_hook_sparse_w_entity
    },
    {
        "on_set_hook_sparse_w_entity",
        ComponentLifecycle_on_set_hook_sparse_w_entity
    },
    {
        "on_add_hook_sparse_w_iter",
        ComponentLifecycle_on_add_hook_sparse_w_iter
    },
    {
        "on_remove_hook_sparse_w_iter",
        ComponentLifecycle_on_remove_hook_sparse_w_iter
    },
    {
        "on_set_hook_sparse_w_iter",
        ComponentLifecycle_on_set_hook_sparse_w_iter
    },
    {
        "chained_hooks",
        ComponentLifecycle_chained_hooks
    },
    {
        "ctor_w_2_worlds",
        ComponentLifecycle_ctor_w_2_worlds
    },
    {
        "ctor_w_2_worlds_explicit_registration",
        ComponentLifecycle_ctor_w_2_worlds_explicit_registration
    },
    {
        "defer_emplace",
        ComponentLifecycle_defer_emplace
    },
    {
        "emplace_w_on_add",
        ComponentLifecycle_emplace_w_on_add
    },
    {
        "emplace_w_on_add_existing",
        ComponentLifecycle_emplace_w_on_add_existing
    },
    {
        "set_pair_no_copy",
        ComponentLifecycle_set_pair_no_copy
    },
    {
        "set_pair_w_entity_no_copy",
        ComponentLifecycle_set_pair_w_entity_no_copy
    },
    {
        "set_pair_second_no_copy",
        ComponentLifecycle_set_pair_second_no_copy
    },
    {
        "set_override_no_copy",
        ComponentLifecycle_set_override_no_copy
    },
    {
        "set_override_pair_no_copy",
        ComponentLifecycle_set_override_pair_no_copy
    },
    {
        "set_override_pair_w_entity_no_copy",
        ComponentLifecycle_set_override_pair_w_entity_no_copy
    },
    {
        "dtor_after_defer_set",
        ComponentLifecycle_dtor_after_defer_set
    },
    {
        "dtor_with_relation",
        ComponentLifecycle_dtor_with_relation
    },
    {
        "dtor_relation_target",
        ComponentLifecycle_dtor_relation_target
    },
    {
        "register_parent_after_child_w_hooks",
        ComponentLifecycle_register_parent_after_child_w_hooks
    },
    {
        "register_parent_after_child_w_hooks_implicit",
        ComponentLifecycle_register_parent_after_child_w_hooks_implicit
    },
    {
        "sparse_component",
        ComponentLifecycle_sparse_component
    },
    {
        "count_in_add_hook",
        ComponentLifecycle_count_in_add_hook
    },
    {
        "count_in_remove_hook",
        ComponentLifecycle_count_in_remove_hook
    },
    {
        "set_multiple_hooks",
        ComponentLifecycle_set_multiple_hooks
    },
    {
        "compare_WithGreaterThan",
        ComponentLifecycle_compare_WithGreaterThan
    },
    {
        "compare_WithLessThan",
        ComponentLifecycle_compare_WithLessThan
    },
    {
        "compare_WithLessAndGreaterThan",
        ComponentLifecycle_compare_WithLessAndGreaterThan
    },
    {
        "compare_WithEqualsAndGreaterThan",
        ComponentLifecycle_compare_WithEqualsAndGreaterThan
    },
    {
        "compare_WithEqualsAndLessThan",
        ComponentLifecycle_compare_WithEqualsAndLessThan
    },
    {
        "compare_WithEqualsOnly",
        ComponentLifecycle_compare_WithEqualsOnly
    },
    {
        "compare_WithoutOperators",
        ComponentLifecycle_compare_WithoutOperators
    },
    {
        "compare_uint8_Enum",
        ComponentLifecycle_compare_uint8_Enum
    },
    {
        "compare_uint16_Enum",
        ComponentLifecycle_compare_uint16_Enum
    },
    {
        "compare_uint32_Enum",
        ComponentLifecycle_compare_uint32_Enum
    },
    {
        "compare_uint64_Enum",
        ComponentLifecycle_compare_uint64_Enum
    },
    {
        "compare_int8_Enum",
        ComponentLifecycle_compare_int8_Enum
    },
    {
        "compare_int16_Enum",
        ComponentLifecycle_compare_int16_Enum
    },
    {
        "compare_int32_Enum",
        ComponentLifecycle_compare_int32_Enum
    },
    {
        "compare_int64_Enum",
        ComponentLifecycle_compare_int64_Enum
    },
    {
        "move_ctor_no_default_ctor",
        ComponentLifecycle_move_ctor_no_default_ctor
    },
    {
        "on_validate_hook",
        ComponentLifecycle_on_validate_hook
    },
    {
        "on_validate_hook_blocks_on_set",
        ComponentLifecycle_on_validate_hook_blocks_on_set
    },
    {
        "on_validate_hook_blocks_observer",
        ComponentLifecycle_on_validate_hook_blocks_observer
    },
    {
        "delete_w_on_remove_hook_removing_other_w_world",
        ComponentLifecycle_delete_w_on_remove_hook_removing_other_w_world
    },
    {
        "delete_w_on_remove_hook_removing_other_w_stage",
        ComponentLifecycle_delete_w_on_remove_hook_removing_other_w_stage
    }
};

bake_test_case Refs_testcases[] = {
    {
        "get_ref_by_ptr",
        Refs_get_ref_by_ptr
    },
    {
        "get_ref_by_method",
        Refs_get_ref_by_method
    },
    {
        "ref_after_add",
        Refs_ref_after_add
    },
    {
        "ref_after_remove",
        Refs_ref_after_remove
    },
    {
        "ref_after_set",
        Refs_ref_after_set
    },
    {
        "ref_before_set",
        Refs_ref_before_set
    },
    {
        "non_const_ref",
        Refs_non_const_ref
    },
    {
        "pair_ref",
        Refs_pair_ref
    },
    {
        "pair_ref_w_pair_type",
        Refs_pair_ref_w_pair_type
    },
    {
        "pair_ref_w_pair_type_second",
        Refs_pair_ref_w_pair_type_second
    },
    {
        "pair_ref_w_entity",
        Refs_pair_ref_w_entity
    },
    {
        "pair_ref_second",
        Refs_pair_ref_second
    },
    {
        "from_stage",
        Refs_from_stage
    },
    {
        "default_ctor",
        Refs_default_ctor
    },
    {
        "ctor_from_entity",
        Refs_ctor_from_entity
    },
    {
        "implicit_operator_bool",
        Refs_implicit_operator_bool
    },
    {
        "try_get",
        Refs_try_get
    },
    {
        "try_get_after_delete",
        Refs_try_get_after_delete
    },
    {
        "has",
        Refs_has
    },
    {
        "bool_operator",
        Refs_bool_operator
    },
    {
        "base_type",
        Refs_base_type
    },
    {
        "empty_base_type",
        Refs_empty_base_type
    },
    {
        "get_component",
        Refs_get_component
    },
    {
        "untyped_get_ref_by_method",
        Refs_untyped_get_ref_by_method
    },
    {
        "untyped_pair_ref",
        Refs_untyped_pair_ref
    },
    {
        "untyped_runtime_component_ref",
        Refs_untyped_runtime_component_ref
    },
    {
        "ref_world",
        Refs_ref_world
    },
    {
        "ref_modified",
        Refs_ref_modified
    },
    {
        "ref_modified_stage",
        Refs_ref_modified_stage
    },
    {
        "untyped_ref_modified",
        Refs_untyped_ref_modified
    },
    {
        "try_get_const",
        Refs_try_get_const
    },
    {
        "try_get_const_after_add",
        Refs_try_get_const_after_add
    },
    {
        "try_get_const_empty",
        Refs_try_get_const_empty
    },
    {
        "untyped_try_get_const",
        Refs_untyped_try_get_const
    }
};

bake_test_case Module_testcases[] = {
    {
        "import",
        Module_import
    },
    {
        "lookup_from_scope",
        Module_lookup_from_scope
    },
    {
        "nested_module",
        Module_nested_module
    },
    {
        "nested_type_module",
        Module_nested_type_module
    },
    {
        "component_redefinition_outside_module",
        Module_component_redefinition_outside_module
    },
    {
        "module_tag_on_namespace",
        Module_module_tag_on_namespace
    },
    {
        "dtor_on_fini",
        Module_dtor_on_fini
    },
    {
        "implicit_module",
        Module_implicit_module
    },
    {
        "module_in_namespace_w_root_name",
        Module_module_in_namespace_w_root_name
    },
    {
        "module_as_entity",
        Module_module_as_entity
    },
    {
        "module_as_component",
        Module_module_as_component
    },
    {
        "module_with_core_name",
        Module_module_with_core_name
    },
    {
        "import_addons_two_worlds",
        Module_import_addons_two_worlds
    },
    {
        "lookup_module_after_reparent",
        Module_lookup_module_after_reparent
    },
    {
        "reparent_module_in_ctor",
        Module_reparent_module_in_ctor
    },
    {
        "component_scopes_do_not_become_modules",
        Module_component_scopes_do_not_become_modules
    },
    {
        "entity_scopes_do_not_become_modules",
        Module_entity_scopes_do_not_become_modules
    },
    {
        "rename_namespace_shorter",
        Module_rename_namespace_shorter
    },
    {
        "rename_namespace_longer",
        Module_rename_namespace_longer
    },
    {
        "rename_namespace_nested",
        Module_rename_namespace_nested
    },
    {
        "rename_reparent_root_module",
        Module_rename_reparent_root_module
    },
    {
        "no_recycle_after_rename_reparent",
        Module_no_recycle_after_rename_reparent
    },
    {
        "reimport_after_delete",
        Module_reimport_after_delete
    },
    {
        "component_name_w_module_name",
        Module_component_name_w_module_name
    },
    {
        "delete_module_w_implicit_component_and_system",
        Module_delete_module_w_implicit_component_and_system
    },
    {
        "delete_module_w_explicit_component_and_system",
        Module_delete_module_w_explicit_component_and_system
    },
    {
        "module_has_singleton",
        Module_module_has_singleton
    },
    {
        "rename_w_existing_entity_in_old_parent",
        Module_rename_w_existing_entity_in_old_parent
    },
    {
        "rename_to_ancestor_w_existing_entity_in_old_parent",
        Module_rename_to_ancestor_w_existing_entity_in_old_parent
    },
    {
        "nested_import_changes_scope_before_module_rename",
        Module_nested_import_changes_scope_before_module_rename
    },
    {
        "nested_import_changes_scope_after_module_rename",
        Module_nested_import_changes_scope_after_module_rename
    },
    {
        "scope_restored_after_import_w_nested_scope_change",
        Module_scope_restored_after_import_w_nested_scope_change
    },
    {
        "nested_import_changes_scope_no_rename",
        Module_nested_import_changes_scope_no_rename
    },
    {
        "rename_w_existing_component_in_old_parent",
        Module_rename_w_existing_component_in_old_parent
    }
};

bake_test_case ImplicitComponents_testcases[] = {
    {
        "add",
        ImplicitComponents_add
    },
    {
        "remove",
        ImplicitComponents_remove
    },
    {
        "has",
        ImplicitComponents_has
    },
    {
        "set",
        ImplicitComponents_set
    },
    {
        "get",
        ImplicitComponents_get
    },
    {
        "add_pair",
        ImplicitComponents_add_pair
    },
    {
        "remove_pair",
        ImplicitComponents_remove_pair
    },
    {
        "module",
        ImplicitComponents_module
    },
    {
        "system",
        ImplicitComponents_system
    },
    {
        "system_optional",
        ImplicitComponents_system_optional
    },
    {
        "system_const",
        ImplicitComponents_system_const
    },
    {
        "query",
        ImplicitComponents_query
    },
    {
        "implicit_name",
        ImplicitComponents_implicit_name
    },
    {
        "reinit",
        ImplicitComponents_reinit
    },
    {
        "reinit_scoped",
        ImplicitComponents_reinit_scoped
    },
    {
        "reinit_w_lifecycle",
        ImplicitComponents_reinit_w_lifecycle
    },
    {
        "first_use_in_system",
        ImplicitComponents_first_use_in_system
    },
    {
        "first_use_tag_in_system",
        ImplicitComponents_first_use_tag_in_system
    },
    {
        "first_use_enum_in_system",
        ImplicitComponents_first_use_enum_in_system
    },
    {
        "use_const",
        ImplicitComponents_use_const
    },
    {
        "use_const_w_stage",
        ImplicitComponents_use_const_w_stage
    },
    {
        "use_const_w_threads",
        ImplicitComponents_use_const_w_threads
    },
    {
        "implicit_base",
        ImplicitComponents_implicit_base
    },
    {
        "implicit_const",
        ImplicitComponents_implicit_const
    },
    {
        "implicit_ref",
        ImplicitComponents_implicit_ref
    },
    {
        "implicit_const_ref",
        ImplicitComponents_implicit_const_ref
    },
    {
        "vector_elem_type",
        ImplicitComponents_vector_elem_type
    },
    {
        "tag_has_component",
        ImplicitComponents_tag_has_component
    },
    {
        "component_has_component",
        ImplicitComponents_component_has_component
    }
};

bake_test_case WorldFactory_testcases[] = {
    {
        "entity",
        WorldFactory_entity
    },
    {
        "entity_w_name",
        WorldFactory_entity_w_name
    },
    {
        "entity_w_id",
        WorldFactory_entity_w_id
    },
    {
        "prefab",
        WorldFactory_prefab
    },
    {
        "prefab_w_name",
        WorldFactory_prefab_w_name
    },
    {
        "system",
        WorldFactory_system
    },
    {
        "system_w_name",
        WorldFactory_system_w_name
    },
    {
        "system_w_expr",
        WorldFactory_system_w_expr
    },
    {
        "query",
        WorldFactory_query
    },
    {
        "query_w_expr",
        WorldFactory_query_w_expr
    },
    {
        "module",
        WorldFactory_module
    }
};

bake_test_case World_testcases[] = {
    {
        "builtin_components",
        World_builtin_components
    },
    {
        "multi_world_empty",
        World_multi_world_empty
    },
    {
        "multi_world_component",
        World_multi_world_component
    },
    {
        "multi_world_component_namespace",
        World_multi_world_component_namespace
    },
    {
        "multi_world_module",
        World_multi_world_module
    },
    {
        "multi_world_recycled_component_different_generation",
        World_multi_world_recycled_component_different_generation
    },
    {
        "type_id",
        World_type_id
    },
    {
        "different_comp_same_name",
        World_different_comp_same_name
    },
    {
        "reregister_after_reset",
        World_reregister_after_reset
    },
    {
        "reregister_after_reset_w_namespace",
        World_reregister_after_reset_w_namespace
    },
    {
        "reregister_namespace",
        World_reregister_namespace
    },
    {
        "reregister_after_delete",
        World_reregister_after_delete
    },
    {
        "implicit_reregister_after_reset",
        World_implicit_reregister_after_reset
    },
    {
        "register_short_template",
        World_register_short_template
    },
    {
        "reimport",
        World_reimport
    },
    {
        "reimport_module_after_reset",
        World_reimport_module_after_reset
    },
    {
        "reimport_module_new_world",
        World_reimport_module_new_world
    },
    {
        "reimport_namespaced_module",
        World_reimport_namespaced_module
    },
    {
        "c_interop_module",
        World_c_interop_module
    },
    {
        "c_interop_after_reset",
        World_c_interop_after_reset
    },
    {
        "c_interop_module_no_names",
        World_c_interop_module_no_names
    },
    {
        "implicit_register_w_new_world",
        World_implicit_register_w_new_world
    },
    {
        "implicit_register_after_reset_register_w_custom_name",
        World_implicit_register_after_reset_register_w_custom_name
    },
    {
        "register_after_reset_register_w_custom_name",
        World_register_after_reset_register_w_custom_name
    },
    {
        "register_builtin_after_reset",
        World_register_builtin_after_reset
    },
    {
        "register_meta_after_reset",
        World_register_meta_after_reset
    },
    {
        "reregister_after_reset_w_hooks_and_in_use",
        World_reregister_after_reset_w_hooks_and_in_use
    },
    {
        "reregister_after_reset_w_hooks_and_in_use_implicit",
        World_reregister_after_reset_w_hooks_and_in_use_implicit
    },
    {
        "register_component_w_core_name",
        World_register_component_w_core_name
    },
    {
        "register_nested_component_in_module",
        World_register_nested_component_in_module
    },
    {
        "count",
        World_count
    },
    {
        "count_id",
        World_count_id
    },
    {
        "count_pair",
        World_count_pair
    },
    {
        "count_pair_type_id",
        World_count_pair_type_id
    },
    {
        "count_pair_id",
        World_count_pair_id
    },
    {
        "staged_count",
        World_staged_count
    },
    {
        "async_stage_add",
        World_async_stage_add
    },
    {
        "with_scope",
        World_with_scope
    },
    {
        "with_scope_nested",
        World_with_scope_nested
    },
    {
        "with_scope_type",
        World_with_scope_type
    },
    {
        "with_scope_type_staged",
        World_with_scope_type_staged
    },
    {
        "with_scope_no_lambda",
        World_with_scope_no_lambda
    },
    {
        "with_scope_type_no_lambda",
        World_with_scope_type_no_lambda
    },
    {
        "recursive_lookup",
        World_recursive_lookup
    },
    {
        "type_w_tag_name",
        World_type_w_tag_name
    },
    {
        "entity_w_tag_name",
        World_entity_w_tag_name
    },
    {
        "template_component_name",
        World_template_component_name
    },
    {
        "template_component_w_namespace_name",
        World_template_component_w_namespace_name
    },
    {
        "template_component_w_same_namespace_name",
        World_template_component_w_same_namespace_name
    },
    {
        "template_component_w_namespace_name_and_namespaced_arg",
        World_template_component_w_namespace_name_and_namespaced_arg
    },
    {
        "template_component_w_same_namespace_name_and_namespaced_arg",
        World_template_component_w_same_namespace_name_and_namespaced_arg
    },
    {
        "template_component_from_module_2_args",
        World_template_component_from_module_2_args
    },
    {
        "entity_as_tag",
        World_entity_as_tag
    },
    {
        "entity_w_name_as_tag",
        World_entity_w_name_as_tag
    },
    {
        "entity_as_component",
        World_entity_as_component
    },
    {
        "entity_w_name_as_component",
        World_entity_w_name_as_component
    },
    {
        "entity_as_component_2_worlds",
        World_entity_as_component_2_worlds
    },
    {
        "entity_as_namespaced_component_2_worlds",
        World_entity_as_namespaced_component_2_worlds
    },
    {
        "entity_as_component_2_worlds_implicit_namespaced",
        World_entity_as_component_2_worlds_implicit_namespaced
    },
    {
        "delete_with_id",
        World_delete_with_id
    },
    {
        "delete_with_type",
        World_delete_with_type
    },
    {
        "delete_with_pair",
        World_delete_with_pair
    },
    {
        "delete_with_pair_type",
        World_delete_with_pair_type
    },
    {
        "delete_with_implicit",
        World_delete_with_implicit
    },
    {
        "delete_with_pair_implicit",
        World_delete_with_pair_implicit
    },
    {
        "remove_all_id",
        World_remove_all_id
    },
    {
        "remove_all_type",
        World_remove_all_type
    },
    {
        "remove_all_pair",
        World_remove_all_pair
    },
    {
        "remove_all_pair_type",
        World_remove_all_pair_type
    },
    {
        "remove_all_implicit",
        World_remove_all_implicit
    },
    {
        "remove_all_pair_implicit",
        World_remove_all_pair_implicit
    },
    {
        "get_scope",
        World_get_scope
    },
    {
        "get_scope_type",
        World_get_scope_type
    },
    {
        "register_namespace_after_component",
        World_register_namespace_after_component
    },
    {
        "is_alive",
        World_is_alive
    },
    {
        "is_valid",
        World_is_valid
    },
    {
        "exists",
        World_exists
    },
    {
        "get_alive",
        World_get_alive
    },
    {
        "make_alive",
        World_make_alive
    },
    {
        "get_tick",
        World_get_tick
    },
    {
        "register_from_scope",
        World_register_from_scope
    },
    {
        "register_nested_from_scope",
        World_register_nested_from_scope
    },
    {
        "register_w_root_name",
        World_register_w_root_name
    },
    {
        "register_nested_w_root_name",
        World_register_nested_w_root_name
    },
    {
        "set_lookup_path",
        World_set_lookup_path
    },
    {
        "run_post_frame",
        World_run_post_frame
    },
    {
        "component_w_low_id",
        World_component_w_low_id
    },
    {
        "get_set_log_level",
        World_get_set_log_level
    },
    {
        "log_warn_caller_file_line",
        World_log_warn_caller_file_line
    },
    {
        "log_err_caller_file_line",
        World_log_err_caller_file_line
    },
    {
        "log_trace_caller_file_line",
        World_log_trace_caller_file_line
    },
    {
        "log_dbg_caller_file_line",
        World_log_dbg_caller_file_line
    },
    {
        "log_push_caller_file_line",
        World_log_push_caller_file_line
    },
    {
        "log_w_std_string_fmt",
        World_log_w_std_string_fmt
    },
    {
        "reset_world",
        World_reset_world
    },
    {
        "reset_set_rest_after_reset",
        World_reset_set_rest_after_reset
    },
    {
        "id_from_pair_type",
        World_id_from_pair_type
    },
    {
        "scope_w_name",
        World_scope_w_name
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
        "make_pair",
        World_make_pair
    },
    {
        "make_pair_of_pair_id",
        World_make_pair_of_pair_id
    },
    {
        "make_pair_of_pair_id_tgt",
        World_make_pair_of_pair_id_tgt
    },
    {
        "make_pair_of_pair_type",
        World_make_pair_of_pair_type
    },
    {
        "delta_time",
        World_delta_time
    },
    {
        "atfini",
        World_atfini
    },
    {
        "atfini_w_ctx",
        World_atfini_w_ctx
    },
    {
        "world_mini",
        World_world_mini
    },
    {
        "copy_world",
        World_copy_world
    },
    {
        "fini_reentrancy",
        World_fini_reentrancy
    },
    {
        "fini_copy_move_assign",
        World_fini_copy_move_assign
    },
    {
        "world_init_fini_log_all",
        World_world_init_fini_log_all
    },
    {
        "exclusive_access_self_mutate",
        World_exclusive_access_self_mutate
    },
    {
        "exclusive_access_other_mutate",
        World_exclusive_access_other_mutate
    },
    {
        "id_if_registered",
        World_id_if_registered
    },
    {
        "get_type_info_t",
        World_get_type_info_t
    },
    {
        "get_type_info_T",
        World_get_type_info_T
    },
    {
        "get_type_info_r_t",
        World_get_type_info_r_t
    },
    {
        "get_type_info_R_t",
        World_get_type_info_R_t
    },
    {
        "get_type_info_R_T",
        World_get_type_info_R_T
    },
    {
        "get_type_info_t_tag",
        World_get_type_info_t_tag
    },
    {
        "get_type_info_T_tag",
        World_get_type_info_T_tag
    },
    {
        "get_type_info_r_t_tag",
        World_get_type_info_r_t_tag
    },
    {
        "get_type_info_R_t_tag",
        World_get_type_info_R_t_tag
    },
    {
        "get_type_info_R_T_tag",
        World_get_type_info_R_T_tag
    },
    {
        "fini_w_scoped_component_added_to_builtin",
        World_fini_w_scoped_component_added_to_builtin
    },
    {
        "fini_w_scoped_tag_added_to_builtin",
        World_fini_w_scoped_tag_added_to_builtin
    },
    {
        "each_w_std_bind_entity",
        World_each_w_std_bind_entity
    },
    {
        "each_w_std_bind_front_entity",
        World_each_w_std_bind_front_entity
    },
    {
        "each_w_stateful_functor_2_tables",
        World_each_w_stateful_functor_2_tables
    },
    {
        "each_id_w_stateful_functor_2_tables",
        World_each_id_w_stateful_functor_2_tables
    }
};

bake_test_case Singleton_testcases[] = {
    {
        "set_get_singleton",
        Singleton_set_get_singleton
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
        "modified_singleton",
        Singleton_modified_singleton
    },
    {
        "add_singleton",
        Singleton_add_singleton
    },
    {
        "remove_singleton",
        Singleton_remove_singleton
    },
    {
        "has_singleton",
        Singleton_has_singleton
    },
    {
        "singleton_system",
        Singleton_singleton_system
    },
    {
        "get_singleton",
        Singleton_get_singleton
    },
    {
        "type_id_from_world",
        Singleton_type_id_from_world
    },
    {
        "set_lambda",
        Singleton_set_lambda
    },
    {
        "get_lambda",
        Singleton_get_lambda
    },
    {
        "get_write_lambda",
        Singleton_get_write_lambda
    },
    {
        "get_set_singleton_pair_R_T",
        Singleton_get_set_singleton_pair_R_T
    },
    {
        "get_set_singleton_pair_R_t",
        Singleton_get_set_singleton_pair_R_t
    },
    {
        "add_remove_singleton_pair_R_T",
        Singleton_add_remove_singleton_pair_R_T
    },
    {
        "add_remove_singleton_pair_R_t",
        Singleton_add_remove_singleton_pair_R_t
    },
    {
        "add_remove_singleton_pair_r_t",
        Singleton_add_remove_singleton_pair_r_t
    },
    {
        "get_target",
        Singleton_get_target
    },
    {
        "singleton_enum",
        Singleton_singleton_enum
    },
    {
        "get_w_id",
        Singleton_get_w_id
    },
    {
        "get_T",
        Singleton_get_T
    },
    {
        "get_r_t",
        Singleton_get_r_t
    },
    {
        "get_R_t",
        Singleton_get_R_t
    },
    {
        "get_R_T",
        Singleton_get_R_T
    },
    {
        "get_w_id_not_found",
        Singleton_get_w_id_not_found
    },
    {
        "get_T_not_found",
        Singleton_get_T_not_found
    },
    {
        "get_r_t_not_found",
        Singleton_get_r_t_not_found
    },
    {
        "get_R_t_not_found",
        Singleton_get_R_t_not_found
    },
    {
        "get_R_T_not_found",
        Singleton_get_R_T_not_found
    },
    {
        "try_get_w_id",
        Singleton_try_get_w_id
    },
    {
        "try_get_T",
        Singleton_try_get_T
    },
    {
        "try_get_r_t",
        Singleton_try_get_r_t
    },
    {
        "try_get_R_t",
        Singleton_try_get_R_t
    },
    {
        "try_get_R_T",
        Singleton_try_get_R_T
    },
    {
        "get_mut_w_id",
        Singleton_get_mut_w_id
    },
    {
        "get_mut_T",
        Singleton_get_mut_T
    },
    {
        "get_mut_r_t",
        Singleton_get_mut_r_t
    },
    {
        "get_mut_R_t",
        Singleton_get_mut_R_t
    },
    {
        "get_mut_R_T",
        Singleton_get_mut_R_T
    },
    {
        "get_mut_w_id_not_found",
        Singleton_get_mut_w_id_not_found
    },
    {
        "get_mut_T_not_found",
        Singleton_get_mut_T_not_found
    },
    {
        "get_mut_r_t_not_found",
        Singleton_get_mut_r_t_not_found
    },
    {
        "get_mut_R_t_not_found",
        Singleton_get_mut_R_t_not_found
    },
    {
        "get_mut_R_T_not_found",
        Singleton_get_mut_R_T_not_found
    },
    {
        "try_get_mut_w_id",
        Singleton_try_get_mut_w_id
    },
    {
        "try_get_mut_T",
        Singleton_try_get_mut_T
    },
    {
        "try_get_mut_r_t",
        Singleton_try_get_mut_r_t
    },
    {
        "try_get_mut_R_t",
        Singleton_try_get_mut_R_t
    },
    {
        "try_get_mut_R_T",
        Singleton_try_get_mut_R_T
    },
    {
        "set_singleton_w_implicit_conversion",
        Singleton_set_singleton_w_implicit_conversion
    },
    {
        "set_singleton_unique_ptr_w_derived",
        Singleton_set_singleton_unique_ptr_w_derived
    },
    {
        "set_singleton_pair_unique_ptr",
        Singleton_set_singleton_pair_unique_ptr
    }
};

bake_test_case Meta_testcases[] = {
    {
        "struct",
        Meta_struct
    },
    {
        "nested_struct",
        Meta_nested_struct
    },
    {
        "struct_w_portable_type",
        Meta_struct_w_portable_type
    },
    {
        "partial_struct",
        Meta_partial_struct
    },
    {
        "partial_struct_custom_offset",
        Meta_partial_struct_custom_offset
    },
    {
        "units",
        Meta_units
    },
    {
        "unit_w_quantity",
        Meta_unit_w_quantity
    },
    {
        "unit_w_prefix",
        Meta_unit_w_prefix
    },
    {
        "unit_w_over",
        Meta_unit_w_over
    },
    {
        "bitmask",
        Meta_bitmask
    },
    {
        "bitmask_w_zero_constant",
        Meta_bitmask_w_zero_constant
    },
    {
        "custom_i32_to_json",
        Meta_custom_i32_to_json
    },
    {
        "custom_std_string_to_json",
        Meta_custom_std_string_to_json
    },
    {
        "custom_std_vector_i32_to_json",
        Meta_custom_std_vector_i32_to_json
    },
    {
        "custom_std_vector_std_string_to_json",
        Meta_custom_std_vector_std_string_to_json
    },
    {
        "type_w_std_vector",
        Meta_type_w_std_vector
    },
    {
        "type_w_std_string",
        Meta_type_w_std_string
    },
    {
        "type_w_std_vector_std_string",
        Meta_type_w_std_vector_std_string
    },
    {
        "type_w_std_string_std_vector",
        Meta_type_w_std_string_std_vector
    },
    {
        "type_w_std_string_std_string",
        Meta_type_w_std_string_std_string
    },
    {
        "type_w_std_vector_std_vector",
        Meta_type_w_std_vector_std_vector
    },
    {
        "type_w_std_vector_std_string_std_vector",
        Meta_type_w_std_vector_std_string_std_vector
    },
    {
        "type_w_std_vector_std_vector_std_string",
        Meta_type_w_std_vector_std_vector_std_string
    },
    {
        "primitive_type",
        Meta_primitive_type
    },
    {
        "array_type",
        Meta_array_type
    },
    {
        "vector_type",
        Meta_vector_type
    },
    {
        "i32_from_json",
        Meta_i32_from_json
    },
    {
        "struct_from_json",
        Meta_struct_from_json
    },
    {
        "void_from_json",
        Meta_void_from_json
    },
    {
        "entity_from_json_empty",
        Meta_entity_from_json_empty
    },
    {
        "entity_from_json_w_path",
        Meta_entity_from_json_w_path
    },
    {
        "entity_from_json_w_ids",
        Meta_entity_from_json_w_ids
    },
    {
        "entity_from_json_w_values",
        Meta_entity_from_json_w_values
    },
    {
        "set_type_json",
        Meta_set_type_json
    },
    {
        "set_pair_R_T_json",
        Meta_set_pair_R_T_json
    },
    {
        "set_pair_R_t_json",
        Meta_set_pair_R_t_json
    },
    {
        "set_pair_r_T_json",
        Meta_set_pair_r_T_json
    },
    {
        "set_pair_r_t_json",
        Meta_set_pair_r_t_json
    },
    {
        "set_id_json",
        Meta_set_id_json
    },
    {
        "ser_deser_std_string",
        Meta_ser_deser_std_string
    },
    {
        "ser_deser_std_vector_int",
        Meta_ser_deser_std_vector_int
    },
    {
        "ser_deser_std_vector_std_string",
        Meta_ser_deser_std_vector_std_string
    },
    {
        "ser_deser_type_w_std_string_std_vector_std_string",
        Meta_ser_deser_type_w_std_string_std_vector_std_string
    },
    {
        "ser_deser_std_optional_int",
        Meta_ser_deser_std_optional_int
    },
    {
        "ser_deser_std_optional_std_vector_int",
        Meta_ser_deser_std_optional_std_vector_int
    },
    {
        "ser_deser_std_optional_std_string",
        Meta_ser_deser_std_optional_std_string
    },
    {
        "std_vector_random_access",
        Meta_std_vector_random_access
    },
    {
        "struct_random_access",
        Meta_struct_random_access
    },
    {
        "ser_deser_flecs_entity",
        Meta_ser_deser_flecs_entity
    },
    {
        "world_ser_deser_flecs_entity",
        Meta_world_ser_deser_flecs_entity
    },
    {
        "new_world_ser_deser_flecs_entity",
        Meta_new_world_ser_deser_flecs_entity
    },
    {
        "new_world_ser_deser_empty_flecs_entity",
        Meta_new_world_ser_deser_empty_flecs_entity
    },
    {
        "opaque_vector_w_builder",
        Meta_opaque_vector_w_builder
    },
    {
        "deser_entity_w_path",
        Meta_deser_entity_w_path
    },
    {
        "enum_w_bits",
        Meta_enum_w_bits
    },
    {
        "value_range",
        Meta_value_range
    },
    {
        "warning_range",
        Meta_warning_range
    },
    {
        "error_range",
        Meta_error_range
    },
    {
        "struct_member_ptr",
        Meta_struct_member_ptr
    },
    {
        "struct_member_ptr_packed_struct",
        Meta_struct_member_ptr_packed_struct
    },
    {
        "component_as_array",
        Meta_component_as_array
    },
    {
        "out_of_order_member_declaration",
        Meta_out_of_order_member_declaration
    },
    {
        "entity_to_json",
        Meta_entity_to_json
    },
    {
        "iter_to_json",
        Meta_iter_to_json
    },
    {
        "query_to_json",
        Meta_query_to_json
    },
    {
        "entity_to_json_w_default_desc",
        Meta_entity_to_json_w_default_desc
    },
    {
        "query_to_json_w_default_desc",
        Meta_query_to_json_w_default_desc
    },
    {
        "script_to_std_vector_int",
        Meta_script_to_std_vector_int
    },
    {
        "script_to_std_vector_std_string",
        Meta_script_to_std_vector_std_string
    },
    {
        "ser_deser_alias",
        Meta_ser_deser_alias
    },
    {
        "ecs_struct_macro",
        Meta_ecs_struct_macro
    },
    {
        "ecs_struct_macro_nested",
        Meta_ecs_struct_macro_nested
    },
    {
        "ecs_struct_macro_idempotent",
        Meta_ecs_struct_macro_idempotent
    },
    {
        "ecs_enum_macro",
        Meta_ecs_enum_macro
    },
    {
        "ecs_bitmask_macro",
        Meta_ecs_bitmask_macro
    },
    {
        "ecs_struct_macro_no_reflection_for_plain_struct",
        Meta_ecs_struct_macro_no_reflection_for_plain_struct
    },
    {
        "entity_to_json_w_pretty",
        Meta_entity_to_json_w_pretty
    },
    {
        "query_to_json_w_pretty",
        Meta_query_to_json_w_pretty
    },
    {
        "string_null_neq_empty",
        Meta_string_null_neq_empty
    },
    {
        "untyped_constant_w_invalid_id_name",
        Meta_untyped_constant_w_invalid_id_name
    }
};

bake_test_case Table_testcases[] = {
    {
        "each",
        Table_each
    },
    {
        "each_locked",
        Table_each_locked
    },
    {
        "each_without_entity",
        Table_each_without_entity
    },
    {
        "each_without_entity_locked",
        Table_each_without_entity_locked
    },
    {
        "iter",
        Table_iter
    },
    {
        "iter_locked",
        Table_iter_locked
    },
    {
        "multi_get",
        Table_multi_get
    },
    {
        "multi_get_locked",
        Table_multi_get_locked
    },
    {
        "multi_set",
        Table_multi_set
    },
    {
        "multi_set_locked",
        Table_multi_set_locked
    },
    {
        "count",
        Table_count
    },
    {
        "has_id",
        Table_has_id
    },
    {
        "has_T",
        Table_has_T
    },
    {
        "has_pair_r_t",
        Table_has_pair_r_t
    },
    {
        "has_pair_R_t",
        Table_has_pair_R_t
    },
    {
        "has_pair_R_T",
        Table_has_pair_R_T
    },
    {
        "get_id",
        Table_get_id
    },
    {
        "get_T",
        Table_get_T
    },
    {
        "get_T_enum",
        Table_get_T_enum
    },
    {
        "get_pair_r_t",
        Table_get_pair_r_t
    },
    {
        "get_pair_R_t",
        Table_get_pair_R_t
    },
    {
        "get_pair_R_T",
        Table_get_pair_R_T
    },
    {
        "range_get_id",
        Table_range_get_id
    },
    {
        "range_get_T",
        Table_range_get_T
    },
    {
        "range_get_pair_r_t",
        Table_range_get_pair_r_t
    },
    {
        "range_get_pair_R_t",
        Table_range_get_pair_R_t
    },
    {
        "range_get_pair_R_T",
        Table_range_get_pair_R_T
    },
    {
        "get_depth",
        Table_get_depth
    },
    {
        "get_depth_w_type",
        Table_get_depth_w_type
    },
    {
        "iter_type",
        Table_iter_type
    },
    {
        "get_size",
        Table_get_size
    },
    {
        "get_entities",
        Table_get_entities
    },
    {
        "get_records",
        Table_get_records
    },
    {
        "get_id",
        Table_get_id
    },
    {
        "lock",
        Table_lock
    },
    {
        "unlock",
        Table_unlock
    },
    {
        "has_flags",
        Table_has_flags
    },
    {
        "clear_entities",
        Table_clear_entities
    },
    {
        "get_T_missing",
        Table_get_T_missing
    },
    {
        "get_id_missing",
        Table_get_id_missing
    },
    {
        "try_get_T_missing",
        Table_try_get_T_missing
    },
    {
        "range_count_through_table_ref",
        Table_range_count_through_table_ref
    },
    {
        "range_get_entities",
        Table_range_get_entities
    }
};

bake_test_case ComponentTraits_testcases[] = {
    {
        "dont_fragment_explicit",
        ComponentTraits_dont_fragment_explicit
    },
    {
        "dont_fragment_implicit",
        ComponentTraits_dont_fragment_implicit
    },
    {
        "on_instantiate_override_explicit",
        ComponentTraits_on_instantiate_override_explicit
    },
    {
        "on_instantiate_override_implicit",
        ComponentTraits_on_instantiate_override_implicit
    },
    {
        "on_instantiate_inherit_explicit",
        ComponentTraits_on_instantiate_inherit_explicit
    },
    {
        "on_instantiate_inherit_implicit",
        ComponentTraits_on_instantiate_inherit_implicit
    },
    {
        "on_instantiate_dont_inherit_explicit",
        ComponentTraits_on_instantiate_dont_inherit_explicit
    },
    {
        "on_instantiate_dont_inherit_implicit",
        ComponentTraits_on_instantiate_dont_inherit_implicit
    },
    {
        "on_instantiate_specialized_explicit",
        ComponentTraits_on_instantiate_specialized_explicit
    },
    {
        "on_instantiate_specialized_implicit",
        ComponentTraits_on_instantiate_specialized_implicit
    },
    {
        "dont_fragment_dont_inherit_explicit",
        ComponentTraits_dont_fragment_dont_inherit_explicit
    },
    {
        "dont_fragment_dont_inherit_implicit",
        ComponentTraits_dont_fragment_dont_inherit_implicit
    },
    {
        "no_traits_explicit",
        ComponentTraits_no_traits_explicit
    },
    {
        "no_traits_implicit",
        ComponentTraits_no_traits_implicit
    },
    {
        "sparse_explicit",
        ComponentTraits_sparse_explicit
    },
    {
        "sparse_implicit",
        ComponentTraits_sparse_implicit
    },
    {
        "sparse_specialized",
        ComponentTraits_sparse_specialized
    },
    {
        "sparse_get_get_mut",
        ComponentTraits_sparse_get_get_mut
    },
    {
        "sparse_try_get_not_found",
        ComponentTraits_sparse_try_get_not_found
    },
    {
        "dont_fragment_get_get_mut",
        ComponentTraits_dont_fragment_get_get_mut
    },
    {
        "on_instantiate_override_get_get_mut",
        ComponentTraits_on_instantiate_override_get_get_mut
    },
    {
        "on_instantiate_dont_inherit_get_get_mut",
        ComponentTraits_on_instantiate_dont_inherit_get_get_mut
    },
    {
        "get_dispatch",
        ComponentTraits_get_dispatch
    },
    {
        "dynamic_inherit_dense_owned",
        ComponentTraits_dynamic_inherit_dense_owned
    },
    {
        "dynamic_inherit_dense_inherited",
        ComponentTraits_dynamic_inherit_dense_inherited
    },
    {
        "dynamic_inherit_sparse_owned",
        ComponentTraits_dynamic_inherit_sparse_owned
    },
    {
        "dynamic_inherit_sparse_owned_get_mut",
        ComponentTraits_dynamic_inherit_sparse_owned_get_mut
    },
    {
        "dynamic_inherit_sparse_inherited",
        ComponentTraits_dynamic_inherit_sparse_inherited
    },
    {
        "dynamic_inherit_dont_fragment_owned",
        ComponentTraits_dynamic_inherit_dont_fragment_owned
    },
    {
        "dynamic_inherit_dont_fragment_owned_get_mut",
        ComponentTraits_dynamic_inherit_dont_fragment_owned_get_mut
    },
    {
        "dynamic_inherit_dont_fragment_inherited",
        ComponentTraits_dynamic_inherit_dont_fragment_inherited
    },
    {
        "static_inherit_dense_owned",
        ComponentTraits_static_inherit_dense_owned
    },
    {
        "static_inherit_dense_inherited",
        ComponentTraits_static_inherit_dense_inherited
    },
    {
        "static_inherit_sparse_owned",
        ComponentTraits_static_inherit_sparse_owned
    },
    {
        "static_inherit_sparse_inherited",
        ComponentTraits_static_inherit_sparse_inherited
    },
    {
        "static_inherit_dont_fragment_owned",
        ComponentTraits_static_inherit_dont_fragment_owned
    },
    {
        "static_inherit_dont_fragment_inherited",
        ComponentTraits_static_inherit_dont_fragment_inherited
    },
    {
        "on_instantiate_children_inherit",
        ComponentTraits_on_instantiate_children_inherit
    },
    {
        "on_instantiate_children_dont_inherit",
        ComponentTraits_on_instantiate_children_dont_inherit
    },
    {
        "target_kind",
        ComponentTraits_target_kind
    }
};

const char* QueryBuilder_cache_kind_param[] = {"default", "auto"};
bake_test_param QueryBuilder_params[] = {
    {"cache_kind", (char**)QueryBuilder_cache_kind_param, 2}
};

static bake_test_suite suites[] = {
    {
        "Script",
        NULL,
        NULL,
        14,
        Script_testcases
    },
    {
        "PrettyFunction",
        NULL,
        NULL,
        2,
        PrettyFunction_testcases
    },
    {
        "Entity",
        NULL,
        NULL,
        422,
        Entity_testcases
    },
    {
        "OrderedChildren",
        NULL,
        NULL,
        4,
        OrderedChildren_testcases
    },
    {
        "Pairs",
        NULL,
        NULL,
        72,
        Pairs_testcases
    },
    {
        "Enum",
        NULL,
        NULL,
        54,
        Enum_testcases
    },
    {
        "Union",
        NULL,
        NULL,
        5,
        Union_testcases
    },
    {
        "Paths",
        NULL,
        NULL,
        25,
        Paths_testcases
    },
    {
        "System",
        NULL,
        NULL,
        81,
        System_testcases
    },
    {
        "Event",
        NULL,
        NULL,
        33,
        Event_testcases
    },
    {
        "Iterable",
        NULL,
        NULL,
        6,
        Iterable_testcases
    },
    {
        "Query",
        NULL,
        NULL,
        184,
        Query_testcases
    },
    {
        "QueryBuilder",
        QueryBuilder_setup,
        NULL,
        196,
        QueryBuilder_testcases,
        1,
        QueryBuilder_params
    },
    {
        "SystemBuilder",
        NULL,
        NULL,
        30,
        SystemBuilder_testcases
    },
    {
        "Observer",
        NULL,
        NULL,
        94,
        Observer_testcases
    },
    {
        "ComponentLifecycle",
        NULL,
        NULL,
        109,
        ComponentLifecycle_testcases
    },
    {
        "Refs",
        NULL,
        NULL,
        34,
        Refs_testcases
    },
    {
        "Module",
        NULL,
        NULL,
        34,
        Module_testcases
    },
    {
        "ImplicitComponents",
        NULL,
        NULL,
        29,
        ImplicitComponents_testcases
    },
    {
        "WorldFactory",
        NULL,
        NULL,
        11,
        WorldFactory_testcases
    },
    {
        "World",
        NULL,
        NULL,
        133,
        World_testcases
    },
    {
        "Singleton",
        NULL,
        NULL,
        53,
        Singleton_testcases
    },
    {
        "Meta",
        NULL,
        NULL,
        80,
        Meta_testcases
    },
    {
        "Table",
        NULL,
        NULL,
        43,
        Table_testcases
    },
    {
        "ComponentTraits",
        NULL,
        NULL,
        40,
        ComponentTraits_testcases
    }
};

int main(int argc, char *argv[]) {
    return bake_test_run("cpp", argc, argv, suites, 25);
}
