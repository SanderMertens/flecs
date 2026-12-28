
/* A friendly warning from bake.test
 * ----------------------------------------------------------------------------
 * This file is generated. To add/remove testcases modify the 'project.json' of
 * the test project. ANY CHANGE TO THIS FILE IS LOST AFTER (RE)BUILDING!
 * ----------------------------------------------------------------------------
 */

#include <script.h>

// Testsuite 'Eval'
void Eval_setup(void);
void Eval_2_components_same_line_w_semicolon(void);
void Eval_2_entities_same_line_w_semicolon(void);
void Eval_semicolon_after_scope_close(void);
void Eval_semicolon_after_scope_close_in_scope(void);
void Eval_semicolon_after_if_scope(void);
void Eval_semicolon_after_with_scope(void);
void Eval_null(void);
void Eval_empty(void);
void Eval_space(void);
void Eval_space_newline(void);
void Eval_two_empty_newlines(void);
void Eval_three_empty_newlines(void);
void Eval_newline_trailing_space(void);
void Eval_newline_trailing_spaces(void);
void Eval_multiple_trailing_newlines(void);
void Eval_space_crlf(void);
void Eval_two_empty_crlfs(void);
void Eval_three_empty_crlfs(void);
void Eval_crlf_trailing_space(void);
void Eval_crlf_trailing_spaces(void);
void Eval_multiple_trailing_crlfs(void);
void Eval_entity(void);
void Eval_entity_newline(void);
void Eval_entity_crlf(void);
void Eval_entity_w_core_name(void);
void Eval_2_entities(void);
void Eval_2_entities_crlf(void);
void Eval_line_comment(void);
void Eval_line_comment_before_stmt(void);
void Eval_line_comment_after_stmt(void);
void Eval_line_comment_between_stmt(void);
void Eval_multiple_line_comment(void);
void Eval_multiple_line_comment_w_newlines(void);
void Eval_line_comment_after_stmt_same_line(void);
void Eval_line_comment_before_scope_open(void);
void Eval_line_comment_after_newline_before_scope_open(void);
void Eval_line_comment_after_newline_before_newline_scope_open(void);
void Eval_line_comment_multiple_before_newline_scope_open(void);
void Eval_line_comment_after_newline_before_whitespace_newline_scope_open(void);
void Eval_line_comment_after_newline_before_newline_scope_open_crlf(void);
void Eval_line_comment_before_multi_line_comment_before_scope_open(void);
void Eval_line_comment_after_newline_before_3_newline_scope_open(void);
void Eval_line_comment_after_newline_before_mixed_comment_newline_scope_open(void);
void Eval_multi_line_comment_after_newline_before_mixed_comment_newline_scope_open(void);
void Eval_multi_line_comment_after_newline_before_mixed_comment_newline_scope_open_crlf(void);
void Eval_line_comment_after_newline_before_mixed_line_endings_scope_open(void);
void Eval_line_comment_after_newline_before_multiple_multi_line_comments_scope_open(void);
void Eval_multi_line_comment(void);
void Eval_multi_line_comment_before_stmt(void);
void Eval_multi_line_comment_after_stmt(void);
void Eval_multi_line_comment_between_stmt(void);
void Eval_multiple_multi_line_comment(void);
void Eval_multiple_multi_line_comment_w_newlines(void);
void Eval_multi_line_comment_after_stmt_same_line(void);
void Eval_multi_line_comment_before_scope_open(void);
void Eval_multi_line_comment_after_newline_before_scope_open(void);
void Eval_multi_line_comment_multiple_lines(void);
void Eval_hierarchy_1_child(void);
void Eval_hierarchy_2_children(void);
void Eval_hierarchy_1_child_same_line(void);
void Eval_entity_after_hierarchy(void);
void Eval_newline_before_scope_open(void);
void Eval_newline_w_whitespace_before_scope_open(void);
void Eval_2_newline_before_scope_open(void);
void Eval_2_newline_w_whitespace_before_scope_open(void);
void Eval_3_newline_before_scope_open(void);
void Eval_3_newline_w_comment_before_scope_open(void);
void Eval_hierarchy_2_levels(void);
void Eval_hierarchy_2_levels_2_subtrees(void);
void Eval_create_in_scope(void);
void Eval_hierarchy_w_pred_subj(void);
void Eval_hierarchy_custom_relation(void);
void Eval_hierarchy_custom_relation_2_levels(void);
void Eval_hierarchy_custom_relation_apply_to_object(void);
void Eval_hierarchy_custom_relation_apply_to_object_2_levels(void);
void Eval_entity_after_hierarchy_custom_relation(void);
void Eval_entity_after_hierarchy_custom_relation_2_levels(void);
void Eval_with_tag(void);
void Eval_with_many_tags(void);
void Eval_with_tag_2_entities(void);
void Eval_with_tag_same_line(void);
void Eval_with_tag_2_levels(void);
void Eval_with_tag_2_levels_2_subtrees(void);
void Eval_with_n_tags(void);
void Eval_with_n_tags_2_levels(void);
void Eval_with_after_scope(void);
void Eval_with_after_with(void);
void Eval_scope_inside_with_inside_scope(void);
void Eval_with_inside_scope(void);
void Eval_with_tag_core_name(void);
void Eval_pair_w_target_from_with(void);
void Eval_pair_w_target_from_with_in_scope(void);
void Eval_inherit(void);
void Eval_inherit_newline(void);
void Eval_inherit_w_colon(void);
void Eval_inherit_w_colon_w_scope(void);
void Eval_inherit_w_colon_prefab_warns(void);
void Eval_assign_component_w_value(void);
void Eval_assign_tag_in_assign_scope(void);
void Eval_assign_tag_in_assign_scope_same_line(void);
void Eval_assign_tag_in_assign_scope_core_name(void);
void Eval_assign_component_value_in_assign_scope(void);
void Eval_assign_2_component_values_in_assign_scope(void);
void Eval_type_and_assign_in_plecs(void);
void Eval_type_and_assign_in_plecs_w_2_members(void);
void Eval_type_and_assign_in_plecs_w_3_members(void);
void Eval_type_and_assign_in_plecs_w_enum(void);
void Eval_type_and_assign_in_plecs_w_enum_using_meta(void);
void Eval_type_and_assign_in_plecs_w_enum_primitive_using_meta(void);
void Eval_type_and_assign_in_plecs_w_enum_primitive_and_struct(void);
void Eval_type_and_assign_in_plecs_nested_member(void);
void Eval_dot_assign_nested_member(void);
void Eval_dot_assign_binary_expr(void);
void Eval_open_scope_no_parent(void);
void Eval_create_subject_in_root_scope_w_resolvable_id(void);
void Eval_create_subject_in_scope_w_resolvable_id(void);
void Eval_create_subject_in_scope_w_resolvable_id_using(void);
void Eval_using_scope(void);
void Eval_using_tab_after_keyword(void);
void Eval_using_nested_scope(void);
void Eval_using_nested_in_scope(void);
void Eval_using_with_scope(void);
void Eval_using_w_entity_ref_in_value_2_members(void);
void Eval_using_w_entity_ref_in_value_3_members(void);
void Eval_script_w_only_using(void);
void Eval_2_using_scope(void);
void Eval_2_using_in_different_scope(void);
void Eval_empty_scope_after_using(void);
void Eval_scope_after_assign(void);
void Eval_assign_after_inherit(void);
void Eval_multiple_tags_single_line(void);
void Eval_multiple_pairs_single_line(void);
void Eval_var_single_line_no_newline(void);
void Eval_var_single_line_composite_type_no_newline(void);
void Eval_multiple_vars_single_line(void);
void Eval_multiple_assignments_single_line(void);
void Eval_2_stmts_in_scope_w_no_parent(void);
void Eval_assign_tag_to_parent(void);
void Eval_assign_component_to_parent(void);
void Eval_assign_to_parent_pair_w_new_entities_in_scope(void);
void Eval_assign_to_parent_pair_w_existing_entities_in_scope(void);
void Eval_struct_type_w_default_child_component(void);
void Eval_struct_w_member_initializer(void);
void Eval_enum_w_constant_values(void);
void Eval_enum_w_underlying_type_and_values(void);
void Eval_enum_w_underlying_type_first(void);
void Eval_enum_w_underlying_type_in_middle(void);
void Eval_bitmask_w_initializer(void);
void Eval_custom_script_visitor(void);
void Eval_struct_type_w_default_child_component_nested_member(void);
void Eval_enum_type_w_default_child_component(void);
void Eval_enum_type_w_underlying_type(void);
void Eval_scope_w_1_subj_and_2_pairs(void);
void Eval_inherit_from_multiple(void);
void Eval_assign_pair_component(void);
void Eval_assign_pair_component_in_scope(void);
void Eval_assign_pair_component_in_script(void);
void Eval_assign_pair_component_in_script_update(void);
void Eval_assign_pair_component_w_newline(void);
void Eval_assign_pair_component_w_newline_and_spaces(void);
void Eval_assign_pair_component_w_empty(void);
void Eval_assign_pair_component_w_newline_empty(void);
void Eval_assign_pair_component_w_newline_and_spaces_empty(void);
void Eval_assign_pair_component_after_component(void);
void Eval_assign_pair_component_after_int_component(void);
void Eval_assign_pair_component_after_entity_component(void);
void Eval_set_entity_names(void);
void Eval_oneof(void);
void Eval_brief_annotation(void);
void Eval_name_annotation(void);
void Eval_name_annotation_crlf(void);
void Eval_link_annotation(void);
void Eval_link_annotation_w_url(void);
void Eval_color_annotation(void);
void Eval_uuid_annotation(void);
void Eval_multiple_annotations(void);
void Eval_annotation_w_trailing_space(void);
void Eval_multiline_string(void);
void Eval_declaration_w_underscore_name(void);
void Eval_annotate_declaration(void);
void Eval_anonymous_entity(void);
void Eval_anonymous_entity_in_scope(void);
void Eval_anonymous_declaration(void);
void Eval_const_var_int(void);
void Eval_const_var_float(void);
void Eval_const_var_bool(void);
void Eval_const_bool_w_entity_true(void);
void Eval_const_bool_w_entity_false(void);
void Eval_const_var_string(void);
void Eval_const_var_struct(void);
void Eval_const_var_scoped(void);
void Eval_assign_component_from_var(void);
void Eval_assign_component_from_var_in_scope(void);
void Eval_scope_w_component_after_const_var(void);
void Eval_component_after_const_paren_expr(void);
void Eval_component_after_const_add_expr(void);
void Eval_component_after_const_sub_expr(void);
void Eval_component_after_const_mul_expr(void);
void Eval_component_after_const_div_expr(void);
void Eval_parse_with_value(void);
void Eval_parse_with_2_values(void);
void Eval_parse_with_2_nested_values(void);
void Eval_parse_with_value_multiline_scope_open(void);
void Eval_parse_with_value_multiline_comment_after_paren(void);
void Eval_parse_with_value_multiline_comment_after_scope_open(void);
void Eval_assign_const_w_expr(void);
void Eval_const_w_type(void);
void Eval_assign_narrowing_f64_expr_to_typed_const_w_i32(void);
void Eval_assign_var_to_typed_const_w_composite_type(void);
void Eval_assign_typed_var_to_typed_const_w_composite_type(void);
void Eval_assign_match_to_typed_const_w_composite_type(void);
void Eval_assign_match_w_var_cases_to_typed_const_w_composite_type(void);
void Eval_assign_match_to_typed_const_w_bool(void);
void Eval_assign_match_to_typed_const_w_char(void);
void Eval_assign_match_to_typed_const_w_byte(void);
void Eval_assign_match_to_typed_const_w_u8(void);
void Eval_assign_match_to_typed_const_w_u16(void);
void Eval_assign_match_to_typed_const_w_u32(void);
void Eval_assign_match_to_typed_const_w_u64(void);
void Eval_assign_match_to_typed_const_w_uptr(void);
void Eval_assign_match_to_typed_const_w_i8(void);
void Eval_assign_match_to_typed_const_w_i16(void);
void Eval_assign_match_to_typed_const_w_i32(void);
void Eval_assign_match_to_typed_const_w_i64(void);
void Eval_assign_match_to_typed_const_w_iptr(void);
void Eval_assign_match_to_typed_const_w_f32(void);
void Eval_assign_match_to_typed_const_w_f64(void);
void Eval_assign_match_to_typed_const_w_string(void);
void Eval_assign_match_to_typed_const_w_entity(void);
void Eval_assign_match_to_typed_const_w_id(void);
void Eval_assign_match_to_typed_const_w_enum(void);
void Eval_assign_match_to_typed_const_w_bitmask(void);
void Eval_assign_match_to_typed_const_w_array(void);
void Eval_assign_match_to_typed_const_w_vector(void);
void Eval_assign_match_to_typed_const_w_map(void);
void Eval_using_wildcard(void);
void Eval_module_scope_takes_precedence_over_using(void);
void Eval_module_scope_takes_precedence_over_using_same_script(void);
void Eval_single_line_comment_in_value(void);
void Eval_single_line_comment_in_value_after_scope(void);
void Eval_multi_line_comment_in_value(void);
void Eval_multi_line_comment_in_value_after_scope(void);
void Eval_module_stmt(void);
void Eval_nested_module_stmt(void);
void Eval_module_stmt_w_component_from_parent_module(void);
void Eval_module_stmt_w_component_from_parent_module_managed(void);
void Eval_module_stmt_w_scope(void);
void Eval_module_stmt_w_nested_scope(void);
void Eval_assign_singleton_tag(void);
void Eval_assign_singleton_component(void);
void Eval_assign_singleton_tag_w_scope(void);
void Eval_assign_singleton_2_tags_w_scope(void);
void Eval_assign_singleton_component_w_scope(void);
void Eval_assign_singleton_2_components_w_scope(void);
void Eval_assign_singleton_component_w_scope_in_managed_script(void);
void Eval_with_pair_in_scope(void);
void Eval_with_pair_component_in_scope(void);
void Eval_pair_w_rel_var(void);
void Eval_pair_w_tgt_var(void);
void Eval_array_component(void);
void Eval_on_set_w_kind_paren_no_reflection(void);
void Eval_on_set_w_kind_paren(void);
void Eval_on_set_w_kind_no_paren_no_reflection(void);
void Eval_on_set_w_single_assign_scoped_w_value(void);
void Eval_on_set_w_single_assign_scoped_no_value(void);
void Eval_on_replace_w_single_assign_scoped_w_value(void);
void Eval_if_true(void);
void Eval_if_true_no_else(void);
void Eval_if_no_space_before_paren(void);
void Eval_if_newline_before_scope(void);
void Eval_if_multiline_cond_newline_before_scope(void);
void Eval_if_newline_before_else(void);
void Eval_if_newline_before_else_if(void);
void Eval_if_newline_before_else_and_scope(void);
void Eval_if_multiple_newlines_before_else_scope(void);
void Eval_if_false(void);
void Eval_if_true_var(void);
void Eval_if_false_var(void);
void Eval_if_10(void);
void Eval_if_256(void);
void Eval_if_0(void);
void Eval_if_entity_var_true(void);
void Eval_if_entity_var_false(void);
void Eval_if_entity_var_and_has_true(void);
void Eval_if_entity_var_and_has_false(void);
void Eval_if_entity_var_and_has_short_circuit(void);
void Eval_if_entity_var_or_has_short_circuit(void);
void Eval_if_and_short_circuit_div_by_zero(void);
void Eval_if_or_short_circuit_div_by_zero(void);
void Eval_if_and_rhs_evaluated(void);
void Eval_if_or_rhs_evaluated(void);
void Eval_if_chained_and_short_circuit(void);
void Eval_if_chained_or_short_circuit(void);
void Eval_if_and_or_precedence_short_circuit(void);
void Eval_if_parens_and_short_circuit(void);
void Eval_if_not_and_short_circuit(void);
void Eval_const_bool_and_short_circuit(void);
void Eval_const_bool_or_short_circuit(void);
void Eval_if_true_in_scope(void);
void Eval_if_false_in_scope(void);
void Eval_if_false_var_in_scope_after_component(void);
void Eval_if_lt(void);
void Eval_if_lt_const(void);
void Eval_if_f64_eq_f64(void);
void Eval_if_f64_eq_flt_literal(void);
void Eval_if_f32_eq_flt_literal(void);
void Eval_if_f32_eq_inexact_flt_literal(void);
void Eval_if_flt_literal_eq_flt_literal_fails(void);
void Eval_if_enum_eq_and_var(void);
void Eval_if_enum_eq_or_var(void);
void Eval_if_enum_eq_and_member(void);
void Eval_if_tab_after_keyword(void);
void Eval_if_else_if(void);
void Eval_if_else_if_else(void);
void Eval_if_else_no_space_before_scope(void);
void Eval_if_else_if_and_short_circuit(void);
void Eval_if_else_if_or_short_circuit(void);
void Eval_if_else_if_div_by_zero_short_circuit(void);
void Eval_if_else_if_chain_short_circuit(void);
void Eval_if_else_if_else_if(void);
void Eval_if_else_newline_if(void);
void Eval_if_else_space_newline_if(void);
void Eval_if_else_comment_newline_if(void);
void Eval_if_else_comment_no_space_newline_if(void);
void Eval_if_else_comment_newline_newline_if(void);
void Eval_if_else_comment_mixed_comment_newline_if(void);
void Eval_if_else_comment_newline_scope_open(void);
void Eval_if_else_comment_mixed_comment_newline_scope_open(void);
void Eval_if_else_comment_mixed_comment_newline_scope_open_crlf(void);
void Eval_if_else_comment_no_space_scope_open(void);
void Eval_if_else_w_stmt_after(void);
void Eval_if_else_if_w_stmt_after(void);
void Eval_isa_in_module(void);
void Eval_isa_hierarchy(void);
void Eval_isa_hierarchy_in_module(void);
void Eval_custom_isa_hierarchy_in_module(void);
void Eval_custom_isa_hierarchy_in_subtree(void);
void Eval_inherit_w_kind(void);
void Eval_inherit_w_kind_scope(void);
void Eval_inherit_w_kind_value(void);
void Eval_inherit_w_kind_value_scope(void);
void Eval_multiple_inherit_w_kind(void);
void Eval_multiple_inherit_w_kind_scope(void);
void Eval_auto_override_tag(void);
void Eval_auto_override_component(void);
void Eval_auto_override_pair(void);
void Eval_auto_override_pair_component(void);
void Eval_lowercase_prefab_kind(void);
void Eval_assign_component_to_const(void);
void Eval_assign_component_member_to_const(void);
void Eval_const_w_component_expr(void);
void Eval_const_w_component_expr_in_scope(void);
void Eval_const_w_component_expr_in_module(void);
void Eval_const_w_component_in_scope_expr_in_scope(void);
void Eval_const_w_component_in_scope_expr_in_module(void);
void Eval_const_w_component_and_entity_in_scope_expr_in_scope(void);
void Eval_const_w_component_and_entity_in_scope_expr_in_module(void);
void Eval_path_tag_in_scope(void);
void Eval_path_tag_in_module(void);
void Eval_path_tag_in_module_w_module_name(void);
void Eval_path_tag_in_nested_scope(void);
void Eval_path_tag_in_nested_module(void);
void Eval_expr_path_to_local_entity(void);
void Eval_expr_path_to_nested_local_entity(void);
void Eval_dont_inherit_script_pair(void);
void Eval_update_script_w_prefab_child(void);
void Eval_update_script_w_anonymous(void);
void Eval_update_script_w_anonymous_paren(void);
void Eval_clear_script(void);
void Eval_clear_script_w_anonymous(void);
void Eval_clear_script_w_anonymous_paren(void);
void Eval_partial_assign(void);
void Eval_partial_assign_nontrivial(void);
void Eval_partial_assign_with(void);
void Eval_partial_assign_nontrivial_with(void);
void Eval_partial_assign_with_large_array(void);
void Eval_partial_assign_to_existing(void);
void Eval_partial_assign_to_new(void);
void Eval_partial_assign_to_existing_nontrivial(void);
void Eval_partial_assign_to_new_nontrivial(void);
void Eval_partial_assign_to_existing_w_var(void);
void Eval_full_assign_to_existing(void);
void Eval_full_assign_fewer_elems_to_existing(void);
void Eval_full_assign_fewer_elems_w_var_to_existing(void);
void Eval_full_assign_fewer_elems_w_expr_to_existing(void);
void Eval_partial_assign_to_existing_w_expr(void);
void Eval_full_assign_empty_to_existing(void);
void Eval_partial_assign_paren_to_existing(void);
void Eval_partial_assign_to_existing_pair(void);
void Eval_partial_assign_nested_to_existing(void);
void Eval_partial_assign_to_inherited(void);
void Eval_non_trivial_var_component(void);
void Eval_update_template_w_tag(void);
void Eval_assign_call_func(void);
void Eval_assign_call_scoped_func(void);
void Eval_assign_call_scoped_func_w_using(void);
void Eval_eval_twice_w_failed_method_call(void);
void Eval_eval_twice_w_failed_method_call_on_var(void);
void Eval_eval_twice_w_failed_method_call_on_call_result(void);
void Eval_eval_twice_w_failed_method_call_on_var_call_result(void);
void Eval_eval_twice_w_failed_expr_after_method_call(void);
void Eval_eval_twice_w_failed_expr_after_component_expr(void);
void Eval_eval_twice_w_failed_expr_in_if_stmt(void);
void Eval_eval_twice_w_failed_expr_in_for_stmt(void);
void Eval_eval_twice_w_failed_expr_in_entity_scope(void);
void Eval_eval_twice_w_failed_expr_in_initializer(void);
void Eval_eval_twice_w_failed_expr_in_match(void);
void Eval_eval_twice_w_failed_expr_in_interpolated_string(void);
void Eval_const_var_w_identifier_value_wo_newline(void);
void Eval_eval_w_runtime(void);
void Eval_component_in_entity_in_with_scope(void);
void Eval_entity_w_string_name(void);
void Eval_entity_w_interpolated_name(void);
void Eval_entity_w_interpolated_name_w_var(void);
void Eval_entity_w_string_name_w_inherit(void);
void Eval_entity_w_string_name_w_inherit_scope(void);
void Eval_entity_w_string_name_w_kind(void);
void Eval_entity_w_string_name_w_kind_value(void);
void Eval_entity_w_string_name_w_kind_scope(void);
void Eval_entity_w_string_name_w_kind_value_scope(void);
void Eval_entity_w_interpolated_name_w_var_in_scope(void);
void Eval_for_range(void);
void Eval_for_range_vars(void);
void Eval_for_range_1_4(void);
void Eval_for_range_min_1_2(void);
void Eval_for_range_newline_before_scope(void);
void Eval_for_continue(void);
void Eval_for_continue_same_line(void);
void Eval_for_continue_nested_scope(void);
void Eval_for_continue_nested_for(void);
void Eval_for_continue_in_template(void);
void Eval_for_continue_updates_managed_script(void);
void Eval_for_continue_outside_for_fails(void);
void Eval_for_continue_in_template_in_for_fails(void);
void Eval_variable_assign_self(void);
void Eval_func_w_entity_arg(void);
void Eval_func_w_entity_arg_w_using(void);
void Eval_method_w_entity_arg(void);
void Eval_method_w_entity_arg_w_using(void);
void Eval_assign_id(void);
void Eval_assign_id_w_using(void);
void Eval_const_assign_empty_initializer(void);
void Eval_const_assign_empty_collection_initializer(void);
void Eval_const_i32_assign_empty_initializer(void);
void Eval_const_i32_assign_empty_collection_initializer(void);
void Eval_unknown_annotation(void);
void Eval_custom_annotation(void);
void Eval_custom_annotation_w_value(void);
void Eval_custom_annotation_mixed(void);
void Eval_custom_annotation_on_template(void);
void Eval_custom_annotation_on_struct_member(void);
void Eval_custom_annotation_update_script(void);
void Eval_custom_annotation_update_struct(void);
void Eval_custom_annotation_on_function(void);
void Eval_custom_annotation_update_function(void);
void Eval_custom_annotation_invalid(void);
void Eval_opaque_struct_component(void);
void Eval_opaque_string_component(void);
void Eval_add_component_w_invalid_ctor(void);
void Eval_add_component_pair_w_invalid_ctor(void);
void Eval_add_component_as_tag_w_invalid_ctor(void);
void Eval_add_component_as_tag_pair_w_invalid_ctor(void);
void Eval_interpolated_name_w_nested_for_loop(void);
void Eval_interpolated_name_w_nested_for_loop_wrong_dollar_sign(void);
void Eval_interpolated_string_as_tag(void);
void Eval_interpolated_string_as_relationship(void);
void Eval_interpolated_string_as_target(void);
void Eval_interpolated_string_as_relationship_and_target(void);
void Eval_interpolated_string_as_relationship_component(void);
void Eval_interpolated_string_as_target_component(void);
void Eval_interpolated_string_as_relationship_and_target_component(void);
void Eval_dynamic_interpolated_string_as_tag(void);
void Eval_dynamic_interpolated_string_as_relationship(void);
void Eval_dynamic_interpolated_string_as_target(void);
void Eval_assign_new_to_const_to_entity_member(void);
void Eval_assign_new_w_component_to_const_to_entity_member(void);
void Eval_assign_new_w_component_w_vars_to_const_to_entity_member(void);
void Eval_assign_new_w_kind_to_const_to_entity_member(void);
void Eval_assign_new_w_name_to_const_to_entity_member(void);
void Eval_assign_new_w_name_w_component_to_const_to_entity_member(void);
void Eval_assign_new_w_name_w_component_w_vars_to_const_to_entity_member(void);
void Eval_assign_new_w_name_w_kind_to_const_to_entity_member(void);
void Eval_assign_new_to_entity_member(void);
void Eval_assign_new_w_component_to_entity_member(void);
void Eval_assign_new_w_component_to_entity_member_w_newlines(void);
void Eval_assign_new_w_component_w_vars_to_entity_member(void);
void Eval_assign_new_w_kind_to_entity_member(void);
void Eval_new_w_kind_in_vector(void);
void Eval_new_w_kind_and_name_in_vector(void);
void Eval_assign_new_w_name_to_entity_member(void);
void Eval_assign_new_w_name_w_component_to_entity_member(void);
void Eval_assign_new_w_name_w_component_w_vars_to_entity_member(void);
void Eval_assign_new_w_name_w_kind_to_entity_member(void);
void Eval_assign_new_w_inheritance_to_entity_member(void);
void Eval_assign_new_w_name_w_inheritance_to_entity_member(void);
void Eval_assign_new_w_child_w_name_to_const(void);
void Eval_assign_new_w_child_w_name_to_entity_member(void);
void Eval_assign_new_to_const_in_scope(void);
void Eval_assign_new_to_const_in_for(void);
void Eval_implicit_var_as_tag(void);
void Eval_implicit_var_as_relationship(void);
void Eval_implicit_var_as_target(void);
void Eval_export_const_var(void);
void Eval_export_mut_var(void);
void Eval_export_const_var_w_type(void);
void Eval_export_mut_var_w_type(void);
void Eval_export_const_var_w_struct(void);
void Eval_export_mut_var_w_struct(void);
void Eval_export_const_var_redeclared(void);
void Eval_export_mut_var_redeclared(void);
void Eval_export_const_var_redeclared_w_export_mut_var(void);
void Eval_export_mut_var_redeclared_w_export_const_var(void);
void Eval_export_const_var_redeclared_w_local_var(void);
void Eval_export_mut_var_redeclared_w_local_var(void);
void Eval_local_const_var_redeclared_w_export_var(void);
void Eval_local_const_var_redeclared_w_export_mut_var(void);
void Eval_export_const_var_used_by_other_script(void);
void Eval_export_mut_var_used_by_other_script(void);
void Eval_export_const_var_as_component(void);
void Eval_export_mut_var_as_component(void);
void Eval_export_scoped_const_var_as_component(void);
void Eval_export_scoped_mut_var_as_component(void);
void Eval_export_const_var_in_scope(void);
void Eval_export_mut_var_in_scope(void);
void Eval_export_mut_var_modified_from_c(void);
void Eval_export_const_var_is_not_mut_var(void);
void Eval_export_mut_var_is_not_const_var(void);
void Eval_export_scoped_const_var_used_by_other_script(void);
void Eval_export_scoped_mut_var_used_by_other_script(void);
void Eval_run_script_w_module_from_scope(void);
void Eval_run_script_w_nested_module_from_scope(void);
void Eval_run_script_w_nested_module_from_named_scope(void);
void Eval_run_script_w_nested_module_from_module(void);
void Eval_run_script_w_nested_module_from_named_scope_managed(void);
void Eval_vector_i32_component(void);
void Eval_vector_string_component(void);
void Eval_vector_struct_component(void);
void Eval_vector_struct_field_in_struct_component(void);
void Eval_vector_field_in_nested_struct_component(void);
void Eval_vector_field_followed_by_scalar(void);
void Eval_two_vector_fields_in_struct_component(void);
void Eval_vector_of_struct_with_vector_field(void);
void Eval_vector_i32_export_var(void);
void Eval_vector_string_export_var(void);
void Eval_vector_struct_export_var(void);
void Eval_opaque_vector_i32_component(void);
void Eval_opaque_vector_i32_export_var(void);
void Eval_pair_after_const_int(void);
void Eval_pair_after_const_string(void);
void Eval_pair_after_const_identifier(void);
void Eval_tree_parent(void);
void Eval_tree_parent_nested(void);
void Eval_tree_parent_nested_childof(void);
void Eval_tree_childof_nested_parent(void);
void Eval_tree_parent_existing_child(void);
void Eval_tree_parent_existing_child_2(void);
void Eval_tree_prefab_override_child(void);
void Eval_tree_parent_nested_w_if_scope(void);
void Eval_tree_parent_nested_w_if_else_scope(void);
void Eval_tree_parent_nested_w_for_scope(void);
void Eval_tree_parent_nested_w_pair_scope(void);
void Eval_tree_parent_nested_w_with_scope(void);
void Eval_update_after_add_remove_tree_parent(void);
void Eval_prefab_default_tree_parent(void);
void Eval_prefab_tree_childof(void);
void Eval_prefab_tree_childof_nested_parent(void);
void Eval_prefab_default_tree_parent_nested_childof(void);
void Eval_prefab_in_tree_childof_scope(void);
void Eval_prefab_default_tree_parent_instance(void);
void Eval_assign_eq_enum_to_component(void);
void Eval_assign_eq_enum_to_const(void);
void Eval_using_w_comment(void);
void Eval_using_comment_no_space_after_keyword(void);
void Eval_2_using_w_comment(void);
void Eval_using_wildcard_w_comment(void);
void Eval_module_stmt_w_comment(void);
void Eval_module_stmt_w_comment_crlf(void);
void Eval_template_stmt_w_comment(void);
void Eval_const_var_expr_w_comment(void);
void Eval_const_var_initializer_w_comment(void);
void Eval_export_const_var_w_comment(void);
void Eval_export_mut_var_w_comment(void);
void Eval_auto_override_tag_w_comment(void);
void Eval_pair_tag_w_comment(void);
void Eval_negative_hex_and_binary_literals(void);
void Eval_scientific_notation_negative_exponent(void);
void Eval_scientific_notation_positive_exponent_sign(void);
void Eval_const_var_w_new_expr_two_tags(void);
void Eval_const_var_w_new_expr_tag_component(void);
void Eval_empty_entity_kind(void);
void Eval_component_expr_scalar(void);
void Eval_component_expr_binary(void);
void Eval_component_expr_var(void);
void Eval_component_expr_function(void);
void Eval_pair_component_expr(void);
void Eval_assign_w_component_expr(void);
void Eval_component_expr_member(void);
void Eval_component_expr_swizzle(void);
void Eval_component_expr_swizzle_reorder(void);
void Eval_component_expr_swizzle_repeat(void);
void Eval_component_expr_swizzle_subset(void);
void Eval_component_expr_swizzle_rgb(void);
void Eval_component_expr_swizzle_no_target_type(void);
void Eval_component_expr_swizzle_incompatible_target(void);
void Eval_component_expr_unresolved_member(void);
void Eval_component_expr_swizzle_initializer_r(void);
void Eval_component_expr_swizzle_initializer_rg(void);
void Eval_component_expr_swizzle_initializer_rgb(void);
void Eval_component_expr_swizzle_initializer_rgba(void);
void Eval_component_expr_member_no_var(void);
void Eval_map_i64_i32_component(void);
void Eval_map_i64_string_component(void);
void Eval_map_entity_struct_component(void);
void Eval_map_component_empty(void);
void Eval_map_component_object_literal(void);
void Eval_map_enum_i32_component(void);
void Eval_map_bitmask_i32_component(void);
void Eval_map_bitmask_i32_component_w_expr_key(void);
void Eval_map_i64_i32_component_w_expr_key(void);
void Eval_map_i64_i32_component_w_var_key(void);
void Eval_map_component_element(void);
void Eval_map_export_var_element(void);
void Eval_struct_export_var_member(void);
void Eval_array_export_var_element(void);
void Eval_vector_export_var_element(void);
void Eval_struct_w_value_member(void);
void Eval_struct_w_value_member_w_type(void);
void Eval_struct_w_value_member_reassign(void);
void Eval_struct_w_value_member_w_struct_at_offset(void);
void Eval_value_component(void);
void Eval_value_const_var(void);
void Eval_var_w_value_name(void);
void Eval_component_expr_free_w_deleted_type(void);
void Eval_component_expr_free_w_deleted_type_w_string(void);
void Eval_component_expr_free_w_type_deleted_by_script_update(void);
void Eval_opaque_vector_member_at_offset(void);
void Eval_opaque_vector_of_structs_member_at_offset(void);
void Eval_opaque_vector_of_structs_member_at_offset_zero(void);
void Eval_opaque_struct_member_at_offset(void);
void Eval_script_expr(void);
void Eval_script_expr_empty(void);
void Eval_script_expr_multiline(void);
void Eval_script_expr_nested(void);
void Eval_script_expr_hoist_using(void);
void Eval_script_expr_hoist_wildcard_using(void);
void Eval_script_expr_followed_by_stmt(void);
void Eval_script_expr_invalid_body(void);
void Eval_script_expr_unterminated(void);
void Eval_using_cleared_after_script(void);
void Eval_pair_scope_new_target_eval_twice(void);
void Eval_for_loop_named_child_in_interpolated_parent(void);
void Eval_entity_scope_after_export_const_same_name(void);
void Eval_existing_child_of_reopened_parent(void);
void Eval_pair_scope_target_shadowed_by_root_entity(void);
void Eval_pair_scope_predeclared_entity_export_const(void);
void Eval_has_expr_pair_w_enum_constant(void);
void Eval_has_expr_in_if(void);
void Eval_const_bool_from_optional_component(void);
void Eval_component_initializer_w_function_that_moves_entity(void);
void Eval_component_initializer_w_function_that_moves_entity_w_on_replace(void);
void Eval_struct_member_initializer_w_function_that_moves_member(void);
void Eval_enum_constant_w_function_that_moves_constant(void);
void Eval_script_update_w_on_remove_observer_that_moves_script_entity(void);
void Eval_struct_member_w_forward_declared_type(void);
void Eval_enum_constant_w_forward_declared_value(void);
void Eval_const_var_large_struct_no_leak(void);
void Eval_delete_managed_script_shared_table_no_leak(void);
void Eval_stmt_after_comment_w_comment_open(void);
void Eval_stmt_after_newline_w_vertical_tab(void);
void Eval_assign_inline_array_member_from_array_expr(void);
void Eval_component_expr_w_type_from_same_script(void);
void Eval_const_var_from_large_component_no_leak(void);
void Eval_const_var_from_large_component_member_no_leak(void);
void Eval_const_var_from_large_array_element_no_leak(void);
void Eval_update_script_that_declares_script_entity(void);
void Eval_update_script_that_declares_parent_of_script_entity(void);
void Eval_update_script_that_declares_struct_w_script_entity_name(void);
void Eval_update_script_that_declares_enum_w_script_entity_name(void);
void Eval_script_refers_to_script_entity(void);
void Eval_vector_of_struct_w_array_member(void);
void Eval_rerun_script_w_enum_type_w_underlying_type_in_use(void);
void Eval_enum_w_float_underlying_type(void);
void Eval_enum_w_struct_underlying_type(void);
void Eval_struct_w_member_of_own_type(void);
void Eval_struct_w_inline_array_member_of_own_type(void);
void Eval_struct_w_32_members(void);
void Eval_struct_w_64_members(void);
void Eval_enum_w_duplicate_constant_values(void);
void Eval_bitmask_w_duplicate_constant_values(void);
void Eval_kind_entity_before_scope_close_same_line(void);
void Eval_kind_entity_w_base_before_scope_close_same_line(void);
void Eval_auto_override_before_scope_close_same_line(void);
void Eval_auto_override_pair_before_scope_close_same_line(void);
void Eval_module_stmt_w_semicolon(void);
void Eval_module_stmt_at_end_of_script(void);
void Eval_ir_managed_script_desc(void);
void Eval_ir_eval_desc(void);
void Eval_ir_to_str(void);
void Eval_ir_managed_script_update_keeps_runtime(void);
void Eval_string_interpolation_of_scalar_types(void);
void Eval_string_interpolation_of_const_parts(void);
void Eval_string_interpolation_of_const_parts_w_leading_literal(void);
void Eval_string_interpolation_of_vector(void);
void Eval_string_interpolation_of_vector_of_strings(void);
void Eval_string_interpolation_of_vector_of_vectors(void);
void Eval_string_interpolation_of_array(void);
void Eval_string_interpolation_of_map(void);
void Eval_string_interpolation_of_struct(void);
void Eval_string_interpolation_of_nested_struct(void);
void Eval_string_interpolation_of_enum(void);
void Eval_string_interpolation_of_bitmask(void);
void Eval_string_interpolation_of_collection_expr(void);
void Eval_string_interpolation_of_collection_in_function(void);
void Eval_interpolated_name_w_collection_literal(void);
void Eval_interpolated_name_w_vector_in_for(void);
void Eval_while_count(void);
void Eval_while_count_vars(void);
void Eval_while_count_1_4(void);
void Eval_while_count_min_1_2(void);
void Eval_while_newline_before_scope(void);
void Eval_while_paren_cond(void);
void Eval_while_no_space_before_paren(void);
void Eval_while_false(void);
void Eval_while_bool_cond(void);
void Eval_while_continue(void);
void Eval_while_continue_same_line(void);
void Eval_while_continue_nested_scope(void);
void Eval_while_continue_nested_while(void);
void Eval_while_continue_nested_for(void);
void Eval_for_continue_nested_while(void);
void Eval_while_w_await(void);
void Eval_while_true_in_script_block(void);
void Eval_while_updates_managed_script(void);
void Eval_while_two_instances(void);
void Eval_while_cond_struct_fails(void);
void Eval_while_outside_async_fails(void);
void Eval_while_in_script_root_fails(void);
void Eval_while_in_entity_scope_fails(void);
void Eval_while_in_for_fails(void);
void Eval_while_missing_scope_fails(void);
void Eval_while_missing_cond_fails(void);
void Eval_while_continue_outside_loop_fails(void);
void Eval_while_entity_in_body_fails(void);
void Eval_while_to_str(void);
void Eval_mut_assign_int(void);
void Eval_mut_assign_typed_i32(void);
void Eval_mut_assign_f32_from_int(void);
void Eval_mut_assign_f32_from_f64_expr(void);
void Eval_mut_assign_int_from_f32(void);
void Eval_mut_assign_bool(void);
void Eval_mut_assign_string(void);
void Eval_mut_assign_string_interpolated(void);
void Eval_mut_assign_entity(void);
void Eval_mut_assign_this(void);
void Eval_mut_assign_struct(void);
void Eval_mut_assign_struct_from_var(void);
void Eval_mut_assign_from_prop(void);
void Eval_mut_assign_from_mut(void);
void Eval_mut_assign_from_const(void);
void Eval_mut_assign_from_local_const(void);
void Eval_mut_assign_twice(void);
void Eval_mut_assign_two_muts(void);
void Eval_mut_assign_updates_child(void);
void Eval_mut_assign_updates_conditional(void);
void Eval_mut_assign_same_value_no_update(void);
void Eval_mut_assign_after_await(void);
void Eval_mut_assign_in_if(void);
void Eval_mut_assign_in_for(void);
void Eval_mut_assign_in_try_catch(void);
void Eval_mut_assign_two_instances(void);
void Eval_mut_assign_then_set_from_c(void);
void Eval_mut_assign_to_str(void);
void Eval_mut_assign_to_prop_fails(void);
void Eval_mut_assign_to_const_fails(void);
void Eval_mut_assign_to_local_const_fails(void);
void Eval_mut_assign_to_this_fails(void);
void Eval_mut_assign_outside_async_fails(void);
void Eval_mut_assign_in_script_root_fails(void);
void Eval_mut_assign_in_script_async(void);
void Eval_mut_assign_unknown_var_fails(void);
void Eval_mut_assign_member_fails(void);
void Eval_mut_assign_string_to_int_fails(void);
void Eval_mut_assign_int_to_string_fails(void);
void Eval_mut_assign_struct_to_int_fails(void);
void Eval_mut_assign_missing_expr_fails(void);
void Eval_struct_wo_members(void);
void Eval_typed_var_w_semicolon(void);
void Eval_typed_var_w_semicolon_in_scope(void);
void Eval_typed_var_before_scope_close(void);
void Eval_typed_var_w_trailing_whitespace(void);
void Eval_typed_var_w_trailing_comment(void);
void Eval_typed_var_w_trailing_multiline_comment(void);
void Eval_typed_var_w_crlf(void);
void Eval_export_typed_var_w_semicolon(void);
void Eval_new_entity_members_newline_separated(void);
void Eval_newline_separated_numbers(void);
void Eval_newline_separated_negative_numbers(void);
void Eval_newline_separated_vector_numbers(void);
void Eval_newline_separated_nested_vectors(void);
void Eval_newline_separated_array_members(void);
void Eval_newline_separated_template_args(void);
void Eval_newline_separated_function_args(void);
void Eval_multiline_string_escaped_backslash(void);
void Eval_multiline_string_escaped_backtick(void);
void Eval_with_newline_after_comma(void);
void Eval_pair_scope_open_on_next_line(void);
void Eval_if_not_wo_space(void);
void Eval_keyword_member_w_space_before_colon(void);
void Eval_using_wildcard_long_name(void);
void Eval_ir_to_str_before_eval(void);
void Eval_ir_to_str_w_async_block(void);
void Eval_tree_parent_w_annot_before_entity(void);
void Eval_update_script_from_system(void);
void Eval_struct_member_w_vector_type_declared_in_same_script(void);
void Eval_struct_member_w_array_type_declared_in_same_script(void);
void Eval_vector_type_w_member_struct_declared_in_same_script(void);
void Eval_vector_type_decl_as_component_in_same_script(void);
void Eval_array_type_decl_as_component_in_same_script(void);
void Eval_struct_member_w_map_type_declared_in_same_script(void);
void Eval_struct_member_w_primitive_type_declared_in_same_script(void);
void Eval_map_type_w_member_struct_declared_in_same_script(void);
void Eval_map_type_decl_as_component_in_same_script(void);
void Eval_primitive_type_decl_as_component_in_same_script(void);
void Eval_primitive_type_w_kind_u64_in_same_script(void);
void Eval_reopen_entity_overwrite_component_warns(void);
void Eval_reopen_entity_different_component_no_warn(void);
void Eval_reopen_entity_overwrite_pair_warns(void);
void Eval_named_entity_in_for_loop_warns(void);
void Eval_named_child_in_for_loop_warns(void);
void Eval_interpolated_name_in_for_loop_no_warn(void);
void Eval_child_of_interpolated_name_in_for_loop_no_warn(void);
void Eval_named_entity_w_tag_in_for_loop_no_warn(void);
void Eval_fini_w_prefab_hierarchy_w_inherited_child(void);
void Eval_typed_var_w_multiline_binary_expr(void);
void Eval_typed_var_w_multiline_conditional(void);
void Eval_typed_var_w_newline_after_assign(void);
void Eval_to_constant_w_enum_type(void);
void Eval_to_constant_wo_type(void);
void Eval_to_constant_w_explicit_values(void);
void Eval_to_constant_w_entity_var(void);
void Eval_to_constant_not_a_constant(void);
void Eval_qualified_enum_constant_wo_type(void);
void Eval_qualified_enum_constant_w_entity_type(void);
void Eval_to_constant_compare_w_int(void);
void Eval_to_constant_as_index(void);
void Eval_entity_as_index(void);
void Eval_entity_as_index_in_export_const(void);
void Eval_const_w_conditional_initializers(void);
void Eval_const_w_conditional_value_and_initializer(void);
void Eval_const_w_conditional_values(void);
void Eval_const_w_positional_list_wo_braces(void);
void Eval_const_w_member_list_wo_braces(void);
void Eval_const_w_match_value(void);
void Eval_const_w_function_value(void);
void Eval_prop_w_conditional_values(void);
void Eval_component_w_single_value_for_struct(void);
void Eval_const_w_single_value_for_struct(void);
void Eval_component_w_single_value_for_vector(void);
void Eval_const_w_single_value_for_vector(void);
void Eval_component_and_const_w_single_value_of_type(void);
void Eval_member_initializer_for_enum_component(void);
void Eval_typed_var_w_newline_in_parens_of_conditional_branch(void);
void Eval_multiline_collection_literal_as_right_operand(void);
void Eval_pair_w_tgt_dollar_var_in_module(void);
void Eval_pair_w_rel_dollar_var_in_module(void);
void Eval_redefine_struct_owned_by_other_script(void);
void Eval_redefine_struct_w_scope_owned_by_other_script(void);
void Eval_redefine_enum_owned_by_other_script(void);
void Eval_redefine_bitmask_owned_by_other_script(void);
void Eval_add_tag_to_entity_owned_by_other_script(void);
void Eval_add_pair_to_entity_owned_by_other_script(void);
void Eval_set_component_on_entity_owned_by_other_script(void);
void Eval_add_component_to_entity_owned_by_other_script(void);
void Eval_add_base_to_entity_owned_by_other_script(void);
void Eval_set_kind_of_entity_owned_by_other_script(void);
void Eval_annotate_entity_owned_by_other_script(void);
void Eval_with_tag_on_entity_owned_by_other_script(void);
void Eval_add_tag_to_child_owned_by_other_script(void);
void Eval_add_tag_in_if_to_entity_owned_by_other_script(void);
void Eval_retype_member_of_struct_owned_by_other_script(void);
void Eval_retype_member_of_builtin_struct(void);
void Eval_match_on_struct_value(void);
void Eval_update_script_w_existing_entity(void);
void Eval_ir_template_mut_fn_call(void);
void Eval_script_clear_not_alive_instance(void);
void Eval_script_update_not_alive_instance(void);
void Eval_script_init_wo_code(void);
void Eval_component_larger_than_stack(void);
void Eval_set_component_size_in_use(void);
void Eval_add_relationship_as_tag(void);
void Eval_eval_function_deleted_after_parse(void);
void Eval_eval_module_deleted_after_parse(void);
void Eval_opaque_assign_char_out_of_signed_range(void);
void Eval_value_member_w_not_alive_entity(void);
void Eval_using_entity_deleted_between_evals(void);
void Eval_redeclare_struct_in_use(void);
void Eval_reeval_method_on_replaced_left_after_type_error(void);
void Eval_reeval_template_after_failed_compile_deleted_template(void);
void Eval_script_visitor_wo_callback(void);
void Eval_script_visitor_wo_callback_dynamic_id(void);
void Eval_component_initializer_non_copyable_member(void);
void Eval_script_replaces_own_script_component(void);
void Eval_reeval_collection_mutate_call_after_type_error(void);
void Eval_reeval_collection_mutate_call_on_invalid_target(void);
void Eval_redefine_struct_in_use_as_vector(void);
void Eval_reactive_query_var_src_only(void);
void Eval_clear_script_w_on_delete_panic_constraint(void);
void Eval_redeclare_struct_in_use_as_bitmask(void);
void Eval_redeclare_enum_in_use_as_bitmask(void);
void Eval_new_unresolved_entity_name_reeval(void);
void Eval_interpolated_name_unresolved_var_reeval(void);
void Eval_export_const_from_export_const(void);
void Eval_export_mut_from_export_const(void);
void Eval_export_const_from_local_const(void);
void Eval_export_const_from_local_const_collection(void);
void Eval_export_const_from_local_const_in_initializer(void);
void Eval_export_mut_from_local_const(void);
void Eval_export_const_from_local_const_in_scope(void);
void Eval_export_const_from_template_prop(void);
void Eval_export_const_from_template_mut(void);
void Eval_pair_scope_isa_creates_cycle(void);
void Eval_struct_member_unit_not_alive(void);
void Eval_redeclare_base_struct_w_member(void);
void Eval_template_redefines_component_in_use(void);
void Eval_type_component_on_non_component(void);
void Eval_template_child_w_relationship_tag(void);
void Eval_redeclare_struct_after_failed_managed_script(void);
void Eval_redefine_instantiated_prefab_w_child(void);
void Eval_template_child_named_variable_entity(void);
void Eval_template_adds_singleton_to_instance(void);
void Eval_struct_member_type_not_alive_in_struct(void);
void Eval_template_on_pair_target_w_other_pairs(void);
void Eval_redeclare_struct_in_tree_scope(void);
void Eval_query_loop_creates_children_of_iterated_parent(void);
void Eval_struct_member_type_element_w_untyped_index(void);
void Eval_template_in_for_w_unknown_range_skip_unknown(void);
void Eval_template_instantiates_itself_in_anonymous_child_eval_twice(void);
void Eval_enum_w_constant_named_as_enum(void);
void Eval_enum_used_by_child_in_own_scope(void);
void Eval_template_on_existing_entity_to_str_after_failed_script(void);
void Eval_function_in_builtin_scope_fails_type_check(void);
void Eval_function_in_builtin_parent_scope_fails_type_check(void);
void Eval_event_named_as_builtin_variable_entity(void);
void Eval_query_loop_childof_var_exceeds_hierarchy_depth(void);
void Eval_struct_member_of_own_type(void);
void Eval_struct_member_of_type_that_contains_struct(void);
void Eval_export_const_named_as_builtin_any_entity(void);
void Eval_vector_named_as_builtin_variable_entity(void);
void Eval_target_kind_trait(void);
void Eval_instantiate_prefab_w_symmetric_child(void);
void Eval_opaque_array_element(void);
void Eval_opaque_vector_element(void);
void Eval_inline_array_member_w_vectors(void);
void Eval_inline_array_member_w_opaque_arrays(void);
void Eval_error_member_out_of_range_int(void);
void Eval_error_const_out_of_range_int(void);
void Eval_assign_member_after_delete_type(void);
void Eval_child_of_entity_deleted_by_observer(void);
void Eval_singleton_component_on_other_entity(void);
void Eval_kind_removed_by_observer(void);
void Eval_entity_with_kind_deleted_by_observer(void);

// Testsuite 'Collection'
void Collection_setup(void);
void Collection_range_bracketed(void);
void Collection_range_bare(void);
void Collection_range_bracketed_index_value(void);
void Collection_range_bracketed_index_value_no_space_before_paren(void);
void Collection_range_bare_index_value(void);
void Collection_range_w_expr_endpoints(void);
void Collection_range_w_vars(void);
void Collection_range_empty(void);
void Collection_range_reverse_empty(void);
void Collection_range_negative(void);
void Collection_range_single(void);
void Collection_range_nested(void);
void Collection_range_too_many_vars(void);
void Collection_array_elem(void);
void Collection_array_index_elem(void);
void Collection_array_struct_elem(void);
void Collection_array_string_elem(void);
void Collection_array_entity_elem(void);
void Collection_array_member_of_struct(void);
void Collection_array_const_var_from_c(void);
void Collection_array_nested(void);
void Collection_array_in_entity_scope(void);
void Collection_array_elem_in_if(void);
void Collection_array_anonymous_entities(void);
void Collection_array_too_many_vars(void);
void Collection_vector_elem(void);
void Collection_vector_index_elem(void);
void Collection_vector_struct_elem(void);
void Collection_vector_member_elem_w_member_index(void);
void Collection_vector_string_elem(void);
void Collection_vector_literal_elem(void);
void Collection_vector_member_w_string_elems(void);
void Collection_vector_empty(void);
void Collection_vector_nested(void);
void Collection_vector_too_many_vars(void);
void Collection_map_elem(void);
void Collection_map_key_elem(void);
void Collection_map_key_index_elem(void);
void Collection_map_key_index_elem_w_var_in_body(void);
void Collection_map_single_entry(void);
void Collection_map_entity_key(void);
void Collection_map_u8_key(void);
void Collection_map_struct_value(void);
void Collection_map_string_value(void);
void Collection_map_empty(void);
void Collection_map_too_many_vars(void);
void Collection_nested_struct_arrays(void);
void Collection_template_w_for_array(void);
void Collection_template_w_for_vector(void);
void Collection_template_w_for_map(void);
void Collection_template_w_for_range_bracketed(void);
void Collection_iterate_int_literal(void);
void Collection_iterate_int_var(void);
void Collection_iterate_entity(void);
void Collection_iterate_undefined_var(void);
void Collection_duplicate_loop_vars(void);
void Collection_duplicate_loop_vars_map(void);
void Collection_missing_in_keyword(void);
void Collection_vector_literal_bool(void);
void Collection_vector_literal_char(void);
void Collection_vector_literal_u8(void);
void Collection_vector_literal_u16(void);
void Collection_vector_literal_u32(void);
void Collection_vector_literal_u64(void);
void Collection_vector_literal_uptr(void);
void Collection_vector_literal_i8(void);
void Collection_vector_literal_i16(void);
void Collection_vector_literal_i32(void);
void Collection_vector_literal_i64(void);
void Collection_vector_literal_iptr(void);
void Collection_vector_literal_f32(void);
void Collection_vector_literal_f64(void);
void Collection_vector_literal_int(void);
void Collection_vector_literal_string(void);
void Collection_vector_literal_entity(void);
void Collection_vector_literal_entity_mut(void);
void Collection_for_inline_array_member_of_component(void);
void Collection_for_inline_array_member_of_const_var(void);
void Collection_vector_literal_int_float(void);
void Collection_vector_literal_float_int(void);
void Collection_vector_literal_mixed_int(void);
void Collection_vector_literal_int_string(void);
void Collection_vector_literal_string_int(void);
void Collection_vector_literal_float_string(void);
void Collection_vector_literal_string_float(void);
void Collection_vector_literal_entity_string(void);
void Collection_vector_literal_string_entity(void);
void Collection_vector_literal_bool_int(void);
void Collection_vector_literal_nested(void);
void Collection_vector_literal_iterate(void);
void Collection_vector_literal_typecache_name(void);
void Collection_vector_literal_typecache_reuse(void);
void Collection_range_literal(void);
void Collection_range_literal_no_spaces(void);
void Collection_range_literal_empty(void);
void Collection_range_literal_reverse_empty(void);
void Collection_range_literal_negative(void);
void Collection_range_literal_w_vars(void);
void Collection_range_literal_w_exprs(void);
void Collection_range_literal_iterate(void);
void Collection_range_literal_typed_vector(void);
void Collection_range_literal_typed_float_vector(void);
void Collection_range_literal_non_vector_type(void);
void Collection_vector_init_from_vector(void);
void Collection_vector_init_from_vector_in_async(void);
void Collection_vector_assign_from_vector(void);
void Collection_struct_vector_init_from_vector(void);
void Collection_struct_vector_assign_from_vector(void);
void Collection_struct_vector_assign_from_untyped_vector(void);
void Collection_string_vector_assign_no_leak(void);
void Collection_map_init_from_map(void);
void Collection_map_assign_from_map(void);
void Collection_map_assign_from_map_literal(void);
void Collection_string_map_assign_no_leak(void);
void Collection_untyped_vector_to_vector_const(void);
void Collection_untyped_vector_to_array_const(void);
void Collection_untyped_vector_to_vector_mut(void);
void Collection_untyped_vector_to_array_mut(void);
void Collection_untyped_vector_to_typed_local_const(void);
void Collection_untyped_vector_to_vector_in_async(void);
void Collection_untyped_vector_to_array_in_async(void);
void Collection_untyped_vector_to_float_vector(void);
void Collection_untyped_vector_to_array_no_leak(void);
void Collection_vector_assign_from_untyped_vector(void);
void Collection_error_untyped_vector_to_vector_elem_type(void);
void Collection_error_untyped_vector_to_array_size(void);
void Collection_error_vector_to_array_size_in_async(void);
void Collection_error_array_to_array_size(void);
void Collection_error_map_to_vector(void);
void Collection_map_init_from_other_map_type(void);
void Collection_map_assign_from_other_map_type(void);
void Collection_map_init_from_other_map_type_in_async(void);
void Collection_string_map_from_other_map_type_no_leak(void);
void Collection_error_map_value_type_mismatch(void);
void Collection_error_map_key_type_mismatch(void);
void Collection_const_vector_to_component_vector_member(void);
void Collection_untyped_const_vector_to_component_vector_member(void);
void Collection_const_vector_to_c_component_vector_member(void);
void Collection_untyped_const_vector_to_c_component_vector_member(void);
void Collection_untyped_vector_to_array_in_fn(void);
void Collection_array_size_from_const(void);
void Collection_array_size_from_export_const(void);
void Collection_array_size_from_const_expr(void);
void Collection_array_size_from_const_in_fn(void);
void Collection_array_size_from_mut(void);
void Collection_array_size_zero(void);
void Collection_array_size_not_integer(void);
void Collection_nested_vector_var_type(void);
void Collection_vector_of_array_var_type(void);
void Collection_array_of_vector_var_type_w_const_size(void);
void Collection_nested_type_fn_param_and_return(void);
void Collection_nested_type_template_prop(void);
void Collection_too_many_type_dims(void);
void Collection_nested_type_to_str(void);
void Collection_array_of_vectors_initializer_too_many_elements(void);

// Testsuite 'Await'
void Await_setup(void);
void Await_task_new_w_deleted_entity(void);
void Await_delete_scope_parent_while_suspended(void);
void Await_fini_w_alive_task(void);
void Await_free_script_w_alive_task(void);
void Await_parse_await_const(void);
void Await_parse_await_stmt(void);
void Await_register_async(void);
void Await_register_async_publishes_complete_function(void);
void Await_replace_async_function_with_sync(void);
void Await_await_const_suspend_resume(void);
void Await_await_stmt_sequence(void);
void Await_reject(void);
void Await_cancel(void);
void Await_preserve_const_and_using(void);
void Await_await_in_if(void);
void Await_await_in_for(void);
void Await_await_in_with(void);
void Await_await_in_entity(void);
void Await_await_in_pair_scope(void);
void Await_preserve_string_const(void);
void Await_owner_context(void);
void Await_qualified_call(void);
void Await_haul_single(void);
void Await_haul_loop_3(void);
void Await_haul_loop_count(void);
void Await_haul_loop_forever(void);
void Await_haul_multiple_owners(void);
void Await_loop_once(void);
void Await_loop_count_multiple_owners(void);
void Await_loop_count_resets_state(void);
void Await_loop_count_invalid(void);
void Await_loop_error_is_terminal(void);
void Await_loop_sync_yields(void);
void Await_entity_enter_error_restores_state(void);
void Await_with_enter_error_restores_state(void);
void Await_cancel_nested_frames(void);
void Await_reject_nested_frames(void);
void Await_cancel_is_terminal(void);
void Await_immediate_resolve(void);
void Await_await_export_const(void);
void Await_await_export_mut(void);
void Await_interleaved_tasks(void);
void Await_await_method_receiver(void);
void Await_await_async_method_init(void);
void Await_task_component_added_on_task_new(void);
void Await_task_component_not_added_without_entity(void);
void Await_task_component_two_tasks(void);
void Await_task_component_entity_delete_cancels_task(void);
void Await_task_component_serialize(void);
void Await_task_component_deferred_one_task(void);
void Await_task_component_deferred_three_tasks(void);
void Await_task_component_deferred_w_existing_task(void);
void Await_second_task_same_script_while_suspended(void);
void Await_loop_forever_recreate_deleted_entity(void);
void Await_task_component_deferred_new_then_free(void);
void Await_loop_forever_counts_iterations(void);
void Await_cancel_task_from_async_callback(void);
void Await_resume_from_async_callback(void);
void Await_free_task_from_async_callback(void);
void Await_await_in_template_body_fails_task(void);
void Await_deep_scope_resume(void);
void Await_deep_scope_cancel(void);
void Await_many_live_strings_resume_and_cancel(void);
void Await_eval_after_task_removes_stale_components(void);
void Await_call_async_immediate_resolve(void);
void Await_call_async_deferred_resolve(void);
void Await_call_async_reject(void);
void Await_call_async_reject_id(void);
void Await_call_async_cancel(void);
void Await_call_async_cancel_after_resolve(void);
void Await_call_async_release_before_resolve(void);
void Await_call_async_function_ctx(void);
void Await_call_async_w_sync_function(void);
void Await_call_sync_w_async_function(void);
void Await_call_async_invalid_arg_count(void);
void Await_call_async_invalid_arg_type(void);
void Await_await_future_status_resolved(void);
void Await_serialize_task_after_state_type_renamed(void);

// Testsuite 'AsyncBlock'
void AsyncBlock_setup(void);
void AsyncBlock_template_outer_capture_restarts_block(void);
void AsyncBlock_template_mut_string_external_update(void);
void AsyncBlock_template_sixty_four_muts_manual_restart(void);
void AsyncBlock_template_unrelated_prop_keeps_blocks_running(void);
void AsyncBlock_template_prop_change_before_progress(void);
void AsyncBlock_template_static_ref_restarts_block(void);
void AsyncBlock_template_dynamic_ref_restarts_block(void);
void AsyncBlock_template_mut_shared_between_blocks(void);
void AsyncBlock_template_mut_incremented_by_two_blocks(void);
void AsyncBlock_template_child_mut_after_reset(void);
void AsyncBlock_template_mut_sparse_external_update(void);
void AsyncBlock_template_resolved_block_cancelled_before_resume(void);
void AsyncBlock_parse_async_block(void);
void AsyncBlock_parse_async_block_no_space_before_scope(void);
void AsyncBlock_parse_while(void);
void AsyncBlock_script_block_runs_on_progress(void);
void AsyncBlock_script_two_blocks(void);
void AsyncBlock_script_no_blocks(void);
void AsyncBlock_script_block_no_await(void);
void AsyncBlock_script_block_captures_const(void);
void AsyncBlock_script_block_for_loop(void);
void AsyncBlock_script_block_if(void);
void AsyncBlock_script_block_try_catch(void);
void AsyncBlock_script_update_cancels_block(void);
void AsyncBlock_script_delete_cancels_block(void);
void AsyncBlock_unmanaged_script_eval(void);
void AsyncBlock_script_run_frees_block(void);
void AsyncBlock_script_progress_from_pipeline(void);
void AsyncBlock_template_block_assign_mut(void);
void AsyncBlock_template_block_this(void);
void AsyncBlock_template_child_this(void);
void AsyncBlock_template_child_scopes_and_instances(void);
void AsyncBlock_template_child_assign_mut(void);
void AsyncBlock_template_child_delete_cancels(void);
void AsyncBlock_template_child_instance_delete_cancels(void);
void AsyncBlock_template_child_remove_cancels(void);
void AsyncBlock_template_child_update_cancels(void);
void AsyncBlock_template_child_delete_before_progress(void);
void AsyncBlock_template_child_prop_change_restarts_block(void);
void AsyncBlock_template_child_condition(void);
void AsyncBlock_template_child_loop(void);
void AsyncBlock_template_child_completed_block_restarts(void);
void AsyncBlock_template_child_nested_template_owner(void);
void AsyncBlock_template_child_anonymous(void);
void AsyncBlock_template_child_branch_keeps_entity(void);
void AsyncBlock_template_child_delete_from_callback(void);
void AsyncBlock_template_child_script_update_cancels(void);
void AsyncBlock_template_child_computed_name(void);
void AsyncBlock_template_child_this_shadows_local(void);
void AsyncBlock_template_child_assign_removes_self(void);
void AsyncBlock_template_block_reads_component_via_this(void);
void AsyncBlock_template_block_captures_consts(void);
void AsyncBlock_template_two_blocks(void);
void AsyncBlock_template_two_instances(void);
void AsyncBlock_template_no_block(void);
void AsyncBlock_template_instance_delete_cancels(void);
void AsyncBlock_template_remove_cancels(void);
void AsyncBlock_template_script_update_cancels(void);
void AsyncBlock_template_update_restarts_block(void);
void AsyncBlock_template_prop_change_restarts_block(void);
void AsyncBlock_template_block_while(void);
void AsyncBlock_template_block_while_no_await(void);
void AsyncBlock_template_block_while_continue(void);
void AsyncBlock_template_block_while_false(void);
void AsyncBlock_template_block_try_catch_assign(void);
void AsyncBlock_template_block_assign_updates_local(void);
void AsyncBlock_template_instance_reactive_after_block_done(void);
void AsyncBlock_template_nested_in_template_instance(void);
void AsyncBlock_template_block_error_frees_task(void);
void AsyncBlock_script_block_error_stops_block(void);
void AsyncBlock_template_block_deletes_own_instance(void);
void AsyncBlock_error_while_outside_async(void);
void AsyncBlock_error_while_in_script_root(void);
void AsyncBlock_error_assign_outside_async(void);
void AsyncBlock_error_assign_to_prop(void);
void AsyncBlock_error_assign_to_const(void);
void AsyncBlock_error_assign_in_script_block(void);
void AsyncBlock_error_assign_unknown_var(void);
void AsyncBlock_error_assign_type_mismatch(void);
void AsyncBlock_error_nested_async(void);
void AsyncBlock_error_async_in_entity_scope(void);
void AsyncBlock_error_async_in_if(void);
void AsyncBlock_error_entity_in_async(void);
void AsyncBlock_error_component_in_async(void);
void AsyncBlock_error_mut_in_async(void);
void AsyncBlock_error_parse_async_missing_scope(void);
void AsyncBlock_error_parse_while_missing_scope(void);
void AsyncBlock_delete_script_from_await_callback(void);
void AsyncBlock_update_script_from_await_callback(void);
void AsyncBlock_script_reads_mut_assigned_by_template_block(void);
void AsyncBlock_assign_export_mut(void);
void AsyncBlock_assign_export_mut_from_template(void);
void AsyncBlock_assign_extern_mut_var(void);
void AsyncBlock_error_assign_to_export_const(void);
void AsyncBlock_compound_assign_export_mut(void);
void AsyncBlock_compound_assign_template_mut_notifies(void);
void AsyncBlock_error_compound_assign_outside_async(void);
void AsyncBlock_error_compound_assign_incompatible_type(void);
void AsyncBlock_break_for(void);
void AsyncBlock_break_while_in_async(void);
void AsyncBlock_break_innermost_loop(void);
void AsyncBlock_error_break_outside_loop(void);
void AsyncBlock_error_break_async_in_loop(void);
void AsyncBlock_local_mut(void);
void AsyncBlock_local_mut_across_await(void);
void AsyncBlock_local_mut_await_initializer(void);
void AsyncBlock_local_mut_resets_in_loop(void);
void AsyncBlock_local_mut_per_task(void);
void AsyncBlock_local_mut_not_reactive(void);
void AsyncBlock_local_mut_array_from_array(void);
void AsyncBlock_error_local_mut_outside_block(void);
void AsyncBlock_restart_only_block_reading_prop(void);
void AsyncBlock_surviving_block_keeps_position(void);
void AsyncBlock_restart_follows_const_chain(void);
void AsyncBlock_block_in_removed_if_branch_stops(void);
void AsyncBlock_block_on_deleted_entity_stops(void);
void AsyncBlock_block_restarts_for_loop_var(void);
void AsyncBlock_export_mut_read_does_not_restart(void);
void AsyncBlock_export_mut_via_template_const_restarts(void);
void AsyncBlock_assign_struct_member(void);
void AsyncBlock_assign_nested_struct_member(void);
void AsyncBlock_assign_array_element(void);
void AsyncBlock_assign_vector_element(void);
void AsyncBlock_assign_element_member(void);
void AsyncBlock_assign_member_element_member(void);
void AsyncBlock_assign_template_mut_element_notifies(void);
void AsyncBlock_assign_export_mut_element_notifies(void);
void AsyncBlock_assign_local_mut_element(void);
void AsyncBlock_assign_index_evaluated_before_value(void);
void AsyncBlock_assign_index_out_of_range(void);
void AsyncBlock_assign_string_element(void);
void AsyncBlock_declare_array_w_type(void);
void AsyncBlock_struct_reset_w_empty_initializer(void);
void AsyncBlock_error_assign_target(void);
void AsyncBlock_assign_template_and_parent_mut_member(void);
void AsyncBlock_assign_component(void);
void AsyncBlock_assign_component_member(void);
void AsyncBlock_compound_assign_component_member(void);
void AsyncBlock_assign_component_member_element(void);
void AsyncBlock_assign_component_from_entity_var(void);
void AsyncBlock_assign_component_this(void);
void AsyncBlock_assign_component_inherited(void);
void AsyncBlock_assign_component_notifies(void);
void AsyncBlock_template_async_toggle_removes_if_component(void);
void AsyncBlock_assign_component_missing(void);
void AsyncBlock_error_assign_component_unresolved(void);
void AsyncBlock_error_assign_component_unresolved_entity(void);
void AsyncBlock_next_frame(void);
void AsyncBlock_delay(void);
void AsyncBlock_delay_large_step(void);
void AsyncBlock_delay_zero_and_negative(void);
void AsyncBlock_delay_time_scale(void);
void AsyncBlock_delay_time_scale_speedup(void);
void AsyncBlock_delay_cancel_on_restart(void);
void AsyncBlock_delay_cancel_on_delete(void);
void AsyncBlock_delay_pending_at_fini(void);
void AsyncBlock_delay_cancel_on_script_delete(void);
void AsyncBlock_event_emit_await(void);
void AsyncBlock_event_listener_after_emitter(void);
void AsyncBlock_event_emit_does_not_pause(void);
void AsyncBlock_event_no_listeners(void);
void AsyncBlock_event_queued_in_order(void);
void AsyncBlock_event_busy_block_receives_queued(void);
void AsyncBlock_event_to_template_blocks(void);
void AsyncBlock_event_from_template_block(void);
void AsyncBlock_event_string_payload(void);
void AsyncBlock_event_no_members(void);
void AsyncBlock_event_self_emit_does_not_hang(void);
void AsyncBlock_event_queue_limit(void);
void AsyncBlock_event_cancel_drops_queue(void);
void AsyncBlock_event_cancel_while_waiting(void);
void AsyncBlock_event_emit_from_c(void);
void AsyncBlock_event_observe_from_c(void);
void AsyncBlock_event_no_members_from_c(void);
void AsyncBlock_event_from_c_without_value(void);
void AsyncBlock_event_script_update_delivers_once(void);
void AsyncBlock_event_no_members_await_value(void);
void AsyncBlock_error_event(void);
void AsyncBlock_fn_call_stmt(void);
void AsyncBlock_fn_call_stmt_no_args(void);
void AsyncBlock_fn_control_flow(void);
void AsyncBlock_fn_call_fn(void);
void AsyncBlock_fn_recursion(void);
void AsyncBlock_fn_infinite_recursion(void);
void AsyncBlock_fn_error_stops_caller(void);
void AsyncBlock_fn_from_template_block(void);
void AsyncBlock_fn_mut_return_value(void);
void AsyncBlock_fn_pure_call_stmt(void);
void AsyncBlock_event_from_fn(void);
void AsyncBlock_local_mut_array_from_array_in_fn(void);
void AsyncBlock_error_fn(void);
void AsyncBlock_progress_resumes_only_resolved(void);
void AsyncBlock_resolve_after_delete_while_awaiting(void);
void AsyncBlock_delete_keeps_resolved_block_ready(void);
void AsyncBlock_finished_block_keeps_resolved_block_ready(void);
void AsyncBlock_to_str_emit_call_break(void);
void AsyncBlock_error_assign_index_not_number(void);
void AsyncBlock_error_assign_tag(void);
void AsyncBlock_error_assign_dead_entity(void);
void AsyncBlock_error_assign_index_eval(void);
void AsyncBlock_slice_assign_after_index(void);
void AsyncBlock_call_fn_returning_string(void);
void AsyncBlock_error_emit_value_eval(void);
void AsyncBlock_disable_script_pauses_block(void);
void AsyncBlock_enable_script_w_pending_future(void);
void AsyncBlock_disable_script_before_first_resume(void);
void AsyncBlock_disabled_script_creates_no_blocks(void);
void AsyncBlock_update_disabled_script_creates_no_blocks(void);
void AsyncBlock_disable_script_pauses_template_block(void);
void AsyncBlock_disabled_script_creates_no_template_blocks(void);
void AsyncBlock_disable_script_keeps_other_script_blocks(void);
void AsyncBlock_delete_disabled_script_cancels_block(void);
void AsyncBlock_disabled_script_keeps_app_tasks(void);
void AsyncBlock_assign_element_w_enum_index(void);
void AsyncBlock_remove_w_enum_index(void);
void AsyncBlock_assign_enum_to_int_var(void);
void AsyncBlock_assign_int_to_enum_var(void);
void AsyncBlock_assign_enum_to_other_enum_var(void);
void AsyncBlock_assign_float_to_enum_var(void);
void AsyncBlock_assign_float_var_to_enum_var(void);
void AsyncBlock_assign_enum_to_float_var(void);
void AsyncBlock_assign_float_to_bitmask_var(void);
void AsyncBlock_template_script_delete_cancels(void);
void AsyncBlock_template_script_delete_cancels_instance_of_other_script(void);
void AsyncBlock_error_assign_unresolved_entity(void);
void AsyncBlock_error_await_deleted_event(void);
void AsyncBlock_assign_non_copyable_component(void);
void AsyncBlock_error_push_non_copyable_type_to_vector(void);
void AsyncBlock_assign_type_deleted_while_suspended(void);
void AsyncBlock_assign_mut_non_copyable_type(void);
void AsyncBlock_query_loop_type_deleted_while_suspended(void);
void AsyncBlock_error_await_var_in_query_loop(void);
void AsyncBlock_error_await_in_nested_loop_in_query_loop(void);
void AsyncBlock_update_script_w_queued_event_of_deleted_type(void);
void AsyncBlock_assign_mut_of_template_redefined_w_other_mut_order(void);

// Testsuite 'Input'
void Input_setup(void);
void Input_click_count_double(void);
void Input_click_count_other_target(void);
void Input_click_count_moved(void);
void Input_click_count_other_button(void);
void Input_click_count_timeout(void);
void Input_click_count_within_time(void);
void Input_click_count_zero_on_move(void);
void Input_click_count_in_script(void);
void Input_import(void);
void Input_press(void);
void Input_press_other_target(void);
void Input_press_no_target(void);
void Input_press_bubbles_to_parent(void);
void Input_press_two_listeners(void);
void Input_press_two_widgets(void);
void Input_press_while_other_button_held(void);
void Input_drag(void);
void Input_no_drag_without_button(void);
void Input_release(void);
void Input_click(void);
void Input_no_click_when_released_elsewhere(void);
void Input_move(void);
void Input_delta_from_event(void);
void Input_button_and_modifiers(void);
void Input_key_down_up(void);
void Input_key_modifiers(void);
void Input_key_focus_follows_press(void);
void Input_key_bubbles_to_parent(void);
void Input_slider(void);
void Input_wrong_arg_fails(void);
void Input_delete_listener(void);
void Input_delete_listener_while_pressed(void);
void Input_fini_w_pending_listener(void);
void Input_script_update_w_pending_listener(void);
void Input_mouse_event_w_stage(void);
void Input_mouse_event_in_progress(void);
void Input_enter_leave(void);
void Input_enter_leave_between_children(void);
void Input_enter_leave_children_listen(void);
void Input_enter_leave_while_dragging(void);
void Input_leave_deleted_hover_target(void);
void Input_propagation_translates_coordinates(void);
void Input_propagation_keeps_deltas(void);
void Input_propagation_press_once_per_level(void);
void Input_drag_not_propagated_to_unrelated_target(void);
void Input_propagation_screen_coords_without_to_local(void);
void Input_stop_propagation_press(void);
void Input_stop_propagation_same_level(void);
void Input_stop_propagation_once(void);
void Input_stop_propagation_result(void);
void Input_stop_propagation_key(void);
void Input_stop_propagation_keeps_enter(void);
void Input_stop_propagation_stale_event(void);
void Input_stop_propagation_enter_event(void);
void Input_set_get_focus(void);
void Input_get_focus_after_press(void);
void Input_key_to_set_focus(void);
void Input_focus_blur_on_press(void);
void Input_focus_blur_on_set_focus(void);
void Input_focus_unchanged_no_events(void);
void Input_focus_between_children_reaches_parent(void);
void Input_stop_propagation_focus(void);
void Input_to_focus_reject_press(void);
void Input_to_focus_redirect(void);
void Input_to_focus_not_invoked_when_unchanged(void);
void Input_remove_event_hooks(void);
void Input_script_focus(void);
void Input_script_focus_returns_to_focus_result(void);
void Input_script_focus_clear(void);
void Input_script_focus_resumes_listeners(void);
void Input_delete_focus(void);
void Input_activate_click(void);
void Input_no_activate_when_released_elsewhere(void);
void Input_activate_enter(void);
void Input_activate_space_on_release(void);
void Input_no_activate_without_focus(void);
void Input_no_activate_space_focus_changed(void);
void Input_no_activate_enter_repeat(void);
void Input_activate_bubbles_to_parent(void);
void Input_activate_once_per_activation(void);
void Input_activate_modifiers(void);
void Input_activate_and_click(void);
void Input_stop_propagation_activate(void);
void Input_get_mouse_state(void);
void Input_listeners(void);
void Input_emit_result(void);
void Input_emit_result_stopped(void);
void Input_click_not_lost_when_template_input_changes(void);
void Input_click_not_lost_after_native_mut_var_modified(void);
void Input_keyboard_event_set_copies_key(void);
void Input_key_down_event_owns_key(void);
void Input_keyboard_event_component_no_leak(void);
void Input_keyboard_event_var_no_leak(void);
void Input_get_mouse_state_after_state_removed(void);
void Input_mouse_event_after_state_removed(void);
void Input_keyboard_event_after_state_removed(void);
void Input_delete_module_w_pending_listener(void);
void Input_delete_state_w_pending_listener(void);

// Testsuite 'TryCatch'
void TryCatch_setup(void);
void TryCatch_parse_try_catch_all(void);
void TryCatch_parse_try_catch_no_space_before_scope(void);
void TryCatch_parse_try_catch_typed(void);
void TryCatch_parse_try_multiple_catch(void);
void TryCatch_parse_try_missing_catch(void);
void TryCatch_parse_try_missing_scope(void);
void TryCatch_parse_catch_missing_scope(void);
void TryCatch_parse_catch_unclosed_paren(void);
void TryCatch_parse_catch_var_error(void);
void TryCatch_try_in_plain_eval(void);
void TryCatch_catch_all_reject(void);
void TryCatch_catch_typed_match(void);
void TryCatch_catch_typed_no_match_propagates(void);
void TryCatch_catch_typed_falls_through_to_catch_all(void);
void TryCatch_catch_first_match_wins(void);
void TryCatch_plain_reject_not_caught_by_typed(void);
void TryCatch_runtime_error_not_caught(void);
void TryCatch_runtime_error_is_terminal(void);
void TryCatch_await_in_catch(void);
void TryCatch_reject_in_catch_propagates(void);
void TryCatch_nested_try_inner_catches(void);
void TryCatch_nested_try_outer_catches(void);
void TryCatch_try_in_entity_scope(void);
void TryCatch_error_in_with_scope_unwinds(void);
void TryCatch_error_in_for_unwinds(void);
void TryCatch_loop_forever_catch_resets(void);
void TryCatch_loop_count_catch(void);
void TryCatch_loop_uncaught_error_is_terminal(void);
void TryCatch_cancel_not_caught(void);
void TryCatch_resolve_skips_catch(void);
void TryCatch_catch_error_from_using_scope(void);
void TryCatch_reject_id_twice_fails(void);
void TryCatch_reject_id_null_msg(void);
void TryCatch_vars_preserved_across_catch(void);
void TryCatch_free_while_pending_in_try(void);
void TryCatch_free_while_pending_in_catch(void);
void TryCatch_this_var_in_catch(void);
void TryCatch_parse_catch_on_next_line(void);

// Testsuite 'Function'
void Function_setup(void);
void Function_simple(void);
void Function_newline_before_scope(void);
void Function_newline_before_return_type_operator(void);
void Function_newline_after_return_type_operator(void);
void Function_no_args(void);
void Function_with_locals(void);
void Function_called_multiple_times(void);
void Function_missing_return_expr(void);
void Function_nested(void);
void Function_string_arg(void);
void Function_string_return(void);
void Function_string_arg_and_return(void);
void Function_struct_arg(void);
void Function_struct_return(void);
void Function_struct_arg_and_return(void);
void Function_match_expr(void);
void Function_match_no_space_before_paren(void);
void Function_recursion(void);
void Function_undefined_var_in_body(void);
void Function_runtime_error_propagation(void);
void Function_missing_arrow(void);
void Function_missing_return_type(void);
void Function_missing_colon_in_param(void);
void Function_missing_close_paren(void);
void Function_trailing_comma_in_params(void);
void Function_unclosed_body(void);
void Function_empty_body(void);
void Function_non_const_stmt_in_body(void);
void Function_fn_as_identifier(void);
void Function_fn_in_entity_scope(void);
void Function_fn_in_template(void);
void Function_unresolved_param_type(void);
void Function_unresolved_return_type(void);
void Function_duplicate_param(void);
void Function_const_missing_initializer(void);
void Function_const_unresolved_type(void);
void Function_const_redeclared(void);
void Function_too_many_params(void);
void Function_too_few_args(void);
void Function_too_many_args(void);
void Function_wrong_arg_type(void);
void Function_undefined_fn(void);
void Function_forward_reference(void);
void Function_fn_in_module(void);
void Function_fn_in_module_qualified_call(void);
void Function_fn_in_module_w_using(void);
void Function_fn_in_namespace_called_from_fn_w_using(void);
void Function_fn_in_nested_namespace_called_from_fn_w_using(void);
void Function_f32_arg_and_return(void);
void Function_f64_arg_and_return(void);
void Function_bool_arg_and_return(void);
void Function_entity_arg_and_return(void);
void Function_enum_arg_and_return(void);
void Function_bitmask_arg_and_return(void);
void Function_mixed_int_arg_float_return(void);
void Function_nested_struct_arg(void);
void Function_array_arg(void);
void Function_struct_with_string_return(void);
void Function_call_in_arithmetic(void);
void Function_call_in_match_value(void);
void Function_call_in_if_condition(void);
void Function_call_in_for_body(void);
void Function_call_in_const_rhs(void);
void Function_call_via_expr_run(void);
void Function_call(void);
void Function_call_w_using(void);
void Function_call_w_using_nested(void);
void Function_call_w_using_wildcard(void);
void Function_call_from_stage(void);
void Function_call_w_new_w_different_args(void);
void Function_call_w_result(void);
void Function_method_call(void);
void Function_method_call_from_stage(void);
void Function_to_str_roundtrip(void);
void Function_arrow_no_spaces(void);
void Function_arrow_split_dash_gt(void);
void Function_nested_runtime_error(void);
void Function_const_runtime_error(void);
void Function_fn_w_hoisted_var(void);
void Function_memoized_against_args_ignores_hidden_state(void);
void Function_fn_w_large_struct_param_no_leak(void);
void Function_entity_lookup_w_null_path(void);
void Function_redeclare_function_no_leak(void);
void Function_redeclare_method_no_leak(void);
void Function_repeated_nested_calls_with_strings(void);
void Function_repeated_calls_after_error(void);
void Function_semicolon_separated_body(void);
void Function_member_of_call_result(void);
void Function_fn_after_nested_template_in_scope(void);
void Function_fn_body_unresolved_const(void);
void Function_fn_return_unresolved(void);
void Function_method_call_collection_count(void);
void Function_struct_return_w_dtor_no_move(void);
void Function_struct_component_from_fn_w_dtor_no_move(void);
void Function_match_struct_w_dtor_no_move(void);
void Function_struct_member_from_fn_w_dtor_no_move(void);
void Function_optional_params(void);
void Function_optional_params_missing_required(void);
void Function_optional_params_call(void);
void Function_param_brief(void);
void Function_void_return_call(void);
void Function_void_call_statement(void);
void Function_void_return_in_expr(void);
void Function_query_as_bool_arg(void);
void Function_query_in_fn_body(void);
void Function_control_flow_w_return(void);
void Function_return_local_from_if(void);
void Function_read_mut_var_is_not_mut(void);
void Function_assign_mut_var_is_mut(void);
void Function_assign_component_is_mut(void);
void Function_call_mut_fn_is_mut(void);
void Function_emit_is_mut(void);
void Function_no_return_type(void);
void Function_no_return_type_in_expr(void);
void Function_native_mut(void);
void Function_redeclare_fn(void);
void Function_redeclare_native_fn(void);
void Function_redeclare_fn_in_scope(void);
void Function_same_fn_name_in_different_scopes(void);
void Function_update_script_w_fn(void);
void Function_update_script_w_fn_twice(void);
void Function_match_case_w_multiline_binary_expr(void);
void Function_vector_param(void);
void Function_array_param(void);
void Function_struct_vector_param(void);
void Function_vector_return(void);
void Function_array_return(void);
void Function_vector_param_no_leak(void);
void Function_type_args_param(void);
void Function_type_args_param_w_const(void);
void Function_type_args_param_w_dims(void);
void Function_type_args_return(void);
void Function_type_args_invalid_param_type(void);
void Function_type_args_to_str(void);
void Function_copy_preserves_is_mut_is_event(void);
void Function_error_fails_script(void);
void Function_error_in_script_function(void);
void Function_error_skips_rest_of_function(void);
void Function_error_call_after_error(void);
void Function_function_shadowed_by_root_entity(void);
void Function_function_shadowed_by_parent_scope_entity_qualified(void);
void Function_export_const_from_call(void);
void Function_call_component_wo_callback(void);
void Function_fn_param_non_copyable_type(void);
void Function_fn_param_type_not_a_type(void);
void Function_error_return_out_of_range_int(void);
void Function_error_assign_out_of_range_int(void);
void Function_call_result_component_assigned_in_function(void);
void Function_component_assigned_in_function_called_from_system(void);
void Function_call_result_nested_struct_assigned_in_function(void);
void Function_error_for_range_out_of_i32_range(void);
void Function_component_operand_before_call_that_creates_entities(void);
void Function_element_operand_before_call_that_replaces_vector(void);
void Function_slice_to_call_that_replaces_vector(void);

// Testsuite 'Template'
void Template_setup(void);
void Template_manual_instantiation(void);
void Template_manual_update_and_remove(void);
void Template_manual_managed_script_clear(void);
void Template_instantiate_w_string_prop_no_leak(void);
void Template_template_no_scope(void);
void Template_template_no_props(void);
void Template_template_no_props_as_tag(void);
void Template_template_no_props_add_deferred(void);
void Template_template_w_props_as_tag(void);
void Template_template_w_props_as_tag_from_c(void);
void Template_template_w_props_as_tag_from_c_deferred(void);
void Template_template_w_props_add_twice(void);
void Template_template_w_props_add_then_set(void);
void Template_template_w_props_set_after_add_deferred(void);
void Template_template_newline_before_scope(void);
void Template_template_prop(void);
void Template_template_props_no_member_entities(void);
void Template_template_2_props(void);
void Template_template_w_using(void);
void Template_template_instance_w_default_values(void);
void Template_template_instance_w_assign_default_values(void);
void Template_template_instance_w_overridden_values(void);
void Template_template_w_prop_implicit_type(void);
void Template_template_w_child(void);
void Template_template_w_child_parse_script(void);
void Template_template_w_child_parse_script_twice(void);
void Template_template_w_child_update_after_parse(void);
void Template_template_w_nested_child(void);
void Template_template_w_prefab(void);
void Template_template_w_prefab_tree(void);
void Template_template_w_nested_template(void);
void Template_instantiate_prefab_w_template(void);
void Template_template_w_prefab_w_template(void);
void Template_3_templates(void);
void Template_template_nested_w_default_var(void);
void Template_template_w_anonymous(void);
void Template_template_w_anonymous_parse_again(void);
void Template_template_w_composite_prop(void);
void Template_template_with_with(void);
void Template_module_w_template(void);
void Template_module_w_nested_template(void);
void Template_template_w_pair_w_this_var(void);
void Template_template_w_pair_w_prop_var(void);
void Template_template_w_pair_w_const_var(void);
void Template_template_w_pair_scope_w_this_var(void);
void Template_template_w_pair_scope_w_prop_var(void);
void Template_template_w_pair_scope_w_const_var(void);
void Template_template_w_this_var_assigned_to_entity_field(void);
void Template_template_w_this_var_in_component_expr(void);
void Template_template_w_const_w_this_kw_in_component_expr(void);
void Template_template_w_pair_w_unresolved_var_first(void);
void Template_template_w_pair_w_unresolved_var_second(void);
void Template_template_w_pair_scope_w_unresolved_var_first(void);
void Template_template_w_pair_scope_w_unresolved_var_second(void);
void Template_prop_without_using_meta(void);
void Template_hoisted_var_from_outer_scope(void);
void Template_hoisted_var_from_outer_scopes(void);
void Template_hoisted_masked_var_from_outer_scope(void);
void Template_hoisted_var_instantiate_after_run(void);
void Template_hoisted_var_w_script_entity(void);
void Template_hoist_var(void);
void Template_hoist_non_folded_var(void);
void Template_hoist_component_var(void);
void Template_hoist_vars_nested(void);
void Template_hoist_vars_nested_w_masked(void);
void Template_anonymous_template_instance(void);
void Template_anonymous_template_instance_no_scope(void);
void Template_anonymous_template_instance_w_prop(void);
void Template_anonymous_template_instance_w_prop_no_scope(void);
void Template_with_after_template(void);
void Template_with_in_scope_after_template(void);
void Template_prefab_w_template(void);
void Template_template_in_scope(void);
void Template_nested_templates_in_prefab(void);
void Template_entity_w_2_template_instances(void);
void Template_template_w_prefab_and_instance(void);
void Template_template_w_child_w_var(void);
void Template_template_w_child_w_prop(void);
void Template_fold_const(void);
void Template_bulk_create_template(void);
void Template_template_w_expr_w_self_ref(void);
void Template_entity_w_assign_with_nested_template(void);
void Template_template_w_for(void);
void Template_template_w_component_w_undefined_identifier(void);
void Template_template_w_child_component_w_undefined_identifier(void);
void Template_template_w_anonymous_child_component_w_undefined_identifier(void);
void Template_clear_script_w_template_w_on_remove_observer(void);
void Template_clear_script_w_template_w_on_remove_observer_added_after(void);
void Template_delete_instance_in_observer_while_updating(void);
void Template_prop_after_const(void);
void Template_const_from_prop(void);
void Template_redefine_nested_template_w_prefab(void);
void Template_redefine_nested_template_w_prefab_2(void);
void Template_redefine_nested_template_w_prefab_3(void);
void Template_template_w_script_component(void);
void Template_template_w_script_pair_component(void);
void Template_template_w_prop_and_pair(void);
void Template_template_w_name_annotation(void);
void Template_template_w_name_annotation_update_script(void);
void Template_template_w_tree_parent(void);
void Template_template_w_tree_parent_change_value(void);
void Template_template_default_tree_parent(void);
void Template_template_w_tree_childof(void);
void Template_template_default_tree_parent_nested_childof(void);
void Template_template_w_nested_template_w_with(void);
void Template_template_w_nested_template_w_with_kind_value(void);
void Template_pair_component_w_entity_prop_target(void);
void Template_child_name_from_string_prop(void);
void Template_template_w_new_expr_in_const(void);
void Template_template_w_new_expr_w_const_in_const(void);
void Template_template_w_existing_observer(void);
void Template_change_string_prop_in_observer_while_updating(void);
void Template_computed_const_skips_dependents_when_unchanged(void);
void Template_computed_const_prop_change(void);
void Template_computed_const_in_entity_scope(void);
void Template_computed_const_not_cached_in_branch(void);
void Template_computed_const_string(void);
void Template_computed_const_instance_deleted(void);
void Template_deferred_updates_batched(void);
void Template_deferred_update_nested_template(void);
void Template_deferred_update_from_system(void);
void Template_pair_on_set_observer_exact(void);
void Template_pair_on_set_observer_rel_wildcard(void);
void Template_pair_on_set_observer_tgt_wildcard(void);
void Template_pair_on_set_observer_wildcard_pair(void);
void Template_component_on_set_observer_any(void);
void Template_template_w_prop_w_value_name(void);
void Template_template_w_var_w_value_name(void);
void Template_eval_twice_w_failed_method_call_in_body(void);
void Template_eval_twice_w_failed_method_call_in_prop_default(void);
void Template_singleton_scope_w_template(void);
void Template_annotation_in_template(void);
void Template_annotation_in_for_in_template(void);
void Template_annotation_in_if_in_template(void);
void Template_multiple_templates_dont_leak_child_names(void);
void Template_template_w_module_qualified_entity_ref(void);
void Template_injected_child_order_w_ordered_children(void);
void Template_remove_template_w_ordered_children(void);
void Template_remove_template_after_delete_child_of_two_templates(void);
void Template_template_prop_default_from_const(void);
void Template_template_root_component_w_string_mut(void);
void Template_template_string_w_escape_and_interpolation(void);
void Template_template_root_component_after_component_w_mut(void);
void Template_template_root_component_w_string_mut_in_nested_if(void);
void Template_template_root_component_w_string_mut_in_match_in_if(void);
void Template_template_props_set_on_multiple_entities_w_bulk_init(void);
void Template_template_in_singleton_scope(void);
void Template_template_instantiated_on_itself(void);
void Template_template_prop_large_struct_no_leak(void);
void Template_many_templates_w_props_in_script(void);
void Template_tree_parent_prefab_before_template(void);
void Template_template_prop_struct_assign_whole_component(void);
void Template_template_prop_struct_assign_whole_component_no_dollar(void);
void Template_template_prop_struct_assign_whole_component_default(void);
void Template_template_prop_struct_in_nested_struct_literal(void);
void Template_template_prop_struct_in_nested_struct_literal_default(void);
void Template_template_prop_struct_in_nested_struct_literal_partial_args(void);
void Template_template_prop_struct_f32_members_in_nested_struct_literal(void);
void Template_template_prop_struct_in_struct_literal_same_scope(void);
void Template_template_prop_struct_in_deeply_nested_child(void);
void Template_template_prop_struct_forwarded_to_nested_template(void);
void Template_template_prop_struct_no_default(void);
void Template_template_prop_typed_no_default_ctor(void);
void Template_template_prop_typed_no_default_override(void);
void Template_template_prop_no_default_missing_type(void);
void Template_template_prop_struct_in_nested_struct_literal_w_using(void);
void Template_template_prop_struct_member_expr_in_struct_literal(void);
void Template_template_prop_w_component_type_in_use(void);
void Template_template_prop_w_array_of_component_type_in_use(void);
void Template_template_prop_w_inline_array_member_in_use(void);
void Template_template_base_w_inline_array_member_elem_in_if(void);
void Template_template_base_w_inline_array_member_elem_in_for(void);
void Template_template_base_w_inline_array_member_reassign(void);
void Template_template_base_w_inline_array_member_reassign_no_index(void);
void Template_template_instantiates_itself(void);
void Template_template_instantiates_itself_w_stop_condition(void);
void Template_prop_as_isa_pair_target(void);
void Template_prop_as_pair_target(void);
void Template_prop_as_pair_target_update(void);
void Template_prop_as_component(void);
void Template_instance_w_props_scope_same_line(void);
void Template_instance_w_props_scope_newline(void);
void Template_instance_wo_props_scope_newline(void);
void Template_anonymous_instance_w_props_scope_newline(void);
void Template_template_w_vector_prop_set_deferred(void);
void Template_template_w_vector_prop_add_set_deferred(void);
void Template_template_w_vector_prop_script_kind_deferred(void);
void Template_template_w_vector_prop_script_component_deferred(void);
void Template_template_add_deferred_instantiates_once(void);
void Template_template_add_remove_deferred_no_instantiate(void);
void Template_template_in_scope_instantiates_once(void);
void Template_template_in_scope_instantiates_once_deferred(void);
void Template_template_w_prop_in_scope_instantiates_once(void);
void Template_template_as_tag_in_scope_instantiates_once(void);
void Template_template_interface_prop_in_scope_instantiates_once(void);
void Template_template_interface_prop_in_scope_instantiates_once_deferred(void);
void Template_template_vector_interface_prop_in_scope_instantiates_once(void);
void Template_for_entity_w_child_w_template(void);
void Template_for_entity_w_child_w_template_after(void);
void Template_for_entity_w_named_child_w_template_after(void);
void Template_for_entity_w_child_in_scope_w_template_after(void);
void Template_for_entity_w_child_in_template_w_template_after(void);
void Template_on_add_instantiates_other_entity(void);
void Template_on_add_instantiates_other_entity_w_props(void);
void Template_on_add_instantiates_other_entity_in_scope(void);
void Template_typed_prop_single_line(void);
void Template_typed_prop_w_semicolon(void);
void Template_typed_prop_w_trailing_comment(void);
void Template_redefine_w_ref_observer(void);
void Template_redefine_w_ref_observer_add_remove_instance(void);
void Template_for_removed_component_is_reapplied(void);
void Template_redefine_w_conditional_existing_instance(void);
void Template_manual_derived_base_ref_change(void);
void Template_manual_base_derived_base_ref_change(void);
void Template_ref_change_readds_annotation_w_shared_table(void);
void Template_template_in_entity_scope(void);
void Template_template_in_entity_scope_w_props(void);
void Template_template_in_entity_scope_w_children(void);
void Template_template_in_nested_entity_scope(void);
void Template_template_in_entity_scope_newline_before_scope(void);
void Template_template_in_kind_entity_scope(void);
void Template_template_in_root_scope_no_name(void);
void Template_template_in_anonymous_entity_scope(void);
void Template_template_in_interpolated_entity_scope(void);
void Template_template_in_if_scope_in_entity_scope(void);
void Template_template_prop_runtime_enum(void);
void Template_template_prop_runtime_bitmask(void);
void Template_read_component_of_nested_instance(void);
void Template_template_w_other_base_in_other_script(void);
void Template_redefine_template_w_other_base_in_same_script(void);
void Template_define_template_used_by_other_script(void);
void Template_define_template_w_run_used_by_other_script(void);
void Template_define_template_w_type_error_used_by_other_script(void);
void Template_template_in_dynamic_scope_in_for(void);
void Template_using_entity_deleted_by_template_reinstance(void);
void Template_using_wildcard_child_deleted_by_template_reinstance(void);
void Template_script_entity_same_as_template_failed_eval(void);
void Template_script_entity_same_as_template(void);
void Template_failed_update_deletes_template_and_prop_type(void);
void Template_redeclare_base_template_w_prop(void);
void Template_redefine_template_in_use_by_other_script(void);
void Template_redefine_template_in_use_by_other_script_same_size(void);
void Template_template_adds_singleton_pair_to_instance(void);
void Template_template_instantiates_itself_exceeds_hierarchy_depth(void);
void Template_redefine_base_template_in_use_by_other_script(void);
void Template_template_named_as_builtin_variable_entity(void);
void Template_redefine_template_in_use_by_other_script_add_mut(void);
void Template_redefine_template_in_use_by_unmanaged_script_add_mut(void);
void Template_template_on_entity_of_other_script(void);
void Template_redefine_template_of_other_script(void);
void Template_redefine_template_of_managed_script_from_unmanaged_script(void);
void Template_template_inherits_queried_component(void);
void Template_ast_to_str_after_template_updated(void);
void Template_eval_parsed_script_after_template_updated(void);
void Template_error_prop_default_value_out_of_range_int(void);
void Template_error_prop_value_out_of_range_int(void);
void Template_delete_type_of_prop(void);
void Template_change_prop_after_delete_type(void);
void Template_change_mut_after_delete_type_of_const(void);
void Template_redefine_w_other_mut_order_and_type(void);
void Template_redefine_w_other_prop_order_and_smaller_type(void);
void Template_redefine_w_other_prop_order(void);
void Template_redefine_w_other_prop_order_set_props(void);
void Template_redefine_w_other_prop_order_w_string(void);
void Template_derive_from_template_redefined_w_other_prop_order(void);
void Template_add_prop_to_template_used_by_other_template(void);
void Template_change_type_of_prop_w_struct_add_member(void);
void Template_struct_redefined_after_initializer(void);
void Template_set_pair_w_mut_component(void);
void Template_set_mut_w_value_rejected_by_on_validate(void);

// Testsuite 'Mut'
void Mut_setup(void);
void Mut_declaration(void);
void Mut_two_members(void);
void Mut_implicit_type(void);
void Mut_instance_w_default(void);
void Mut_instance_w_props_and_mut(void);
void Mut_value_in_template_body(void);
void Mut_value_w_prop_in_template_body(void);
void Mut_modified_reinstantiates(void);
void Mut_set_reinstantiates(void);
void Mut_modified_reinstantiates_only_instance(void);
void Mut_deferred_modified_reinstantiates(void);
void Mut_bulk_create(void);
void Mut_prop_update_preserves_mut(void);
void Mut_mut_component_without_template(void);
void Mut_string_default(void);
void Mut_const_from_mut(void);
void Mut_script_update_reinstantiates(void);
void Mut_not_exposed_as_prop(void);
void Mut_using(void);
void Mut_type_without_using_meta(void);
void Mut_composite(void);
void Mut_entity_pair(void);
void Mut_entity_pair_scope(void);
void Mut_pair_component_entity_target(void);
void Mut_anonymous_instance(void);
void Mut_managed_script_twice(void);
void Mut_module(void);
void Mut_multiple_templates(void);
void Mut_anonymous_children(void);
void Mut_fold_const(void);
void Mut_script_component(void);
void Mut_script_pair_component(void);
void Mut_tree_parent(void);
void Mut_child_name_from_string(void);
void Mut_value_name(void);
void Mut_const_value_name(void);
void Mut_hoist_var(void);
void Mut_nested_template(void);
void Mut_redeclare_mut_as_mut(void);
void Mut_redeclare_mut_as_const(void);
void Mut_managed_script_twice_after_low_id_exhaustion(void);
void Mut_eval_error(void);
void Mut_eval_error_w_runtime(void);
void Mut_outside_template(void);
void Mut_after_const(void);
void Mut_redeclare_prop_as_mut(void);
void Mut_redeclare_mut_as_prop(void);
void Mut_get_i32(void);
void Mut_get_string(void);
void Mut_get_string_is_owned(void);
void Mut_get_struct(void);
void Mut_get_from_script(void);
void Mut_get_not_found(void);
void Mut_get_not_a_mut_var(void);
void Mut_get_w_invalid_size(void);
void Mut_get_w_invalid_type(void);
void Mut_get_i32_as_i64(void);
void Mut_set_i32(void);
void Mut_set_string(void);
void Mut_set_string_is_copied(void);
void Mut_set_struct(void);
void Mut_set_not_found(void);
void Mut_set_not_a_mut_var(void);
void Mut_set_w_invalid_size(void);
void Mut_set_w_invalid_type(void);
void Mut_set_i32_w_i64(void);
void Mut_set_reevaluates_script(void);
void Mut_get_from_stage(void);
void Mut_get_struct_from_stage(void);
void Mut_set_from_stage(void);
void Mut_set_struct_from_stage(void);
void Mut_modified_from_stage(void);
void Mut_typed_mut_single_line(void);
void Mut_typed_mut_w_semicolon(void);
void Mut_export_mut_script_struct_update(void);
void Mut_delete_global_var_read_by_async(void);
void Mut_named_as_builtin_any_entity(void);

// Testsuite 'Error'
void Error_setup(void);
void Error_missing_separator_between_components(void);
void Error_pair_scope_isa_entity_creates_cycle(void);
void Error_unexpected_mod_token(void);
void Error_missing_separator_between_component_and_tag(void);
void Error_missing_separator_between_component_and_pair(void);
void Error_missing_separator_after_scope(void);
void Error_missing_separator_between_const(void);
void Error_long_binary_expression(void);
void Error_deeply_chained_else_if(void);
void Error_multi_line_comment_after_newline_before_newline_scope_open(void);
void Error_unterminated_multi_line_comment_after_line_comment(void);
void Error_missing_end_of_scope(void);
void Error_with_n_tags_2_levels_invalid_tag(void);
void Error_assignment_to_non_component(void);
void Error_struct_w_member_w_assignment_to_nothing(void);
void Error_struct_w_member_w_assignment_to_empty_scope(void);
void Error_invalid_nested_assignment(void);
void Error_invalid_partial_pair_assignment(void);
void Error_empty_assignment(void);
void Error_empty_assignment_before_end_of_scope(void);
void Error_invalid_oneof(void);
void Error_unterminated_multiline_string(void);
void Error_unterminated_string_ending_with_backslash(void);
void Error_invalid_assign_multiline_string(void);
void Error_const_var_redeclare(void);
void Error_typed_const_w_composite_type_invalid_assignment(void);
void Error_unterminated_multi_line_comment_in_value(void);
void Error_pair_w_rel_var_invalid_type(void);
void Error_pair_w_tgt_var_invalid_type(void);
void Error_with_value_not_a_component(void);
void Error_component_in_with_scope(void);
void Error_component_in_with_scope_nested(void);
void Error_assign_after_with_in_scope(void);
void Error_not_an_array_component(void);
void Error_array_component_w_curly_brackets(void);
void Error_unknown_identifier(void);
void Error_unknown_identifier_for_int_field(void);
void Error_tag_not_found(void);
void Error_component_not_found(void);
void Error_pair_first_not_found(void);
void Error_pair_second_not_found(void);
void Error_kind_not_found(void);
void Error_base_not_found(void);
void Error_entity_w_anonymous_tag(void);
void Error_member_expr_without_value_end_of_scope(void);
void Error_member_expr_without_value_comma(void);
void Error_member_expr_without_value_newline(void);
void Error_2_member_expr_without_value(void);
void Error_expr_junk_after_number(void);
void Error_expr_junk_after_unary_minus(void);
void Error_expr_comma_after_nothing(void);
void Error_expr_digit_with_two_dots(void);
void Error_template_empty(void);
void Error_template_unresolved_tag(void);
void Error_template_unresolved_component(void);
void Error_template_unresolved_pair_relationship(void);
void Error_template_unresolved_pair_target(void);
void Error_template_unresolved_with_tag(void);
void Error_template_unresolved_with_pair_relationship(void);
void Error_template_unresolved_with_pair_target(void);
void Error_template_unresolved_tag_in_child(void);
void Error_template_prop_no_type(void);
void Error_template_w_composite_prop_invalid_assignment(void);
void Error_template_redeclare_prop_as_const(void);
void Error_template_redeclare_prop_as_prop(void);
void Error_template_redeclare_const_as_const(void);
void Error_template_w_invalid_var_in_expr(void);
void Error_run_template_after_error(void);
void Error_update_template_after_error(void);
void Error_template_in_template(void);
void Error_unterminated_binary(void);
void Error_tag_in_with_scope(void);
void Error_tag_in_with_scope_2(void);
void Error_pair_tag_in_with_scope_2(void);
void Error_component_in_with_scope(void);
void Error_component_in_with_scope_2(void);
void Error_component_in_with_scope_3(void);
void Error_component_in_with_scope_4(void);
void Error_component_in_with_scope_5(void);
void Error_component_in_with_scope_nested(void);
void Error_component_in_with_scope_after_entity(void);
void Error_component_in_with_in_template(void);
void Error_reload_script_w_component_w_error(void);
void Error_reload_script_w_component_w_error_again(void);
void Error_initializer_w_int_to_struct(void);
void Error_script_initializer_w_int_to_struct(void);
void Error_capture_error(void);
void Error_invalid_hex_number_prefix(void);
void Error_invalid_binary_number_prefix(void);
void Error_unterminated_multiline_string_capture_error(void);
void Error_invalid_char_literal_two_chars(void);
void Error_const_w_old_typed_syntax(void);
void Error_struct_member_negative_count(void);
void Error_struct_member_huge_count(void);
void Error_struct_member_wo_name(void);
void Error_enum_constant_w_invalid_expr(void);
void Error_const_w_old_untyped_syntax(void);
void Error_assign_component_to_entity_syntax(void);
void Error_typed_const_w_await(void);
void Error_match_operator_without_equals_capture_error(void);
void Error_eval_root_var_component_capture_error(void);
void Error_string_tag_with_gt_capture_error(void);
void Error_unresolved_component_error_w_script_run(void);
void Error_unresolved_component_error_w_script_init(void);
void Error_unresolved_component_error_w_script_init_existing(void);
void Error_unresolved_component_error_w_script_eval(void);
void Error_unresolved_component_error_w_script_eval_multiple_times(void);
void Error_annotation_without_newline(void);
void Error_annotation_at_end_of_script(void);
void Error_annotation_without_entity(void);
void Error_annotation_to_unresolved_identifier(void);
void Error_annotation_to_unresolved_identifier_managed_parse_twice(void);
void Error_annotation_to_unresolved_identifier_managed_parse_twice_2(void);
void Error_annotation_to_tag(void);
void Error_parse_error_logged(void);
void Error_eval_error_logged(void);
void Error_on_set_error_logged(void);
void Error_template_unresolved_var_in_entity_name(void);
void Error_parse_error_line_column(void);
void Error_parse_error_first_line_column(void);
void Error_eval_error_line_column(void);
void Error_eval_error_line_column_after_blank_lines(void);
void Error_eval_error_line_column_after_multiline_string(void);
void Error_interpolated_expr_error_line_column(void);
void Error_interpolated_var_error_line_column(void);
void Error_interpolated_parse_error_line_column(void);
void Error_template_eval_error_line_column(void);
void Error_expr_error_line_column(void);
void Error_division_by_zero_error_line(void);
void Error_division_by_zero_error_in_template_from_other_script(void);
void Error_division_by_zero_error_in_nested_include(void);
void Error_const_redeclaration_error_line(void);
void Error_function_unresolved_const_type_error_line(void);
void Error_function_duplicate_param_error_line(void);
void Error_function_unresolved_param_type_error_line(void);
void Error_function_unresolved_return_type_error_line(void);
void Error_multiple_unresolved_refs(void);
void Error_multiple_unresolved_refs_w_unresolved_const_type(void);
void Error_unresolved_component_ref(void);
void Error_no_unresolved_component_ref_when_component_exists(void);
void Error_multiple_unresolved_component_refs(void);
void Error_unresolved_component_ref_w_unresolved_component(void);
void Error_unresolved_component_ref_w_unresolved_entity(void);
void Error_unresolved_component_ref_w_unresolved_entity_and_component(void);
void Error_no_error_line_column(void);
void Error_script_parse_line_column(void);
void Error_script_eval_line_column(void);
void Error_using_in_scope(void);
void Error_using_after_other_stmt(void);
void Error_using_script_defined_entity(void);
void Error_using_wildcard_script_defined_entity(void);
void Error_module_after_other_stmt(void);
void Error_module_in_scope(void);
void Error_module_after_using(void);
void Error_include_after_using(void);
void Error_include_after_other_stmt(void);
void Error_using_unresolved_path(void);
void Error_entity_path_w_scope(void);
void Error_entity_path_w_kind_w_scope(void);
void Error_entity_path_w_scope_on_newline(void);
void Error_entity_path_w_inherit_w_scope(void);
void Error_entity_path_w_kind(void);
void Error_entity_path_w_inherit(void);
void Error_entity_path_w_comma(void);
void Error_entity_path_after_comma(void);
void Error_entity_path_w_string_name(void);
void Error_entity_comma_list(void);
void Error_entity_comma_list_in_scope(void);
void Error_entity_comma_list_w_trailing_comma(void);
void Error_oneof_pair_target_shadowed_by_script_entity(void);
void Error_any_as_pair_first(void);
void Error_any_as_pair_second(void);
void Error_any_as_pair_first_from_template_prop(void);
void Error_any_as_tag_from_template_prop(void);
void Error_any_as_with_tag_from_template_prop(void);
void Error_any_from_interpolated_pair_first(void);
void Error_zero_entity_var_as_pair_second(void);
void Error_zero_entity_var_as_pair_first_from_template_prop(void);
void Error_zero_entity_var_as_with_tag_from_template_prop(void);
void Error_unresolved_interpolated_pair_first(void);
void Error_any_from_interpolated_pair_component(void);
void Error_runtime_any_as_with_tag_from_template_prop(void);
void Error_runtime_any_as_with_component_from_template_prop(void);
void Error_runtime_any_as_pair_scope_target(void);
void Error_has_question_space_bracket(void);
void Error_has_unresolved_component(void);
void Error_has_unresolved_pair_first(void);
void Error_has_unresolved_pair_second(void);
void Error_has_on_non_entity_type(void);
void Error_has_unterminated(void);
void Error_has_pair_missing_paren_close(void);
void Error_has_pair_missing_second(void);
void Error_script_update_failure_is_reported(void);
void Error_script_init_eval_error_sets_error(void);
void Error_script_init_parse_error_sets_error(void);
void Error_script_init_from_missing_file_returns_0(void);
void Error_script_update_clears_error(void);
void Error_script_init_success_has_no_error(void);
void Error_script_declares_entity_named_after_script(void);
void Error_if_component_presence_check_on_non_singleton(void);
void Error_this_at_plain_scope_kills_file(void);
void Error_doc_detail_not_readable_from_script(void);
void Error_script_declares_entity_named_after_script_w_child(void);
void Error_component_ref_via_var_entity_zero(void);
void Error_component_ref_via_var_entity_deleted(void);
void Error_failing_script_does_not_delete_shared_module(void);
void Error_failing_script_update_does_not_delete_shared_module(void);
void Error_deleted_script_does_not_delete_shared_module(void);
void Error_failing_script_does_not_delete_shared_scope(void);
void Error_parse_error_in_large_script_reports_position(void);
void Error_function_w_too_many_params(void);
void Error_struct_member_count_size_overflow(void);
void Error_member_of_tag_component_in_function(void);
void Error_collection_literal_for_struct_type_reports_type_name(void);
void Error_template_instantiated_on_own_entity_as_kind(void);
void Error_template_instantiated_on_own_entity_as_bare_kind(void);
void Error_unary_not_on_struct_value(void);
void Error_binary_left_operand_struct_vs_entity(void);
void Error_binary_right_operand_struct_vs_entity(void);
void Error_collection_literal_enum_element_vs_entity(void);
void Error_function_argument_struct_value(void);
void Error_match_case_enum_vs_entity(void);
void Error_match_case_value_struct_vs_entity(void);
void Error_range_from_struct_value(void);
void Error_range_to_struct_value(void);
void Error_component_member_on_missing_entity(void);
void Error_component_on_missing_entity(void);
void Error_component_member_on_entity_without_component(void);
void Error_component_member_on_var_w_missing_entity(void);
void Error_component_member_on_missing_entity_in_template(void);
void Error_typed_var_expected_newline_message(void);
void Error_missing_comma_between_named_members(void);
void Error_missing_comma_between_positional_members(void);
void Error_missing_comma_between_entity_members(void);
void Error_missing_comma_in_typed_var(void);
void Error_missing_comma_in_typed_var_wo_braces(void);
void Error_missing_comma_after_typed_scalar_var(void);
void Error_missing_comma_in_vector(void);
void Error_missing_comma_in_template_args(void);
void Error_missing_comma_in_struct_definition(void);
void Error_missing_comma_in_enum_definition(void);
void Error_unterminated_string_after_if_reported_once(void);
void Error_nested_index_exceeds_max_depth(void);
void Error_match_missing_scope_open_no_leak(void);
void Error_new_non_entity_stmt_no_leak(void);
void Error_new_in_component_value_error_column(void);
void Error_nested_script_error_line(void);
void Error_nested_script_error_line_w_using(void);
void Error_nested_script_eval_error_line(void);
void Error_unsigned_literal_out_of_range(void);
void Error_signed_literal_out_of_range(void);
void Error_unary_minus_string(void);
void Error_prop_any_template_non_template_value(void);
void Error_number_literal_w_suffix(void);
void Error_pair_scope_unresolved_first(void);
void Error_pair_scope_unresolved_second(void);
void Error_compare_vector_types(void);
void Error_divide_strings(void);
void Error_invalid_char_escape(void);
void Error_call_literal(void);
void Error_fn_body_scope_too_deep(void);
void Error_nested_script_too_deep(void);
void Error_expr_freed_on_parse_error(void);
void Error_nested_script_w_escaped_using(void);
void Error_script_init_w_wildcard_entity(void);
void Error_script_init_w_any_entity(void);
void Error_entity_name_entity_var(void);
void Error_entity_name_string_var(void);
void Error_entity_name_var_w_kind(void);
void Error_entity_name_var_w_base(void);
void Error_set_script_component(void);
void Error_parse_error_on_other_thread_not_captured(void);
void Error_interpolated_string_w_script_expr(void);
void Error_serialize_ast_initializer_var_not_member(void);

// Testsuite 'Format'
void Format_setup(void);
void Format_precision_f32_literal(void);
void Format_precision_f32_variable(void);
void Format_precision_f32_expression(void);
void Format_precision_f64_literal(void);
void Format_precision_f64_variable(void);
void Format_precision_f64_expression(void);
void Format_min_width_f32_literal(void);
void Format_min_width_f32_variable(void);
void Format_min_width_f32_expression(void);
void Format_min_width_f64_literal(void);
void Format_min_width_f64_variable(void);
void Format_min_width_f64_expression(void);
void Format_align_left_f32_literal(void);
void Format_align_left_f32_variable(void);
void Format_align_left_f32_expression(void);
void Format_align_left_f64_literal(void);
void Format_align_left_f64_variable(void);
void Format_align_left_f64_expression(void);
void Format_align_center_f32_literal(void);
void Format_align_center_f32_variable(void);
void Format_align_center_f32_expression(void);
void Format_align_center_f64_literal(void);
void Format_align_center_f64_variable(void);
void Format_align_center_f64_expression(void);
void Format_align_right_f32_literal(void);
void Format_align_right_f32_variable(void);
void Format_align_right_f32_expression(void);
void Format_align_right_f64_literal(void);
void Format_align_right_f64_variable(void);
void Format_align_right_f64_expression(void);
void Format_fill_left_f32_literal(void);
void Format_fill_left_f32_variable(void);
void Format_fill_left_f32_expression(void);
void Format_fill_left_f64_literal(void);
void Format_fill_left_f64_variable(void);
void Format_fill_left_f64_expression(void);
void Format_fill_center_f32_literal(void);
void Format_fill_center_f32_variable(void);
void Format_fill_center_f32_expression(void);
void Format_fill_center_f64_literal(void);
void Format_fill_center_f64_variable(void);
void Format_fill_center_f64_expression(void);
void Format_fill_right_f32_literal(void);
void Format_fill_right_f32_variable(void);
void Format_fill_right_f32_expression(void);
void Format_fill_right_f64_literal(void);
void Format_fill_right_f64_variable(void);
void Format_fill_right_f64_expression(void);
void Format_leading_zeros_f32_literal(void);
void Format_leading_zeros_f32_variable(void);
void Format_leading_zeros_f32_expression(void);
void Format_leading_zeros_f64_literal(void);
void Format_leading_zeros_f64_variable(void);
void Format_leading_zeros_f64_expression(void);
void Format_always_sign_f32_literal(void);
void Format_always_sign_f32_variable(void);
void Format_always_sign_f32_expression(void);
void Format_always_sign_f64_literal(void);
void Format_always_sign_f64_variable(void);
void Format_always_sign_f64_expression(void);
void Format_scientific_lower_f32_literal(void);
void Format_scientific_lower_f32_variable(void);
void Format_scientific_lower_f32_expression(void);
void Format_scientific_lower_f64_literal(void);
void Format_scientific_lower_f64_variable(void);
void Format_scientific_lower_f64_expression(void);
void Format_scientific_upper_f32_literal(void);
void Format_scientific_upper_f32_variable(void);
void Format_scientific_upper_f32_expression(void);
void Format_scientific_upper_f64_literal(void);
void Format_scientific_upper_f64_variable(void);
void Format_scientific_upper_f64_expression(void);
void Format_literal_value_precision(void);
void Format_literal_value_min_width(void);
void Format_literal_value_align_left(void);
void Format_literal_value_align_center(void);
void Format_literal_value_align_right(void);
void Format_literal_value_fill_left(void);
void Format_literal_value_fill_center(void);
void Format_literal_value_fill_right(void);
void Format_literal_value_leading_zeros(void);
void Format_literal_value_always_sign(void);
void Format_literal_value_scientific_lower(void);
void Format_literal_value_scientific_upper(void);
void Format_literal_value_combined_width_precision(void);
void Format_fold_literal(void);
void Format_fold_const_expression(void);
void Format_dont_fold_dynamic_expression(void);
void Format_reproducer_precision_variable_ending_in_e(void);
void Format_reproducer_width_variable_named_e(void);
void Format_boundary_precision_zero_f32_literal(void);
void Format_boundary_precision_zero_f32_variable(void);
void Format_boundary_precision_zero_f32_expression(void);
void Format_boundary_precision_zero_f64_literal(void);
void Format_boundary_precision_zero_f64_variable(void);
void Format_boundary_precision_zero_f64_expression(void);
void Format_boundary_precision_negative_f32_literal(void);
void Format_boundary_precision_negative_f32_variable(void);
void Format_boundary_precision_negative_f32_expression(void);
void Format_boundary_precision_negative_f64_literal(void);
void Format_boundary_precision_negative_f64_variable(void);
void Format_boundary_precision_negative_f64_expression(void);
void Format_boundary_precision_large_f32_literal(void);
void Format_boundary_precision_large_f32_variable(void);
void Format_boundary_precision_large_f32_expression(void);
void Format_boundary_precision_large_f64_literal(void);
void Format_boundary_precision_large_f64_variable(void);
void Format_boundary_precision_large_f64_expression(void);
void Format_boundary_width_zero_f32_literal(void);
void Format_boundary_width_zero_f32_variable(void);
void Format_boundary_width_zero_f32_expression(void);
void Format_boundary_width_zero_f64_literal(void);
void Format_boundary_width_zero_f64_variable(void);
void Format_boundary_width_zero_f64_expression(void);
void Format_boundary_width_negative_f32_literal(void);
void Format_boundary_width_negative_f32_variable(void);
void Format_boundary_width_negative_f32_expression(void);
void Format_boundary_width_negative_f64_literal(void);
void Format_boundary_width_negative_f64_variable(void);
void Format_boundary_width_negative_f64_expression(void);
void Format_boundary_width_large_f32_literal(void);
void Format_boundary_width_large_f32_variable(void);
void Format_boundary_width_large_f32_expression(void);
void Format_boundary_width_large_f64_literal(void);
void Format_boundary_width_large_f64_variable(void);
void Format_boundary_width_large_f64_expression(void);
void Format_boundary_precision_zero_literal_value(void);
void Format_boundary_precision_negative_literal_value(void);
void Format_boundary_precision_large_literal_value(void);
void Format_boundary_width_zero_literal_value(void);
void Format_boundary_width_negative_literal_value(void);
void Format_boundary_width_large_literal_value(void);
void Format_boundary_precision_max_literal_value(void);
void Format_boundary_width_max_literal_value(void);
void Format_component_member_expression_value_precision(void);
void Format_component_member_ratio_value_precision(void);
void Format_leading_zeros_i32_variable(void);
void Format_min_width_i32_variable(void);
void Format_min_width_i64_variable(void);
void Format_min_width_u32_variable(void);
void Format_align_left_string_variable(void);
void Format_align_left_string_member(void);
void Format_min_width_i32_component_member(void);
void Format_precision_i32_variable_fails(void);
void Format_scientific_i32_variable_fails(void);
void Format_always_sign_i32_variable(void);
void Format_min_width_bool_variable(void);
void Format_min_width_char_variable(void);

// Testsuite 'Expr'
void Expr_setup(void);
void Expr_count_w_arguments(void);
void Expr_count_non_collection(void);
void Expr_count_array(void);
void Expr_count_inline_array(void);
void Expr_count_vector_empty(void);
void Expr_count_vector(void);
void Expr_count_collection_literal(void);
void Expr_count_map_empty(void);
void Expr_count_map(void);
void Expr_add_2_int_literals(void);
void Expr_add_2_int_literals_twice(void);
void Expr_sub_2_int_literals(void);
void Expr_mul_2_int_literals(void);
void Expr_div_2_int_literals(void);
void Expr_add_3_int_literals(void);
void Expr_add_3_int_literals_dec_hex_bin(void);
void Expr_add_3_int_literals_twice(void);
void Expr_sub_3_int_literals(void);
void Expr_mul_3_int_literals(void);
void Expr_div_3_int_literals(void);
void Expr_mod_2_int_literals(void);
void Expr_mod_2_flt_literals(void);
void Expr_mod_flt_by_int_literal(void);
void Expr_mod_int_by_flt_literal(void);
void Expr_mod_negative_flt(void);
void Expr_mod_f32_var(void);
void Expr_mod_flt_by_0_var(void);
void Expr_mod_flt_component_member(void);
void Expr_add_no_space(void);
void Expr_sub_no_space(void);
void Expr_div_no_space(void);
void Expr_mul_no_space(void);
void Expr_add_no_space_var(void);
void Expr_sub_no_space_var(void);
void Expr_div_no_space_var(void);
void Expr_mul_no_space_var(void);
void Expr_add_no_space_var_reverse(void);
void Expr_sub_no_space_var_reverse(void);
void Expr_sub_space_before_operator(void);
void Expr_sub_space_before_operator_var(void);
void Expr_div_no_space_var_reverse(void);
void Expr_mul_no_space_var_reverse(void);
void Expr_div_by_0(void);
void Expr_div_by_0_var(void);
void Expr_mod_by_0(void);
void Expr_mod_by_0_var(void);
void Expr_int_to_bool(void);
void Expr_bool_to_int(void);
void Expr_bool_to_uint(void);
void Expr_bool_to_entity(void);
void Expr_float_to_entity(void);
void Expr_char(void);
void Expr_char_to_int(void);
void Expr_add_mul_3_int_literals(void);
void Expr_sub_mul_3_int_literals(void);
void Expr_div_mul_3_int_literals(void);
void Expr_add_div_3_int_literals(void);
void Expr_sub_div_3_int_literals(void);
void Expr_mul_div_3_int_literals(void);
void Expr_mul_add_mul_add_int_literals(void);
void Expr_mul_sub_mul_sub_int_literals(void);
void Expr_mul_div_mul_div_int_literals(void);
void Expr_div_add_div_add_int_literals(void);
void Expr_div_sub_div_sub_int_literals(void);
void Expr_div_sub_div_mul_int_literals(void);
void Expr_div_mul_div_mul_int_literals(void);
void Expr_add_2_flt_literals(void);
void Expr_sub_2_flt_literals(void);
void Expr_mul_2_flt_literals(void);
void Expr_div_2_flt_literals(void);
void Expr_add_2_int_neg_literals(void);
void Expr_sub_2_int_neg_literals(void);
void Expr_mul_2_int_neg_literals(void);
void Expr_div_2_int_neg_literals(void);
void Expr_mul_lparen_add_add_rparen_int_literals(void);
void Expr_mul_lparen_add_add_add_rparen_int_literals(void);
void Expr_mul_lparen_add_add_rparen_add_int_literals(void);
void Expr_lparen_add_add_rparen_mul_int_literals(void);
void Expr_lparen_add_add_add_rparen_mul_int_literals(void);
void Expr_double_paren_add_add(void);
void Expr_double_paren_literal(void);
void Expr_lparen_add_add_rparen_mul_lparen_add_add_rparen(void);
void Expr_float_result_add_2_int_literals(void);
void Expr_struct_result_implicit_members(void);
void Expr_struct_result_explicit_members(void);
void Expr_struct_result_explicit_members_reverse(void);
void Expr_struct_result_nested_implicit_members(void);
void Expr_struct_result_nested_explicit_members(void);
void Expr_struct_result_nested_explicit_members_reverse(void);
void Expr_struct_result_nested_explicit_dotmembers(void);
void Expr_struct_result_add_2_int_literals(void);
void Expr_struct_result_add_2_2_fields_int_literals(void);
void Expr_struct_result_add_3_int_literals(void);
void Expr_struct_result_lparen_int_rparen(void);
void Expr_add_to_var(void);
void Expr_add_var_to(void);
void Expr_var_member(void);
void Expr_var_member_member(void);
void Expr_var_member_w_dtor_member(void);
void Expr_var_element(void);
void Expr_var_element_out_of_range(void);
void Expr_element_on_non_collection(void);
void Expr_var_element_w_var_index(void);
void Expr_var_element_w_i64_var_index(void);
void Expr_var_member_element_w_var_member_index(void);
void Expr_var_vector_member_element_w_var_member_index(void);
void Expr_var_element_element(void);
void Expr_var_member_element(void);
void Expr_var_member_element_inline(void);
void Expr_var_element_member(void);
void Expr_var_element_map_i64_i32(void);
void Expr_var_element_map_entity_i32(void);
void Expr_var_element_map_enum_i32(void);
void Expr_var_element_map_bitmask_i32(void);
void Expr_var_element_map_expr_key(void);
void Expr_var_element_map_struct(void);
void Expr_var_element_map_struct_member(void);
void Expr_var_element_map_missing_key(void);
void Expr_bool_cond_and_bool(void);
void Expr_bool_cond_or_bool(void);
void Expr_int_cond_and_int(void);
void Expr_int_cond_or_int(void);
void Expr_bool_cond_and_int(void);
void Expr_int_cond_and_bool(void);
void Expr_bool_cond_or_int(void);
void Expr_int_cond_or_bool(void);
void Expr_cond_and_short_circuit(void);
void Expr_cond_or_short_circuit(void);
void Expr_cond_chained_short_circuit(void);
void Expr_cond_no_short_circuit_error(void);
void Expr_cond_eq_bool(void);
void Expr_cond_eq_int(void);
void Expr_cond_eq_enum(void);
void Expr_cond_eq_enum_literal(void);
void Expr_cond_eq_string(void);
void Expr_cond_eq_entity(void);
void Expr_cond_neq_bool(void);
void Expr_cond_neq_int(void);
void Expr_cond_neq_enum(void);
void Expr_cond_neq_enum_literal(void);
void Expr_cond_neq_string(void);
void Expr_cond_neq_entity(void);
void Expr_cond_eq_bool_int(void);
void Expr_cond_eq_int_flt(void);
void Expr_cond_eq_flt(void);
void Expr_cond_eq_cond_and(void);
void Expr_cond_eq_cond_or(void);
void Expr_cond_gt_bool(void);
void Expr_cond_gt_int(void);
void Expr_cond_gt_flt(void);
void Expr_cond_gt_enum(void);
void Expr_cond_gt_enum_literal(void);
void Expr_cond_gteq_bool(void);
void Expr_cond_gteq_int(void);
void Expr_cond_gteq_flt(void);
void Expr_cond_gteq_enum(void);
void Expr_cond_gteq_enum_literal(void);
void Expr_cond_lt_bool(void);
void Expr_cond_lt_int(void);
void Expr_cond_lt_flt(void);
void Expr_cond_lt_enum(void);
void Expr_cond_lt_enum_literal(void);
void Expr_cond_lteq_bool(void);
void Expr_cond_lteq_int(void);
void Expr_cond_lteq_flt(void);
void Expr_cond_lteq_enum(void);
void Expr_cond_lteq_enum_literal(void);
void Expr_cond_gt_entity(void);
void Expr_cond_gt_string(void);
void Expr_cond_gt_large_uint_bool(void);
void Expr_min_lparen_int_rparen(void);
void Expr_min_lparen_int_add_int_rparen(void);
void Expr_min_number_hex(void);
void Expr_min_number_bin(void);
void Expr_number_hex_w_fraction(void);
void Expr_number_bin_w_fraction(void);
void Expr_min_var(void);
void Expr_min_lparen_int_rparen_to_i64(void);
void Expr_min_lparen_int_rparen_to_i32(void);
void Expr_min_var_add(void);
void Expr_min_var_sub(void);
void Expr_min_var_mul(void);
void Expr_min_var_div(void);
void Expr_struct_w_min_var(void);
void Expr_struct_w_min_lparen_int_rparen(void);
void Expr_struct_w_min_lparen_var_rparen(void);
void Expr_not_bool(void);
void Expr_not_int(void);
void Expr_not_paren_int(void);
void Expr_not_paren_expr(void);
void Expr_not_var(void);
void Expr_shift_left_int(void);
void Expr_shift_right_int(void);
void Expr_shift_left_int_add_int(void);
void Expr_shift_left_int_mul_int(void);
void Expr_add_int_shift_left_int(void);
void Expr_mul_int_shift_left_int(void);
void Expr_add_int_shift_left_int_add_int(void);
void Expr_mul_int_shift_left_int_mul_int(void);
void Expr_entity_expr(void);
void Expr_entity_0_expr(void);
void Expr_entity_path_expr(void);
void Expr_root_lookup_func(void);
void Expr_root_lookup_func_not_found(void);
void Expr_root_lookup_func_w_entity_arg(void);
void Expr_entity_lookup_func(void);
void Expr_entity_lookup_func_w_path(void);
void Expr_entity_lookup_func_not_found(void);
void Expr_entity_lookup_func_w_entity_arg(void);
void Expr_entity_parent_func(void);
void Expr_entity_target_func(void);
void Expr_entity_target_func_no_target(void);
void Expr_entity_target_func_childof(void);
void Expr_entity_name_func(void);
void Expr_entity_has_func(void);
void Expr_entity_has_func_w_pair(void);
void Expr_entity_has_func_w_pair_pair_invalid(void);
void Expr_entity_doc_name_func(void);
void Expr_entity_doc_uuid_func(void);
void Expr_entity_doc_brief_func(void);
void Expr_entity_doc_detail_func(void);
void Expr_entity_doc_link_func(void);
void Expr_entity_doc_color_func(void);
void Expr_entity_path_func(void);
void Expr_entity_chain_func(void);
void Expr_var_parent_func(void);
void Expr_var_name_func(void);
void Expr_var_doc_name_func(void);
void Expr_var_chain_func(void);
void Expr_root_func_void_return(void);
void Expr_root_func(void);
void Expr_scoped_func(void);
void Expr_root_func_w_1_arg(void);
void Expr_root_func_w_1_arg_expr(void);
void Expr_root_func_w_2_args(void);
void Expr_root_func_w_enum_arg(void);
void Expr_root_func_w_struct_arg(void);
void Expr_root_func_w_array_arg(void);
void Expr_root_func_mismatching_args(void);
void Expr_method_w_1_arg(void);
void Expr_vector_func_sum_w_int_literal(void);
void Expr_vector_func_sum_w_float_literal(void);
void Expr_vector_func_sum_w_i32(void);
void Expr_vector_func_sum_w_i64(void);
void Expr_vector_func_sum_w_int_literal_no_int_callback(void);
void Expr_vector_func_sum_w_i32_no_int_callback(void);
void Expr_vector_func_sum_w_i64_no_int_callback(void);
void Expr_vector_func_sum_w_struct(void);
void Expr_vector_func_sum_w_array(void);
void Expr_vector_func_sum_w_vector(void);
void Expr_vector_func_add_w_int_literal(void);
void Expr_vector_func_add_w_float_literal(void);
void Expr_vector_func_add_w_i32(void);
void Expr_vector_func_add_w_i64(void);
void Expr_vector_func_add_w_i32_w_literal(void);
void Expr_vector_func_add_w_i64_w_literal(void);
void Expr_vector_func_add_w_f32_w_literal(void);
void Expr_vector_func_add_w_f64_w_literal(void);
void Expr_vector_func_add_w_struct(void);
void Expr_vector_func_add_w_vector(void);
void Expr_vector_func_add_w_vector_different_lengths(void);
void Expr_vector_add_struct_int_literal(void);
void Expr_vector_add_struct_float_literal(void);
void Expr_vector_add_struct_i32(void);
void Expr_vector_add_struct_i64(void);
void Expr_vector_add_struct_f32(void);
void Expr_vector_add_struct_f64(void);
void Expr_vector_add_struct_struct(void);
void Expr_vector_add_struct_struct_const_vars(void);
void Expr_vector_shift_struct_int(void);
void Expr_vector_add_struct_incompatible_struct(void);
void Expr_interpolate_string_w_i32_var(void);
void Expr_interpolate_string_w_f32_struct_var(void);
void Expr_interpolate_string_w_string_var(void);
void Expr_interpolate_string_w_null_string_var(void);
void Expr_interpolate_string_w_null_string_member(void);
void Expr_interpolate_string_w_entity_var(void);
void Expr_interpolate_string_w_id_var(void);
void Expr_interpolate_string_w_var_not_found(void);
void Expr_interpolate_string_w_entity_var_0(void);
void Expr_interpolate_string_w_var_special_chars(void);
void Expr_interpolate_string_w_var_before_after_text(void);
void Expr_interpolate_string_w_curly_brackets_var(void);
void Expr_interpolate_string_w_curly_brackets_expr(void);
void Expr_interpolate_string_w_curly_brackets_expr_w_var(void);
void Expr_interpolate_string_w_curly_brackets_expr_w_composite_var(void);
void Expr_interpolate_string_w_escape_var_operator(void);
void Expr_interpolate_string_w_escape_curly_brackets(void);
void Expr_interpolate_string_w_escape_var_operator_and_var(void);
void Expr_interpolate_string_w_escape_curly_brackets_and_expr(void);
void Expr_interpolate_string_w_escape_sequence_and_expr(void);
void Expr_interpolate_string_w_escaped_backslash_and_expr(void);
void Expr_interpolate_string_w_func(void);
void Expr_interpolate_string_w_func_chain(void);
void Expr_interpolate_string_w_var_followed_by_curly_var(void);
void Expr_interpolate_string_w_adjacent_curly_vars(void);
void Expr_interpolate_string_w_adjacent_curly_exprs(void);
void Expr_interpolate_string_w_adjacent_curly_vars_w_trailing_text(void);
void Expr_interpolate_string_w_string_parts(void);
void Expr_interpolate_string_w_part_boundary_special_chars(void);
void Expr_interpolate_string_w_300_expressions(void);
void Expr_interpolate_in_expr_var_name(void);
void Expr_interpolate_in_expr_var_name_w_pre(void);
void Expr_interpolate_in_expr_var_name_w_post(void);
void Expr_interpolate_in_expr_var_name_w_pre_post(void);
void Expr_interpolate_in_expr_var_name_bool(void);
void Expr_interpolate_in_expr_var_name_char(void);
void Expr_interpolate_in_expr_var_name_i32(void);
void Expr_interpolate_in_expr_var_name_u32(void);
void Expr_interpolate_in_expr_var_name_f32(void);
void Expr_interpolate_in_expr_var_name_entity(void);
void Expr_interpolate_in_expr_w_curly_brackets(void);
void Expr_interpolate_in_expr_w_curly_brackets_w_var(void);
void Expr_iter_to_vars_no_data(void);
void Expr_iter_to_vars_1_comp(void);
void Expr_iter_to_vars_2_comps(void);
void Expr_iter_to_vars_1_comp_1_tag(void);
void Expr_iter_to_vars_w_1_query_var(void);
void Expr_iter_to_vars_w_2_query_vars(void);
void Expr_component_expr(void);
void Expr_component_member_expr(void);
void Expr_component_elem_expr(void);
void Expr_component_expr_string(void);
void Expr_component_expr_pair(void);
void Expr_null_string_var_eq_neq(void);
void Expr_null_string_member_eq_neq(void);
void Expr_null_string_eq_matches_type_hooks(void);
void Expr_null_string_member_eq_matches_type_hooks(void);
void Expr_component_member_expr_string(void);
void Expr_component_elem_expr_string(void);
void Expr_component_inline_elem_expr_string(void);
void Expr_component_member_inline_elem_member_expr(void);
void Expr_component_member_inline_elem_member_expr_string(void);
void Expr_component_member_inline_elem_member_elem_member_expr(void);
void Expr_var_member_inline_elem_member_expr(void);
void Expr_component_expr_in_object(void);
void Expr_component_member_expr_in_object(void);
void Expr_var_expr(void);
void Expr_var_member_expr(void);
void Expr_var_elem_expr(void);
void Expr_var_expr_string(void);
void Expr_var_member_expr_string(void);
void Expr_var_elem_expr_string(void);
void Expr_var_inline_elem_expr_string(void);
void Expr_var_expr_no_desc(void);
void Expr_var_expr_desc_w_no_vars(void);
void Expr_parse_eval(void);
void Expr_parse_eval_multiple_times(void);
void Expr_parse_error(void);
void Expr_parse_eval_error(void);
void Expr_remainder_after_number(void);
void Expr_remainder_after_string(void);
void Expr_remainder_after_unary(void);
void Expr_remainder_after_binary(void);
void Expr_remainder_after_parens(void);
void Expr_remainder_after_initializer(void);
void Expr_remainder_after_collection_initializer(void);
void Expr_remainder_after_initializer_w_newlines(void);
void Expr_remainder_after_initializer_w_crlf(void);
void Expr_remainder_after_initializer_before_parens(void);
void Expr_space_at_start(void);
void Expr_newline_at_start(void);
void Expr_crlf_at_start(void);
void Expr_global_const_var(void);
void Expr_global_mut_var(void);
void Expr_scoped_global_const_var(void);
void Expr_scoped_global_mut_var(void);
void Expr_escape_newline(void);
void Expr_match_i32_1_i_case(void);
void Expr_match_i32_2_i_cases(void);
void Expr_match_i32_2_i_f_cases(void);
void Expr_match_i32_2_f_i_cases(void);
void Expr_match_i32_3_i_cases(void);
void Expr_match_i32_3_i_i_f_cases(void);
void Expr_match_i32_3_i_f_i_cases(void);
void Expr_match_i32_3_f_i_i_cases(void);
void Expr_match_i32_1_struct_case(void);
void Expr_match_i32_2_struct_cases(void);
void Expr_match_i32_3_struct_cases(void);
void Expr_match_i32_empty_struct_cases(void);
void Expr_match_i32_struct_cases_unknown_type(void);
void Expr_match_i32_1_collection_case(void);
void Expr_match_i32_1_collection_case_crlf(void);
void Expr_match_i32_2_collection_cases(void);
void Expr_match_i32_3_collection_cases(void);
void Expr_match_i32_empty_collection_case(void);
void Expr_match_i32_collection_case_unknown_type(void);
void Expr_match_i32_struct_invalid_case_type(void);
void Expr_match_i32_collection_invalid_case_type(void);
void Expr_match_i32_string(void);
void Expr_match_enum_string(void);
void Expr_match_string_i(void);
void Expr_match_w_any(void);
void Expr_match_w_any_not_last(void);
void Expr_match_w_any_first(void);
void Expr_match_w_any_mismatching_type(void);
void Expr_match_i_w_any_f(void);
void Expr_match_case_expr_runtime_error(void);
void Expr_match_f64_i_cases(void);
void Expr_match_f32_i_cases(void);
void Expr_match_f64_i_cases_no_match(void);
void Expr_match_f64_literal_i_cases(void);
void Expr_identifier_as_var(void);
void Expr_member_w_identifier_as_var(void);
void Expr_member_w_identifier_as_var_and_entity(void);
void Expr_nested_member_w_identifier_as_var_and_entity(void);
void Expr_identifier_as_const_var(void);
void Expr_identifier_as_mut_var(void);
void Expr_expr_w_identifier_as_var(void);
void Expr_initializer_w_identifier_as_var(void);
void Expr_new_entity(void);
void Expr_new_entity_w_component_w_on_replace(void);
void Expr_new_entity_w_component(void);
void Expr_new_entity_w_component_w_newline(void);
void Expr_new_entity_w_kind(void);
void Expr_new_entity_w_component_w_vars(void);
void Expr_new_named_entity(void);
void Expr_new_named_entity_w_component(void);
void Expr_new_named_entity_w_kind(void);
void Expr_new_name_expr_entity(void);
void Expr_new_name_expr_entity_w_component(void);
void Expr_new_name_expr_entity_w_kind(void);
void Expr_new_entity_w_unterminated_scope(void);
void Expr_has_component(void);
void Expr_has_tag(void);
void Expr_has_pair(void);
void Expr_has_singleton(void);
void Expr_has_singleton_pair(void);
void Expr_has_not(void);
void Expr_has_w_space_before(void);
void Expr_has_question_space_bracket_not_has(void);
void Expr_has_pair_w_enum_constant_target(void);
void Expr_has_w_entity_var(void);
void Expr_has_in_binary_expr(void);
void Expr_member_of_large_struct_var_no_leak(void);
void Expr_match_i32_1_i_case_one_line(void);
void Expr_match_i32_2_i_cases_one_line(void);
void Expr_platform_consts(void);
void Expr_match_bool_enum_const_var(void);
void Expr_match_bool_enum_const_var_to_mut_var(void);
void Expr_enum_const_var_to_mut_var(void);
void Expr_bool_mul_flt(void);
void Expr_flt_mul_bool(void);
void Expr_bool_add_flt(void);
void Expr_bool_sub_flt(void);
void Expr_bool_div_flt(void);
void Expr_flt_div_bool(void);
void Expr_bool_mul_int(void);
void Expr_bool_mul_bool(void);
void Expr_bool_var_mul_flt(void);
void Expr_bool_var_mul_flt_lvalue(void);
void Expr_iptr_var_mul_flt(void);
void Expr_uptr_var_mul_flt(void);
void Expr_uptr_var_add_uptr_var(void);
void Expr_iptr_var_add_iptr_var(void);
void Expr_byte_var_eq_byte_var(void);
void Expr_id_var_eq_id_var(void);
void Expr_entity_var_add_entity_var(void);
void Expr_match_w_large_var_case(void);
void Expr_match_w_string_var_case(void);
void Expr_initializer_w_many_var_elements(void);
void Expr_dynamic_initializer_w_many_var_elements(void);
void Expr_method_into_existing_string(void);
void Expr_interpolated_string_into_existing_string(void);
void Expr_entity_method_on_0_entity(void);
void Expr_entity_method_on_dead_entity(void);
void Expr_collection_literal_types_w_same_short_name(void);
void Expr_id_var_eq_literal(void);
void Expr_vector_func_array_of_struct_error_type_name(void);
void Expr_partial_initializer(void);
void Expr_partial_nested_initializer(void);
void Expr_conditional(void);
void Expr_conditional_nested(void);
void Expr_conditional_non_bool_condition(void);
void Expr_conditional_evaluates_one_branch(void);
void Expr_conditional_unify_types(void);
void Expr_error_conditional(void);
void Expr_conditional_collection_branches(void);
void Expr_bitwise_xor(void);
void Expr_bitwise_xor_precedence(void);
void Expr_bitwise_xor_var(void);
void Expr_bitwise_not(void);
void Expr_bitwise_not_precedence(void);
void Expr_bitwise_not_var(void);
void Expr_bitwise_not_literal(void);
void Expr_error_bitwise_invalid_type(void);
void Expr_match_multiple_patterns(void);
void Expr_match_multiple_patterns_const(void);
void Expr_match_multiple_patterns_enum(void);
void Expr_match_multiple_patterns_no_match(void);
void Expr_error_match_multiple_patterns(void);
void Expr_match_multiple_patterns_to_str(void);
void Expr_conditional_vector_w_strings(void);
void Expr_bitwise_not_uptr(void);
void Expr_interpolate_var_f32_shortest(void);
void Expr_interpolate_member_f32_shortest(void);
void Expr_long_binary_chain(void);
void Expr_interpolated_string_w_script_and_query(void);
void Expr_index_vector_of_interpolated_strings(void);
void Expr_string_w_escaped_single_quote(void);
void Expr_conditional_w_comment_in_vector(void);
void Expr_entity_has_func_w_0(void);
void Expr_parse_eval_var_type_changed(void);
void Expr_int_overflow_shift_and_division(void);
void Expr_cast_int_literal_to_narrower_int(void);
void Expr_cast_out_of_range_float_to_int(void);
void Expr_cast_float_literal_to_int_saturate_max(void);
void Expr_cast_float_literal_to_int_saturate_min(void);
void Expr_cast_float_literal_to_int_in_range(void);
void Expr_cast_f32_var_to_int_saturate(void);
void Expr_cast_f64_var_to_int_saturate(void);
void Expr_cast_nan_to_int(void);
void Expr_cast_float_const_to_int_saturate(void);
void Expr_cast_int_literal_to_int_limits(void);
void Expr_cast_int_literal_out_of_range_signed(void);
void Expr_cast_int_literal_out_of_range_unsigned(void);
void Expr_math_vector_var_arg(void);
void Expr_math_vector_type_arg(void);
void Expr_math_perlin2_large_coordinate(void);
void Expr_math_clamp_out_of_range_bounds(void);
void Expr_math_rng_self_copy(void);
void Expr_swizzle_string_members(void);
void Expr_swizzle_string_members_no_initializer(void);
void Expr_swizzle_string_members_component(void);
void Expr_swizzle_string_members_array(void);
void Expr_error_assign_value_to_unreflected_component(void);
void Expr_error_copy_non_copyable_component(void);
void Expr_error_copy_non_copyable_lambda_or_match_result(void);
void Expr_error_cast_to_type_wo_reflection(void);
void Expr_error_empty_initializer_type_wo_type_info(void);
void Expr_equality_on_custom_primitive(void);
void Expr_error_vector_func_w_id_arg(void);
void Expr_error_nested_paren_binary_chain_depth(void);
void Expr_error_nested_right_operand_binary_chain_depth(void);
void Expr_error_vector_expr_to_map_output(void);
void Expr_map_var_enum_key_to_int_key_map(void);
void Expr_map_var_int_key_to_enum_key_map(void);
void Expr_push_args_alias_vector(void);
void Expr_insert_args_alias_vector(void);
void Expr_error_slice_non_copyable_elements(void);
void Expr_error_slice_non_copyable_member_elements(void);
void Expr_error_vector_concat_result_too_large(void);
void Expr_has_on_custom_entity_primitive(void);
void Expr_has_on_custom_id_primitive(void);
void Expr_error_collection_method_non_copyable_elements(void);
void Expr_error_string_concat_result_too_large(void);
void Expr_error_iterate_collection_mutated_by_lambda(void);
void Expr_error_iterate_collection_mutated_by_function_in_lambda(void);
void Expr_new_w_vars_in_nested_scope(void);

// Testsuite 'ExprAst'
void ExprAst_setup(void);
void ExprAst_binary_f32_var_add_f32_var(void);
void ExprAst_binary_f32_var_add_int(void);
void ExprAst_binary_f32_var_div_int(void);
void ExprAst_binary_i32_var_mod_int(void);
void ExprAst_binary_f32_var_add_flt(void);
void ExprAst_binary_f32_var_div_by_int_sub_int(void);
void ExprAst_interpolated_string_var(void);
void ExprAst_interpolated_string_curly_brackets(void);
void ExprAst_interpolated_string_curly_brackets_w_var(void);
void ExprAst_template_w_foldable_const(void);

// Testsuite 'Vars'
void Vars_declare_1_var(void);
void Vars_declare_2_vars(void);
void Vars_declare_vars_nested_scope(void);
void Vars_declare_vars_2_scopes(void);
void Vars_redeclare_var(void);
void Vars_i32_expr_w_i32_var(void);
void Vars_i32_expr_w_f32_var(void);
void Vars_i32_expr_w_string_var(void);
void Vars_string_expr_w_string_var(void);
void Vars_struct_expr_w_i32_vars(void);
void Vars_struct_expr_w_struct_var(void);
void Vars_nested_struct_expr_w_struct_var(void);
void Vars_redeclare_in_scope(void);
void Vars_init_fini_vars(void);
void Vars_from_iter_17_fields(void);
void Vars_define_large_type_no_leak(void);
void Vars_from_iter_w_derived_component(void);
void Vars_from_iter_w_pair(void);
void Vars_from_iter_w_pair_wildcard(void);
void Vars_from_iter_w_sparse(void);
void Vars_from_iter_w_sparse_up(void);

// Testsuite 'Serialize'
void Serialize_bool(void);
void Serialize_byte(void);
void Serialize_char(void);
void Serialize_i8(void);
void Serialize_i16(void);
void Serialize_i32(void);
void Serialize_i64(void);
void Serialize_iptr(void);
void Serialize_u8(void);
void Serialize_u16(void);
void Serialize_u32(void);
void Serialize_u64(void);
void Serialize_uptr(void);
void Serialize_float(void);
void Serialize_double(void);
void Serialize_string(void);
void Serialize_entity(void);
void Serialize_entity_10k(void);
void Serialize_id(void);
void Serialize_enum(void);
void Serialize_enum_underlying_i8(void);
void Serialize_enum_underlying_i16(void);
void Serialize_enum_underlying_i32(void);
void Serialize_enum_underlying_iptr(void);
void Serialize_enum_underlying_i64(void);
void Serialize_enum_underlying_u8(void);
void Serialize_enum_underlying_u16(void);
void Serialize_enum_underlying_u32(void);
void Serialize_enum_underlying_uptr(void);
void Serialize_enum_underlying_u64(void);
void Serialize_bitmask(void);
void Serialize_float_nan(void);
void Serialize_float_inf(void);
void Serialize_double_nan(void);
void Serialize_double_inf(void);
void Serialize_float_shortest(void);
void Serialize_double_shortest(void);
void Serialize_float_roundtrip(void);
void Serialize_double_roundtrip(void);
void Serialize_struct_enum(void);
void Serialize_struct_bitmask(void);
void Serialize_struct_i32(void);
void Serialize_struct_i32_i32(void);
void Serialize_struct_entity(void);
void Serialize_struct_id(void);
void Serialize_array_i32_3(void);
void Serialize_array_struct_i32_i32(void);
void Serialize_array_array_i32_3(void);
void Serialize_vector_i32_3(void);
void Serialize_vector_struct_i32_i32(void);
void Serialize_vector_array_i32_3(void);
void Serialize_entity_entity_after_float(void);
void Serialize_struct_nested_i32(void);
void Serialize_struct_nested_i32_i32(void);
void Serialize_struct_2_nested_i32_i32(void);
void Serialize_struct_i32_array_3(void);
void Serialize_struct_struct_i32_array_3(void);
void Serialize_struct_struct_i32_i32_array_3(void);
void Serialize_struct_w_array_type_i32_i32(void);
void Serialize_struct_w_array_type_struct(void);
void Serialize_struct_w_2_array_type_i32_i32(void);
void Serialize_struct_w_2_array_type_struct(void);
void Serialize_struct_partial(void);
void Serialize_escape_simple_string(void);
void Serialize_escape_newline(void);
void Serialize_escape_2_newlines(void);
void Serialize_escape_string_w_trailing_newline(void);
void Serialize_escape_string_w_2_trailing_newlines(void);
void Serialize_escape_string_w_delim(void);
void Serialize_opaque_i32(void);
void Serialize_opaque_string(void);
void Serialize_opaque_struct(void);
void Serialize_opaque_array(void);
void Serialize_opaque_vector(void);
void Serialize_opaque_string_vector(void);
void Serialize_map_i64_i32_1(void);
void Serialize_map_i64_i32_3(void);
void Serialize_map_i64_string(void);
void Serialize_map_entity_i32(void);
void Serialize_map_i64_struct(void);
void Serialize_map_empty(void);
void Serialize_map_bool_i32(void);
void Serialize_map_char_i32(void);
void Serialize_map_i32_i32_negative_key(void);
void Serialize_map_u64_i32(void);
void Serialize_map_enum_i32(void);
void Serialize_map_bitmask_i32(void);
void Serialize_value_i64(void);
void Serialize_value_u16(void);
void Serialize_value_f64(void);
void Serialize_value_string(void);
void Serialize_value_entity(void);
void Serialize_value_struct(void);
void Serialize_struct_w_value(void);
void Serialize_value_roundtrip(void);
void Serialize_string_w_interpolation_escaped(void);
void Serialize_string_w_curly_brace_escaped(void);
void Serialize_string_w_braces_script_roundtrip(void);
void Serialize_char_w_curly_brace_escaped(void);

// Testsuite 'Deserialize'
void Deserialize_setup(void);
void Deserialize_bool(void);
void Deserialize_byte(void);
void Deserialize_char(void);
void Deserialize_char_literal(void);
void Deserialize_i8(void);
void Deserialize_i16(void);
void Deserialize_i32(void);
void Deserialize_i64(void);
void Deserialize_iptr(void);
void Deserialize_u8(void);
void Deserialize_u16(void);
void Deserialize_u32(void);
void Deserialize_u64(void);
void Deserialize_uptr(void);
void Deserialize_float(void);
void Deserialize_double(void);
void Deserialize_negative_int(void);
void Deserialize_negative_float(void);
void Deserialize_invalid_i8(void);
void Deserialize_invalid_i16(void);
void Deserialize_invalid_i32(void);
void Deserialize_invalid_i64(void);
void Deserialize_invalid_iptr(void);
void Deserialize_invalid_u8(void);
void Deserialize_invalid_u16(void);
void Deserialize_invalid_u32(void);
void Deserialize_invalid_u64(void);
void Deserialize_invalid_uptr(void);
void Deserialize_invalid_float(void);
void Deserialize_invalid_double(void);
void Deserialize_string(void);
void Deserialize_entity(void);
void Deserialize_id(void);
void Deserialize_enum(void);
void Deserialize_bitmask(void);
void Deserialize_struct_enum(void);
void Deserialize_struct_bitmask(void);
void Deserialize_struct_i32(void);
void Deserialize_struct_i32_neg(void);
void Deserialize_struct_i32_i32(void);
void Deserialize_struct_string(void);
void Deserialize_struct_string_from_name(void);
void Deserialize_struct_string_from_path(void);
void Deserialize_struct_string_from_var(void);
void Deserialize_struct_entity(void);
void Deserialize_struct_id(void);
void Deserialize_struct_nested_i32(void);
void Deserialize_struct_nested_i32_i32(void);
void Deserialize_struct_2_nested_i32_i32(void);
void Deserialize_struct_nested_empty(void);
void Deserialize_struct_member_i32(void);
void Deserialize_struct_member_i32_neg(void);
void Deserialize_struct_member_i32_i32(void);
void Deserialize_struct_member_nested_i32(void);
void Deserialize_struct_member_nested_i32_i32(void);
void Deserialize_struct_member_2_nested_i32_i32(void);
void Deserialize_struct_member_2_nested_i32_i32_reverse(void);
void Deserialize_struct_from_var(void);
void Deserialize_struct_member_from_var(void);
void Deserialize_struct_member_auto_var(void);
void Deserialize_struct_member_auto_vars(void);
void Deserialize_struct_nested_member_auto_var(void);
void Deserialize_struct_nested_member_auto_vars(void);
void Deserialize_struct_auto_vars(void);
void Deserialize_struct_i32_array_3(void);
void Deserialize_struct_i32_array_3_empty(void);
void Deserialize_struct_struct_i32_array_3(void);
void Deserialize_struct_struct_i32_i32_array_3(void);
void Deserialize_struct_w_array_type_i32_i32(void);
void Deserialize_struct_w_array_type_struct(void);
void Deserialize_struct_w_2_array_type_i32_i32(void);
void Deserialize_struct_w_2_array_type_struct(void);
void Deserialize_struct_w_newline(void);
void Deserialize_struct_w_members_newline(void);
void Deserialize_struct_w_trailing_comma(void);
void Deserialize_array_w_trailing_comma(void);
void Deserialize_array_i32_2(void);
void Deserialize_array_string_2(void);
void Deserialize_vector_i32_0(void);
void Deserialize_vector_i32_2(void);
void Deserialize_vector_i32_0_into_2(void);
void Deserialize_vector_i32_1_into_2(void);
void Deserialize_vector_string_0(void);
void Deserialize_vector_string_2(void);
void Deserialize_vector_string_0_into_2(void);
void Deserialize_vector_string_1_into_2(void);
void Deserialize_vector_struct_0(void);
void Deserialize_vector_struct_2(void);
void Deserialize_vector_struct_2_empty(void);
void Deserialize_vector_struct_0_into_2(void);
void Deserialize_vector_struct_1_into_2(void);
void Deserialize_discover_type_int(void);
void Deserialize_discover_type_negative_int(void);
void Deserialize_discover_type_float(void);
void Deserialize_discover_type_negative_float(void);
void Deserialize_discover_type_string(void);
void Deserialize_discover_type_multiline_string(void);
void Deserialize_discover_type_entity(void);
void Deserialize_discover_type_bool(void);
void Deserialize_discover_type_unknown(void);
void Deserialize_discover_type_invalid(void);
void Deserialize_opaque_struct(void);
void Deserialize_opaque_struct_w_member(void);
void Deserialize_opaque_struct_w_member_reverse(void);
void Deserialize_struct_w_opaque_member(void);
void Deserialize_opaque_string(void);
void Deserialize_opaque_entity(void);
void Deserialize_struct_w_opaque_entity_member(void);
void Deserialize_opaque_vector_i32_0(void);
void Deserialize_opaque_vector_i32_2(void);
void Deserialize_opaque_vector_i32_0_into_2(void);
void Deserialize_opaque_vector_i32_1_into_2(void);
void Deserialize_opaque_vector_string_0(void);
void Deserialize_opaque_vector_string_2(void);
void Deserialize_opaque_vector_string_0_into_2(void);
void Deserialize_opaque_vector_string_1_into_2(void);
void Deserialize_opaque_vector_opaque_string_0(void);
void Deserialize_opaque_vector_opaque_string_2(void);
void Deserialize_opaque_vector_opaque_string_0_into_2(void);
void Deserialize_opaque_vector_opaque_string_1_into_2(void);
void Deserialize_opaque_vector_struct_0(void);
void Deserialize_opaque_vector_struct_2(void);
void Deserialize_opaque_vector_struct_0_into_2(void);
void Deserialize_opaque_vector_struct_1_into_2(void);
void Deserialize_map_i64_i32_0(void);
void Deserialize_map_i64_i32_2(void);
void Deserialize_map_i64_i32_2_into_2(void);
void Deserialize_map_i64_string_2(void);
void Deserialize_map_entity_i32_2(void);
void Deserialize_map_i64_struct_2(void);
void Deserialize_struct_w_map_i64_i32(void);
void Deserialize_map_bool_i32_2(void);
void Deserialize_map_char_i32_2(void);
void Deserialize_map_i64_i32_negative_key(void);
void Deserialize_map_u64_i32_2(void);
void Deserialize_map_enum_i32_2(void);
void Deserialize_map_bitmask_i32_2(void);
void Deserialize_map_bitmask_i32_multi_flag_key(void);
void Deserialize_map_i64_i32_expr_key(void);
void Deserialize_map_i64_i32_var_key(void);
void Deserialize_vector_i32_w_key(void);
void Deserialize_value_i64(void);
void Deserialize_value_negative_i64(void);
void Deserialize_value_f64(void);
void Deserialize_value_bool(void);
void Deserialize_value_string(void);
void Deserialize_value_entity(void);
void Deserialize_value_expr(void);
void Deserialize_value_w_type_u16(void);
void Deserialize_value_w_type_f32(void);
void Deserialize_value_w_type_string(void);
void Deserialize_value_w_type_struct(void);
void Deserialize_value_w_type_vector(void);
void Deserialize_value_assign_same_type(void);
void Deserialize_value_assign_different_type(void);
void Deserialize_struct_w_value(void);
void Deserialize_struct_w_value_w_type(void);
void Deserialize_struct_w_value_string(void);
void Deserialize_value_unknown_type(void);

// Testsuite 'Include'
void Include_setup(void);
void Include_include_simple(void);
void Include_include_cycle(void);
void Include_include_subdir(void);
void Include_include_missing_file(void);
void Include_include_parent_dir_not_allowed(void);
void Include_include_relative_to_current_script(void);
void Include_include_nested(void);
void Include_include_managed_creates_script_entity(void);
void Include_include_managed_skips_existing(void);
void Include_include_managed_nested(void);
void Include_include_managed_unloaded_when_no_longer_included(void);
void Include_include_managed_nested_unloaded_when_no_longer_included(void);
void Include_include_managed_removed_include_of_two(void);
void Include_include_managed_shared_kept_while_included(void);
void Include_include_managed_loaded_directly_kept(void);
void Include_include_managed_released_last_first(void);
void Include_include_inline_does_not_create_script_entity(void);
void Include_include_rejects_absolute_unix_path(void);
void Include_include_rejects_windows_drive_letter(void);
void Include_include_with_line_comment(void);
void Include_include_with_block_comment(void);
void Include_include_not_allowed_in_template(void);
void Include_include_not_allowed_in_entity_scope(void);
void Include_include_not_allowed_in_with_scope(void);
void Include_include_not_allowed_in_if_scope(void);
void Include_include_not_allowed_in_for_scope(void);
void Include_include_auto_appends_extension(void);
void Include_include_auto_appends_extension_subdir(void);
void Include_include_keeps_explicit_extension(void);
void Include_include_auto_appends_extension_managed(void);
void Include_fopen_override_remaps_filename(void);
void Include_include_managed_eval_error_logged(void);
void Include_include_managed_eval_error_set_on_script(void);
void Include_include_using_not_visible_in_parent(void);
void Include_include_managed_using_not_visible_in_parent(void);
void Include_include_managed_keeps_implicit_meta_in_parent(void);
void Include_include_keeps_implicit_meta_in_parent(void);
void Include_include_forward_ref_to_later_include_is_retried(void);
void Include_const_does_not_cross_include(void);
void Include_export_const_in_scope_crosses_include(void);
void Include_include_forward_ref_to_later_include_inline(void);
void Include_include_forward_ref_to_nested_later_include(void);
void Include_include_forward_ref_from_nested_include(void);
void Include_include_forward_ref_chain_requires_multiple_passes(void);
void Include_include_forward_ref_never_resolved_reports_error(void);
void Include_include_mutually_recursive_fns_reports_error(void);
void Include_include_forward_ref_never_resolved_inline_reports_error(void);
void Include_include_diamond_evaluates_shared_once(void);
void Include_include_diamond_forward_ref_is_retried(void);
void Include_include_forward_ref_to_struct_in_later_include(void);
void Include_include_forward_ref_to_const_in_later_include(void);
void Include_include_forward_ref_to_entity_in_later_include(void);
void Include_include_retried_script_keeps_scope_and_components(void);
void Include_include_error_reports_failing_file(void);
void Include_include_parse_error_sets_error_on_parent(void);
void Include_include_parse_error_logs_error(void);
void Include_include_eval_error_sets_error_on_parent(void);
void Include_include_nested_parse_error_sets_error_on_parent(void);
void Include_include_parse_error_run_file_fails(void);
void Include_include_nested_index_parse_error_sets_error_on_parent(void);
void Include_include_nested_error_reports_position(void);
void Include_include_error_in_large_file_reports_position(void);
void Include_include_missing_file_managed_sets_error_on_parent(void);
void Include_include_nested_manifest_w_cross_file_refs(void);
void Include_include_diamond_absolute_path_evaluates_shared_once(void);
void Include_include_absolute_path_template_from_shared_include(void);
void Include_include_absolute_path_unresolved_refs_no_infinite_loop(void);
void Include_include_w_semicolon(void);
void Include_include_wo_trailing_newline(void);
void Include_include_managed_named_after_script_entity(void);
void Include_include_managed_missing_file_no_orphan_entity(void);
void Include_include_managed_missing_file_w_other_include_sets_error(void);
void Include_include_managed_same_relative_path_different_dir(void);
void Include_include_template_waits_for_component_on_entity(void);
void Include_include_waits_for_component_on_entity(void);
void Include_include_error_not_masked_by_forward_ref(void);
void Include_include_managed_reload_include_reevaluates_sibling(void);
void Include_include_managed_reload_parent_keeps_loaded_include(void);
void Include_include_managed_reload_include_restores_children_of_sibling(void);
void Include_include_managed_unloaded_when_includer_deleted(void);
void Include_include_managed_shared_kept_while_other_includer_alive(void);
void Include_include_managed_invalid_entity_path_fails(void);
void Include_include_managed_builtin_scope_fails(void);

// Testsuite 'Fuzzing'
void Fuzzing_setup(void);
void Fuzzing_1(void);
void Fuzzing_2(void);
void Fuzzing_3(void);
void Fuzzing_4(void);
void Fuzzing_5(void);
void Fuzzing_6(void);
void Fuzzing_7(void);
void Fuzzing_8(void);
void Fuzzing_9(void);
void Fuzzing_10(void);
void Fuzzing_11(void);
void Fuzzing_12(void);
void Fuzzing_13(void);
void Fuzzing_14(void);
void Fuzzing_15(void);
void Fuzzing_16(void);
void Fuzzing_17(void);
void Fuzzing_18(void);
void Fuzzing_19(void);
void Fuzzing_20(void);
void Fuzzing_21(void);
void Fuzzing_22(void);
void Fuzzing_23(void);
void Fuzzing_24(void);
void Fuzzing_25(void);
void Fuzzing_26(void);
void Fuzzing_27(void);
void Fuzzing_28(void);
void Fuzzing_29(void);
void Fuzzing_30(void);
void Fuzzing_31(void);
void Fuzzing_32(void);
void Fuzzing_33(void);
void Fuzzing_34(void);
void Fuzzing_35(void);
void Fuzzing_36(void);
void Fuzzing_37(void);
void Fuzzing_38(void);
void Fuzzing_39(void);
void Fuzzing_40(void);
void Fuzzing_41(void);
void Fuzzing_42(void);
void Fuzzing_43(void);
void Fuzzing_44(void);
void Fuzzing_45(void);
void Fuzzing_46(void);
void Fuzzing_47(void);
void Fuzzing_48(void);
void Fuzzing_49(void);
void Fuzzing_50(void);
void Fuzzing_51(void);
void Fuzzing_52(void);
void Fuzzing_53(void);
void Fuzzing_54(void);
void Fuzzing_55(void);
void Fuzzing_56(void);
void Fuzzing_57(void);
void Fuzzing_58(void);
void Fuzzing_59(void);
void Fuzzing_60(void);
void Fuzzing_61(void);
void Fuzzing_62(void);
void Fuzzing_63(void);
void Fuzzing_64(void);
void Fuzzing_65(void);
void Fuzzing_66(void);
void Fuzzing_67(void);
void Fuzzing_68(void);
void Fuzzing_69(void);
void Fuzzing_70(void);
void Fuzzing_71(void);
void Fuzzing_72(void);
void Fuzzing_73(void);
void Fuzzing_74(void);
void Fuzzing_75(void);
void Fuzzing_76(void);
void Fuzzing_77(void);
void Fuzzing_78(void);
void Fuzzing_79(void);
void Fuzzing_80(void);
void Fuzzing_81(void);
void Fuzzing_82(void);
void Fuzzing_83(void);
void Fuzzing_84(void);
void Fuzzing_85(void);
void Fuzzing_86(void);
void Fuzzing_87(void);
void Fuzzing_88(void);
void Fuzzing_89(void);
void Fuzzing_90(void);
void Fuzzing_91(void);
void Fuzzing_92(void);
void Fuzzing_93(void);
void Fuzzing_94(void);
void Fuzzing_95(void);
void Fuzzing_96(void);
void Fuzzing_97(void);
void Fuzzing_98(void);
void Fuzzing_99(void);
void Fuzzing_100(void);
void Fuzzing_101(void);
void Fuzzing_102(void);
void Fuzzing_103(void);
void Fuzzing_104(void);
void Fuzzing_105(void);
void Fuzzing_106(void);
void Fuzzing_107(void);
void Fuzzing_108(void);
void Fuzzing_109(void);
void Fuzzing_110(void);
void Fuzzing_111(void);
void Fuzzing_112(void);
void Fuzzing_113(void);
void Fuzzing_114(void);
void Fuzzing_115(void);
void Fuzzing_116(void);
void Fuzzing_117(void);
void Fuzzing_118(void);
void Fuzzing_119(void);
void Fuzzing_120(void);
void Fuzzing_121(void);
void Fuzzing_122(void);
void Fuzzing_123(void);
void Fuzzing_124(void);
void Fuzzing_125(void);
void Fuzzing_126(void);
void Fuzzing_127(void);
void Fuzzing_128(void);
void Fuzzing_129(void);
void Fuzzing_130(void);
void Fuzzing_131(void);
void Fuzzing_132(void);
void Fuzzing_133(void);
void Fuzzing_134(void);
void Fuzzing_135(void);
void Fuzzing_136(void);
void Fuzzing_137(void);
void Fuzzing_138(void);
void Fuzzing_140(void);
void Fuzzing_141(void);
void Fuzzing_144(void);
void Fuzzing_145(void);
void Fuzzing_146(void);
void Fuzzing_147(void);
void Fuzzing_149(void);
void Fuzzing_150(void);
void Fuzzing_rerun_empty_struct_in_use(void);
void Fuzzing_rerun_derived_template_in_use(void);
void Fuzzing_rerun_derived_template_w_prop_override_in_use(void);
void Fuzzing_template_prop_w_default_of_non_type(void);
void Fuzzing_struct_member_w_integer_type(void);
void Fuzzing_struct_member_w_integer_type_generation(void);
void Fuzzing_struct_member_initializer_w_integer_type(void);
void Fuzzing_enum_w_integer_underlying_type(void);
void Fuzzing_entity_w_wildcard_kind(void);
void Fuzzing_ast_to_str_empty_quoted_identifier(void);
void Fuzzing_struct_member_w_alive_non_type(void);
void Fuzzing_set_component_on_entity_id_zero(void);
void Fuzzing_set_member_on_invalid_anonymous_id(void);
void Fuzzing_entity_kind_parent(void);
void Fuzzing_enum_duplicate_constant_w_underlying_type(void);
void Fuzzing_export_const_new_w_unresolved_var(void);
void Fuzzing_export_mut_new_w_unresolved_var(void);
void Fuzzing_export_const_new_w_unresolved_var_in_child(void);
void Fuzzing_export_const_new_w_unresolved_pair_var(void);

// Testsuite 'Refs'
void Refs_setup(void);
void Refs_ref_in_component_initializer(void);
void Refs_ref_in_const_var(void);
void Refs_ref_in_with_initializer(void);
void Refs_ref_in_match_expr(void);
void Refs_ref_in_if_expr(void);
void Refs_ref_in_for_expr(void);
void Refs_non_managed_script_no_update(void);
void Refs_set_after_managed_script_deleted(void);
void Refs_global_mut_var_in_component_initializer(void);
void Refs_global_mut_var_in_with_initializer(void);
void Refs_global_mut_var_in_match_expr(void);
void Refs_global_mut_var_in_if_expr(void);
void Refs_global_mut_var_in_for_expr(void);
void Refs_global_const_var_non_managed_script_no_update(void);
void Refs_global_mut_var_non_managed_script_no_update(void);
void Refs_global_mut_var_set_after_managed_script_deleted(void);
void Refs_global_mut_var_modified(void);
void Refs_ref_in_function(void);
void Refs_global_mut_var_in_function(void);
void Refs_ref_in_new_expr(void);
void Refs_global_mut_var_in_new_expr(void);
void Refs_ref_in_function_in_new_expr(void);
void Refs_global_mut_var_in_function_in_new_expr(void);
void Refs_ref_in_script_function_body(void);
void Refs_global_mut_var_in_script_function_body(void);
void Refs_ref_assigned_to_component(void);
void Refs_global_mut_var_assigned_to_component(void);
void Refs_reeval_hierarchy(void);
void Refs_reeval_prefab_in_branch(void);
void Refs_progress_reeval_prefab_w_isa_observer(void);
void Refs_reeval_prefab_delete_with_inherited_component(void);
void Refs_ref_in_template_not_instantiated(void);
void Refs_template_ref_observer_lifecycle(void);
void Refs_ref_in_template_component_initializer(void);
void Refs_multiple_refs_in_template_initializer_dont_reeval_others(void);
void Refs_multiple_refs_in_template_const_dont_reeval_others(void);
void Refs_multiple_refs_in_template_const_dont_reeval_others_deferred(void);
void Refs_ref_in_template_with_initializer(void);
void Refs_ref_in_template_match_expr(void);
void Refs_ref_in_template_if_expr(void);
void Refs_ref_in_template_for_expr(void);
void Refs_ref_in_template_function(void);
void Refs_ref_in_template_new_expr(void);
void Refs_ref_in_template_function_in_new_expr(void);
void Refs_ref_in_template_script_function_body(void);
void Refs_ref_in_template_assigned_to_component(void);
void Refs_global_const_var_in_template_component_initializer(void);
void Refs_global_mut_var_in_template_component_initializer(void);
void Refs_global_const_var_in_template_with_initializer(void);
void Refs_global_mut_var_in_template_with_initializer(void);
void Refs_global_const_var_in_template_match_expr(void);
void Refs_global_mut_var_in_template_match_expr(void);
void Refs_global_const_var_in_template_if_expr(void);
void Refs_global_mut_var_in_template_if_expr(void);
void Refs_global_const_var_in_template_for_expr(void);
void Refs_global_mut_var_in_template_for_expr(void);
void Refs_global_const_var_in_template_function(void);
void Refs_global_mut_var_in_template_function(void);
void Refs_global_const_var_in_template_new_expr(void);
void Refs_global_mut_var_in_template_new_expr(void);
void Refs_global_const_var_in_template_function_in_new_expr(void);
void Refs_global_mut_var_in_template_function_in_new_expr(void);
void Refs_global_mut_var_in_template_script_function_body(void);
void Refs_global_const_var_in_template_assigned_to_component(void);
void Refs_global_mut_var_in_template_assigned_to_component(void);
void Refs_this_ref_in_template_component_initializer(void);
void Refs_this_ref_in_template_with_initializer(void);
void Refs_this_ref_in_template_match_expr(void);
void Refs_this_ref_in_template_if_expr(void);
void Refs_this_ref_in_template_for_expr(void);
void Refs_this_ref_in_template_function(void);
void Refs_this_ref_in_template_new_expr(void);
void Refs_this_ref_in_template_function_in_new_expr(void);
void Refs_this_ref_in_template_assigned_to_component(void);
void Refs_template_this_ref_observer_lifecycle(void);
void Refs_prop_ref_in_template_component_initializer(void);
void Refs_prop_ref_in_template_with_initializer(void);
void Refs_prop_ref_in_template_match_expr(void);
void Refs_prop_ref_in_template_if_expr(void);
void Refs_prop_ref_in_template_for_expr(void);
void Refs_prop_ref_in_template_function(void);
void Refs_prop_ref_in_template_new_expr(void);
void Refs_prop_ref_in_template_function_in_new_expr(void);
void Refs_prop_ref_in_template_assigned_to_component(void);
void Refs_template_prop_ref_observer_lifecycle(void);
void Refs_template_prop_ref_retarget(void);
void Refs_global_const_var_declared_in_same_script(void);
void Refs_global_mut_var_declared_in_same_script(void);
void Refs_global_const_var_declared_in_same_script_w_fn(void);
void Refs_global_mut_var_declared_in_same_script_w_fn(void);
void Refs_global_mut_var_declared_in_same_script_w_fn_other_script(void);
void Refs_global_mut_var_declared_in_same_script_w_fn_other_script_w_implicit_var(void);
void Refs_global_mut_var_declared_in_same_script_w_fn_other_scripts(void);
void Refs_global_mut_var_declared_in_same_script_w_fn_other_scripts_w_implicit_var(void);
void Refs_global_mut_var_in_scoped_function_other_script(void);
void Refs_ref_declared_in_same_script(void);
void Refs_ref_declared_in_same_script_w_fn(void);
void Refs_ref_declared_in_same_script_w_fn_other_script(void);
void Refs_ref_declared_in_same_script_w_fn_other_scripts(void);
void Refs_global_const_var_declared_in_same_script_w_template(void);
void Refs_global_mut_var_declared_in_same_script_w_template(void);
void Refs_reeval_instantiates_template_w_global_mut_var_ref(void);
void Refs_global_mut_var_modified_twice(void);
void Refs_global_const_var_and_mut_var_in_same_expr(void);
void Refs_global_mut_var_declared_in_same_script_modified(void);
void Refs_global_mut_var_declared_in_same_script_reacts(void);
void Refs_two_global_mut_vars_declared_in_same_script(void);
void Refs_global_mut_var_declared_in_same_script_modified_deferred(void);
void Refs_global_mut_var_declared_in_same_script_modified_in_system(void);
void Refs_global_mut_var_modified_in_system_other_script(void);
void Refs_reeval_during_script_preserves_using(void);
void Refs_has_component_ref(void);
void Refs_has_tag_ref(void);
void Refs_has_pair_ref(void);
void Refs_has_singleton_ref(void);
void Refs_has_singleton_pair_ref(void);
void Refs_has_ref_in_const_var(void);
void Refs_has_ref_in_template_component_initializer(void);
void Refs_has_ref_and_value_ref_same_component(void);
void Refs_wait_for_unresolved_tag(void);
void Refs_wait_for_unresolved_component(void);
void Refs_wait_for_component_on_entity(void);
void Refs_wait_for_unresolved_entity_then_component(void);
void Refs_wait_for_unresolved_entity_w_component_set_before_name(void);
void Refs_wait_for_unresolved_const_type(void);
void Refs_wait_for_multiple_unresolved_refs(void);
void Refs_wait_for_unresolved_component_entity_named_first(void);
void Refs_delete_script_while_waiting(void);
void Refs_wait_for_has_unresolved_component(void);
void Refs_wait_for_has_unresolved_entity(void);
void Refs_has_ref_resolve_observer_on_add(void);
void Refs_update_script_during_ref_eval(void);
void Refs_delete_script_during_ref_eval(void);
void Refs_interpolated_string_w_query_unresolved_identifier(void);
void Refs_error_ref_to_component_of_failed_script(void);

// Testsuite 'Query'
void Query_setup(void);
void Query_one_term(void);
void Query_multiple_terms(void);
void Query_multiline(void);
void Query_pair(void);
void Query_not_term(void);
void Query_optional_term_present(void);
void Query_optional_term_absent(void);
void Query_malformed_expr(void);
void Query_missing_scope_close(void);
void Query_empty_expr(void);
void Query_unresolved_name(void);
void Query_wait_for_unresolved_name(void);
void Query_update_w_partial_name(void);
void Query_query_as_member_name(void);
void Query_query_as_entity_name(void);
void Query_for_entity_and_two_fields(void);
void Query_for_two_fields(void);
void Query_for_tag_query(void);
void Query_for_paren_vars(void);
void Query_for_wrong_var_count(void);
void Query_for_tag_query_wrong_var_count(void);
void Query_for_assign_to_value(void);
void Query_for_assign_to_member(void);
void Query_for_continue(void);
void Query_for_break(void);
void Query_for_body_adds_to_iterated_table(void);
void Query_for_paren_vars_many(void);
void Query_for_bracket_vars(void);
void Query_unbound_var(void);
void Query_if_true(void);
void Query_if_false(void);
void Query_if_not(void);
void Query_if_and_or(void);
void Query_const_from_query(void);
void Query_if_in_template(void);
void Query_scope(void);
void Query_redeclare(void);
void Query_identifier_name(void);
void Query_using(void);
void Query_ast_to_str(void);
void Query_bind_const(void);
void Query_bind_prop(void);
void Query_bind_loop_var(void);
void Query_bind_src(void);
void Query_bind_unset(void);
void Query_bind_not_entity(void);
void Query_bind_var_twice(void);
void Query_bind_too_many_vars(void);
void Query_reactive_bind_src(void);
void Query_reactive_bind_first(void);
void Query_comments_and_strings(void);
void Query_nested_braces(void);
void Query_for_member_value_term(void);
void Query_for_member_value_term_and_component(void);
void Query_update_script_w_query(void);
void Query_update_script_w_query_template_and_child(void);
void Query_query_stmt_in_interpolated_string_w_traversal(void);
void Query_self_up_traversal(void);
void Query_var_set_to_wildcard_matches_non_fragmenting_target(void);
void Query_auto_override_term_cached_table_delete(void);
void Query_not_toggle_term_cached_table_delete(void);
void Query_for_field_after_body_grows_table(void);
void Query_for_bind_non_copyable_field(void);
void Query_childof_term_cached_parent_table_delete(void);

// Testsuite 'Reactivity'
void Reactivity_setup(void);
void Reactivity_template_rerun_by_other_script_keeps_children(void);
void Reactivity_template_rerun_of_deleted_entity_row(void);
void Reactivity_count_array_is_reactive(void);
void Reactivity_count_inline_array_is_reactive(void);
void Reactivity_count_range_is_reactive(void);
void Reactivity_count_vector_is_reactive(void);
void Reactivity_count_map_is_reactive(void);
void Reactivity_count_template_prop_is_reactive(void);
void Reactivity_external_inputs_are_isolated(void);
void Reactivity_script_update_recreates_observers(void);
void Reactivity_annotation_follows_dependent_statement(void);
void Reactivity_reentrant_input_change_is_reevaluated(void);
void Reactivity_failed_update_is_atomic(void);
void Reactivity_extern_variables_are_isolated(void);
void Reactivity_const_dependency_is_transitive(void);
void Reactivity_if_inherits_branch_dependencies(void);
void Reactivity_if_cleans_up_entities(void);
void Reactivity_if_branch_flip_same_entity(void);
void Reactivity_mutual_component_refs_converge(void);
void Reactivity_cross_referencing_templates_resolve(void);
void Reactivity_if_cleans_up_components(void);
void Reactivity_if_cleans_up_singleton_component(void);
void Reactivity_mutually_exclusive_component_owner(void);
void Reactivity_mutually_exclusive_component_owner_three_branches(void);
void Reactivity_non_exclusive_component_owner_fails(void);
void Reactivity_template_non_exclusive_component_owner_fails(void);
void Reactivity_component_in_static_and_interpolated_named_children(void);
void Reactivity_component_in_two_interpolated_named_children(void);
void Reactivity_component_in_matching_interpolated_named_children_fails(void);
void Reactivity_component_in_interpolated_named_children_w_different_suffix(void);
void Reactivity_component_in_interpolated_named_children_w_leading_interpolation(void);
void Reactivity_component_in_template_interpolated_named_children_w_different_suffix(void);
void Reactivity_component_in_interpolated_named_children_w_longer_prefix(void);
void Reactivity_component_in_template_interpolated_named_children_w_longer_prefix(void);
void Reactivity_component_in_interpolated_named_children_w_different_middle(void);
void Reactivity_partial_assignment_does_not_own_component(void);
void Reactivity_same_entity_in_two_non_exclusive_scopes(void);
void Reactivity_partial_component_in_two_non_exclusive_scopes(void);
void Reactivity_for_preserves_named_entities(void);
void Reactivity_nested_for_clears_previous_entities(void);
void Reactivity_inactive_for_cleans_up_entities(void);
void Reactivity_new_entity_survives_reevaluation(void);
void Reactivity_new_entity_not_duplicated_on_reevaluation(void);
void Reactivity_new_entity_child_reclaimed_on_reevaluation(void);
void Reactivity_new_entity_survives_skipped_statement(void);
void Reactivity_with_scope_is_reactive(void);
void Reactivity_with_expression_is_reactive(void);
void Reactivity_pair_scope_is_reactive(void);
void Reactivity_nested_template_is_reactive(void);
void Reactivity_template_with_scope_is_reactive(void);
void Reactivity_try_in_managed_script_fails(void);
void Reactivity_try_catch_scope_dependencies(void);
void Reactivity_await_expression_dependencies(void);
void Reactivity_element_expr_is_reactive(void);
void Reactivity_range_expr_is_reactive(void);
void Reactivity_swizzle_expr_is_reactive(void);
void Reactivity_has_expr_is_reactive(void);
void Reactivity_method_expr_is_reactive(void);
void Reactivity_interpolated_string_width_is_reactive(void);
void Reactivity_interpolated_string_precision_is_reactive(void);
void Reactivity_parse_failure_keeps_observers(void);
void Reactivity_script_deleted_while_evaluating(void);
void Reactivity_template_props_are_isolated(void);
void Reactivity_template_same_prop_value_skips(void);
void Reactivity_template_muts_are_isolated(void);
void Reactivity_template_const_dependency_is_transitive(void);
void Reactivity_template_if_cleans_up_entities(void);
void Reactivity_template_if_cleans_up_components(void);
void Reactivity_template_owner_cleans_up_instance_state(void);
void Reactivity_template_entity_delete_cleans_up_instance_state(void);
void Reactivity_template_for_preserves_named_entities(void);
void Reactivity_template_inactive_for_cleans_up_entities(void);
void Reactivity_template_instances_have_private_slots(void);
void Reactivity_template_capture_is_reactive(void);
void Reactivity_sixty_four_inputs(void);
void Reactivity_sixty_five_inputs_fail(void);
void Reactivity_new_entity_survives_skipped_statement_in_nested_initializer(void);
void Reactivity_new_entity_survives_skipped_statement_in_function_arg(void);
void Reactivity_new_entity_survives_skipped_statement_in_interpolated_string(void);
void Reactivity_new_entity_survives_skipped_statement_in_component_expr(void);
void Reactivity_new_entity_survives_skipped_statement_in_template_prop(void);
void Reactivity_new_entity_survives_skipped_statement_in_entity_name(void);
void Reactivity_new_entity_survives_skipped_statement_in_if_condition(void);
void Reactivity_for_preserves_unchanged_entities(void);
void Reactivity_for_keyed_entity_survives_collection_change(void);
void Reactivity_for_keyed_external_component_survives(void);
void Reactivity_for_keyed_removed_key_is_deleted(void);
void Reactivity_for_keyed_new_key_is_added(void);
void Reactivity_for_keyed_reorder_preserves_identity(void);
void Reactivity_for_keyed_unkeyed_entity_is_kept(void);
void Reactivity_for_keyed_mixed_external_components(void);
void Reactivity_for_keyed_multiple_keys_per_iteration(void);
void Reactivity_for_keyed_multiple_keys_removed_together(void);
void Reactivity_for_unkeyed_only_entities_are_kept(void);
void Reactivity_for_keyed_outer_condition_toggles_rows(void);
void Reactivity_for_keyed_per_item_condition_toggles_row(void);
void Reactivity_conditional_component_on_named_entity(void);
void Reactivity_conditional_component_on_keyed_for_entity(void);
void Reactivity_conditional_component_on_template_instance(void);
void Reactivity_two_conditional_components_toggle_independently(void);
void Reactivity_conditional_component_on_child_entity(void);
void Reactivity_interpolated_name_w_indexed_expr(void);
void Reactivity_interpolated_name_w_indexed_expr_in_for(void);
void Reactivity_template_for_keyed_entity_survives_collection_change(void);
void Reactivity_template_for_keyed_external_component_survives(void);
void Reactivity_template_for_keyed_removed_key_is_deleted(void);
void Reactivity_template_for_keyed_new_key_is_added(void);
void Reactivity_template_for_keyed_reorder_preserves_identity(void);
void Reactivity_template_for_keyed_unkeyed_entity_is_kept(void);
void Reactivity_template_for_keyed_mixed_external_components(void);
void Reactivity_template_for_keyed_multiple_keys_per_iteration(void);
void Reactivity_template_for_keyed_multiple_keys_removed_together(void);
void Reactivity_template_for_unkeyed_only_entities_are_kept(void);
void Reactivity_template_for_keyed_outer_condition_toggles_rows(void);
void Reactivity_template_for_keyed_per_item_condition_toggles_row(void);
void Reactivity_template_conditional_component_on_keyed_for_entity(void);
void Reactivity_component_ref_via_loop_var_entity_is_reactive(void);
void Reactivity_component_ref_via_var_entity_is_reactive(void);
void Reactivity_component_ref_via_for_elem_var_entity_is_reactive(void);
void Reactivity_component_presence_via_var_entity_is_reactive(void);
void Reactivity_component_ref_via_var_entity_in_if_is_reactive(void);
void Reactivity_for_keyed_reorders_children(void);
void Reactivity_base_component_w_conditional_override(void);
void Reactivity_two_dyn_refs_alternating_updates(void);
void Reactivity_three_dyn_refs_alternating_updates(void);
void Reactivity_static_ref_and_dyn_ref_in_same_script(void);
void Reactivity_dyn_ref_in_nested_scope_is_independent(void);
void Reactivity_dyn_ref_var_retargeting(void);
void Reactivity_dyn_ref_in_if_condition_flips_both_ways(void);
void Reactivity_dyn_ref_guarded_by_static_if(void);
void Reactivity_dyn_ref_in_for_rows_are_independent(void);
void Reactivity_dyn_ref_in_nested_for(void);
void Reactivity_dyn_ref_in_template_instance_and_script(void);
void Reactivity_dyn_ref_presence_two_independent_refs(void);
void Reactivity_dyn_ref_recovers_after_invalid_entity(void);
void Reactivity_template_prop_change_keeps_for_entities(void);
void Reactivity_template_prop_change_keeps_for_entities_in_child_scope(void);
void Reactivity_template_for_range_change_keeps_named_and_anonymous(void);
void Reactivity_for_keyed_template_instance_survives_collection_change(void);
void Reactivity_component_ref_set_from_system_reevaluates(void);
void Reactivity_template_prop_ensure_modified_from_system_reevaluates(void);
void Reactivity_template_prop_set_from_system_reevaluates(void);
void Reactivity_template_ref_modified_on_world_from_system_reevaluates(void);
void Reactivity_template_first_stmt_conditional_component_on_child(void);
void Reactivity_template_first_stmt_conditional_pair_on_child(void);
void Reactivity_template_first_stmt_conditional_tag_on_child(void);
void Reactivity_template_first_stmt_conditional_component_on_root(void);
void Reactivity_template_after_stmt_conditional_component_on_child(void);
void Reactivity_conditional_component_w_named_initializer_toggles(void);
void Reactivity_conditional_pair_w_named_initializer_toggles(void);
void Reactivity_conditional_component_w_named_initializer_on_entity(void);
void Reactivity_branch_cleanup_deletes_entity_w_child(void);
void Reactivity_sparse_blocks_preserve_ownership(void);
void Reactivity_sparse_blocks_restore_cached_constants(void);
void Reactivity_computed_const_skips_unchanged(void);
void Reactivity_computed_const_capture_skips_unchanged(void);
void Reactivity_computed_const_cache_restored_and_reset(void);
void Reactivity_component_in_interpolated_children_w_string_prefix_collision(void);
void Reactivity_component_in_interpolated_children_w_string_suffix_collision(void);
void Reactivity_component_in_interpolated_children_w_string_middle_collision(void);
void Reactivity_component_in_interpolated_children_w_numeric_boundary_collision(void);
void Reactivity_component_in_interpolated_children_w_formatted_integer(void);
void Reactivity_component_in_interpolated_children_w_fill_collision(void);
void Reactivity_template_switch_keeps_child_of_same_name(void);
void Reactivity_template_switch_in_for_keeps_child_of_same_name(void);
void Reactivity_template_switch_keeps_tag_both_templates_add(void);
void Reactivity_template_this_has_ref_add_tag_reinstantiates(void);
void Reactivity_template_switch_keeps_child_created_in_for_of_new_template(void);
void Reactivity_template_switch_keeps_child_created_in_for_of_old_template(void);
void Reactivity_template_switch_keeps_shared_base_template_state(void);
void Reactivity_template_switch_keeps_tag_added_by_script(void);
void Reactivity_fini_w_instance_of_derived_template(void);
void Reactivity_template_update_reads_own_component(void);
void Reactivity_template_reeval_error_stored_on_template(void);
void Reactivity_template_reeval_error_in_other_script_eval(void);
void Reactivity_template_first_instantiation_error_from_c(void);
void Reactivity_script_reeval_error_in_other_script_eval(void);
void Reactivity_if_else_switch_keeps_component_w_fewer_members(void);
void Reactivity_partial_after_conditional_owner_reapplied(void);
void Reactivity_component_in_literal_and_interpolated_named_children_w_disjoint_range(void);
void Reactivity_component_in_literal_and_interpolated_named_children_w_overlapping_range_fails(void);
void Reactivity_component_in_same_literal_named_children_fails(void);
void Reactivity_template_instance_scope_assigns_template_component_fails(void);
void Reactivity_template_instance_scope_assigns_template_component_w_const_prop_fails(void);
void Reactivity_template_instance_scope_assigns_template_component_after_template_fails(void);
void Reactivity_template_instance_scope_assigns_template_component_before_template_fails(void);
void Reactivity_template_instance_scope_assigns_base_template_component_fails(void);
void Reactivity_template_instance_scope_partial_assigns_template_component(void);
void Reactivity_template_instance_scope_assigns_other_component(void);
void Reactivity_template_instance_scope_assigns_template_component_from_other_script_fails(void);
void Reactivity_query_loop_entity_created(void);
void Reactivity_query_loop_component_added(void);
void Reactivity_query_loop_component_removed(void);
void Reactivity_query_loop_entity_deleted(void);
void Reactivity_query_loop_value_set(void);
void Reactivity_query_loop_childof_child_added(void);
void Reactivity_query_loop_childof_child_deleted(void);
void Reactivity_query_loop_childof_reparent_away(void);
void Reactivity_query_loop_childof_reparent_in(void);
void Reactivity_query_loop_childof_nonfragmenting(void);
void Reactivity_query_loop_outside_not_rerun(void);
void Reactivity_query_instance_delete_deletes_observers(void);
void Reactivity_query_script_update_deletes_observers(void);
void Reactivity_query_if_first_match(void);
void Reactivity_query_if_last_match(void);
void Reactivity_query_if_second_match_no_rerun(void);
void Reactivity_query_if_in_template_reactive(void);
void Reactivity_query_loop_named_instance_kept(void);
void Reactivity_query_loop_rename(void);
void Reactivity_query_loop_root_entities(void);
void Reactivity_query_loop_exclude_name(void);
void Reactivity_query_bind_child_added(void);
void Reactivity_query_bind_child_deleted(void);
void Reactivity_query_bind_prop_changed(void);
void Reactivity_query_bind_if(void);
void Reactivity_query_bind_optional_prefab(void);
void Reactivity_query_bind_recursive_template(void);
void Reactivity_query_no_update_at_fini(void);
void Reactivity_for_range_anonymous_shrink(void);
void Reactivity_for_array_anonymous_kept(void);
void Reactivity_for_map_anonymous_kept(void);
void Reactivity_for_query_anonymous_kept(void);
void Reactivity_for_nested_anonymous_kept(void);
void Reactivity_for_anonymous_child_kept(void);
void Reactivity_for_query_duplicate_anonymous_kept(void);
void Reactivity_for_new_expr_kept(void);
void Reactivity_template_for_query_anonymous_kept(void);
void Reactivity_template_query_batch_single_update(void);
void Reactivity_remove_sibling_template_w_for(void);
void Reactivity_for_range_from_var(void);
void Reactivity_for_unchanged_component_keeps_external_value(void);
void Reactivity_for_array_unchanged_component_keeps_external_value(void);
void Reactivity_for_query_unchanged_component_keeps_external_value(void);
void Reactivity_for_anonymous_unchanged_component_keeps_external_value(void);
void Reactivity_for_nested_unchanged_component_keeps_external_value(void);
void Reactivity_for_child_unchanged_component_keeps_external_value(void);
void Reactivity_for_partial_unchanged_component_keeps_external_value(void);
void Reactivity_for_if_unchanged_component_keeps_external_value(void);
void Reactivity_for_with_unchanged_component_keeps_external_value(void);
void Reactivity_for_pair_unchanged_component_keeps_external_value(void);
void Reactivity_for_range_grow_keeps_external_value(void);
void Reactivity_for_removed_component_is_reapplied(void);
void Reactivity_change_vector_in_observer_while_looping(void);
void Reactivity_template_for_unchanged_component_keeps_external_value(void);
void Reactivity_with_interpolated_name_unchanged_component_keeps_external_value(void);
void Reactivity_external_set_on_entity_declared_in_same_script(void);
void Reactivity_external_set_on_entity_declared_in_same_script_component_value(void);
void Reactivity_external_set_on_entity_declared_in_same_script_loop(void);
void Reactivity_external_set_on_entity_declared_in_same_script_deferred(void);
void Reactivity_external_set_on_entity_declared_in_same_script_with_input(void);
void Reactivity_external_set_on_entity_declared_in_same_script_self_ref(void);
void Reactivity_for_var_change_skips_unrelated_dependents(void);
void Reactivity_script_update_keeps_export_mut_value(void);
void Reactivity_script_update_keeps_export_mut_value_used_in_same_script(void);
void Reactivity_script_update_w_changed_initializer_resets_export_mut_value(void);
void Reactivity_script_update_w_changed_type_resets_export_mut_value(void);
void Reactivity_for_swap_reorders_named_children(void);
void Reactivity_for_swap_reorders_anonymous_children(void);
void Reactivity_for_swap_reorders_w_static_siblings(void);
void Reactivity_for_swap_reorders_nested_for(void);
void Reactivity_for_swap_reorders_nested_for_same_parent(void);
void Reactivity_for_swap_reorders_template_instances(void);
void Reactivity_for_swap_reorders_in_script_scope(void);
void Reactivity_for_swap_wo_ordered_children(void);
void Reactivity_for_from_empty_keeps_declaration_order(void);
void Reactivity_if_branch_keeps_declaration_order(void);
void Reactivity_pair_component_read(void);
void Reactivity_query_loop_pair_read_child_created_w_name(void);
void Reactivity_template_more_than_64_consts_memoized(void);
void Reactivity_template_more_than_64_consts_chain(void);
void Reactivity_more_than_64_consts_memoized(void);
void Reactivity_reactive_function_call(void);
void Reactivity_non_reactive_function_call_not_reevaluated(void);
void Reactivity_reactive_function_call_only_reevaluates_call(void);
void Reactivity_reactive_function_call_follows_argument(void);
void Reactivity_reactive_function_read_any_entity(void);
void Reactivity_reactive_function_read_pair_target_deleted(void);
void Reactivity_reactive_function_read_has_wildcard(void);
void Reactivity_user_function_dynamic_read(void);
void Reactivity_user_function_calls_reactive_function(void);
void Reactivity_user_function_static_read_not_dynamic(void);
void Reactivity_has_method_w_id_var(void);
void Reactivity_name_method_follows_rename(void);
void Reactivity_path_method_follows_parent_rename(void);
void Reactivity_reactive_function_call_in_template(void);
void Reactivity_reactive_function_call_in_for(void);
void Reactivity_reactive_function_call_in_async_not_tracked(void);
void Reactivity_instance_updates_after_parent_instance(void);
void Reactivity_dyn_has_reads_same_entity(void);
void Reactivity_dyn_has_and_value_reads_same_entity(void);
void Reactivity_dyn_reads_share_observers(void);
void Reactivity_dyn_reads_instance_delete_releases_observers(void);
void Reactivity_dyn_reads_script_delete_releases_observers(void);
void Reactivity_dyn_reads_prop_retarget(void);
void Reactivity_dyn_reads_observed_entity_deleted(void);
void Reactivity_dyn_has_read_inherited(void);
void Reactivity_dyn_has_read_pair_wildcard_shared(void);
void Reactivity_dyn_reads_template_delete_removes_observers(void);
void Reactivity_dyn_reads_template_redefine(void);
void Reactivity_dyn_reads_script_update_error(void);
void Reactivity_dyn_reads_two_templates_same_entity(void);
void Reactivity_query_member_value_term(void);
void Reactivity_query_member_value_term_bound_loop_var(void);
void Reactivity_lookup_root_entity(void);
void Reactivity_lookup_child_entity(void);
void Reactivity_lookup_from_entity(void);
void Reactivity_nested_lookup_after_reparent(void);
void Reactivity_lookup_in_function(void);
void Reactivity_root_query_loop_not_reevaluated_by_own_observers(void);
void Reactivity_function_reads_query(void);
void Reactivity_query_loop_read_component_set_later(void);
void Reactivity_template_prop_has_component_added_later(void);
void Reactivity_script_reload_keeps_export_mut_value(void);
void Reactivity_script_reset_resets_export_mut_value(void);
void Reactivity_for_entity_vector_insert_keeps_items(void);
void Reactivity_for_entity_vector_reorder_moves_items(void);
void Reactivity_for_entity_array_reorder_moves_items(void);
void Reactivity_for_entity_vector_replace_deletes_item(void);
void Reactivity_for_entity_vector_duplicate_entities(void);
void Reactivity_for_entity_vector_null_element_uses_index(void);
void Reactivity_for_vector_insert_keys_by_index(void);
void Reactivity_for_vector_remove_keeps_children_of_named_parent(void);
void Reactivity_for_vector_remove_keeps_first_child_of_repeated_named_parent(void);
void Reactivity_for_struct_w_entity_vector_insert_keys_by_index(void);
void Reactivity_template_for_entity_vector_insert_keeps_items(void);
void Reactivity_template_of_other_script_runs_once_per_update(void);
void Reactivity_delete_component_used_by_script(void);
void Reactivity_delete_tag_used_by_script(void);
void Reactivity_delete_pair_target_used_by_script(void);
void Reactivity_delete_relationship_of_entity_pair_used_by_script(void);
void Reactivity_delete_target_of_entity_pair_used_by_script(void);
void Reactivity_new_expr_children_kept_when_branch_changes(void);
void Reactivity_partial_assign_before_full_assign(void);

// Testsuite 'ConstVar'
void ConstVar_setup(void);
void ConstVar_get_bool(void);
void ConstVar_get_char(void);
void ConstVar_get_byte(void);
void ConstVar_get_u8(void);
void ConstVar_get_u16(void);
void ConstVar_get_u32(void);
void ConstVar_get_u64(void);
void ConstVar_get_i8(void);
void ConstVar_get_i16(void);
void ConstVar_get_i32(void);
void ConstVar_get_i64(void);
void ConstVar_get_f32(void);
void ConstVar_get_f64(void);
void ConstVar_get_uptr(void);
void ConstVar_get_iptr(void);
void ConstVar_get_string(void);
void ConstVar_get_string_is_owned(void);
void ConstVar_get_struct_w_string_is_owned(void);
void ConstVar_get_entity(void);
void ConstVar_get_id(void);
void ConstVar_get_struct(void);
void ConstVar_get_nested_struct(void);
void ConstVar_get_in_parent(void);
void ConstVar_get_from_script(void);
void ConstVar_get_not_found(void);
void ConstVar_get_not_a_const_var(void);
void ConstVar_get_w_invalid_size(void);
void ConstVar_get_w_invalid_type(void);
void ConstVar_get_i32_as_i64(void);
void ConstVar_get_i32_as_f64(void);
void ConstVar_get_f64_as_i32(void);
void ConstVar_get_u32_as_u64(void);
void ConstVar_get_u8_as_i32(void);
void ConstVar_get_bool_as_i32(void);
void ConstVar_get_i32_as_string(void);
void ConstVar_get_string_as_i32(void);
void ConstVar_get_struct_as_i32(void);
void ConstVar_get_i32_as_struct(void);
void ConstVar_get_struct_as_other_struct(void);
void ConstVar_nested_const_shadows_export_const(void);
void ConstVar_get_from_stage(void);
void ConstVar_get_struct_from_stage(void);
void ConstVar_copy_string_and_set_from_json(void);
void ConstVar_named_as_builtin_any_entity(void);
void ConstVar_redeclare_in_scope(void);

// Testsuite 'SkipUnknown'
void SkipUnknown_setup(void);
void SkipUnknown_unknown_tag(void);
void SkipUnknown_unknown_component_w_value(void);
void SkipUnknown_unknown_component_w_nested_value(void);
void SkipUnknown_unknown_component_in_scope(void);
void SkipUnknown_unknown_pair(void);
void SkipUnknown_unknown_member_on_known_component(void);
void SkipUnknown_unknown_nested_member_on_known_component(void);
void SkipUnknown_unknown_function_in_expr(void);
void SkipUnknown_unknown_vector_in_for(void);
void SkipUnknown_unknown_function_in_for(void);
void SkipUnknown_warn_once_per_name(void);
void SkipUnknown_warn_per_distinct_name(void);
void SkipUnknown_warn_unresolved_entity_in_value(void);
void SkipUnknown_strict_unknown_tag_errors(void);
void SkipUnknown_strict_unknown_member_errors(void);
void SkipUnknown_skip_unknown_disabled_after_enable(void);
void SkipUnknown_no_placeholder_then_strict_load(void);
void SkipUnknown_template_w_unknown_component(void);
void SkipUnknown_template_child_w_unknown_component(void);
void SkipUnknown_isa_unresolved_errors(void);
void SkipUnknown_eval_desc(void);
void SkipUnknown_managed_script_desc(void);
void SkipUnknown_managed_script_strict_errors(void);
void SkipUnknown_unknown_with_tag(void);
void SkipUnknown_template_w_unknown_prop_type_w_default(void);
void SkipUnknown_template_w_unknown_prop_type_no_default(void);
void SkipUnknown_template_w_unknown_prop_type_in_for(void);
void SkipUnknown_template_w_unknown_prop_type_in_expr(void);
void SkipUnknown_template_w_unknown_prop_type_set_at_instantiate(void);
void SkipUnknown_template_w_unknown_const_type(void);
void SkipUnknown_const_w_unresolved_function_initializer(void);
void SkipUnknown_strict_unknown_prop_type_errors(void);
void SkipUnknown_managed_script_skip_unknown_after_table_change(void);
void SkipUnknown_unknown_using(void);
void SkipUnknown_strict_unknown_using_errors(void);
void SkipUnknown_unknown_fn_param_type(void);
void SkipUnknown_unknown_fn_return_type(void);
void SkipUnknown_strict_unknown_fn_param_type_errors(void);
void SkipUnknown_unknown_component_read_member_in_expr(void);
void SkipUnknown_unknown_component_read_member_in_interpolated_string(void);
void SkipUnknown_unknown_component_read_member_in_binary_expr(void);
void SkipUnknown_unknown_component_read_member_in_fn_arg(void);
void SkipUnknown_unknown_component_read_member_in_if(void);
void SkipUnknown_unknown_component_read_member_in_for(void);
void SkipUnknown_unknown_component_read_member_in_template(void);
void SkipUnknown_template_w_unknown_prop_type_member_in_interpolated_string(void);
void SkipUnknown_unknown_component_on_known_entity_member(void);
void SkipUnknown_unknown_component_on_known_entity_member_in_string(void);
void SkipUnknown_unknown_member_on_known_component_read(void);
void SkipUnknown_unknown_member_on_known_component_read_in_string(void);
void SkipUnknown_known_component_read_member_in_string(void);
void SkipUnknown_strict_unknown_member_on_known_component_read_errors(void);
void SkipUnknown_template_unresolved_base_errors(void);
void SkipUnknown_warn_once_for_unknown_using(void);
void SkipUnknown_unknown_fn_body_const(void);
void SkipUnknown_unknown_fn_body_const_type(void);
void SkipUnknown_unknown_fn_return_expr(void);
void SkipUnknown_unknown_emit_value_in_async(void);
void SkipUnknown_unknown_assign_expr_in_async(void);
void SkipUnknown_unknown_assign_entity_in_async(void);
void SkipUnknown_unknown_assign_index_in_async(void);
void SkipUnknown_call_function_registered_after_failed_eval(void);
void SkipUnknown_const_w_type_registered_after_eval(void);
void SkipUnknown_component_registered_after_eval(void);
void SkipUnknown_template_w_value_for_non_component(void);

// Testsuite 'StructInheritance'
void StructInheritance_setup(void);
void StructInheritance_paren_syntax(void);
void StructInheritance_paren_syntax_space_before_paren(void);
void StructInheritance_no_own_members(void);
void StructInheritance_no_own_members_newline_before_scope(void);
void StructInheritance_chain(void);
void StructInheritance_chain_w_padding(void);
void StructInheritance_two_derived(void);
void StructInheritance_base_w_padding(void);
void StructInheritance_set_component(void);
void StructInheritance_set_component_partial(void);
void StructInheritance_set_component_positional(void);
void StructInheritance_set_base_and_derived(void);
void StructInheritance_entity_to_json(void);
void StructInheritance_expr_run(void);
void StructInheritance_add_member_to_base_w_derived(void);
void StructInheritance_base_defined_in_c(void);
void StructInheritance_derived_defined_in_c(void);
void StructInheritance_base_in_module(void);
void StructInheritance_base_w_using(void);
void StructInheritance_derived_as_member(void);
void StructInheritance_base_w_string_member(void);
void StructInheritance_base_w_array_member(void);
void StructInheritance_duplicate_member_paren(void);
void StructInheritance_duplicate_member_block(void);
void StructInheritance_base_not_a_struct(void);
void StructInheritance_self_inherit(void);
void StructInheritance_inheritance_cycle(void);
void StructInheritance_base_is_prefab(void);
void StructInheritance_base_is_enum(void);
void StructInheritance_base_is_primitive(void);
void StructInheritance_base_unresolved(void);
void StructInheritance_base_declared_after_derived(void);
void StructInheritance_run_script_twice(void);
void StructInheritance_managed_script_update(void);
void StructInheritance_managed_script_update_add_member(void);
void StructInheritance_query_derived(void);
void StructInheritance_derived_in_nested_scope(void);
void StructInheritance_derived_member_access_in_expr(void);
void StructInheritance_multiple_bases(void);
void StructInheritance_assign_derived_to_base_const(void);
void StructInheritance_assign_derived_to_base_const_member_access(void);
void StructInheritance_assign_derived_to_base_const_chain(void);
void StructInheritance_assign_derived_to_base_const_w_string(void);
void StructInheritance_assign_derived_to_base_prop(void);
void StructInheritance_assign_derived_to_base_prop_at_instantiate(void);
void StructInheritance_assign_derived_to_base_mut(void);
void StructInheritance_assign_derived_to_base_component(void);
void StructInheritance_assign_derived_to_base_component_in_template(void);
void StructInheritance_assign_derived_to_base_nested_member(void);
void StructInheritance_assign_derived_to_base_nested_member_const(void);
void StructInheritance_assign_derived_to_base_with(void);
void StructInheritance_assign_derived_to_base_expr_run(void);
void StructInheritance_assign_base_to_derived_fails(void);
void StructInheritance_assign_base_to_derived_component_fails(void);
void StructInheritance_assign_unrelated_struct_fails(void);
void StructInheritance_assign_unrelated_struct_prop_fails(void);
void StructInheritance_empty_base(void);
void StructInheritance_empty_base_empty_derived(void);

// Testsuite 'TemplateParent'
void TemplateParent_setup(void);
void TemplateParent_props(void);
void TemplateParent_muts(void);
void TemplateParent_mut_from_prop(void);
void TemplateParent_masking(void);
void TemplateParent_inheritance(void);
void TemplateParent_inherited_constraint(void);
void TemplateParent_radio_group(void);
void TemplateParent_missing_parent(void);
void TemplateParent_wrong_parent(void);
void TemplateParent_invalid_constraint(void);
void TemplateParent_duplicate_constraint(void);
void TemplateParent_empty_base(void);
void TemplateParent_parent_before_base(void);
void TemplateParent_nested_members(void);
void TemplateParent_multiple_instances(void);
void TemplateParent_qualified_assignment(void);
void TemplateParent_async_mut_read(void);
void TemplateParent_assign_prop(void);
void TemplateParent_assign_masked_const(void);
void TemplateParent_conflicting_constraint(void);
void TemplateParent_unknown_constraint(void);
void TemplateParent_parent_is_immediate(void);
void TemplateParent_radio_events(void);
void TemplateParent_anonymous_instances(void);
void TemplateParent_native_instantiation(void);
void TemplateParent_non_fragmenting_parent(void);
void TemplateParent_missing_constraint_name(void);
void TemplateParent_unknown_member(void);
void TemplateParent_assign_unknown_member(void);

// Testsuite 'TemplateInheritance'
void TemplateInheritance_setup(void);
void TemplateInheritance_base_template_prop(void);
void TemplateInheritance_base_template_two_props(void);
void TemplateInheritance_base_template_no_own_props(void);
void TemplateInheritance_base_template_prop_default(void);
void TemplateInheritance_base_template_prop_default_in_body(void);
void TemplateInheritance_base_template_prop_set_at_instantiate(void);
void TemplateInheritance_base_template_prop_w_expr_default(void);
void TemplateInheritance_base_template_body(void);
void TemplateInheritance_base_template_string_prop(void);
void TemplateInheritance_base_template_entity_prop(void);
void TemplateInheritance_base_struct(void);
void TemplateInheritance_base_component_defined_in_c(void);
void TemplateInheritance_chain(void);
void TemplateInheritance_chain_props_in_body(void);
void TemplateInheritance_chain_partial_defaults(void);
void TemplateInheritance_chain_defaults_in_body(void);
void TemplateInheritance_two_derived(void);
void TemplateInheritance_base_prop_change_updates_instance(void);
void TemplateInheritance_base_prop_used_by_derived_prop_default(void);
void TemplateInheritance_base_w_mut(void);
void TemplateInheritance_derived_w_mut(void);
void TemplateInheritance_derived_prop_same_name_as_base(void);
void TemplateInheritance_base_not_a_struct(void);
void TemplateInheritance_delete_base_template(void);
void TemplateInheritance_mut_shadows_base_prop(void);
void TemplateInheritance_base_w_anonymous_array_member(void);
void TemplateInheritance_base_w_count_one_array_member(void);
void TemplateInheritance_base_is_prefab(void);
void TemplateInheritance_base_is_enum(void);
void TemplateInheritance_base_unresolved(void);
void TemplateInheritance_base_declared_after_derived(void);
void TemplateInheritance_self_inherit(void);
void TemplateInheritance_missing_base_name(void);
void TemplateInheritance_newline_before_scope(void);
void TemplateInheritance_no_space_around_colon(void);
void TemplateInheritance_base_in_module(void);
void TemplateInheritance_base_in_module_path(void);
void TemplateInheritance_base_in_separate_script(void);
void TemplateInheritance_run_script_twice(void);
void TemplateInheritance_managed_script_update(void);
void TemplateInheritance_managed_script_update_base_default(void);
void TemplateInheritance_ast_to_str(void);
void TemplateInheritance_derived_instance_json(void);
void TemplateInheritance_derived_instance_set_from_c(void);
void TemplateInheritance_const_before_prop_in_derived(void);
void TemplateInheritance_const_after_prop_in_derived(void);
void TemplateInheritance_derived_from_template_w_captured_const(void);
void TemplateInheritance_derived_prop_override_base_default(void);
void TemplateInheritance_derived_prop_override_struct_default(void);
void TemplateInheritance_derived_prop_override_used_in_body(void);
void TemplateInheritance_derived_prop_override_chain(void);
void TemplateInheritance_derived_prop_override_wrong_type_fails(void);
void TemplateInheritance_derived_prop_override_no_default_fails(void);
void TemplateInheritance_base_body_default_props(void);
void TemplateInheritance_base_body_partial_props(void);
void TemplateInheritance_base_body_and_derived_body(void);
void TemplateInheritance_base_body_multi_level(void);
void TemplateInheritance_base_body_multi_level_default_props(void);
void TemplateInheritance_base_body_prop_override(void);
void TemplateInheritance_base_body_prop_override_provided_value(void);
void TemplateInheritance_base_body_prop_override_multi_level(void);
void TemplateInheritance_base_body_prop_override_multi_level_provided_value(void);
void TemplateInheritance_base_body_prop_change(void);
void TemplateInheritance_base_body_prop_change_multi_level(void);
void TemplateInheritance_derived_body_overrides_base_component(void);
void TemplateInheritance_base_body_children(void);
void TemplateInheritance_remove_derived_cleans_up_base_body(void);
void TemplateInheritance_base_mut_in_derived_body(void);
void TemplateInheritance_base_mut_and_derived_mut(void);
void TemplateInheritance_base_mut_multi_level(void);
void TemplateInheritance_base_mut_init_w_prop_override(void);
void TemplateInheritance_base_mut_set_from_c(void);
void TemplateInheritance_mut_shadows_base_mut(void);
void TemplateInheritance_prop_shadows_base_mut(void);
void TemplateInheritance_base_async_block(void);
void TemplateInheritance_base_async_block_default_props(void);
void TemplateInheritance_base_async_block_multi_level(void);
void TemplateInheritance_derived_async_block_assign_base_mut(void);
void TemplateInheritance_base_async_block_mut_change_keeps_derived_block(void);
void TemplateInheritance_base_async_block_prop_change_restarts(void);
void TemplateInheritance_base_async_block_remove_cancels(void);
void TemplateInheritance_base_async_block_delete_cancels(void);
void TemplateInheritance_base_async_block_two_instances(void);
void TemplateInheritance_template_update_w_base(void);
void TemplateInheritance_template_in_entity_scope_w_base(void);
void TemplateInheritance_template_in_entity_scope_w_base_body(void);
void TemplateInheritance_template_in_kind_entity_scope_w_base(void);
void TemplateInheritance_template_in_entity_scope_w_two_bases(void);
void TemplateInheritance_derived_refers_to_base_child(void);
void TemplateInheritance_template_switch_base_async_assigns_mut_of_new_template(void);
void TemplateInheritance_template_for_derived_struct_w_base_prop(void);
void TemplateInheritance_redefine_template(void);
void TemplateInheritance_inherit_from_queried_struct(void);
void TemplateInheritance_inherit_from_template_w_queried_mut(void);
void TemplateInheritance_derived_prop_override_array_w_base_elements(void);
void TemplateInheritance_change_last_element_of_inherited_array(void);
void TemplateInheritance_change_prop_after_delete_type_of_other_prop(void);

// Testsuite 'TemplateProp'
void TemplateProp_setup(void);
void TemplateProp_prop_template_type(void);
void TemplateProp_prop_template_type_default(void);
void TemplateProp_use_as_tag(void);
void TemplateProp_use_as_tag_dollar(void);
void TemplateProp_use_as_tag_default(void);
void TemplateProp_use_as_tag_on_instance(void);
void TemplateProp_use_w_initializer_partial(void);
void TemplateProp_use_w_initializer_partial_dollar(void);
void TemplateProp_use_w_initializer_full(void);
void TemplateProp_use_w_initializer_positional(void);
void TemplateProp_use_w_initializer_expr(void);
void TemplateProp_use_w_empty_initializer(void);
void TemplateProp_use_in_with(void);
void TemplateProp_use_in_with_dollar(void);
void TemplateProp_use_in_with_w_initializer(void);
void TemplateProp_use_in_with_w_positional_initializer(void);
void TemplateProp_member_access_in_expr(void);
void TemplateProp_member_access_in_binary_expr_w_loop_var(void);
void TemplateProp_prop_change_updates_children(void);
void TemplateProp_prop_change_from_c_updates_children(void);
void TemplateProp_multiple_template_props(void);
void TemplateProp_template_prop_w_other_props(void);
void TemplateProp_template_prop_w_string_member(void);
void TemplateProp_inherited_template_prop(void);
void TemplateProp_inherited_template_prop_dollar(void);
void TemplateProp_inherited_template_prop_chain(void);
void TemplateProp_prop_of_derived_template_type(void);
void TemplateProp_struct_prop_default_to_struct(void);
void TemplateProp_struct_prop_explicit_struct_default(void);
void TemplateProp_struct_prop_default_and_derived_template(void);
void TemplateProp_nested_template_instantiation(void);
void TemplateProp_template_prop_in_for_loop(void);
void TemplateProp_template_prop_in_if(void);
void TemplateProp_use_wo_template_keyword(void);
void TemplateProp_prop_wo_template_keyword_as_value(void);
void TemplateProp_type_not_a_template(void);
void TemplateProp_type_is_primitive(void);
void TemplateProp_type_unresolved(void);
void TemplateProp_type_is_self(void);
void TemplateProp_mut_template_type(void);
void TemplateProp_const_template_type(void);
void TemplateProp_missing_type_name(void);
void TemplateProp_use_as_pair_first(void);
void TemplateProp_use_as_pair_second(void);
void TemplateProp_use_as_pair_first_dollar(void);
void TemplateProp_use_as_entity_kind(void);
void TemplateProp_use_w_wrong_member(void);
void TemplateProp_run_script_twice(void);
void TemplateProp_managed_script_update(void);
void TemplateProp_ast_to_str(void);
void TemplateProp_instance_to_json(void);
void TemplateProp_pass_to_child_template_same_type(void);
void TemplateProp_pass_to_child_template_same_type_dollar(void);
void TemplateProp_pass_to_child_template_positional(void);
void TemplateProp_pass_to_child_template_w_expr(void);
void TemplateProp_pass_to_child_template_w_with(void);
void TemplateProp_pass_to_child_template_default(void);
void TemplateProp_pass_to_child_template_update(void);
void TemplateProp_pass_to_child_template_from_c(void);
void TemplateProp_pass_to_child_template_two_levels(void);
void TemplateProp_pass_to_child_template_and_use_in_outer(void);
void TemplateProp_pass_derived_to_child_template_base(void);
void TemplateProp_pass_derived_to_child_template_base_positional(void);
void TemplateProp_pass_derived_to_child_template_base_w_with(void);
void TemplateProp_pass_derived_to_child_template_base_update(void);
void TemplateProp_pass_derived_to_child_template_derived(void);
void TemplateProp_pass_derived_to_child_template_base_two_levels(void);
void TemplateProp_pass_base_to_child_template_derived_fails(void);
void TemplateProp_pass_unrelated_to_child_template_fails(void);
void TemplateProp_interface_prop_invalid_value(void);
void TemplateProp_interface_prop_unrelated_template(void);
void TemplateProp_interface_prop_missing_value_defaults_to_interface(void);
void TemplateProp_interface_prop_empty_initializer(void);
void TemplateProp_interface_prop_in_with_w_initializer(void);
void TemplateProp_interface_prop_dollar_initializer(void);
void TemplateProp_interface_prop_self_template(void);
void TemplateProp_interface_prop_instantiates_passed_template(void);
void TemplateProp_interface_prop_paren_syntax(void);
void TemplateProp_interface_prop_false_branch(void);
void TemplateProp_interface_prop_with_other_components(void);
void TemplateProp_interface_prop_default_template(void);
void TemplateProp_interface_prop_default_overridden(void);
void TemplateProp_interface_prop_default_overridden_from_c(void);
void TemplateProp_interface_prop_as_tag(void);
void TemplateProp_interface_prop_as_tag_instantiates(void);
void TemplateProp_interface_prop_from_c(void);
void TemplateProp_interface_prop_change_template(void);
void TemplateProp_interface_prop_not_derived_fails(void);
void TemplateProp_interface_prop_not_template_fails(void);
void TemplateProp_interface_prop_unset_defaults_to_interface(void);
void TemplateProp_interface_prop_unknown_member_fails(void);
void TemplateProp_bool_prop_mul_flt_member(void);
void TemplateProp_bool_prop_in_flt_member_initializer(void);
void TemplateProp_bool_prop_mul_flt_member_const(void);
void TemplateProp_string_prop_in_const(void);
void TemplateProp_string_prop_in_2_consts(void);
void TemplateProp_string_prop_in_3_consts(void);
void TemplateProp_string_prop_in_const_w_adjacent_prop(void);
void TemplateProp_string_prop_in_chained_consts(void);
void TemplateProp_string_prop_in_consts_reassign(void);
void TemplateProp_string_prop_in_consts_deferred(void);
void TemplateProp_string_prop_in_consts_nested_template(void);
void TemplateProp_template_ref_call_empty(void);
void TemplateProp_template_ref_call_positional(void);
void TemplateProp_template_ref_call_positional_inherited(void);
void TemplateProp_template_ref_call_named(void);
void TemplateProp_template_ref_call_named_inherited_member(void);
void TemplateProp_template_ref_call_use_site_overrides(void);
void TemplateProp_template_ref_call_tag_form(void);
void TemplateProp_template_ref_call_in_with(void);
void TemplateProp_template_ref_call_default(void);
void TemplateProp_template_ref_call_w_const(void);
void TemplateProp_template_ref_call_w_prop_expr(void);
void TemplateProp_template_ref_call_update(void);
void TemplateProp_template_ref_call_from_c_w_value(void);
void TemplateProp_template_ref_call_too_many_args_fails(void);
void TemplateProp_template_ref_call_unknown_member_fails(void);
void TemplateProp_template_ref_call_not_derived_fails(void);
void TemplateProp_template_ref_call_not_template_fails(void);
void TemplateProp_template_ref_call_ast_to_str(void);
void TemplateProp_template_ref_call_to_json(void);
void TemplateProp_template_ref_nested_empty(void);
void TemplateProp_template_ref_nested_positional(void);
void TemplateProp_template_ref_nested_named(void);
void TemplateProp_template_ref_nested_multiple(void);
void TemplateProp_template_ref_nested_update(void);
void TemplateProp_template_ref_nested_default(void);
void TemplateProp_any_prop_template_value(void);
void TemplateProp_any_prop_template_call_value(void);
void TemplateProp_any_prop_struct_value(void);
void TemplateProp_any_prop_default_template(void);
void TemplateProp_any_prop_default_struct(void);
void TemplateProp_any_prop_in_with(void);
void TemplateProp_any_prop_update(void);
void TemplateProp_any_prop_vector(void);
void TemplateProp_any_prop_from_c(void);
void TemplateProp_any_prop_ast_to_str(void);
void TemplateProp_any_prop_missing_value_fails(void);
void TemplateProp_any_prop_initializer_fails(void);
void TemplateProp_any_prop_with_initializer_fails(void);
void TemplateProp_any_prop_not_struct_fails(void);
void TemplateProp_any_prop_mut_fails(void);
void TemplateProp_template_ref_prop_call_as_template_arg(void);
void TemplateProp_derived_template_inherits_base_defaults(void);
void TemplateProp_template_interface_prop_default(void);
void TemplateProp_template_interface_prop_call_as_template_arg(void);
void TemplateProp_empty_struct_base(void);
void TemplateProp_empty_struct_interface_prop(void);
void TemplateProp_empty_struct_interface_prop_as_template_arg(void);
void TemplateProp_empty_struct_in_interface_scope(void);
void TemplateProp_empty_template_base(void);
void TemplateProp_empty_template_interface_prop(void);
void TemplateProp_empty_template_in_interface_scope(void);
void TemplateProp_prop_default_from_nested_struct_const(void);
void TemplateProp_prop_default_from_nested_struct_const_member(void);
void TemplateProp_interface_prop_deleted_template(void);
void TemplateProp_interface_prop_as_tag_deleted_template(void);
void TemplateProp_prop_w_own_template_type(void);
void TemplateProp_prop_redeclared_in_nested_scope(void);
void TemplateProp_mut_redeclared_in_with_scope(void);
void TemplateProp_interface_prop_partial_assign_existing_component(void);

// Testsuite 'TemplateVectorProp'
void TemplateVectorProp_setup(void);
void TemplateVectorProp_declaration_w_default(void);
void TemplateVectorProp_declaration_wo_default(void);
void TemplateVectorProp_count(void);
void TemplateVectorProp_index_instantiate_w_initializer(void);
void TemplateVectorProp_index_tag_form(void);
void TemplateVectorProp_index_tag_form_instantiates(void);
void TemplateVectorProp_index_empty_initializer(void);
void TemplateVectorProp_pass_element_to_interface_prop(void);
void TemplateVectorProp_iterate_w_for(void);
void TemplateVectorProp_index_by_rng(void);
void TemplateVectorProp_override_kind_syntax(void);
void TemplateVectorProp_override_component_syntax(void);
void TemplateVectorProp_native_set_id(void);
void TemplateVectorProp_expr_run_props(void);
void TemplateVectorProp_index_out_of_range_fails(void);
void TemplateVectorProp_index_empty_vector_fails(void);
void TemplateVectorProp_default_not_derived_fails(void);
void TemplateVectorProp_value_not_derived_fails(void);
void TemplateVectorProp_value_not_derived_from_c_fails(void);
void TemplateVectorProp_template_type_vector(void);
void TemplateVectorProp_bare_vector_prop_as_component_fails(void);
void TemplateVectorProp_reactive_prop_change(void);
void TemplateVectorProp_reactive_prop_change_from_script(void);
void TemplateVectorProp_nested_template(void);
void TemplateVectorProp_template_inheritance(void);
void TemplateVectorProp_index_in_interpolated_string(void);
void TemplateVectorProp_collection_value_still_parses(void);
void TemplateVectorProp_to_str(void);
void TemplateVectorProp_template_ref_call_default(void);
void TemplateVectorProp_template_ref_call_positional(void);
void TemplateVectorProp_template_ref_call_instance(void);
void TemplateVectorProp_template_ref_call_tag_form(void);
void TemplateVectorProp_template_ref_call_iterate_w_for(void);
void TemplateVectorProp_template_ref_call_pass_element_to_interface_prop(void);
void TemplateVectorProp_template_ref_call_index_in_interpolated_string(void);
void TemplateVectorProp_template_ref_call_update(void);
void TemplateVectorProp_template_ref_from_c_w_value(void);
void TemplateVectorProp_template_ref_call_nested(void);
void TemplateVectorProp_template_ref_call_nested_ref(void);
void TemplateVectorProp_template_ref_call_not_derived_fails(void);

// Testsuite 'Scenario'
void Scenario_setup(void);
void Scenario_rocket_instantiate(void);
void Scenario_rocket_partial_loaded(void);
void Scenario_rocket_partial_fuel(void);
void Scenario_rocket_partial_engines(void);
void Scenario_rocket_partial_valid_toggle_twice(void);
void Scenario_rocket_many_instances_independent(void);
void Scenario_bunny_partial_value(void);
void Scenario_bunny_partial_branch(void);
void Scenario_gauge_partial_text_and_frac(void);
void Scenario_nested_template_reeval_keeps_children(void);
void Scenario_template_tree_annotation_applies_to_instances(void);
void Scenario_ir_and_ast_instances_coexist(void);
void Scenario_traffic_car_blinkers(void);
void Scenario_traffic_streetlamp_daylight(void);

// Testsuite 'Edit'
void Edit_setup(void);
void Edit_source_entity(void);
void Edit_source_entity_w_scope(void);
void Edit_source_entity_w_kind(void);
void Edit_source_entity_w_kind_scope(void);
void Edit_source_entity_w_base(void);
void Edit_source_entity_w_base_scope(void);
void Edit_source_entity_w_paren(void);
void Edit_source_entity_w_paren_scope(void);
void Edit_source_anonymous_entity(void);
void Edit_source_child_entity(void);
void Edit_source_entity_w_trailing_comment(void);
void Edit_source_entity_in_with_scope(void);
void Edit_source_template_instance(void);
void Edit_source_template_body_entity(void);
void Edit_source_for_loop_entity(void);
void Edit_source_foreign_entity(void);
void Edit_source_unknown_entity(void);
void Edit_source_entity_declared_twice(void);
void Edit_source_include_entity(void);
void Edit_source_managed_script(void);
void Edit_source_line_column(void);
void Edit_source_component_stmt_ends(void);
void Edit_set_named_initializer(void);
void Edit_set_positional_initializer(void);
void Edit_set_positional_enum_map(void);
void Edit_set_empty_initializer(void);
void Edit_set_partial_initializer(void);
void Edit_set_multi_line_initializer(void);
void Edit_set_value_form(void);
void Edit_set_collection_form(void);
void Edit_set_paren_initializer(void);
void Edit_set_preserves_comments(void);
void Edit_set_preserves_blank_lines_and_indent(void);
void Edit_set_tabs_indent(void);
void Edit_set_append_to_existing_scope(void);
void Edit_set_append_to_empty_scope(void);
void Edit_set_append_no_scope(void);
void Edit_set_append_w_using(void);
void Edit_set_append_w_module(void);
void Edit_set_expr(void);
void Edit_set_expr_append(void);
void Edit_set_nested_child(void);
void Edit_set_anonymous_entity(void);
void Edit_set_in_with_scope(void);
void Edit_set_float_roundtrip(void);
void Edit_set_template_body_entity(void);
void Edit_set_for_loop_entity_fails(void);
void Edit_set_foreign_entity_fails(void);
void Edit_set_twice_same_component(void);
void Edit_remove_component(void);
void Edit_remove_component_multi_line(void);
void Edit_remove_missing_component(void);
void Edit_remove_tag(void);
void Edit_delete_first(void);
void Edit_delete_w_annotation(void);
void Edit_custom_annotation(void);
void Edit_delete_w_custom_annotation(void);
void Edit_function_w_annotation(void);
void Edit_remove_component_second_block(void);
void Edit_delete_middle(void);
void Edit_delete_last(void);
void Edit_delete_nested_child(void);
void Edit_delete_entity_w_edits_inside(void);
void Edit_delete_w_trailing_comment(void);
void Edit_delete_preserves_preceding_comment(void);
void Edit_multiple_edits_one_apply(void);
void Edit_apply_twice_same_result(void);
void Edit_apply_result_runs(void);
void Edit_apply_deleted_entity_gone(void);
void Edit_apply_no_edits(void);
void Edit_set_in_module_script(void);
void Edit_set_replaces_tag_stmt(void);
void Edit_set_f32_shortest_repr(void);
void Edit_set_f32_integral_no_fraction(void);
void Edit_set_f32_negative_zero(void);
void Edit_set_f32_third(void);
void Edit_set_f32_small_exponent(void);
void Edit_set_f32_roundtrips_in_script(void);
void Edit_set_f64_shortest_repr(void);
void Edit_delete_blank_line_before_and_after(void);
void Edit_delete_blank_line_first_in_file(void);
void Edit_delete_blank_line_last_in_file(void);
void Edit_delete_blank_line_first_in_scope(void);
void Edit_delete_blank_line_last_in_scope(void);
void Edit_delete_blank_line_middle_in_scope(void);
void Edit_delete_blank_line_only_after(void);
void Edit_delete_blank_line_only_before(void);
void Edit_source_two_managed_code_scripts(void);
void Edit_edit_two_managed_code_scripts(void);
void Edit_source_two_managed_file_scripts(void);
void Edit_include_creates_managed_script(void);
void Edit_include_resolves_relative_to_script_dir(void);
void Edit_include_edit_applies_to_included_file(void);
void Edit_include_parent_update_keeps_included_script(void);
void Edit_include_update_included_script(void);
void Edit_include_clear_parent_keeps_included_script(void);
void Edit_entity_owner_plain(void);
void Edit_entity_owner_no_script(void);
void Edit_entity_owner_unmanaged_script(void);
void Edit_entity_owner_for_loop_entity(void);
void Edit_delete_recorded_before_entity_deleted(void);
void Edit_clear_delete_after_entity_deleted(void);
void Edit_clear_set(void);
void Edit_clear_unknown_edit(void);
void Edit_set_after_clear(void);
void Edit_count_edits(void);
void Edit_set_for_recreated_entity_after_clear(void);
void Edit_from_scene_no_changes(void);
void Edit_from_scene_no_changes_float_literal(void);
void Edit_from_scene_changed_value(void);
void Edit_from_scene_changed_value_named(void);
void Edit_from_scene_preserves_layout(void);
void Edit_from_scene_changed_child(void);
void Edit_from_scene_multiple_entities(void);
void Edit_from_scene_partial_initializer(void);
void Edit_from_scene_updates_entities(void);
void Edit_from_scene_skip_variable_expr(void);
void Edit_from_scene_skip_removed_component(void);
void Edit_from_scene_skip_added_component(void);
void Edit_from_scene_skip_deleted_component(void);
void Edit_from_scene_skip_template_body(void);
void Edit_from_scene_pair(void);
void Edit_from_scene_not_a_script(void);
void Edit_save(void);
void Edit_save_no_filename(void);
void Edit_save_not_a_script(void);
void Edit_set_append_no_scope_two_components(void);
void Edit_set_append_no_scope_four_spaces(void);
void Edit_set_append_no_scope_tabs(void);
void Edit_set_append_to_one_line_scope_two_components(void);
void Edit_set_null_entity_member(void);
void Edit_set_null_entity_positional(void);
void Edit_source_entity_id_is_literal(void);
void Edit_source_entity_id_expr_not_literal(void);
void Edit_set_member_of_vector_element(void);
void Edit_set_member_through_value(void);
void Edit_set_long_value_one_line(void);
void Edit_set_wraps_long_value(void);
void Edit_set_wraps_nested_value(void);
void Edit_set_member_wraps_long_value(void);
void Edit_set_member_wraps_in_multi_line_value(void);
void Edit_set_f32_member_shortest(void);
void Edit_set_member_newline_separated(void);
void Edit_set_member_newline_separated_positional(void);
void Edit_set_member_newline_separated_array(void);
void Edit_set_member_newline_separated_negative(void);
void Edit_set_member_newline_separated_operator(void);
void Edit_set_member_newline_separated_string(void);
void Edit_set_member_newline_separated_nested(void);
void Edit_set_member_newline_separated_comment(void);
void Edit_set_member_newline_separated_add(void);
void Edit_set_member_add_after_comment(void);
void Edit_set_member_newline_separated_vector_element(void);
void Edit_set_member_newline_separated_vector_struct_element(void);
void Edit_source_char_literal(void);
void Edit_set_member_after_char_literal(void);
void Edit_from_scene_changed_value_w_char_literal(void);
void Edit_rename_entity(void);
void Edit_rename_entity_w_kind(void);
void Edit_rename_instance(void);
void Edit_set_member_empty_path_on_tag(void);
void Edit_lookup_in_scope(void);
void Edit_id_str_in_scope(void);
void Edit_set_names_component_in_scope(void);
void Edit_add_child_to_prefab_not_owned_by_script(void);
void Edit_set_parent_to_prefab_not_owned_by_script(void);

// Testsuite 'EditTemplate'
void EditTemplate_setup(void);
void EditTemplate_source_body_entity(void);
void EditTemplate_source_body_entity_no_scope(void);
void EditTemplate_source_body_entity_nested(void);
void EditTemplate_source_body_entity_anonymous(void);
void EditTemplate_source_body_entity_in_with_scope(void);
void EditTemplate_source_body_entity_in_if_scope(void);
void EditTemplate_source_body_for_loop_entity(void);
void EditTemplate_source_body_entity_computed_name(void);
void EditTemplate_source_instance_stmt_has_no_template(void);
void EditTemplate_source_body_entity_two_instances(void);
void EditTemplate_source_nested_template_instance(void);
void EditTemplate_source_body_entity_other_script(void);
void EditTemplate_set_body_entity(void);
void EditTemplate_set_body_entity_replaces_prop_expr(void);
void EditTemplate_set_body_entity_empty_scope(void);
void EditTemplate_set_body_entity_via_either_instance(void);
void EditTemplate_delete_body_entity(void);
void EditTemplate_remove_body_entity_component(void);
void EditTemplate_edit_body_for_loop_entity_fails(void);
void EditTemplate_apply_update_all_instances(void);
void EditTemplate_apply_update_instance_override_wins(void);
void EditTemplate_apply_update_delete_removes_from_all(void);
void EditTemplate_entity_owner_body_entity(void);
void EditTemplate_entity_owner_body_entity_unmanaged(void);
void EditTemplate_source_template_in_included_file(void);
void EditTemplate_edit_template_in_included_file(void);
void EditTemplate_body_entity_template_pair_in_nested_scopes(void);
void EditTemplate_source_body_entity_nested_in_if_scope(void);
void EditTemplate_source_body_entity_in_else_scope(void);
void EditTemplate_source_body_entity_in_with_scope_nested(void);
void EditTemplate_entity_owner_nested_template_component_assignment(void);
void EditTemplate_entity_owner_body_entity_in_for_loop_rows(void);
void EditTemplate_source_body_entity_not_in_scene_script(void);
void EditTemplate_apply_update_body_entity_in_if_scope(void);
void EditTemplate_delete_body_entity_recorded_before_delete(void);
void EditTemplate_clear_delete_body_entity(void);
void EditTemplate_clear_set_body_entity(void);
void EditTemplate_apply_update_delete_body_entity_recorded_before_delete(void);
void EditTemplate_source_template(void);
void EditTemplate_source_template_other_script(void);
void EditTemplate_entity_owner_template(void);

// Testsuite 'Reload'
void Reload_setup(void);
void Reload_added_entity(void);
void Reload_changed_entity(void);
void Reload_removed_entity(void);
void Reload_removed_component(void);
void Reload_parse_error_keeps_world(void);
void Reload_parse_error_then_reload(void);
void Reload_from_file(void);
void Reload_from_file_removed_entity(void);
void Reload_from_file_parse_error_keeps_world(void);
void Reload_without_filename(void);
void Reload_not_a_script(void);
void Reload_keeps_entities_outside_script(void);
void Reload_saved_code_from_file(void);
void Reload_saved_code_from_code(void);
void Reload_undo(void);
void Reload_undo_same_code(void);
void Reload_undo_bounded(void);
void Reload_prefab_inherited_by_entity_of_other_script(void);
void Reload_prefab_inherited_by_entity_of_other_script_same_code(void);
void Reload_conditional_isa_of_other_script(void);
void Reload_entity_in_component_value_of_other_script(void);
void Reload_children_of_entity_of_other_script(void);
void Reload_using_scope_of_other_script(void);
void Reload_template_of_other_script(void);
void Reload_exported_const_of_other_script(void);
void Reload_function_of_other_script(void);
void Reload_transitive_dependents(void);
void Reload_dependent_evaluated_once(void);
void Reload_diamond_dependents(void);
void Reload_cyclic_dependents(void);
void Reload_failed_update_reevaluates_dependents(void);
void Reload_deleted_script_keeps_dependents(void);
void Reload_dependency_dropped_after_update(void);
void Reload_template_body_refs_entity_of_other_script(void);
void Reload_template_instance_refs_entity_of_instantiating_script(void);
void Reload_failed_dependent_evaluated_once_after_fix(void);
void Reload_recreate_deleted_script_w_function(void);
void Reload_redefine_function_of_deleted_script(void);
void Reload_function_of_deleted_script_is_deleted(void);
void Reload_redefine_function_of_other_script(void);
void Reload_recreate_deleted_script_w_template(void);
void Reload_redefine_template_of_deleted_script(void);
void Reload_delete_script_deletes_its_entities(void);
void Reload_update_deletes_own_script_entity(void);
void Reload_delete_script_reevaluates_dependents(void);

// Testsuite 'Command'
void Command_setup(void);
void Command_session_init(void);
void Command_session_init_w_desc(void);
void Command_session_init_after_sessions_deleted(void);
void Command_get_session_outside_command(void);
void Command_get_session_in_command(void);
void Command_custom_command_optional_args(void);
void Command_custom_command_error(void);
void Command_history(void);
void Command_history_bounded(void);
void Command_history_results(void);
void Command_history_results_bounded(void);
void Command_history_results_deleted_scope(void);
void Command_clear(void);
void Command_clear_results(void);
void Command_invalid_session(void);
void Command_unknown_command(void);
void Command_empty_command(void);
void Command_too_many_args(void);
void Command_missing_arg(void);
void Command_invalid_arg(void);
void Command_invalid_arg_backtick_string(void);
void Command_quoted_arg(void);
void Command_quoted_arg_w_escape(void);
void Command_backtick_arg(void);
void Command_unterminated_quote(void);
void Command_grouped_arg(void);
void Command_unbalanced_group(void);
void Command_lookup_relative_to_scope(void);
void Command_command_does_not_set_scope(void);
void Command_singleton_arg(void);
void Command_singleton_arg_no_component(void);
void Command_pair_arg(void);
void Command_help(void);
void Command_help_command(void);
void Command_help_unknown(void);
void Command_ls(void);
void Command_ls_root(void);
void Command_ls_session_scope(void);
void Command_invalid_entity(void);
void Command_tree(void);
void Command_tree_root_skips_flecs(void);
void Command_cat(void);
void Command_cat_exported_var(void);
void Command_set_exported_mut_var_value_of_other_type(void);
void Command_schema(void);
void Command_schema_not_a_type(void);
void Command_schema_value(void);
void Command_set_ctor_illegal(void);
void Command_emit_ctor_illegal(void);
void Command_emit_wildcard_event(void);
void Command_schema_value_ctor_illegal(void);
void Command_cd_pwd(void);
void Command_cd_parent(void);
void Command_cd_parent_parent(void);
void Command_cd_parent_sibling(void);
void Command_cd_parent_sibling_child(void);
void Command_cd_parent_at_root(void);
void Command_cd_current(void);
void Command_cd_relative_not_found(void);
void Command_ls_parent(void);
void Command_get(void);
void Command_get_not_present(void);
void Command_get_copy_illegal(void);
void Command_get_copy_illegal_component(void);
void Command_set(void);
void Command_set_partial(void);
void Command_set_nested_partial(void);
void Command_set_invalid_value(void);
void Command_modified(void);
void Command_modified_not_present(void);
void Command_modified_copy_illegal(void);
void Command_modified_copy_illegal_component(void);
void Command_emit(void);
void Command_emit_value(void);
void Command_emit_value_no_type(void);
void Command_add_remove(void);
void Command_add_childof_cycle(void);
void Command_add_isa_cycle(void);
void Command_new(void);
void Command_new_in_scope(void);
void Command_new_existing(void);
void Command_delete(void);
void Command_mv(void);
void Command_mv_errors(void);
void Command_mv_wildcard_parent(void);
void Command_man(void);
void Command_eval(void);
void Command_eval_error(void);
void Command_query(void);
void Command_query_error(void);
void Command_quit(void);
void Command_find(void);
void Command_find_root_skips_flecs(void);
void Command_grep(void);
void Command_grep_i(void);
void Command_scripts(void);
void Command_scripts_unsaved(void);
void Command_script_read(void);
void Command_script_read_not_a_script(void);
void Command_script_grep(void);
void Command_script_where(void);
void Command_script_where_not_declared(void);
void Command_script_where_template(void);
void Command_script_get(void);
void Command_script_get_not_declared(void);
void Command_script_get_member(void);
void Command_script_set_member(void);
void Command_script_set_member_multiline(void);
void Command_script_set_member_error(void);
void Command_script_insert(void);
void Command_script_insert_in_script(void);
void Command_script_insert_error(void);
void Command_script_errors(void);
void Command_script_replace(void);
void Command_script_replace_not_found(void);
void Command_script_replace_multiple(void);
void Command_script_replace_all(void);
void Command_script_write(void);
void Command_script_write_in_scope(void);
void Command_script_patch(void);
void Command_script_patch_anchor(void);
void Command_script_patch_insert_after_anchor(void);
void Command_script_patch_multiple_hunks(void);
void Command_script_patch_no_match(void);
void Command_script_patch_ambiguous(void);
void Command_script_patch_all_or_nothing(void);
void Command_script_patch_anchor_not_found(void);
void Command_script_edit_reload_error(void);
void Command_script_set(void);
void Command_script_set_not_declared(void);
void Command_script_set_edit_width(void);
void Command_script_set_ctor_illegal(void);
void Command_script_remove(void);
void Command_script_remove_zero_component(void);
void Command_script_delete(void);
void Command_script_sync(void);
void Command_script_diff(void);
void Command_script_diff_patch_roundtrip(void);
void Command_script_save(void);
void Command_script_save_conflict(void);
void Command_script_disk_changed(void);
void Command_script_save_as(void);
void Command_script_reload(void);
void Command_script_clear(void);
void Command_script_reset(void);
void Command_script_check(void);
void Command_script_undo(void);
void Command_focus_blur(void);
void Command_click(void);
void Command_press_release(void);
void Command_move_drag(void);
void Command_move_to_screen(void);
void Command_key(void);
void Command_key_plus(void);
void Command_invalid_button(void);
void Command_mouse_keyboard_event(void);
void Command_listeners(void);
void Command_call_from_script(void);
void Command_shell_singleton(void);
void Command_custom_command_path(void);
void Command_command_path_order(void);
void Command_help_command_modules(void);
void Command_help_custom_command_path(void);
void Command_nested_command(void);
void Command_nested_command_unknown(void);
void Command_help_nested_command(void);
void Command_usage_repeated_param(void);
void Command_no_command_paths(void);
void Command_command_path_from_script(void);
void Command_multi_command(void);
void Command_multi_command_no_whitespace(void);
void Command_multi_command_empty_commands(void);
void Command_multi_command_only_separators(void);
void Command_multi_command_stop_on_error(void);
void Command_multi_command_stop_on_parse_error(void);
void Command_multi_command_separator_in_argument(void);
void Command_multi_command_history(void);
void Command_multi_command_history_errors_per_command(void);
void Command_multi_command_help(void);
void Command_query_sparse(void);
void Command_query_derived_component(void);
void Command_script_update_emits_on_set(void);
void Command_script_save_emits_on_set(void);
void Command_script_reeval_error_emits_on_set(void);
void Command_script_errors_is_reactive(void);
void Command_scripts_is_reactive(void);
void Command_script_read_is_reactive(void);
void Command_script_get_is_reactive(void);
void Command_script_get_singleton(void);
void Command_script_get_singleton_not_declared(void);
void Command_script_set_singleton(void);
void Command_script_set_singleton_second_scope(void);
void Command_script_set_singleton_not_declared(void);
void Command_script_set_member_singleton(void);
void Command_script_remove_singleton(void);
void Command_script_remove_last_singleton(void);
void Command_script_rename(void);
void Command_script_insert_reindents(void);
void Command_async_command_immediate(void);
void Command_async_command_run_cannot_wait(void);
void Command_task_resolve(void);
void Command_task_reject(void);
void Command_task_cancel(void);
void Command_task_free_pending(void);
void Command_task_interleaved_history(void);
void Command_query_none_sparse(void);
void Command_script_reload_parse_error(void);
void Command_cd_from_script(void);
void Command_keyboard_event_var_arg(void);
void Command_rm_entity_w_on_delete_panic(void);

// Testsuite 'CommandResource'
void CommandResource_setup(void);
void CommandResource_lookup_type(void);
void CommandResource_create(void);
void CommandResource_create_multiple(void);
void CommandResource_create_default_content_type(void);
void CommandResource_create_empty(void);
void CommandResource_create_not_a_session(void);
void CommandResource_no_dir_without_resource(void);
void CommandResource_names_per_session(void);
void CommandResource_read(void);
void CommandResource_read_binary(void);
void CommandResource_read_unknown(void);
void CommandResource_read_other_session(void);
void CommandResource_read_not_a_session(void);
void CommandResource_delete_session(void);
void CommandResource_delete_session_keeps_other_session(void);
void CommandResource_world_fini(void);
void CommandResource_command_returns_resource(void);

// Testsuite 'SerializeType'
void SerializeType_struct(void);
void SerializeType_struct_w_deps(void);
void SerializeType_struct_w_array_member(void);
void SerializeType_struct_w_unit(void);
void SerializeType_struct_inheritance(void);
void SerializeType_enum(void);
void SerializeType_enum_underlying_type(void);
void SerializeType_bitmask(void);
void SerializeType_vector(void);
void SerializeType_array(void);
void SerializeType_map(void);
void SerializeType_scoped(void);
void SerializeType_shared_dep(void);
void SerializeType_builtin_dep(void);
void SerializeType_roundtrip(void);
void SerializeType_primitive(void);
void SerializeType_not_a_type(void);
void SerializeType_opaque_dep(void);
void SerializeType_typecache_struct_dep(void);
void SerializeType_unnamed_parent(void);
void SerializeType_unnamed_type(void);
void SerializeType_unnamed_type_w_parent(void);
void SerializeType_unnamed_dep(void);

// Testsuite 'ValueType'
void ValueType_setup(void);
void ValueType_const_primitive(void);
void ValueType_const_enum(void);
void ValueType_const_string(void);
void ValueType_const_struct_derived(void);
void ValueType_const_struct_type_only(void);
void ValueType_const_struct_unrelated(void);
void ValueType_const_unresolved_param(void);
void ValueType_const_param_on_non_value(void);
void ValueType_const_param_value(void);
void ValueType_const_as_component_w_initializer(void);
void ValueType_const_member_access(void);
void ValueType_const_vector_index(void);
void ValueType_const_vector_for(void);
void ValueType_const_vector_unrelated(void);
void ValueType_value_type_decl(void);
void ValueType_value_type_decl_unconstrained(void);
void ValueType_value_type_decl_self(void);
void ValueType_struct_member(void);
void ValueType_struct_member_type_only(void);
void ValueType_struct_member_unrelated(void);
void ValueType_template_prop_named_value_type(void);
void ValueType_template_prop_primitive(void);
void ValueType_template_prop_primitive_mismatch(void);
void ValueType_template_prop_enum(void);
void ValueType_template_prop_unconstrained_struct(void);
void ValueType_template_prop_unconstrained_primitive(void);
void ValueType_template_inherit_value_member_from_struct(void);
void ValueType_interpolate(void);
void ValueType_ptr_to_expr(void);
void ValueType_expr_roundtrip(void);
void ValueType_serialize_type(void);
void ValueType_ast_to_str(void);
void ValueType_const_member_on_primitive_value(void);
void ValueType_const_from_unconstrained(void);
void ValueType_template_call_on_primitive_value(void);
void ValueType_const_primitive_from_template(void);

// Testsuite 'AnonymousType'
void AnonymousType_setup(void);
void AnonymousType_const_vector(void);
void AnonymousType_const_array(void);
void AnonymousType_const_map(void);
void AnonymousType_const_map_named_args(void);
void AnonymousType_const_value_empty_args(void);
void AnonymousType_const_vector_of_value(void);
void AnonymousType_same_as_shorthand(void);
void AnonymousType_struct_member_map(void);
void AnonymousType_struct_member_value(void);
void AnonymousType_struct_member_value_unrelated(void);
void AnonymousType_struct_member_nested(void);
void AnonymousType_struct_member_w_count(void);
void AnonymousType_template_prop_map(void);
void AnonymousType_type_as_value(void);
void AnonymousType_same_args_same_type(void);
void AnonymousType_invalid_vector_args(void);
void AnonymousType_invalid_array_count(void);
void AnonymousType_invalid_map_key(void);
void AnonymousType_invalid_value_of_value(void);
void AnonymousType_args_on_non_kind(void);
void AnonymousType_value_component(void);
void AnonymousType_serialize_type(void);
void AnonymousType_serialize_type_roundtrip(void);
void AnonymousType_to_str_type_args(void);
void AnonymousType_invalid_type_arg(void);
void AnonymousType_struct_member_collection_shorthand(void);
void AnonymousType_struct_member_nested_collection_shorthand(void);
void AnonymousType_struct_member_shorthand_w_member_initializer(void);
void AnonymousType_struct_member_shorthand_w_local_type(void);
void AnonymousType_struct_member_shorthand_w_const_count(void);
void AnonymousType_type_arg_collection_shorthand(void);
void AnonymousType_named_type_collection_shorthand(void);
void AnonymousType_const_w_type_arg_collection_shorthand(void);
void AnonymousType_entity_value_collection_shorthand(void);
void AnonymousType_invalid_collection_shorthand_count(void);
void AnonymousType_collection_shorthand_on_non_type(void);

// Testsuite 'Lambda'
void Lambda_setup(void);
void Lambda_map_vector(void);
void Lambda_map_vector_single_line(void);
void Lambda_map_vector_w_index(void);
void Lambda_map_vector_literal(void);
void Lambda_map_vector_to_string(void);
void Lambda_map_string_vector(void);
void Lambda_map_array(void);
void Lambda_map_array_w_index(void);
void Lambda_map_empty_vector(void);
void Lambda_map_struct(void);
void Lambda_map_map(void);
void Lambda_map_map_w_key(void);
void Lambda_map_map_multiple(void);
void Lambda_map_empty_map(void);
void Lambda_map_values(void);
void Lambda_map_values_w_key(void);
void Lambda_map_values_empty(void);
void Lambda_filter_vector(void);
void Lambda_filter_vector_w_index(void);
void Lambda_filter_vector_none(void);
void Lambda_filter_vector_all(void);
void Lambda_filter_string_vector(void);
void Lambda_filter_array(void);
void Lambda_filter_empty_vector(void);
void Lambda_filter_map(void);
void Lambda_filter_map_w_key(void);
void Lambda_reduce_vector(void);
void Lambda_reduce_vector_w_init(void);
void Lambda_reduce_vector_w_index(void);
void Lambda_reduce_empty_vector(void);
void Lambda_reduce_empty_vector_w_init(void);
void Lambda_reduce_init_var(void);
void Lambda_reduce_init_other_type(void);
void Lambda_reduce_to_string(void);
void Lambda_reduce_string_vector(void);
void Lambda_reduce_array(void);
void Lambda_reduce_struct(void);
void Lambda_reduce_map(void);
void Lambda_reduce_map_w_key(void);
void Lambda_reduce_empty_map_w_init(void);
void Lambda_capture_var(void);
void Lambda_shadow_var(void);
void Lambda_nested(void);
void Lambda_nested_capture_outer_param(void);
void Lambda_chained(void);
void Lambda_chained_reduce(void);
void Lambda_in_for(void);
void Lambda_in_fn(void);
void Lambda_in_template(void);
void Lambda_in_match(void);
void Lambda_in_if(void);
void Lambda_sum_vector(void);
void Lambda_sum_w_lambda(void);
void Lambda_sum_w_index(void);
void Lambda_sum_empty(void);
void Lambda_sum_array(void);
void Lambda_sum_float(void);
void Lambda_sum_map(void);
void Lambda_sum_map_w_key(void);
void Lambda_sum_struct_member(void);
void Lambda_min_vector(void);
void Lambda_max_vector(void);
void Lambda_min_w_lambda(void);
void Lambda_max_w_lambda(void);
void Lambda_min_single(void);
void Lambda_max_float(void);
void Lambda_min_map(void);
void Lambda_max_map_w_key(void);
void Lambda_any_w_lambda(void);
void Lambda_any_w_lambda_false(void);
void Lambda_any_bools(void);
void Lambda_any_empty(void);
void Lambda_any_map_w_key(void);
void Lambda_all_w_lambda(void);
void Lambda_all_w_lambda_false(void);
void Lambda_all_bools(void);
void Lambda_all_empty(void);
void Lambda_count_w_lambda(void);
void Lambda_count_w_index(void);
void Lambda_count_map(void);
void Lambda_count_without_lambda(void);
void Lambda_filter_then_sum(void);
void Lambda_map_then_max(void);
void Lambda_sum_in_fn(void);
void Lambda_map_values_vector(void);
void Lambda_min_empty(void);
void Lambda_max_empty(void);
void Lambda_sum_strings(void);
void Lambda_min_w_string_lambda(void);
void Lambda_any_without_lambda_non_bool(void);
void Lambda_sum_non_collection(void);
void Lambda_sum_too_many_args(void);
void Lambda_count_too_many_args(void);
void Lambda_lambda_as_value(void);
void Lambda_lambda_as_function_arg(void);
void Lambda_lambda_unknown_method(void);
void Lambda_map_non_collection(void);
void Lambda_map_too_many_params(void);
void Lambda_reduce_too_few_params(void);
void Lambda_reduce_too_many_params(void);
void Lambda_duplicate_param(void);
void Lambda_map_too_many_args(void);
void Lambda_reduce_too_many_args(void);
void Lambda_reduce_init_before_lambda(void);
void Lambda_filter_non_bool(void);
void Lambda_body_without_braces(void);
void Lambda_unresolved_in_body(void);
void Lambda_param_out_of_scope(void);
void Lambda_reduce_lambda_init(void);
void Lambda_reduce_init_eval_error(void);
void Lambda_invalid_collection(void);
void Lambda_contains_not_comparable(void);
void Lambda_sort_by_not_comparable(void);
void Lambda_to_str(void);
void Lambda_map_to_typed_vector_var(void);
void Lambda_map_to_typed_mut_vector_var(void);

// Testsuite 'CollectionOps'
void CollectionOps_setup(void);
void CollectionOps_concat_vectors(void);
void CollectionOps_concat_vector_vars(void);
void CollectionOps_concat_typed_vector_literal(void);
void CollectionOps_concat_mixed_elem_types(void);
void CollectionOps_concat_array_vector(void);
void CollectionOps_concat_empty(void);
void CollectionOps_concat_string_vectors(void);
void CollectionOps_concat_struct_vectors(void);
void CollectionOps_concat_strings(void);
void CollectionOps_concat_string_literals(void);
void CollectionOps_concat_empty_strings(void);
void CollectionOps_concat_maps(void);
void CollectionOps_concat_string_w_number(void);
void CollectionOps_concat_vector_w_elem(void);
void CollectionOps_concat_incompatible_elems(void);
void CollectionOps_subtract_vectors(void);
void CollectionOps_slice_vector(void);
void CollectionOps_slice_array(void);
void CollectionOps_slice_var_bounds(void);
void CollectionOps_slice_enum_bounds(void);
void CollectionOps_slice_w_method(void);
void CollectionOps_slice_out_of_range(void);
void CollectionOps_slice_negative(void);
void CollectionOps_slice_reversed_bounds(void);
void CollectionOps_slice_non_collection(void);
void CollectionOps_append_compound(void);
void CollectionOps_append_self(void);
void CollectionOps_append_converts_elems(void);
void CollectionOps_append_string_compound(void);
void CollectionOps_append_local_mut(void);
void CollectionOps_append_member(void);
void CollectionOps_append_notifies(void);
void CollectionOps_slice_assign(void);
void CollectionOps_slice_assign_strings(void);
void CollectionOps_slice_assign_self(void);
void CollectionOps_slice_assign_array(void);
void CollectionOps_slice_assign_array_count_mismatch(void);
void CollectionOps_slice_assign_out_of_range(void);
void CollectionOps_slice_assign_not_last(void);
void CollectionOps_push(void);
void CollectionOps_push_struct(void);
void CollectionOps_push_string(void);
void CollectionOps_push_member_element(void);
void CollectionOps_push_local_mut(void);
void CollectionOps_push_in_function(void);
void CollectionOps_push_notifies(void);
void CollectionOps_push_template_mut(void);
void CollectionOps_push_component(void);
void CollectionOps_pop(void);
void CollectionOps_pop_string(void);
void CollectionOps_pop_empty(void);
void CollectionOps_pop_outside_async(void);
void CollectionOps_insert(void);
void CollectionOps_insert_out_of_range(void);
void CollectionOps_remove(void);
void CollectionOps_remove_out_of_range(void);
void CollectionOps_clear(void);
void CollectionOps_map_remove_clear(void);
void CollectionOps_push_const(void);
void CollectionOps_push_array(void);
void CollectionOps_push_map(void);
void CollectionOps_push_as_value(void);
void CollectionOps_push_wrong_arg_count(void);
void CollectionOps_push_wrong_type(void);
void CollectionOps_contains(void);
void CollectionOps_contains_struct(void);
void CollectionOps_index_of(void);
void CollectionOps_first_last(void);
void CollectionOps_first_empty(void);
void CollectionOps_reverse(void);
void CollectionOps_sort(void);
void CollectionOps_sort_w_lambda(void);
void CollectionOps_sort_empty(void);
void CollectionOps_contains_w_lambda(void);
void CollectionOps_index_of_map(void);
void CollectionOps_methods_in_async(void);
void CollectionOps_sort_odd_count(void);
void CollectionOps_concat_implicit_cast_elems(void);
void CollectionOps_pop_dollar_var(void);
void CollectionOps_push_component_var(void);
void CollectionOps_push_non_collection(void);
void CollectionOps_push_expression(void);
void CollectionOps_push_expression_element(void);
void CollectionOps_push_invalid_arg(void);
void CollectionOps_remove_wrong_arg_count(void);
void CollectionOps_insert_index_not_number(void);
void CollectionOps_contains_wrong_arg_count(void);
void CollectionOps_unknown_method(void);
void CollectionOps_slice_bound_not_number(void);
void CollectionOps_slice_invalid_bound(void);
void CollectionOps_slice_invalid_left(void);
void CollectionOps_slice_left_eval_error(void);
void CollectionOps_slice_from_eval_error(void);
void CollectionOps_slice_to_eval_error(void);
void CollectionOps_contains_arg_eval_error(void);
void CollectionOps_method_left_eval_error(void);
void CollectionOps_struct_value_map(void);
void CollectionOps_contains_invalid_arg(void);
void CollectionOps_reduce_invalid_init(void);
void CollectionOps_concat_invalid_right(void);
void CollectionOps_concat_map_different_types(void);
void CollectionOps_concat_map_w_vector(void);
void CollectionOps_push_arg_eval_error(void);
void CollectionOps_push_index_eval_error(void);
void CollectionOps_to_str(void);
void CollectionOps_single_elem_initializer_invalid(void);
void CollectionOps_copy_collection_elem_error(void);
void CollectionOps_push_number_to_enum_vector(void);
void CollectionOps_push_enum_to_number_vector(void);
void CollectionOps_push_float_to_enum_vector(void);
void CollectionOps_insert_float_to_enum_vector(void);
void CollectionOps_push_enum_to_float_vector(void);
void CollectionOps_contains_and_sort_type_wo_hooks(void);

// Testsuite 'Reconcile'
void Reconcile_setup(void);
void Reconcile_keep_entity_ids(void);
void Reconcile_reopened_struct_add_member(void);
void Reconcile_unchanged_component_not_set(void);
void Reconcile_remove_component(void);
void Reconcile_remove_tag(void);
void Reconcile_add_component(void);
void Reconcile_delete_undeclared_entity(void);
void Reconcile_rename_entity(void);
void Reconcile_keep_child_ids(void);
void Reconcile_child_order(void);
void Reconcile_conditional_entity_recreated(void);
void Reconcile_for_entity_recreated(void);
void Reconcile_anonymous_entity_recreated(void);
void Reconcile_prefab_change_updates_instance(void);
void Reconcile_prefab_add_component_updates_instance(void);
void Reconcile_prefab_remove_component_updates_instance(void);
void Reconcile_prefab_value_change_keeps_instance(void);
void Reconcile_prefab_child_value_change_keeps_instance(void);
void Reconcile_prefab_child_value_change_keeps_override(void);
void Reconcile_prefab_child_value_change_keeps_instance_in_other_script(void);
void Reconcile_prefab_new_child_instantiated(void);
void Reconcile_prefab_child_value_change_updates_inherited_component(void);
void Reconcile_prefab_child_value_change_keeps_values_script_did_not_change(void);
void Reconcile_change_base(void);
void Reconcile_with_block(void);
void Reconcile_change_var(void);
void Reconcile_template_instance(void);
void Reconcile_failed_update(void);
void Reconcile_restore_modified_value(void);
void Reconcile_empty_update_deletes_template_entities(void);
void Reconcile_update_restores_removed_tag(void);
void Reconcile_reload_keeps_runtime_child(void);
void Reconcile_reset_recreates_entity_w_runtime_child(void);
void Reconcile_reset_recreates_entity_w_runtime_grandchild(void);
void Reconcile_reset_keeps_entity_ids(void);
void Reconcile_reset_keeps_prefab_instance(void);
void Reconcile_reset_keeps_template_instance(void);
void Reconcile_reset_parse_error_keeps_world(void);
void Reconcile_prefab_add_child_updates_instance(void);
void Reconcile_prefab_remove_child_updates_instance(void);
void Reconcile_nested_prefab_add_child_updates_instance(void);
void Reconcile_parse_error_keeps_entities(void);
void Reconcile_eval_error_keeps_entities(void);
void Reconcile_eval_error_keeps_renamed_entity(void);
void Reconcile_runtime_error_keeps_entities(void);
void Reconcile_runtime_error_restores_exclusive_pair(void);
void Reconcile_runtime_error_then_update(void);
void Reconcile_eval_error_keeps_prefab_instance(void);
void Reconcile_eval_error_keeps_template_instance(void);
void Reconcile_reload_eval_error_keeps_entities(void);
void Reconcile_reload_unresolved_value_keeps_prefab_child(void);
void Reconcile_update_deletes_component_observed_by_ref_observer(void);
void Reconcile_update_deletes_base_of_template_in_use_on_foreign_entity(void);
void Reconcile_update_assign_member_of_inherited_component(void);
void Reconcile_update_add_component_to_prefab_and_assign_member_of_instance(void);
void Reconcile_update_own_struct_used_by_vector_const(void);
void Reconcile_update_own_nested_struct_used_by_const(void);
void Reconcile_delete_undeclared_prefab(void);

// Testsuite 'Ast'
void Ast_setup(void);
void Ast_root(void);
void Ast_custom_annotation(void);
void Ast_inspect_component(void);

bake_test_case Eval_testcases[] = {
    {
        "2_components_same_line_w_semicolon",
        Eval_2_components_same_line_w_semicolon
    },
    {
        "2_entities_same_line_w_semicolon",
        Eval_2_entities_same_line_w_semicolon
    },
    {
        "semicolon_after_scope_close",
        Eval_semicolon_after_scope_close
    },
    {
        "semicolon_after_scope_close_in_scope",
        Eval_semicolon_after_scope_close_in_scope
    },
    {
        "semicolon_after_if_scope",
        Eval_semicolon_after_if_scope
    },
    {
        "semicolon_after_with_scope",
        Eval_semicolon_after_with_scope
    },
    {
        "null",
        Eval_null
    },
    {
        "empty",
        Eval_empty
    },
    {
        "space",
        Eval_space
    },
    {
        "space_newline",
        Eval_space_newline
    },
    {
        "two_empty_newlines",
        Eval_two_empty_newlines
    },
    {
        "three_empty_newlines",
        Eval_three_empty_newlines
    },
    {
        "newline_trailing_space",
        Eval_newline_trailing_space
    },
    {
        "newline_trailing_spaces",
        Eval_newline_trailing_spaces
    },
    {
        "multiple_trailing_newlines",
        Eval_multiple_trailing_newlines
    },
    {
        "space_crlf",
        Eval_space_crlf
    },
    {
        "two_empty_crlfs",
        Eval_two_empty_crlfs
    },
    {
        "three_empty_crlfs",
        Eval_three_empty_crlfs
    },
    {
        "crlf_trailing_space",
        Eval_crlf_trailing_space
    },
    {
        "crlf_trailing_spaces",
        Eval_crlf_trailing_spaces
    },
    {
        "multiple_trailing_crlfs",
        Eval_multiple_trailing_crlfs
    },
    {
        "entity",
        Eval_entity
    },
    {
        "entity_newline",
        Eval_entity_newline
    },
    {
        "entity_crlf",
        Eval_entity_crlf
    },
    {
        "entity_w_core_name",
        Eval_entity_w_core_name
    },
    {
        "2_entities",
        Eval_2_entities
    },
    {
        "2_entities_crlf",
        Eval_2_entities_crlf
    },
    {
        "line_comment",
        Eval_line_comment
    },
    {
        "line_comment_before_stmt",
        Eval_line_comment_before_stmt
    },
    {
        "line_comment_after_stmt",
        Eval_line_comment_after_stmt
    },
    {
        "line_comment_between_stmt",
        Eval_line_comment_between_stmt
    },
    {
        "multiple_line_comment",
        Eval_multiple_line_comment
    },
    {
        "multiple_line_comment_w_newlines",
        Eval_multiple_line_comment_w_newlines
    },
    {
        "line_comment_after_stmt_same_line",
        Eval_line_comment_after_stmt_same_line
    },
    {
        "line_comment_before_scope_open",
        Eval_line_comment_before_scope_open
    },
    {
        "line_comment_after_newline_before_scope_open",
        Eval_line_comment_after_newline_before_scope_open
    },
    {
        "line_comment_after_newline_before_newline_scope_open",
        Eval_line_comment_after_newline_before_newline_scope_open
    },
    {
        "line_comment_multiple_before_newline_scope_open",
        Eval_line_comment_multiple_before_newline_scope_open
    },
    {
        "line_comment_after_newline_before_whitespace_newline_scope_open",
        Eval_line_comment_after_newline_before_whitespace_newline_scope_open
    },
    {
        "line_comment_after_newline_before_newline_scope_open_crlf",
        Eval_line_comment_after_newline_before_newline_scope_open_crlf
    },
    {
        "line_comment_before_multi_line_comment_before_scope_open",
        Eval_line_comment_before_multi_line_comment_before_scope_open
    },
    {
        "line_comment_after_newline_before_3_newline_scope_open",
        Eval_line_comment_after_newline_before_3_newline_scope_open
    },
    {
        "line_comment_after_newline_before_mixed_comment_newline_scope_open",
        Eval_line_comment_after_newline_before_mixed_comment_newline_scope_open
    },
    {
        "multi_line_comment_after_newline_before_mixed_comment_newline_scope_open",
        Eval_multi_line_comment_after_newline_before_mixed_comment_newline_scope_open
    },
    {
        "multi_line_comment_after_newline_before_mixed_comment_newline_scope_open_crlf",
        Eval_multi_line_comment_after_newline_before_mixed_comment_newline_scope_open_crlf
    },
    {
        "line_comment_after_newline_before_mixed_line_endings_scope_open",
        Eval_line_comment_after_newline_before_mixed_line_endings_scope_open
    },
    {
        "line_comment_after_newline_before_multiple_multi_line_comments_scope_open",
        Eval_line_comment_after_newline_before_multiple_multi_line_comments_scope_open
    },
    {
        "multi_line_comment",
        Eval_multi_line_comment
    },
    {
        "multi_line_comment_before_stmt",
        Eval_multi_line_comment_before_stmt
    },
    {
        "multi_line_comment_after_stmt",
        Eval_multi_line_comment_after_stmt
    },
    {
        "multi_line_comment_between_stmt",
        Eval_multi_line_comment_between_stmt
    },
    {
        "multiple_multi_line_comment",
        Eval_multiple_multi_line_comment
    },
    {
        "multiple_multi_line_comment_w_newlines",
        Eval_multiple_multi_line_comment_w_newlines
    },
    {
        "multi_line_comment_after_stmt_same_line",
        Eval_multi_line_comment_after_stmt_same_line
    },
    {
        "multi_line_comment_before_scope_open",
        Eval_multi_line_comment_before_scope_open
    },
    {
        "multi_line_comment_after_newline_before_scope_open",
        Eval_multi_line_comment_after_newline_before_scope_open
    },
    {
        "multi_line_comment_multiple_lines",
        Eval_multi_line_comment_multiple_lines
    },
    {
        "hierarchy_1_child",
        Eval_hierarchy_1_child
    },
    {
        "hierarchy_2_children",
        Eval_hierarchy_2_children
    },
    {
        "hierarchy_1_child_same_line",
        Eval_hierarchy_1_child_same_line
    },
    {
        "entity_after_hierarchy",
        Eval_entity_after_hierarchy
    },
    {
        "newline_before_scope_open",
        Eval_newline_before_scope_open
    },
    {
        "newline_w_whitespace_before_scope_open",
        Eval_newline_w_whitespace_before_scope_open
    },
    {
        "2_newline_before_scope_open",
        Eval_2_newline_before_scope_open
    },
    {
        "2_newline_w_whitespace_before_scope_open",
        Eval_2_newline_w_whitespace_before_scope_open
    },
    {
        "3_newline_before_scope_open",
        Eval_3_newline_before_scope_open
    },
    {
        "3_newline_w_comment_before_scope_open",
        Eval_3_newline_w_comment_before_scope_open
    },
    {
        "hierarchy_2_levels",
        Eval_hierarchy_2_levels
    },
    {
        "hierarchy_2_levels_2_subtrees",
        Eval_hierarchy_2_levels_2_subtrees
    },
    {
        "create_in_scope",
        Eval_create_in_scope
    },
    {
        "hierarchy_w_pred_subj",
        Eval_hierarchy_w_pred_subj
    },
    {
        "hierarchy_custom_relation",
        Eval_hierarchy_custom_relation
    },
    {
        "hierarchy_custom_relation_2_levels",
        Eval_hierarchy_custom_relation_2_levels
    },
    {
        "hierarchy_custom_relation_apply_to_object",
        Eval_hierarchy_custom_relation_apply_to_object
    },
    {
        "hierarchy_custom_relation_apply_to_object_2_levels",
        Eval_hierarchy_custom_relation_apply_to_object_2_levels
    },
    {
        "entity_after_hierarchy_custom_relation",
        Eval_entity_after_hierarchy_custom_relation
    },
    {
        "entity_after_hierarchy_custom_relation_2_levels",
        Eval_entity_after_hierarchy_custom_relation_2_levels
    },
    {
        "with_tag",
        Eval_with_tag
    },
    {
        "with_many_tags",
        Eval_with_many_tags
    },
    {
        "with_tag_2_entities",
        Eval_with_tag_2_entities
    },
    {
        "with_tag_same_line",
        Eval_with_tag_same_line
    },
    {
        "with_tag_2_levels",
        Eval_with_tag_2_levels
    },
    {
        "with_tag_2_levels_2_subtrees",
        Eval_with_tag_2_levels_2_subtrees
    },
    {
        "with_n_tags",
        Eval_with_n_tags
    },
    {
        "with_n_tags_2_levels",
        Eval_with_n_tags_2_levels
    },
    {
        "with_after_scope",
        Eval_with_after_scope
    },
    {
        "with_after_with",
        Eval_with_after_with
    },
    {
        "scope_inside_with_inside_scope",
        Eval_scope_inside_with_inside_scope
    },
    {
        "with_inside_scope",
        Eval_with_inside_scope
    },
    {
        "with_tag_core_name",
        Eval_with_tag_core_name
    },
    {
        "pair_w_target_from_with",
        Eval_pair_w_target_from_with
    },
    {
        "pair_w_target_from_with_in_scope",
        Eval_pair_w_target_from_with_in_scope
    },
    {
        "inherit",
        Eval_inherit
    },
    {
        "inherit_newline",
        Eval_inherit_newline
    },
    {
        "inherit_w_colon",
        Eval_inherit_w_colon
    },
    {
        "inherit_w_colon_w_scope",
        Eval_inherit_w_colon_w_scope
    },
    {
        "inherit_w_colon_prefab_warns",
        Eval_inherit_w_colon_prefab_warns
    },
    {
        "assign_component_w_value",
        Eval_assign_component_w_value
    },
    {
        "assign_tag_in_assign_scope",
        Eval_assign_tag_in_assign_scope
    },
    {
        "assign_tag_in_assign_scope_same_line",
        Eval_assign_tag_in_assign_scope_same_line
    },
    {
        "assign_tag_in_assign_scope_core_name",
        Eval_assign_tag_in_assign_scope_core_name
    },
    {
        "assign_component_value_in_assign_scope",
        Eval_assign_component_value_in_assign_scope
    },
    {
        "assign_2_component_values_in_assign_scope",
        Eval_assign_2_component_values_in_assign_scope
    },
    {
        "type_and_assign_in_plecs",
        Eval_type_and_assign_in_plecs
    },
    {
        "type_and_assign_in_plecs_w_2_members",
        Eval_type_and_assign_in_plecs_w_2_members
    },
    {
        "type_and_assign_in_plecs_w_3_members",
        Eval_type_and_assign_in_plecs_w_3_members
    },
    {
        "type_and_assign_in_plecs_w_enum",
        Eval_type_and_assign_in_plecs_w_enum
    },
    {
        "type_and_assign_in_plecs_w_enum_using_meta",
        Eval_type_and_assign_in_plecs_w_enum_using_meta
    },
    {
        "type_and_assign_in_plecs_w_enum_primitive_using_meta",
        Eval_type_and_assign_in_plecs_w_enum_primitive_using_meta
    },
    {
        "type_and_assign_in_plecs_w_enum_primitive_and_struct",
        Eval_type_and_assign_in_plecs_w_enum_primitive_and_struct
    },
    {
        "type_and_assign_in_plecs_nested_member",
        Eval_type_and_assign_in_plecs_nested_member
    },
    {
        "dot_assign_nested_member",
        Eval_dot_assign_nested_member
    },
    {
        "dot_assign_binary_expr",
        Eval_dot_assign_binary_expr
    },
    {
        "open_scope_no_parent",
        Eval_open_scope_no_parent
    },
    {
        "create_subject_in_root_scope_w_resolvable_id",
        Eval_create_subject_in_root_scope_w_resolvable_id
    },
    {
        "create_subject_in_scope_w_resolvable_id",
        Eval_create_subject_in_scope_w_resolvable_id
    },
    {
        "create_subject_in_scope_w_resolvable_id_using",
        Eval_create_subject_in_scope_w_resolvable_id_using
    },
    {
        "using_scope",
        Eval_using_scope
    },
    {
        "using_tab_after_keyword",
        Eval_using_tab_after_keyword
    },
    {
        "using_nested_scope",
        Eval_using_nested_scope
    },
    {
        "using_nested_in_scope",
        Eval_using_nested_in_scope
    },
    {
        "using_with_scope",
        Eval_using_with_scope
    },
    {
        "using_w_entity_ref_in_value_2_members",
        Eval_using_w_entity_ref_in_value_2_members
    },
    {
        "using_w_entity_ref_in_value_3_members",
        Eval_using_w_entity_ref_in_value_3_members
    },
    {
        "script_w_only_using",
        Eval_script_w_only_using
    },
    {
        "2_using_scope",
        Eval_2_using_scope
    },
    {
        "2_using_in_different_scope",
        Eval_2_using_in_different_scope
    },
    {
        "empty_scope_after_using",
        Eval_empty_scope_after_using
    },
    {
        "scope_after_assign",
        Eval_scope_after_assign
    },
    {
        "assign_after_inherit",
        Eval_assign_after_inherit
    },
    {
        "multiple_tags_single_line",
        Eval_multiple_tags_single_line
    },
    {
        "multiple_pairs_single_line",
        Eval_multiple_pairs_single_line
    },
    {
        "var_single_line_no_newline",
        Eval_var_single_line_no_newline
    },
    {
        "var_single_line_composite_type_no_newline",
        Eval_var_single_line_composite_type_no_newline
    },
    {
        "multiple_vars_single_line",
        Eval_multiple_vars_single_line
    },
    {
        "multiple_assignments_single_line",
        Eval_multiple_assignments_single_line
    },
    {
        "2_stmts_in_scope_w_no_parent",
        Eval_2_stmts_in_scope_w_no_parent
    },
    {
        "assign_tag_to_parent",
        Eval_assign_tag_to_parent
    },
    {
        "assign_component_to_parent",
        Eval_assign_component_to_parent
    },
    {
        "assign_to_parent_pair_w_new_entities_in_scope",
        Eval_assign_to_parent_pair_w_new_entities_in_scope
    },
    {
        "assign_to_parent_pair_w_existing_entities_in_scope",
        Eval_assign_to_parent_pair_w_existing_entities_in_scope
    },
    {
        "struct_type_w_default_child_component",
        Eval_struct_type_w_default_child_component
    },
    {
        "struct_w_member_initializer",
        Eval_struct_w_member_initializer
    },
    {
        "enum_w_constant_values",
        Eval_enum_w_constant_values
    },
    {
        "enum_w_underlying_type_and_values",
        Eval_enum_w_underlying_type_and_values
    },
    {
        "enum_w_underlying_type_first",
        Eval_enum_w_underlying_type_first
    },
    {
        "enum_w_underlying_type_in_middle",
        Eval_enum_w_underlying_type_in_middle
    },
    {
        "bitmask_w_initializer",
        Eval_bitmask_w_initializer
    },
    {
        "custom_script_visitor",
        Eval_custom_script_visitor
    },
    {
        "struct_type_w_default_child_component_nested_member",
        Eval_struct_type_w_default_child_component_nested_member
    },
    {
        "enum_type_w_default_child_component",
        Eval_enum_type_w_default_child_component
    },
    {
        "enum_type_w_underlying_type",
        Eval_enum_type_w_underlying_type
    },
    {
        "scope_w_1_subj_and_2_pairs",
        Eval_scope_w_1_subj_and_2_pairs
    },
    {
        "inherit_from_multiple",
        Eval_inherit_from_multiple
    },
    {
        "assign_pair_component",
        Eval_assign_pair_component
    },
    {
        "assign_pair_component_in_scope",
        Eval_assign_pair_component_in_scope
    },
    {
        "assign_pair_component_in_script",
        Eval_assign_pair_component_in_script
    },
    {
        "assign_pair_component_in_script_update",
        Eval_assign_pair_component_in_script_update
    },
    {
        "assign_pair_component_w_newline",
        Eval_assign_pair_component_w_newline
    },
    {
        "assign_pair_component_w_newline_and_spaces",
        Eval_assign_pair_component_w_newline_and_spaces
    },
    {
        "assign_pair_component_w_empty",
        Eval_assign_pair_component_w_empty
    },
    {
        "assign_pair_component_w_newline_empty",
        Eval_assign_pair_component_w_newline_empty
    },
    {
        "assign_pair_component_w_newline_and_spaces_empty",
        Eval_assign_pair_component_w_newline_and_spaces_empty
    },
    {
        "assign_pair_component_after_component",
        Eval_assign_pair_component_after_component
    },
    {
        "assign_pair_component_after_int_component",
        Eval_assign_pair_component_after_int_component
    },
    {
        "assign_pair_component_after_entity_component",
        Eval_assign_pair_component_after_entity_component
    },
    {
        "set_entity_names",
        Eval_set_entity_names
    },
    {
        "oneof",
        Eval_oneof
    },
    {
        "brief_annotation",
        Eval_brief_annotation
    },
    {
        "name_annotation",
        Eval_name_annotation
    },
    {
        "name_annotation_crlf",
        Eval_name_annotation_crlf
    },
    {
        "link_annotation",
        Eval_link_annotation
    },
    {
        "link_annotation_w_url",
        Eval_link_annotation_w_url
    },
    {
        "color_annotation",
        Eval_color_annotation
    },
    {
        "uuid_annotation",
        Eval_uuid_annotation
    },
    {
        "multiple_annotations",
        Eval_multiple_annotations
    },
    {
        "annotation_w_trailing_space",
        Eval_annotation_w_trailing_space
    },
    {
        "multiline_string",
        Eval_multiline_string
    },
    {
        "declaration_w_underscore_name",
        Eval_declaration_w_underscore_name
    },
    {
        "annotate_declaration",
        Eval_annotate_declaration
    },
    {
        "anonymous_entity",
        Eval_anonymous_entity
    },
    {
        "anonymous_entity_in_scope",
        Eval_anonymous_entity_in_scope
    },
    {
        "anonymous_declaration",
        Eval_anonymous_declaration
    },
    {
        "const_var_int",
        Eval_const_var_int
    },
    {
        "const_var_float",
        Eval_const_var_float
    },
    {
        "const_var_bool",
        Eval_const_var_bool
    },
    {
        "const_bool_w_entity_true",
        Eval_const_bool_w_entity_true
    },
    {
        "const_bool_w_entity_false",
        Eval_const_bool_w_entity_false
    },
    {
        "const_var_string",
        Eval_const_var_string
    },
    {
        "const_var_struct",
        Eval_const_var_struct
    },
    {
        "const_var_scoped",
        Eval_const_var_scoped
    },
    {
        "assign_component_from_var",
        Eval_assign_component_from_var
    },
    {
        "assign_component_from_var_in_scope",
        Eval_assign_component_from_var_in_scope
    },
    {
        "scope_w_component_after_const_var",
        Eval_scope_w_component_after_const_var
    },
    {
        "component_after_const_paren_expr",
        Eval_component_after_const_paren_expr
    },
    {
        "component_after_const_add_expr",
        Eval_component_after_const_add_expr
    },
    {
        "component_after_const_sub_expr",
        Eval_component_after_const_sub_expr
    },
    {
        "component_after_const_mul_expr",
        Eval_component_after_const_mul_expr
    },
    {
        "component_after_const_div_expr",
        Eval_component_after_const_div_expr
    },
    {
        "parse_with_value",
        Eval_parse_with_value
    },
    {
        "parse_with_2_values",
        Eval_parse_with_2_values
    },
    {
        "parse_with_2_nested_values",
        Eval_parse_with_2_nested_values
    },
    {
        "parse_with_value_multiline_scope_open",
        Eval_parse_with_value_multiline_scope_open
    },
    {
        "parse_with_value_multiline_comment_after_paren",
        Eval_parse_with_value_multiline_comment_after_paren
    },
    {
        "parse_with_value_multiline_comment_after_scope_open",
        Eval_parse_with_value_multiline_comment_after_scope_open
    },
    {
        "assign_const_w_expr",
        Eval_assign_const_w_expr
    },
    {
        "const_w_type",
        Eval_const_w_type
    },
    {
        "assign_narrowing_f64_expr_to_typed_const_w_i32",
        Eval_assign_narrowing_f64_expr_to_typed_const_w_i32
    },
    {
        "assign_var_to_typed_const_w_composite_type",
        Eval_assign_var_to_typed_const_w_composite_type
    },
    {
        "assign_typed_var_to_typed_const_w_composite_type",
        Eval_assign_typed_var_to_typed_const_w_composite_type
    },
    {
        "assign_match_to_typed_const_w_composite_type",
        Eval_assign_match_to_typed_const_w_composite_type
    },
    {
        "assign_match_w_var_cases_to_typed_const_w_composite_type",
        Eval_assign_match_w_var_cases_to_typed_const_w_composite_type
    },
    {
        "assign_match_to_typed_const_w_bool",
        Eval_assign_match_to_typed_const_w_bool
    },
    {
        "assign_match_to_typed_const_w_char",
        Eval_assign_match_to_typed_const_w_char
    },
    {
        "assign_match_to_typed_const_w_byte",
        Eval_assign_match_to_typed_const_w_byte
    },
    {
        "assign_match_to_typed_const_w_u8",
        Eval_assign_match_to_typed_const_w_u8
    },
    {
        "assign_match_to_typed_const_w_u16",
        Eval_assign_match_to_typed_const_w_u16
    },
    {
        "assign_match_to_typed_const_w_u32",
        Eval_assign_match_to_typed_const_w_u32
    },
    {
        "assign_match_to_typed_const_w_u64",
        Eval_assign_match_to_typed_const_w_u64
    },
    {
        "assign_match_to_typed_const_w_uptr",
        Eval_assign_match_to_typed_const_w_uptr
    },
    {
        "assign_match_to_typed_const_w_i8",
        Eval_assign_match_to_typed_const_w_i8
    },
    {
        "assign_match_to_typed_const_w_i16",
        Eval_assign_match_to_typed_const_w_i16
    },
    {
        "assign_match_to_typed_const_w_i32",
        Eval_assign_match_to_typed_const_w_i32
    },
    {
        "assign_match_to_typed_const_w_i64",
        Eval_assign_match_to_typed_const_w_i64
    },
    {
        "assign_match_to_typed_const_w_iptr",
        Eval_assign_match_to_typed_const_w_iptr
    },
    {
        "assign_match_to_typed_const_w_f32",
        Eval_assign_match_to_typed_const_w_f32
    },
    {
        "assign_match_to_typed_const_w_f64",
        Eval_assign_match_to_typed_const_w_f64
    },
    {
        "assign_match_to_typed_const_w_string",
        Eval_assign_match_to_typed_const_w_string
    },
    {
        "assign_match_to_typed_const_w_entity",
        Eval_assign_match_to_typed_const_w_entity
    },
    {
        "assign_match_to_typed_const_w_id",
        Eval_assign_match_to_typed_const_w_id
    },
    {
        "assign_match_to_typed_const_w_enum",
        Eval_assign_match_to_typed_const_w_enum
    },
    {
        "assign_match_to_typed_const_w_bitmask",
        Eval_assign_match_to_typed_const_w_bitmask
    },
    {
        "assign_match_to_typed_const_w_array",
        Eval_assign_match_to_typed_const_w_array
    },
    {
        "assign_match_to_typed_const_w_vector",
        Eval_assign_match_to_typed_const_w_vector
    },
    {
        "assign_match_to_typed_const_w_map",
        Eval_assign_match_to_typed_const_w_map
    },
    {
        "using_wildcard",
        Eval_using_wildcard
    },
    {
        "module_scope_takes_precedence_over_using",
        Eval_module_scope_takes_precedence_over_using
    },
    {
        "module_scope_takes_precedence_over_using_same_script",
        Eval_module_scope_takes_precedence_over_using_same_script
    },
    {
        "single_line_comment_in_value",
        Eval_single_line_comment_in_value
    },
    {
        "single_line_comment_in_value_after_scope",
        Eval_single_line_comment_in_value_after_scope
    },
    {
        "multi_line_comment_in_value",
        Eval_multi_line_comment_in_value
    },
    {
        "multi_line_comment_in_value_after_scope",
        Eval_multi_line_comment_in_value_after_scope
    },
    {
        "module_stmt",
        Eval_module_stmt
    },
    {
        "nested_module_stmt",
        Eval_nested_module_stmt
    },
    {
        "module_stmt_w_component_from_parent_module",
        Eval_module_stmt_w_component_from_parent_module
    },
    {
        "module_stmt_w_component_from_parent_module_managed",
        Eval_module_stmt_w_component_from_parent_module_managed
    },
    {
        "module_stmt_w_scope",
        Eval_module_stmt_w_scope
    },
    {
        "module_stmt_w_nested_scope",
        Eval_module_stmt_w_nested_scope
    },
    {
        "assign_singleton_tag",
        Eval_assign_singleton_tag
    },
    {
        "assign_singleton_component",
        Eval_assign_singleton_component
    },
    {
        "assign_singleton_tag_w_scope",
        Eval_assign_singleton_tag_w_scope
    },
    {
        "assign_singleton_2_tags_w_scope",
        Eval_assign_singleton_2_tags_w_scope
    },
    {
        "assign_singleton_component_w_scope",
        Eval_assign_singleton_component_w_scope
    },
    {
        "assign_singleton_2_components_w_scope",
        Eval_assign_singleton_2_components_w_scope
    },
    {
        "assign_singleton_component_w_scope_in_managed_script",
        Eval_assign_singleton_component_w_scope_in_managed_script
    },
    {
        "with_pair_in_scope",
        Eval_with_pair_in_scope
    },
    {
        "with_pair_component_in_scope",
        Eval_with_pair_component_in_scope
    },
    {
        "pair_w_rel_var",
        Eval_pair_w_rel_var
    },
    {
        "pair_w_tgt_var",
        Eval_pair_w_tgt_var
    },
    {
        "array_component",
        Eval_array_component
    },
    {
        "on_set_w_kind_paren_no_reflection",
        Eval_on_set_w_kind_paren_no_reflection
    },
    {
        "on_set_w_kind_paren",
        Eval_on_set_w_kind_paren
    },
    {
        "on_set_w_kind_no_paren_no_reflection",
        Eval_on_set_w_kind_no_paren_no_reflection
    },
    {
        "on_set_w_single_assign_scoped_w_value",
        Eval_on_set_w_single_assign_scoped_w_value
    },
    {
        "on_set_w_single_assign_scoped_no_value",
        Eval_on_set_w_single_assign_scoped_no_value
    },
    {
        "on_replace_w_single_assign_scoped_w_value",
        Eval_on_replace_w_single_assign_scoped_w_value
    },
    {
        "if_true",
        Eval_if_true
    },
    {
        "if_true_no_else",
        Eval_if_true_no_else
    },
    {
        "if_no_space_before_paren",
        Eval_if_no_space_before_paren
    },
    {
        "if_newline_before_scope",
        Eval_if_newline_before_scope
    },
    {
        "if_multiline_cond_newline_before_scope",
        Eval_if_multiline_cond_newline_before_scope
    },
    {
        "if_newline_before_else",
        Eval_if_newline_before_else
    },
    {
        "if_newline_before_else_if",
        Eval_if_newline_before_else_if
    },
    {
        "if_newline_before_else_and_scope",
        Eval_if_newline_before_else_and_scope
    },
    {
        "if_multiple_newlines_before_else_scope",
        Eval_if_multiple_newlines_before_else_scope
    },
    {
        "if_false",
        Eval_if_false
    },
    {
        "if_true_var",
        Eval_if_true_var
    },
    {
        "if_false_var",
        Eval_if_false_var
    },
    {
        "if_10",
        Eval_if_10
    },
    {
        "if_256",
        Eval_if_256
    },
    {
        "if_0",
        Eval_if_0
    },
    {
        "if_entity_var_true",
        Eval_if_entity_var_true
    },
    {
        "if_entity_var_false",
        Eval_if_entity_var_false
    },
    {
        "if_entity_var_and_has_true",
        Eval_if_entity_var_and_has_true
    },
    {
        "if_entity_var_and_has_false",
        Eval_if_entity_var_and_has_false
    },
    {
        "if_entity_var_and_has_short_circuit",
        Eval_if_entity_var_and_has_short_circuit
    },
    {
        "if_entity_var_or_has_short_circuit",
        Eval_if_entity_var_or_has_short_circuit
    },
    {
        "if_and_short_circuit_div_by_zero",
        Eval_if_and_short_circuit_div_by_zero
    },
    {
        "if_or_short_circuit_div_by_zero",
        Eval_if_or_short_circuit_div_by_zero
    },
    {
        "if_and_rhs_evaluated",
        Eval_if_and_rhs_evaluated
    },
    {
        "if_or_rhs_evaluated",
        Eval_if_or_rhs_evaluated
    },
    {
        "if_chained_and_short_circuit",
        Eval_if_chained_and_short_circuit
    },
    {
        "if_chained_or_short_circuit",
        Eval_if_chained_or_short_circuit
    },
    {
        "if_and_or_precedence_short_circuit",
        Eval_if_and_or_precedence_short_circuit
    },
    {
        "if_parens_and_short_circuit",
        Eval_if_parens_and_short_circuit
    },
    {
        "if_not_and_short_circuit",
        Eval_if_not_and_short_circuit
    },
    {
        "const_bool_and_short_circuit",
        Eval_const_bool_and_short_circuit
    },
    {
        "const_bool_or_short_circuit",
        Eval_const_bool_or_short_circuit
    },
    {
        "if_true_in_scope",
        Eval_if_true_in_scope
    },
    {
        "if_false_in_scope",
        Eval_if_false_in_scope
    },
    {
        "if_false_var_in_scope_after_component",
        Eval_if_false_var_in_scope_after_component
    },
    {
        "if_lt",
        Eval_if_lt
    },
    {
        "if_lt_const",
        Eval_if_lt_const
    },
    {
        "if_f64_eq_f64",
        Eval_if_f64_eq_f64
    },
    {
        "if_f64_eq_flt_literal",
        Eval_if_f64_eq_flt_literal
    },
    {
        "if_f32_eq_flt_literal",
        Eval_if_f32_eq_flt_literal
    },
    {
        "if_f32_eq_inexact_flt_literal",
        Eval_if_f32_eq_inexact_flt_literal
    },
    {
        "if_flt_literal_eq_flt_literal_fails",
        Eval_if_flt_literal_eq_flt_literal_fails
    },
    {
        "if_enum_eq_and_var",
        Eval_if_enum_eq_and_var
    },
    {
        "if_enum_eq_or_var",
        Eval_if_enum_eq_or_var
    },
    {
        "if_enum_eq_and_member",
        Eval_if_enum_eq_and_member
    },
    {
        "if_tab_after_keyword",
        Eval_if_tab_after_keyword
    },
    {
        "if_else_if",
        Eval_if_else_if
    },
    {
        "if_else_if_else",
        Eval_if_else_if_else
    },
    {
        "if_else_no_space_before_scope",
        Eval_if_else_no_space_before_scope
    },
    {
        "if_else_if_and_short_circuit",
        Eval_if_else_if_and_short_circuit
    },
    {
        "if_else_if_or_short_circuit",
        Eval_if_else_if_or_short_circuit
    },
    {
        "if_else_if_div_by_zero_short_circuit",
        Eval_if_else_if_div_by_zero_short_circuit
    },
    {
        "if_else_if_chain_short_circuit",
        Eval_if_else_if_chain_short_circuit
    },
    {
        "if_else_if_else_if",
        Eval_if_else_if_else_if
    },
    {
        "if_else_newline_if",
        Eval_if_else_newline_if
    },
    {
        "if_else_space_newline_if",
        Eval_if_else_space_newline_if
    },
    {
        "if_else_comment_newline_if",
        Eval_if_else_comment_newline_if
    },
    {
        "if_else_comment_no_space_newline_if",
        Eval_if_else_comment_no_space_newline_if
    },
    {
        "if_else_comment_newline_newline_if",
        Eval_if_else_comment_newline_newline_if
    },
    {
        "if_else_comment_mixed_comment_newline_if",
        Eval_if_else_comment_mixed_comment_newline_if
    },
    {
        "if_else_comment_newline_scope_open",
        Eval_if_else_comment_newline_scope_open
    },
    {
        "if_else_comment_mixed_comment_newline_scope_open",
        Eval_if_else_comment_mixed_comment_newline_scope_open
    },
    {
        "if_else_comment_mixed_comment_newline_scope_open_crlf",
        Eval_if_else_comment_mixed_comment_newline_scope_open_crlf
    },
    {
        "if_else_comment_no_space_scope_open",
        Eval_if_else_comment_no_space_scope_open
    },
    {
        "if_else_w_stmt_after",
        Eval_if_else_w_stmt_after
    },
    {
        "if_else_if_w_stmt_after",
        Eval_if_else_if_w_stmt_after
    },
    {
        "isa_in_module",
        Eval_isa_in_module
    },
    {
        "isa_hierarchy",
        Eval_isa_hierarchy
    },
    {
        "isa_hierarchy_in_module",
        Eval_isa_hierarchy_in_module
    },
    {
        "custom_isa_hierarchy_in_module",
        Eval_custom_isa_hierarchy_in_module
    },
    {
        "custom_isa_hierarchy_in_subtree",
        Eval_custom_isa_hierarchy_in_subtree
    },
    {
        "inherit_w_kind",
        Eval_inherit_w_kind
    },
    {
        "inherit_w_kind_scope",
        Eval_inherit_w_kind_scope
    },
    {
        "inherit_w_kind_value",
        Eval_inherit_w_kind_value
    },
    {
        "inherit_w_kind_value_scope",
        Eval_inherit_w_kind_value_scope
    },
    {
        "multiple_inherit_w_kind",
        Eval_multiple_inherit_w_kind
    },
    {
        "multiple_inherit_w_kind_scope",
        Eval_multiple_inherit_w_kind_scope
    },
    {
        "auto_override_tag",
        Eval_auto_override_tag
    },
    {
        "auto_override_component",
        Eval_auto_override_component
    },
    {
        "auto_override_pair",
        Eval_auto_override_pair
    },
    {
        "auto_override_pair_component",
        Eval_auto_override_pair_component
    },
    {
        "lowercase_prefab_kind",
        Eval_lowercase_prefab_kind
    },
    {
        "assign_component_to_const",
        Eval_assign_component_to_const
    },
    {
        "assign_component_member_to_const",
        Eval_assign_component_member_to_const
    },
    {
        "const_w_component_expr",
        Eval_const_w_component_expr
    },
    {
        "const_w_component_expr_in_scope",
        Eval_const_w_component_expr_in_scope
    },
    {
        "const_w_component_expr_in_module",
        Eval_const_w_component_expr_in_module
    },
    {
        "const_w_component_in_scope_expr_in_scope",
        Eval_const_w_component_in_scope_expr_in_scope
    },
    {
        "const_w_component_in_scope_expr_in_module",
        Eval_const_w_component_in_scope_expr_in_module
    },
    {
        "const_w_component_and_entity_in_scope_expr_in_scope",
        Eval_const_w_component_and_entity_in_scope_expr_in_scope
    },
    {
        "const_w_component_and_entity_in_scope_expr_in_module",
        Eval_const_w_component_and_entity_in_scope_expr_in_module
    },
    {
        "path_tag_in_scope",
        Eval_path_tag_in_scope
    },
    {
        "path_tag_in_module",
        Eval_path_tag_in_module
    },
    {
        "path_tag_in_module_w_module_name",
        Eval_path_tag_in_module_w_module_name
    },
    {
        "path_tag_in_nested_scope",
        Eval_path_tag_in_nested_scope
    },
    {
        "path_tag_in_nested_module",
        Eval_path_tag_in_nested_module
    },
    {
        "expr_path_to_local_entity",
        Eval_expr_path_to_local_entity
    },
    {
        "expr_path_to_nested_local_entity",
        Eval_expr_path_to_nested_local_entity
    },
    {
        "dont_inherit_script_pair",
        Eval_dont_inherit_script_pair
    },
    {
        "update_script_w_prefab_child",
        Eval_update_script_w_prefab_child
    },
    {
        "update_script_w_anonymous",
        Eval_update_script_w_anonymous
    },
    {
        "update_script_w_anonymous_paren",
        Eval_update_script_w_anonymous_paren
    },
    {
        "clear_script",
        Eval_clear_script
    },
    {
        "clear_script_w_anonymous",
        Eval_clear_script_w_anonymous
    },
    {
        "clear_script_w_anonymous_paren",
        Eval_clear_script_w_anonymous_paren
    },
    {
        "partial_assign",
        Eval_partial_assign
    },
    {
        "partial_assign_nontrivial",
        Eval_partial_assign_nontrivial
    },
    {
        "partial_assign_with",
        Eval_partial_assign_with
    },
    {
        "partial_assign_nontrivial_with",
        Eval_partial_assign_nontrivial_with
    },
    {
        "partial_assign_with_large_array",
        Eval_partial_assign_with_large_array
    },
    {
        "partial_assign_to_existing",
        Eval_partial_assign_to_existing
    },
    {
        "partial_assign_to_new",
        Eval_partial_assign_to_new
    },
    {
        "partial_assign_to_existing_nontrivial",
        Eval_partial_assign_to_existing_nontrivial
    },
    {
        "partial_assign_to_new_nontrivial",
        Eval_partial_assign_to_new_nontrivial
    },
    {
        "partial_assign_to_existing_w_var",
        Eval_partial_assign_to_existing_w_var
    },
    {
        "full_assign_to_existing",
        Eval_full_assign_to_existing
    },
    {
        "full_assign_fewer_elems_to_existing",
        Eval_full_assign_fewer_elems_to_existing
    },
    {
        "full_assign_fewer_elems_w_var_to_existing",
        Eval_full_assign_fewer_elems_w_var_to_existing
    },
    {
        "full_assign_fewer_elems_w_expr_to_existing",
        Eval_full_assign_fewer_elems_w_expr_to_existing
    },
    {
        "partial_assign_to_existing_w_expr",
        Eval_partial_assign_to_existing_w_expr
    },
    {
        "full_assign_empty_to_existing",
        Eval_full_assign_empty_to_existing
    },
    {
        "partial_assign_paren_to_existing",
        Eval_partial_assign_paren_to_existing
    },
    {
        "partial_assign_to_existing_pair",
        Eval_partial_assign_to_existing_pair
    },
    {
        "partial_assign_nested_to_existing",
        Eval_partial_assign_nested_to_existing
    },
    {
        "partial_assign_to_inherited",
        Eval_partial_assign_to_inherited
    },
    {
        "non_trivial_var_component",
        Eval_non_trivial_var_component
    },
    {
        "update_template_w_tag",
        Eval_update_template_w_tag
    },
    {
        "assign_call_func",
        Eval_assign_call_func
    },
    {
        "assign_call_scoped_func",
        Eval_assign_call_scoped_func
    },
    {
        "assign_call_scoped_func_w_using",
        Eval_assign_call_scoped_func_w_using
    },
    {
        "eval_twice_w_failed_method_call",
        Eval_eval_twice_w_failed_method_call
    },
    {
        "eval_twice_w_failed_method_call_on_var",
        Eval_eval_twice_w_failed_method_call_on_var
    },
    {
        "eval_twice_w_failed_method_call_on_call_result",
        Eval_eval_twice_w_failed_method_call_on_call_result
    },
    {
        "eval_twice_w_failed_method_call_on_var_call_result",
        Eval_eval_twice_w_failed_method_call_on_var_call_result
    },
    {
        "eval_twice_w_failed_expr_after_method_call",
        Eval_eval_twice_w_failed_expr_after_method_call
    },
    {
        "eval_twice_w_failed_expr_after_component_expr",
        Eval_eval_twice_w_failed_expr_after_component_expr
    },
    {
        "eval_twice_w_failed_expr_in_if_stmt",
        Eval_eval_twice_w_failed_expr_in_if_stmt
    },
    {
        "eval_twice_w_failed_expr_in_for_stmt",
        Eval_eval_twice_w_failed_expr_in_for_stmt
    },
    {
        "eval_twice_w_failed_expr_in_entity_scope",
        Eval_eval_twice_w_failed_expr_in_entity_scope
    },
    {
        "eval_twice_w_failed_expr_in_initializer",
        Eval_eval_twice_w_failed_expr_in_initializer
    },
    {
        "eval_twice_w_failed_expr_in_match",
        Eval_eval_twice_w_failed_expr_in_match
    },
    {
        "eval_twice_w_failed_expr_in_interpolated_string",
        Eval_eval_twice_w_failed_expr_in_interpolated_string
    },
    {
        "const_var_w_identifier_value_wo_newline",
        Eval_const_var_w_identifier_value_wo_newline
    },
    {
        "eval_w_runtime",
        Eval_eval_w_runtime
    },
    {
        "component_in_entity_in_with_scope",
        Eval_component_in_entity_in_with_scope
    },
    {
        "entity_w_string_name",
        Eval_entity_w_string_name
    },
    {
        "entity_w_interpolated_name",
        Eval_entity_w_interpolated_name
    },
    {
        "entity_w_interpolated_name_w_var",
        Eval_entity_w_interpolated_name_w_var
    },
    {
        "entity_w_string_name_w_inherit",
        Eval_entity_w_string_name_w_inherit
    },
    {
        "entity_w_string_name_w_inherit_scope",
        Eval_entity_w_string_name_w_inherit_scope
    },
    {
        "entity_w_string_name_w_kind",
        Eval_entity_w_string_name_w_kind
    },
    {
        "entity_w_string_name_w_kind_value",
        Eval_entity_w_string_name_w_kind_value
    },
    {
        "entity_w_string_name_w_kind_scope",
        Eval_entity_w_string_name_w_kind_scope
    },
    {
        "entity_w_string_name_w_kind_value_scope",
        Eval_entity_w_string_name_w_kind_value_scope
    },
    {
        "entity_w_interpolated_name_w_var_in_scope",
        Eval_entity_w_interpolated_name_w_var_in_scope
    },
    {
        "for_range",
        Eval_for_range
    },
    {
        "for_range_vars",
        Eval_for_range_vars
    },
    {
        "for_range_1_4",
        Eval_for_range_1_4
    },
    {
        "for_range_min_1_2",
        Eval_for_range_min_1_2
    },
    {
        "for_range_newline_before_scope",
        Eval_for_range_newline_before_scope
    },
    {
        "for_continue",
        Eval_for_continue
    },
    {
        "for_continue_same_line",
        Eval_for_continue_same_line
    },
    {
        "for_continue_nested_scope",
        Eval_for_continue_nested_scope
    },
    {
        "for_continue_nested_for",
        Eval_for_continue_nested_for
    },
    {
        "for_continue_in_template",
        Eval_for_continue_in_template
    },
    {
        "for_continue_updates_managed_script",
        Eval_for_continue_updates_managed_script
    },
    {
        "for_continue_outside_for_fails",
        Eval_for_continue_outside_for_fails
    },
    {
        "for_continue_in_template_in_for_fails",
        Eval_for_continue_in_template_in_for_fails
    },
    {
        "variable_assign_self",
        Eval_variable_assign_self
    },
    {
        "func_w_entity_arg",
        Eval_func_w_entity_arg
    },
    {
        "func_w_entity_arg_w_using",
        Eval_func_w_entity_arg_w_using
    },
    {
        "method_w_entity_arg",
        Eval_method_w_entity_arg
    },
    {
        "method_w_entity_arg_w_using",
        Eval_method_w_entity_arg_w_using
    },
    {
        "assign_id",
        Eval_assign_id
    },
    {
        "assign_id_w_using",
        Eval_assign_id_w_using
    },
    {
        "const_assign_empty_initializer",
        Eval_const_assign_empty_initializer
    },
    {
        "const_assign_empty_collection_initializer",
        Eval_const_assign_empty_collection_initializer
    },
    {
        "const_i32_assign_empty_initializer",
        Eval_const_i32_assign_empty_initializer
    },
    {
        "const_i32_assign_empty_collection_initializer",
        Eval_const_i32_assign_empty_collection_initializer
    },
    {
        "unknown_annotation",
        Eval_unknown_annotation
    },
    {
        "custom_annotation",
        Eval_custom_annotation
    },
    {
        "custom_annotation_w_value",
        Eval_custom_annotation_w_value
    },
    {
        "custom_annotation_mixed",
        Eval_custom_annotation_mixed
    },
    {
        "custom_annotation_on_template",
        Eval_custom_annotation_on_template
    },
    {
        "custom_annotation_on_struct_member",
        Eval_custom_annotation_on_struct_member
    },
    {
        "custom_annotation_update_script",
        Eval_custom_annotation_update_script
    },
    {
        "custom_annotation_update_struct",
        Eval_custom_annotation_update_struct
    },
    {
        "custom_annotation_on_function",
        Eval_custom_annotation_on_function
    },
    {
        "custom_annotation_update_function",
        Eval_custom_annotation_update_function
    },
    {
        "custom_annotation_invalid",
        Eval_custom_annotation_invalid
    },
    {
        "opaque_struct_component",
        Eval_opaque_struct_component
    },
    {
        "opaque_string_component",
        Eval_opaque_string_component
    },
    {
        "add_component_w_invalid_ctor",
        Eval_add_component_w_invalid_ctor
    },
    {
        "add_component_pair_w_invalid_ctor",
        Eval_add_component_pair_w_invalid_ctor
    },
    {
        "add_component_as_tag_w_invalid_ctor",
        Eval_add_component_as_tag_w_invalid_ctor
    },
    {
        "add_component_as_tag_pair_w_invalid_ctor",
        Eval_add_component_as_tag_pair_w_invalid_ctor
    },
    {
        "interpolated_name_w_nested_for_loop",
        Eval_interpolated_name_w_nested_for_loop
    },
    {
        "interpolated_name_w_nested_for_loop_wrong_dollar_sign",
        Eval_interpolated_name_w_nested_for_loop_wrong_dollar_sign
    },
    {
        "interpolated_string_as_tag",
        Eval_interpolated_string_as_tag
    },
    {
        "interpolated_string_as_relationship",
        Eval_interpolated_string_as_relationship
    },
    {
        "interpolated_string_as_target",
        Eval_interpolated_string_as_target
    },
    {
        "interpolated_string_as_relationship_and_target",
        Eval_interpolated_string_as_relationship_and_target
    },
    {
        "interpolated_string_as_relationship_component",
        Eval_interpolated_string_as_relationship_component
    },
    {
        "interpolated_string_as_target_component",
        Eval_interpolated_string_as_target_component
    },
    {
        "interpolated_string_as_relationship_and_target_component",
        Eval_interpolated_string_as_relationship_and_target_component
    },
    {
        "dynamic_interpolated_string_as_tag",
        Eval_dynamic_interpolated_string_as_tag
    },
    {
        "dynamic_interpolated_string_as_relationship",
        Eval_dynamic_interpolated_string_as_relationship
    },
    {
        "dynamic_interpolated_string_as_target",
        Eval_dynamic_interpolated_string_as_target
    },
    {
        "assign_new_to_const_to_entity_member",
        Eval_assign_new_to_const_to_entity_member
    },
    {
        "assign_new_w_component_to_const_to_entity_member",
        Eval_assign_new_w_component_to_const_to_entity_member
    },
    {
        "assign_new_w_component_w_vars_to_const_to_entity_member",
        Eval_assign_new_w_component_w_vars_to_const_to_entity_member
    },
    {
        "assign_new_w_kind_to_const_to_entity_member",
        Eval_assign_new_w_kind_to_const_to_entity_member
    },
    {
        "assign_new_w_name_to_const_to_entity_member",
        Eval_assign_new_w_name_to_const_to_entity_member
    },
    {
        "assign_new_w_name_w_component_to_const_to_entity_member",
        Eval_assign_new_w_name_w_component_to_const_to_entity_member
    },
    {
        "assign_new_w_name_w_component_w_vars_to_const_to_entity_member",
        Eval_assign_new_w_name_w_component_w_vars_to_const_to_entity_member
    },
    {
        "assign_new_w_name_w_kind_to_const_to_entity_member",
        Eval_assign_new_w_name_w_kind_to_const_to_entity_member
    },
    {
        "assign_new_to_entity_member",
        Eval_assign_new_to_entity_member
    },
    {
        "assign_new_w_component_to_entity_member",
        Eval_assign_new_w_component_to_entity_member
    },
    {
        "assign_new_w_component_to_entity_member_w_newlines",
        Eval_assign_new_w_component_to_entity_member_w_newlines
    },
    {
        "assign_new_w_component_w_vars_to_entity_member",
        Eval_assign_new_w_component_w_vars_to_entity_member
    },
    {
        "assign_new_w_kind_to_entity_member",
        Eval_assign_new_w_kind_to_entity_member
    },
    {
        "new_w_kind_in_vector",
        Eval_new_w_kind_in_vector
    },
    {
        "new_w_kind_and_name_in_vector",
        Eval_new_w_kind_and_name_in_vector
    },
    {
        "assign_new_w_name_to_entity_member",
        Eval_assign_new_w_name_to_entity_member
    },
    {
        "assign_new_w_name_w_component_to_entity_member",
        Eval_assign_new_w_name_w_component_to_entity_member
    },
    {
        "assign_new_w_name_w_component_w_vars_to_entity_member",
        Eval_assign_new_w_name_w_component_w_vars_to_entity_member
    },
    {
        "assign_new_w_name_w_kind_to_entity_member",
        Eval_assign_new_w_name_w_kind_to_entity_member
    },
    {
        "assign_new_w_inheritance_to_entity_member",
        Eval_assign_new_w_inheritance_to_entity_member
    },
    {
        "assign_new_w_name_w_inheritance_to_entity_member",
        Eval_assign_new_w_name_w_inheritance_to_entity_member
    },
    {
        "assign_new_w_child_w_name_to_const",
        Eval_assign_new_w_child_w_name_to_const
    },
    {
        "assign_new_w_child_w_name_to_entity_member",
        Eval_assign_new_w_child_w_name_to_entity_member
    },
    {
        "assign_new_to_const_in_scope",
        Eval_assign_new_to_const_in_scope
    },
    {
        "assign_new_to_const_in_for",
        Eval_assign_new_to_const_in_for
    },
    {
        "implicit_var_as_tag",
        Eval_implicit_var_as_tag
    },
    {
        "implicit_var_as_relationship",
        Eval_implicit_var_as_relationship
    },
    {
        "implicit_var_as_target",
        Eval_implicit_var_as_target
    },
    {
        "export_const_var",
        Eval_export_const_var
    },
    {
        "export_mut_var",
        Eval_export_mut_var
    },
    {
        "export_const_var_w_type",
        Eval_export_const_var_w_type
    },
    {
        "export_mut_var_w_type",
        Eval_export_mut_var_w_type
    },
    {
        "export_const_var_w_struct",
        Eval_export_const_var_w_struct
    },
    {
        "export_mut_var_w_struct",
        Eval_export_mut_var_w_struct
    },
    {
        "export_const_var_redeclared",
        Eval_export_const_var_redeclared
    },
    {
        "export_mut_var_redeclared",
        Eval_export_mut_var_redeclared
    },
    {
        "export_const_var_redeclared_w_export_mut_var",
        Eval_export_const_var_redeclared_w_export_mut_var
    },
    {
        "export_mut_var_redeclared_w_export_const_var",
        Eval_export_mut_var_redeclared_w_export_const_var
    },
    {
        "export_const_var_redeclared_w_local_var",
        Eval_export_const_var_redeclared_w_local_var
    },
    {
        "export_mut_var_redeclared_w_local_var",
        Eval_export_mut_var_redeclared_w_local_var
    },
    {
        "local_const_var_redeclared_w_export_var",
        Eval_local_const_var_redeclared_w_export_var
    },
    {
        "local_const_var_redeclared_w_export_mut_var",
        Eval_local_const_var_redeclared_w_export_mut_var
    },
    {
        "export_const_var_used_by_other_script",
        Eval_export_const_var_used_by_other_script
    },
    {
        "export_mut_var_used_by_other_script",
        Eval_export_mut_var_used_by_other_script
    },
    {
        "export_const_var_as_component",
        Eval_export_const_var_as_component
    },
    {
        "export_mut_var_as_component",
        Eval_export_mut_var_as_component
    },
    {
        "export_scoped_const_var_as_component",
        Eval_export_scoped_const_var_as_component
    },
    {
        "export_scoped_mut_var_as_component",
        Eval_export_scoped_mut_var_as_component
    },
    {
        "export_const_var_in_scope",
        Eval_export_const_var_in_scope
    },
    {
        "export_mut_var_in_scope",
        Eval_export_mut_var_in_scope
    },
    {
        "export_mut_var_modified_from_c",
        Eval_export_mut_var_modified_from_c
    },
    {
        "export_const_var_is_not_mut_var",
        Eval_export_const_var_is_not_mut_var
    },
    {
        "export_mut_var_is_not_const_var",
        Eval_export_mut_var_is_not_const_var
    },
    {
        "export_scoped_const_var_used_by_other_script",
        Eval_export_scoped_const_var_used_by_other_script
    },
    {
        "export_scoped_mut_var_used_by_other_script",
        Eval_export_scoped_mut_var_used_by_other_script
    },
    {
        "run_script_w_module_from_scope",
        Eval_run_script_w_module_from_scope
    },
    {
        "run_script_w_nested_module_from_scope",
        Eval_run_script_w_nested_module_from_scope
    },
    {
        "run_script_w_nested_module_from_named_scope",
        Eval_run_script_w_nested_module_from_named_scope
    },
    {
        "run_script_w_nested_module_from_module",
        Eval_run_script_w_nested_module_from_module
    },
    {
        "run_script_w_nested_module_from_named_scope_managed",
        Eval_run_script_w_nested_module_from_named_scope_managed
    },
    {
        "vector_i32_component",
        Eval_vector_i32_component
    },
    {
        "vector_string_component",
        Eval_vector_string_component
    },
    {
        "vector_struct_component",
        Eval_vector_struct_component
    },
    {
        "vector_struct_field_in_struct_component",
        Eval_vector_struct_field_in_struct_component
    },
    {
        "vector_field_in_nested_struct_component",
        Eval_vector_field_in_nested_struct_component
    },
    {
        "vector_field_followed_by_scalar",
        Eval_vector_field_followed_by_scalar
    },
    {
        "two_vector_fields_in_struct_component",
        Eval_two_vector_fields_in_struct_component
    },
    {
        "vector_of_struct_with_vector_field",
        Eval_vector_of_struct_with_vector_field
    },
    {
        "vector_i32_export_var",
        Eval_vector_i32_export_var
    },
    {
        "vector_string_export_var",
        Eval_vector_string_export_var
    },
    {
        "vector_struct_export_var",
        Eval_vector_struct_export_var
    },
    {
        "opaque_vector_i32_component",
        Eval_opaque_vector_i32_component
    },
    {
        "opaque_vector_i32_export_var",
        Eval_opaque_vector_i32_export_var
    },
    {
        "pair_after_const_int",
        Eval_pair_after_const_int
    },
    {
        "pair_after_const_string",
        Eval_pair_after_const_string
    },
    {
        "pair_after_const_identifier",
        Eval_pair_after_const_identifier
    },
    {
        "tree_parent",
        Eval_tree_parent
    },
    {
        "tree_parent_nested",
        Eval_tree_parent_nested
    },
    {
        "tree_parent_nested_childof",
        Eval_tree_parent_nested_childof
    },
    {
        "tree_childof_nested_parent",
        Eval_tree_childof_nested_parent
    },
    {
        "tree_parent_existing_child",
        Eval_tree_parent_existing_child
    },
    {
        "tree_parent_existing_child_2",
        Eval_tree_parent_existing_child_2
    },
    {
        "tree_prefab_override_child",
        Eval_tree_prefab_override_child
    },
    {
        "tree_parent_nested_w_if_scope",
        Eval_tree_parent_nested_w_if_scope
    },
    {
        "tree_parent_nested_w_if_else_scope",
        Eval_tree_parent_nested_w_if_else_scope
    },
    {
        "tree_parent_nested_w_for_scope",
        Eval_tree_parent_nested_w_for_scope
    },
    {
        "tree_parent_nested_w_pair_scope",
        Eval_tree_parent_nested_w_pair_scope
    },
    {
        "tree_parent_nested_w_with_scope",
        Eval_tree_parent_nested_w_with_scope
    },
    {
        "update_after_add_remove_tree_parent",
        Eval_update_after_add_remove_tree_parent
    },
    {
        "prefab_default_tree_parent",
        Eval_prefab_default_tree_parent
    },
    {
        "prefab_tree_childof",
        Eval_prefab_tree_childof
    },
    {
        "prefab_tree_childof_nested_parent",
        Eval_prefab_tree_childof_nested_parent
    },
    {
        "prefab_default_tree_parent_nested_childof",
        Eval_prefab_default_tree_parent_nested_childof
    },
    {
        "prefab_in_tree_childof_scope",
        Eval_prefab_in_tree_childof_scope
    },
    {
        "prefab_default_tree_parent_instance",
        Eval_prefab_default_tree_parent_instance
    },
    {
        "assign_eq_enum_to_component",
        Eval_assign_eq_enum_to_component
    },
    {
        "assign_eq_enum_to_const",
        Eval_assign_eq_enum_to_const
    },
    {
        "using_w_comment",
        Eval_using_w_comment
    },
    {
        "using_comment_no_space_after_keyword",
        Eval_using_comment_no_space_after_keyword
    },
    {
        "2_using_w_comment",
        Eval_2_using_w_comment
    },
    {
        "using_wildcard_w_comment",
        Eval_using_wildcard_w_comment
    },
    {
        "module_stmt_w_comment",
        Eval_module_stmt_w_comment
    },
    {
        "module_stmt_w_comment_crlf",
        Eval_module_stmt_w_comment_crlf
    },
    {
        "template_stmt_w_comment",
        Eval_template_stmt_w_comment
    },
    {
        "const_var_expr_w_comment",
        Eval_const_var_expr_w_comment
    },
    {
        "const_var_initializer_w_comment",
        Eval_const_var_initializer_w_comment
    },
    {
        "export_const_var_w_comment",
        Eval_export_const_var_w_comment
    },
    {
        "export_mut_var_w_comment",
        Eval_export_mut_var_w_comment
    },
    {
        "auto_override_tag_w_comment",
        Eval_auto_override_tag_w_comment
    },
    {
        "pair_tag_w_comment",
        Eval_pair_tag_w_comment
    },
    {
        "negative_hex_and_binary_literals",
        Eval_negative_hex_and_binary_literals
    },
    {
        "scientific_notation_negative_exponent",
        Eval_scientific_notation_negative_exponent
    },
    {
        "scientific_notation_positive_exponent_sign",
        Eval_scientific_notation_positive_exponent_sign
    },
    {
        "const_var_w_new_expr_two_tags",
        Eval_const_var_w_new_expr_two_tags
    },
    {
        "const_var_w_new_expr_tag_component",
        Eval_const_var_w_new_expr_tag_component
    },
    {
        "empty_entity_kind",
        Eval_empty_entity_kind
    },
    {
        "component_expr_scalar",
        Eval_component_expr_scalar
    },
    {
        "component_expr_binary",
        Eval_component_expr_binary
    },
    {
        "component_expr_var",
        Eval_component_expr_var
    },
    {
        "component_expr_function",
        Eval_component_expr_function
    },
    {
        "pair_component_expr",
        Eval_pair_component_expr
    },
    {
        "assign_w_component_expr",
        Eval_assign_w_component_expr
    },
    {
        "component_expr_member",
        Eval_component_expr_member
    },
    {
        "component_expr_swizzle",
        Eval_component_expr_swizzle
    },
    {
        "component_expr_swizzle_reorder",
        Eval_component_expr_swizzle_reorder
    },
    {
        "component_expr_swizzle_repeat",
        Eval_component_expr_swizzle_repeat
    },
    {
        "component_expr_swizzle_subset",
        Eval_component_expr_swizzle_subset
    },
    {
        "component_expr_swizzle_rgb",
        Eval_component_expr_swizzle_rgb
    },
    {
        "component_expr_swizzle_no_target_type",
        Eval_component_expr_swizzle_no_target_type
    },
    {
        "component_expr_swizzle_incompatible_target",
        Eval_component_expr_swizzle_incompatible_target
    },
    {
        "component_expr_unresolved_member",
        Eval_component_expr_unresolved_member
    },
    {
        "component_expr_swizzle_initializer_r",
        Eval_component_expr_swizzle_initializer_r
    },
    {
        "component_expr_swizzle_initializer_rg",
        Eval_component_expr_swizzle_initializer_rg
    },
    {
        "component_expr_swizzle_initializer_rgb",
        Eval_component_expr_swizzle_initializer_rgb
    },
    {
        "component_expr_swizzle_initializer_rgba",
        Eval_component_expr_swizzle_initializer_rgba
    },
    {
        "component_expr_member_no_var",
        Eval_component_expr_member_no_var
    },
    {
        "map_i64_i32_component",
        Eval_map_i64_i32_component
    },
    {
        "map_i64_string_component",
        Eval_map_i64_string_component
    },
    {
        "map_entity_struct_component",
        Eval_map_entity_struct_component
    },
    {
        "map_component_empty",
        Eval_map_component_empty
    },
    {
        "map_component_object_literal",
        Eval_map_component_object_literal
    },
    {
        "map_enum_i32_component",
        Eval_map_enum_i32_component
    },
    {
        "map_bitmask_i32_component",
        Eval_map_bitmask_i32_component
    },
    {
        "map_bitmask_i32_component_w_expr_key",
        Eval_map_bitmask_i32_component_w_expr_key
    },
    {
        "map_i64_i32_component_w_expr_key",
        Eval_map_i64_i32_component_w_expr_key
    },
    {
        "map_i64_i32_component_w_var_key",
        Eval_map_i64_i32_component_w_var_key
    },
    {
        "map_component_element",
        Eval_map_component_element
    },
    {
        "map_export_var_element",
        Eval_map_export_var_element
    },
    {
        "struct_export_var_member",
        Eval_struct_export_var_member
    },
    {
        "array_export_var_element",
        Eval_array_export_var_element
    },
    {
        "vector_export_var_element",
        Eval_vector_export_var_element
    },
    {
        "struct_w_value_member",
        Eval_struct_w_value_member
    },
    {
        "struct_w_value_member_w_type",
        Eval_struct_w_value_member_w_type
    },
    {
        "struct_w_value_member_reassign",
        Eval_struct_w_value_member_reassign
    },
    {
        "struct_w_value_member_w_struct_at_offset",
        Eval_struct_w_value_member_w_struct_at_offset
    },
    {
        "value_component",
        Eval_value_component
    },
    {
        "value_const_var",
        Eval_value_const_var
    },
    {
        "var_w_value_name",
        Eval_var_w_value_name
    },
    {
        "component_expr_free_w_deleted_type",
        Eval_component_expr_free_w_deleted_type
    },
    {
        "component_expr_free_w_deleted_type_w_string",
        Eval_component_expr_free_w_deleted_type_w_string
    },
    {
        "component_expr_free_w_type_deleted_by_script_update",
        Eval_component_expr_free_w_type_deleted_by_script_update
    },
    {
        "opaque_vector_member_at_offset",
        Eval_opaque_vector_member_at_offset
    },
    {
        "opaque_vector_of_structs_member_at_offset",
        Eval_opaque_vector_of_structs_member_at_offset
    },
    {
        "opaque_vector_of_structs_member_at_offset_zero",
        Eval_opaque_vector_of_structs_member_at_offset_zero
    },
    {
        "opaque_struct_member_at_offset",
        Eval_opaque_struct_member_at_offset
    },
    {
        "script_expr",
        Eval_script_expr
    },
    {
        "script_expr_empty",
        Eval_script_expr_empty
    },
    {
        "script_expr_multiline",
        Eval_script_expr_multiline
    },
    {
        "script_expr_nested",
        Eval_script_expr_nested
    },
    {
        "script_expr_hoist_using",
        Eval_script_expr_hoist_using
    },
    {
        "script_expr_hoist_wildcard_using",
        Eval_script_expr_hoist_wildcard_using
    },
    {
        "script_expr_followed_by_stmt",
        Eval_script_expr_followed_by_stmt
    },
    {
        "script_expr_invalid_body",
        Eval_script_expr_invalid_body
    },
    {
        "script_expr_unterminated",
        Eval_script_expr_unterminated
    },
    {
        "using_cleared_after_script",
        Eval_using_cleared_after_script
    },
    {
        "pair_scope_new_target_eval_twice",
        Eval_pair_scope_new_target_eval_twice
    },
    {
        "for_loop_named_child_in_interpolated_parent",
        Eval_for_loop_named_child_in_interpolated_parent
    },
    {
        "entity_scope_after_export_const_same_name",
        Eval_entity_scope_after_export_const_same_name
    },
    {
        "existing_child_of_reopened_parent",
        Eval_existing_child_of_reopened_parent
    },
    {
        "pair_scope_target_shadowed_by_root_entity",
        Eval_pair_scope_target_shadowed_by_root_entity
    },
    {
        "pair_scope_predeclared_entity_export_const",
        Eval_pair_scope_predeclared_entity_export_const
    },
    {
        "has_expr_pair_w_enum_constant",
        Eval_has_expr_pair_w_enum_constant
    },
    {
        "has_expr_in_if",
        Eval_has_expr_in_if
    },
    {
        "const_bool_from_optional_component",
        Eval_const_bool_from_optional_component
    },
    {
        "component_initializer_w_function_that_moves_entity",
        Eval_component_initializer_w_function_that_moves_entity
    },
    {
        "component_initializer_w_function_that_moves_entity_w_on_replace",
        Eval_component_initializer_w_function_that_moves_entity_w_on_replace
    },
    {
        "struct_member_initializer_w_function_that_moves_member",
        Eval_struct_member_initializer_w_function_that_moves_member
    },
    {
        "enum_constant_w_function_that_moves_constant",
        Eval_enum_constant_w_function_that_moves_constant
    },
    {
        "script_update_w_on_remove_observer_that_moves_script_entity",
        Eval_script_update_w_on_remove_observer_that_moves_script_entity
    },
    {
        "struct_member_w_forward_declared_type",
        Eval_struct_member_w_forward_declared_type
    },
    {
        "enum_constant_w_forward_declared_value",
        Eval_enum_constant_w_forward_declared_value
    },
    {
        "const_var_large_struct_no_leak",
        Eval_const_var_large_struct_no_leak
    },
    {
        "delete_managed_script_shared_table_no_leak",
        Eval_delete_managed_script_shared_table_no_leak
    },
    {
        "stmt_after_comment_w_comment_open",
        Eval_stmt_after_comment_w_comment_open
    },
    {
        "stmt_after_newline_w_vertical_tab",
        Eval_stmt_after_newline_w_vertical_tab
    },
    {
        "assign_inline_array_member_from_array_expr",
        Eval_assign_inline_array_member_from_array_expr
    },
    {
        "component_expr_w_type_from_same_script",
        Eval_component_expr_w_type_from_same_script
    },
    {
        "const_var_from_large_component_no_leak",
        Eval_const_var_from_large_component_no_leak
    },
    {
        "const_var_from_large_component_member_no_leak",
        Eval_const_var_from_large_component_member_no_leak
    },
    {
        "const_var_from_large_array_element_no_leak",
        Eval_const_var_from_large_array_element_no_leak
    },
    {
        "update_script_that_declares_script_entity",
        Eval_update_script_that_declares_script_entity
    },
    {
        "update_script_that_declares_parent_of_script_entity",
        Eval_update_script_that_declares_parent_of_script_entity
    },
    {
        "update_script_that_declares_struct_w_script_entity_name",
        Eval_update_script_that_declares_struct_w_script_entity_name
    },
    {
        "update_script_that_declares_enum_w_script_entity_name",
        Eval_update_script_that_declares_enum_w_script_entity_name
    },
    {
        "script_refers_to_script_entity",
        Eval_script_refers_to_script_entity
    },
    {
        "vector_of_struct_w_array_member",
        Eval_vector_of_struct_w_array_member
    },
    {
        "rerun_script_w_enum_type_w_underlying_type_in_use",
        Eval_rerun_script_w_enum_type_w_underlying_type_in_use
    },
    {
        "enum_w_float_underlying_type",
        Eval_enum_w_float_underlying_type
    },
    {
        "enum_w_struct_underlying_type",
        Eval_enum_w_struct_underlying_type
    },
    {
        "struct_w_member_of_own_type",
        Eval_struct_w_member_of_own_type
    },
    {
        "struct_w_inline_array_member_of_own_type",
        Eval_struct_w_inline_array_member_of_own_type
    },
    {
        "struct_w_32_members",
        Eval_struct_w_32_members
    },
    {
        "struct_w_64_members",
        Eval_struct_w_64_members
    },
    {
        "enum_w_duplicate_constant_values",
        Eval_enum_w_duplicate_constant_values
    },
    {
        "bitmask_w_duplicate_constant_values",
        Eval_bitmask_w_duplicate_constant_values
    },
    {
        "kind_entity_before_scope_close_same_line",
        Eval_kind_entity_before_scope_close_same_line
    },
    {
        "kind_entity_w_base_before_scope_close_same_line",
        Eval_kind_entity_w_base_before_scope_close_same_line
    },
    {
        "auto_override_before_scope_close_same_line",
        Eval_auto_override_before_scope_close_same_line
    },
    {
        "auto_override_pair_before_scope_close_same_line",
        Eval_auto_override_pair_before_scope_close_same_line
    },
    {
        "module_stmt_w_semicolon",
        Eval_module_stmt_w_semicolon
    },
    {
        "module_stmt_at_end_of_script",
        Eval_module_stmt_at_end_of_script
    },
    {
        "ir_managed_script_desc",
        Eval_ir_managed_script_desc
    },
    {
        "ir_eval_desc",
        Eval_ir_eval_desc
    },
    {
        "ir_to_str",
        Eval_ir_to_str
    },
    {
        "ir_managed_script_update_keeps_runtime",
        Eval_ir_managed_script_update_keeps_runtime
    },
    {
        "string_interpolation_of_scalar_types",
        Eval_string_interpolation_of_scalar_types
    },
    {
        "string_interpolation_of_const_parts",
        Eval_string_interpolation_of_const_parts
    },
    {
        "string_interpolation_of_const_parts_w_leading_literal",
        Eval_string_interpolation_of_const_parts_w_leading_literal
    },
    {
        "string_interpolation_of_vector",
        Eval_string_interpolation_of_vector
    },
    {
        "string_interpolation_of_vector_of_strings",
        Eval_string_interpolation_of_vector_of_strings
    },
    {
        "string_interpolation_of_vector_of_vectors",
        Eval_string_interpolation_of_vector_of_vectors
    },
    {
        "string_interpolation_of_array",
        Eval_string_interpolation_of_array
    },
    {
        "string_interpolation_of_map",
        Eval_string_interpolation_of_map
    },
    {
        "string_interpolation_of_struct",
        Eval_string_interpolation_of_struct
    },
    {
        "string_interpolation_of_nested_struct",
        Eval_string_interpolation_of_nested_struct
    },
    {
        "string_interpolation_of_enum",
        Eval_string_interpolation_of_enum
    },
    {
        "string_interpolation_of_bitmask",
        Eval_string_interpolation_of_bitmask
    },
    {
        "string_interpolation_of_collection_expr",
        Eval_string_interpolation_of_collection_expr
    },
    {
        "string_interpolation_of_collection_in_function",
        Eval_string_interpolation_of_collection_in_function
    },
    {
        "interpolated_name_w_collection_literal",
        Eval_interpolated_name_w_collection_literal
    },
    {
        "interpolated_name_w_vector_in_for",
        Eval_interpolated_name_w_vector_in_for
    },
    {
        "while_count",
        Eval_while_count
    },
    {
        "while_count_vars",
        Eval_while_count_vars
    },
    {
        "while_count_1_4",
        Eval_while_count_1_4
    },
    {
        "while_count_min_1_2",
        Eval_while_count_min_1_2
    },
    {
        "while_newline_before_scope",
        Eval_while_newline_before_scope
    },
    {
        "while_paren_cond",
        Eval_while_paren_cond
    },
    {
        "while_no_space_before_paren",
        Eval_while_no_space_before_paren
    },
    {
        "while_false",
        Eval_while_false
    },
    {
        "while_bool_cond",
        Eval_while_bool_cond
    },
    {
        "while_continue",
        Eval_while_continue
    },
    {
        "while_continue_same_line",
        Eval_while_continue_same_line
    },
    {
        "while_continue_nested_scope",
        Eval_while_continue_nested_scope
    },
    {
        "while_continue_nested_while",
        Eval_while_continue_nested_while
    },
    {
        "while_continue_nested_for",
        Eval_while_continue_nested_for
    },
    {
        "for_continue_nested_while",
        Eval_for_continue_nested_while
    },
    {
        "while_w_await",
        Eval_while_w_await
    },
    {
        "while_true_in_script_block",
        Eval_while_true_in_script_block
    },
    {
        "while_updates_managed_script",
        Eval_while_updates_managed_script
    },
    {
        "while_two_instances",
        Eval_while_two_instances
    },
    {
        "while_cond_struct_fails",
        Eval_while_cond_struct_fails
    },
    {
        "while_outside_async_fails",
        Eval_while_outside_async_fails
    },
    {
        "while_in_script_root_fails",
        Eval_while_in_script_root_fails
    },
    {
        "while_in_entity_scope_fails",
        Eval_while_in_entity_scope_fails
    },
    {
        "while_in_for_fails",
        Eval_while_in_for_fails
    },
    {
        "while_missing_scope_fails",
        Eval_while_missing_scope_fails
    },
    {
        "while_missing_cond_fails",
        Eval_while_missing_cond_fails
    },
    {
        "while_continue_outside_loop_fails",
        Eval_while_continue_outside_loop_fails
    },
    {
        "while_entity_in_body_fails",
        Eval_while_entity_in_body_fails
    },
    {
        "while_to_str",
        Eval_while_to_str
    },
    {
        "mut_assign_int",
        Eval_mut_assign_int
    },
    {
        "mut_assign_typed_i32",
        Eval_mut_assign_typed_i32
    },
    {
        "mut_assign_f32_from_int",
        Eval_mut_assign_f32_from_int
    },
    {
        "mut_assign_f32_from_f64_expr",
        Eval_mut_assign_f32_from_f64_expr
    },
    {
        "mut_assign_int_from_f32",
        Eval_mut_assign_int_from_f32
    },
    {
        "mut_assign_bool",
        Eval_mut_assign_bool
    },
    {
        "mut_assign_string",
        Eval_mut_assign_string
    },
    {
        "mut_assign_string_interpolated",
        Eval_mut_assign_string_interpolated
    },
    {
        "mut_assign_entity",
        Eval_mut_assign_entity
    },
    {
        "mut_assign_this",
        Eval_mut_assign_this
    },
    {
        "mut_assign_struct",
        Eval_mut_assign_struct
    },
    {
        "mut_assign_struct_from_var",
        Eval_mut_assign_struct_from_var
    },
    {
        "mut_assign_from_prop",
        Eval_mut_assign_from_prop
    },
    {
        "mut_assign_from_mut",
        Eval_mut_assign_from_mut
    },
    {
        "mut_assign_from_const",
        Eval_mut_assign_from_const
    },
    {
        "mut_assign_from_local_const",
        Eval_mut_assign_from_local_const
    },
    {
        "mut_assign_twice",
        Eval_mut_assign_twice
    },
    {
        "mut_assign_two_muts",
        Eval_mut_assign_two_muts
    },
    {
        "mut_assign_updates_child",
        Eval_mut_assign_updates_child
    },
    {
        "mut_assign_updates_conditional",
        Eval_mut_assign_updates_conditional
    },
    {
        "mut_assign_same_value_no_update",
        Eval_mut_assign_same_value_no_update
    },
    {
        "mut_assign_after_await",
        Eval_mut_assign_after_await
    },
    {
        "mut_assign_in_if",
        Eval_mut_assign_in_if
    },
    {
        "mut_assign_in_for",
        Eval_mut_assign_in_for
    },
    {
        "mut_assign_in_try_catch",
        Eval_mut_assign_in_try_catch
    },
    {
        "mut_assign_two_instances",
        Eval_mut_assign_two_instances
    },
    {
        "mut_assign_then_set_from_c",
        Eval_mut_assign_then_set_from_c
    },
    {
        "mut_assign_to_str",
        Eval_mut_assign_to_str
    },
    {
        "mut_assign_to_prop_fails",
        Eval_mut_assign_to_prop_fails
    },
    {
        "mut_assign_to_const_fails",
        Eval_mut_assign_to_const_fails
    },
    {
        "mut_assign_to_local_const_fails",
        Eval_mut_assign_to_local_const_fails
    },
    {
        "mut_assign_to_this_fails",
        Eval_mut_assign_to_this_fails
    },
    {
        "mut_assign_outside_async_fails",
        Eval_mut_assign_outside_async_fails
    },
    {
        "mut_assign_in_script_root_fails",
        Eval_mut_assign_in_script_root_fails
    },
    {
        "mut_assign_in_script_async",
        Eval_mut_assign_in_script_async
    },
    {
        "mut_assign_unknown_var_fails",
        Eval_mut_assign_unknown_var_fails
    },
    {
        "mut_assign_member_fails",
        Eval_mut_assign_member_fails
    },
    {
        "mut_assign_string_to_int_fails",
        Eval_mut_assign_string_to_int_fails
    },
    {
        "mut_assign_int_to_string_fails",
        Eval_mut_assign_int_to_string_fails
    },
    {
        "mut_assign_struct_to_int_fails",
        Eval_mut_assign_struct_to_int_fails
    },
    {
        "mut_assign_missing_expr_fails",
        Eval_mut_assign_missing_expr_fails
    },
    {
        "struct_wo_members",
        Eval_struct_wo_members
    },
    {
        "typed_var_w_semicolon",
        Eval_typed_var_w_semicolon
    },
    {
        "typed_var_w_semicolon_in_scope",
        Eval_typed_var_w_semicolon_in_scope
    },
    {
        "typed_var_before_scope_close",
        Eval_typed_var_before_scope_close
    },
    {
        "typed_var_w_trailing_whitespace",
        Eval_typed_var_w_trailing_whitespace
    },
    {
        "typed_var_w_trailing_comment",
        Eval_typed_var_w_trailing_comment
    },
    {
        "typed_var_w_trailing_multiline_comment",
        Eval_typed_var_w_trailing_multiline_comment
    },
    {
        "typed_var_w_crlf",
        Eval_typed_var_w_crlf
    },
    {
        "export_typed_var_w_semicolon",
        Eval_export_typed_var_w_semicolon
    },
    {
        "new_entity_members_newline_separated",
        Eval_new_entity_members_newline_separated
    },
    {
        "newline_separated_numbers",
        Eval_newline_separated_numbers
    },
    {
        "newline_separated_negative_numbers",
        Eval_newline_separated_negative_numbers
    },
    {
        "newline_separated_vector_numbers",
        Eval_newline_separated_vector_numbers
    },
    {
        "newline_separated_nested_vectors",
        Eval_newline_separated_nested_vectors
    },
    {
        "newline_separated_array_members",
        Eval_newline_separated_array_members
    },
    {
        "newline_separated_template_args",
        Eval_newline_separated_template_args
    },
    {
        "newline_separated_function_args",
        Eval_newline_separated_function_args
    },
    {
        "multiline_string_escaped_backslash",
        Eval_multiline_string_escaped_backslash
    },
    {
        "multiline_string_escaped_backtick",
        Eval_multiline_string_escaped_backtick
    },
    {
        "with_newline_after_comma",
        Eval_with_newline_after_comma
    },
    {
        "pair_scope_open_on_next_line",
        Eval_pair_scope_open_on_next_line
    },
    {
        "if_not_wo_space",
        Eval_if_not_wo_space
    },
    {
        "keyword_member_w_space_before_colon",
        Eval_keyword_member_w_space_before_colon
    },
    {
        "using_wildcard_long_name",
        Eval_using_wildcard_long_name
    },
    {
        "ir_to_str_before_eval",
        Eval_ir_to_str_before_eval
    },
    {
        "ir_to_str_w_async_block",
        Eval_ir_to_str_w_async_block
    },
    {
        "tree_parent_w_annot_before_entity",
        Eval_tree_parent_w_annot_before_entity
    },
    {
        "update_script_from_system",
        Eval_update_script_from_system
    },
    {
        "struct_member_w_vector_type_declared_in_same_script",
        Eval_struct_member_w_vector_type_declared_in_same_script
    },
    {
        "struct_member_w_array_type_declared_in_same_script",
        Eval_struct_member_w_array_type_declared_in_same_script
    },
    {
        "vector_type_w_member_struct_declared_in_same_script",
        Eval_vector_type_w_member_struct_declared_in_same_script
    },
    {
        "vector_type_decl_as_component_in_same_script",
        Eval_vector_type_decl_as_component_in_same_script
    },
    {
        "array_type_decl_as_component_in_same_script",
        Eval_array_type_decl_as_component_in_same_script
    },
    {
        "struct_member_w_map_type_declared_in_same_script",
        Eval_struct_member_w_map_type_declared_in_same_script
    },
    {
        "struct_member_w_primitive_type_declared_in_same_script",
        Eval_struct_member_w_primitive_type_declared_in_same_script
    },
    {
        "map_type_w_member_struct_declared_in_same_script",
        Eval_map_type_w_member_struct_declared_in_same_script
    },
    {
        "map_type_decl_as_component_in_same_script",
        Eval_map_type_decl_as_component_in_same_script
    },
    {
        "primitive_type_decl_as_component_in_same_script",
        Eval_primitive_type_decl_as_component_in_same_script
    },
    {
        "primitive_type_w_kind_u64_in_same_script",
        Eval_primitive_type_w_kind_u64_in_same_script
    },
    {
        "reopen_entity_overwrite_component_warns",
        Eval_reopen_entity_overwrite_component_warns
    },
    {
        "reopen_entity_different_component_no_warn",
        Eval_reopen_entity_different_component_no_warn
    },
    {
        "reopen_entity_overwrite_pair_warns",
        Eval_reopen_entity_overwrite_pair_warns
    },
    {
        "named_entity_in_for_loop_warns",
        Eval_named_entity_in_for_loop_warns
    },
    {
        "named_child_in_for_loop_warns",
        Eval_named_child_in_for_loop_warns
    },
    {
        "interpolated_name_in_for_loop_no_warn",
        Eval_interpolated_name_in_for_loop_no_warn
    },
    {
        "child_of_interpolated_name_in_for_loop_no_warn",
        Eval_child_of_interpolated_name_in_for_loop_no_warn
    },
    {
        "named_entity_w_tag_in_for_loop_no_warn",
        Eval_named_entity_w_tag_in_for_loop_no_warn
    },
    {
        "fini_w_prefab_hierarchy_w_inherited_child",
        Eval_fini_w_prefab_hierarchy_w_inherited_child
    },
    {
        "typed_var_w_multiline_binary_expr",
        Eval_typed_var_w_multiline_binary_expr
    },
    {
        "typed_var_w_multiline_conditional",
        Eval_typed_var_w_multiline_conditional
    },
    {
        "typed_var_w_newline_after_assign",
        Eval_typed_var_w_newline_after_assign
    },
    {
        "to_constant_w_enum_type",
        Eval_to_constant_w_enum_type
    },
    {
        "to_constant_wo_type",
        Eval_to_constant_wo_type
    },
    {
        "to_constant_w_explicit_values",
        Eval_to_constant_w_explicit_values
    },
    {
        "to_constant_w_entity_var",
        Eval_to_constant_w_entity_var
    },
    {
        "to_constant_not_a_constant",
        Eval_to_constant_not_a_constant
    },
    {
        "qualified_enum_constant_wo_type",
        Eval_qualified_enum_constant_wo_type
    },
    {
        "qualified_enum_constant_w_entity_type",
        Eval_qualified_enum_constant_w_entity_type
    },
    {
        "to_constant_compare_w_int",
        Eval_to_constant_compare_w_int
    },
    {
        "to_constant_as_index",
        Eval_to_constant_as_index
    },
    {
        "entity_as_index",
        Eval_entity_as_index
    },
    {
        "entity_as_index_in_export_const",
        Eval_entity_as_index_in_export_const
    },
    {
        "const_w_conditional_initializers",
        Eval_const_w_conditional_initializers
    },
    {
        "const_w_conditional_value_and_initializer",
        Eval_const_w_conditional_value_and_initializer
    },
    {
        "const_w_conditional_values",
        Eval_const_w_conditional_values
    },
    {
        "const_w_positional_list_wo_braces",
        Eval_const_w_positional_list_wo_braces
    },
    {
        "const_w_member_list_wo_braces",
        Eval_const_w_member_list_wo_braces
    },
    {
        "const_w_match_value",
        Eval_const_w_match_value
    },
    {
        "const_w_function_value",
        Eval_const_w_function_value
    },
    {
        "prop_w_conditional_values",
        Eval_prop_w_conditional_values
    },
    {
        "component_w_single_value_for_struct",
        Eval_component_w_single_value_for_struct
    },
    {
        "const_w_single_value_for_struct",
        Eval_const_w_single_value_for_struct
    },
    {
        "component_w_single_value_for_vector",
        Eval_component_w_single_value_for_vector
    },
    {
        "const_w_single_value_for_vector",
        Eval_const_w_single_value_for_vector
    },
    {
        "component_and_const_w_single_value_of_type",
        Eval_component_and_const_w_single_value_of_type
    },
    {
        "member_initializer_for_enum_component",
        Eval_member_initializer_for_enum_component
    },
    {
        "typed_var_w_newline_in_parens_of_conditional_branch",
        Eval_typed_var_w_newline_in_parens_of_conditional_branch
    },
    {
        "multiline_collection_literal_as_right_operand",
        Eval_multiline_collection_literal_as_right_operand
    },
    {
        "pair_w_tgt_dollar_var_in_module",
        Eval_pair_w_tgt_dollar_var_in_module
    },
    {
        "pair_w_rel_dollar_var_in_module",
        Eval_pair_w_rel_dollar_var_in_module
    },
    {
        "redefine_struct_owned_by_other_script",
        Eval_redefine_struct_owned_by_other_script
    },
    {
        "redefine_struct_w_scope_owned_by_other_script",
        Eval_redefine_struct_w_scope_owned_by_other_script
    },
    {
        "redefine_enum_owned_by_other_script",
        Eval_redefine_enum_owned_by_other_script
    },
    {
        "redefine_bitmask_owned_by_other_script",
        Eval_redefine_bitmask_owned_by_other_script
    },
    {
        "add_tag_to_entity_owned_by_other_script",
        Eval_add_tag_to_entity_owned_by_other_script
    },
    {
        "add_pair_to_entity_owned_by_other_script",
        Eval_add_pair_to_entity_owned_by_other_script
    },
    {
        "set_component_on_entity_owned_by_other_script",
        Eval_set_component_on_entity_owned_by_other_script
    },
    {
        "add_component_to_entity_owned_by_other_script",
        Eval_add_component_to_entity_owned_by_other_script
    },
    {
        "add_base_to_entity_owned_by_other_script",
        Eval_add_base_to_entity_owned_by_other_script
    },
    {
        "set_kind_of_entity_owned_by_other_script",
        Eval_set_kind_of_entity_owned_by_other_script
    },
    {
        "annotate_entity_owned_by_other_script",
        Eval_annotate_entity_owned_by_other_script
    },
    {
        "with_tag_on_entity_owned_by_other_script",
        Eval_with_tag_on_entity_owned_by_other_script
    },
    {
        "add_tag_to_child_owned_by_other_script",
        Eval_add_tag_to_child_owned_by_other_script
    },
    {
        "add_tag_in_if_to_entity_owned_by_other_script",
        Eval_add_tag_in_if_to_entity_owned_by_other_script
    },
    {
        "retype_member_of_struct_owned_by_other_script",
        Eval_retype_member_of_struct_owned_by_other_script
    },
    {
        "retype_member_of_builtin_struct",
        Eval_retype_member_of_builtin_struct
    },
    {
        "match_on_struct_value",
        Eval_match_on_struct_value
    },
    {
        "update_script_w_existing_entity",
        Eval_update_script_w_existing_entity
    },
    {
        "ir_template_mut_fn_call",
        Eval_ir_template_mut_fn_call
    },
    {
        "script_clear_not_alive_instance",
        Eval_script_clear_not_alive_instance
    },
    {
        "script_update_not_alive_instance",
        Eval_script_update_not_alive_instance
    },
    {
        "script_init_wo_code",
        Eval_script_init_wo_code
    },
    {
        "component_larger_than_stack",
        Eval_component_larger_than_stack
    },
    {
        "set_component_size_in_use",
        Eval_set_component_size_in_use
    },
    {
        "add_relationship_as_tag",
        Eval_add_relationship_as_tag
    },
    {
        "eval_function_deleted_after_parse",
        Eval_eval_function_deleted_after_parse
    },
    {
        "eval_module_deleted_after_parse",
        Eval_eval_module_deleted_after_parse
    },
    {
        "opaque_assign_char_out_of_signed_range",
        Eval_opaque_assign_char_out_of_signed_range
    },
    {
        "value_member_w_not_alive_entity",
        Eval_value_member_w_not_alive_entity
    },
    {
        "using_entity_deleted_between_evals",
        Eval_using_entity_deleted_between_evals
    },
    {
        "redeclare_struct_in_use",
        Eval_redeclare_struct_in_use
    },
    {
        "reeval_method_on_replaced_left_after_type_error",
        Eval_reeval_method_on_replaced_left_after_type_error
    },
    {
        "reeval_template_after_failed_compile_deleted_template",
        Eval_reeval_template_after_failed_compile_deleted_template
    },
    {
        "script_visitor_wo_callback",
        Eval_script_visitor_wo_callback
    },
    {
        "script_visitor_wo_callback_dynamic_id",
        Eval_script_visitor_wo_callback_dynamic_id
    },
    {
        "component_initializer_non_copyable_member",
        Eval_component_initializer_non_copyable_member
    },
    {
        "script_replaces_own_script_component",
        Eval_script_replaces_own_script_component
    },
    {
        "reeval_collection_mutate_call_after_type_error",
        Eval_reeval_collection_mutate_call_after_type_error
    },
    {
        "reeval_collection_mutate_call_on_invalid_target",
        Eval_reeval_collection_mutate_call_on_invalid_target
    },
    {
        "redefine_struct_in_use_as_vector",
        Eval_redefine_struct_in_use_as_vector
    },
    {
        "reactive_query_var_src_only",
        Eval_reactive_query_var_src_only
    },
    {
        "clear_script_w_on_delete_panic_constraint",
        Eval_clear_script_w_on_delete_panic_constraint
    },
    {
        "redeclare_struct_in_use_as_bitmask",
        Eval_redeclare_struct_in_use_as_bitmask
    },
    {
        "redeclare_enum_in_use_as_bitmask",
        Eval_redeclare_enum_in_use_as_bitmask
    },
    {
        "new_unresolved_entity_name_reeval",
        Eval_new_unresolved_entity_name_reeval
    },
    {
        "interpolated_name_unresolved_var_reeval",
        Eval_interpolated_name_unresolved_var_reeval
    },
    {
        "export_const_from_export_const",
        Eval_export_const_from_export_const
    },
    {
        "export_mut_from_export_const",
        Eval_export_mut_from_export_const
    },
    {
        "export_const_from_local_const",
        Eval_export_const_from_local_const
    },
    {
        "export_const_from_local_const_collection",
        Eval_export_const_from_local_const_collection
    },
    {
        "export_const_from_local_const_in_initializer",
        Eval_export_const_from_local_const_in_initializer
    },
    {
        "export_mut_from_local_const",
        Eval_export_mut_from_local_const
    },
    {
        "export_const_from_local_const_in_scope",
        Eval_export_const_from_local_const_in_scope
    },
    {
        "export_const_from_template_prop",
        Eval_export_const_from_template_prop
    },
    {
        "export_const_from_template_mut",
        Eval_export_const_from_template_mut
    },
    {
        "pair_scope_isa_creates_cycle",
        Eval_pair_scope_isa_creates_cycle
    },
    {
        "struct_member_unit_not_alive",
        Eval_struct_member_unit_not_alive
    },
    {
        "redeclare_base_struct_w_member",
        Eval_redeclare_base_struct_w_member
    },
    {
        "template_redefines_component_in_use",
        Eval_template_redefines_component_in_use
    },
    {
        "type_component_on_non_component",
        Eval_type_component_on_non_component
    },
    {
        "template_child_w_relationship_tag",
        Eval_template_child_w_relationship_tag
    },
    {
        "redeclare_struct_after_failed_managed_script",
        Eval_redeclare_struct_after_failed_managed_script
    },
    {
        "redefine_instantiated_prefab_w_child",
        Eval_redefine_instantiated_prefab_w_child
    },
    {
        "template_child_named_variable_entity",
        Eval_template_child_named_variable_entity
    },
    {
        "template_adds_singleton_to_instance",
        Eval_template_adds_singleton_to_instance
    },
    {
        "struct_member_type_not_alive_in_struct",
        Eval_struct_member_type_not_alive_in_struct
    },
    {
        "template_on_pair_target_w_other_pairs",
        Eval_template_on_pair_target_w_other_pairs
    },
    {
        "redeclare_struct_in_tree_scope",
        Eval_redeclare_struct_in_tree_scope
    },
    {
        "query_loop_creates_children_of_iterated_parent",
        Eval_query_loop_creates_children_of_iterated_parent
    },
    {
        "struct_member_type_element_w_untyped_index",
        Eval_struct_member_type_element_w_untyped_index
    },
    {
        "template_in_for_w_unknown_range_skip_unknown",
        Eval_template_in_for_w_unknown_range_skip_unknown
    },
    {
        "template_instantiates_itself_in_anonymous_child_eval_twice",
        Eval_template_instantiates_itself_in_anonymous_child_eval_twice
    },
    {
        "enum_w_constant_named_as_enum",
        Eval_enum_w_constant_named_as_enum
    },
    {
        "enum_used_by_child_in_own_scope",
        Eval_enum_used_by_child_in_own_scope
    },
    {
        "template_on_existing_entity_to_str_after_failed_script",
        Eval_template_on_existing_entity_to_str_after_failed_script
    },
    {
        "function_in_builtin_scope_fails_type_check",
        Eval_function_in_builtin_scope_fails_type_check
    },
    {
        "function_in_builtin_parent_scope_fails_type_check",
        Eval_function_in_builtin_parent_scope_fails_type_check
    },
    {
        "event_named_as_builtin_variable_entity",
        Eval_event_named_as_builtin_variable_entity
    },
    {
        "query_loop_childof_var_exceeds_hierarchy_depth",
        Eval_query_loop_childof_var_exceeds_hierarchy_depth
    },
    {
        "struct_member_of_own_type",
        Eval_struct_member_of_own_type
    },
    {
        "struct_member_of_type_that_contains_struct",
        Eval_struct_member_of_type_that_contains_struct
    },
    {
        "export_const_named_as_builtin_any_entity",
        Eval_export_const_named_as_builtin_any_entity
    },
    {
        "vector_named_as_builtin_variable_entity",
        Eval_vector_named_as_builtin_variable_entity
    },
    {
        "target_kind_trait",
        Eval_target_kind_trait
    },
    {
        "instantiate_prefab_w_symmetric_child",
        Eval_instantiate_prefab_w_symmetric_child
    },
    {
        "opaque_array_element",
        Eval_opaque_array_element
    },
    {
        "opaque_vector_element",
        Eval_opaque_vector_element
    },
    {
        "inline_array_member_w_vectors",
        Eval_inline_array_member_w_vectors
    },
    {
        "inline_array_member_w_opaque_arrays",
        Eval_inline_array_member_w_opaque_arrays
    },
    {
        "error_member_out_of_range_int",
        Eval_error_member_out_of_range_int
    },
    {
        "error_const_out_of_range_int",
        Eval_error_const_out_of_range_int
    },
    {
        "assign_member_after_delete_type",
        Eval_assign_member_after_delete_type
    },
    {
        "child_of_entity_deleted_by_observer",
        Eval_child_of_entity_deleted_by_observer
    },
    {
        "singleton_component_on_other_entity",
        Eval_singleton_component_on_other_entity
    },
    {
        "kind_removed_by_observer",
        Eval_kind_removed_by_observer
    },
    {
        "entity_with_kind_deleted_by_observer",
        Eval_entity_with_kind_deleted_by_observer
    }
};

bake_test_case Collection_testcases[] = {
    {
        "range_bracketed",
        Collection_range_bracketed
    },
    {
        "range_bare",
        Collection_range_bare
    },
    {
        "range_bracketed_index_value",
        Collection_range_bracketed_index_value
    },
    {
        "range_bracketed_index_value_no_space_before_paren",
        Collection_range_bracketed_index_value_no_space_before_paren
    },
    {
        "range_bare_index_value",
        Collection_range_bare_index_value
    },
    {
        "range_w_expr_endpoints",
        Collection_range_w_expr_endpoints
    },
    {
        "range_w_vars",
        Collection_range_w_vars
    },
    {
        "range_empty",
        Collection_range_empty
    },
    {
        "range_reverse_empty",
        Collection_range_reverse_empty
    },
    {
        "range_negative",
        Collection_range_negative
    },
    {
        "range_single",
        Collection_range_single
    },
    {
        "range_nested",
        Collection_range_nested
    },
    {
        "range_too_many_vars",
        Collection_range_too_many_vars
    },
    {
        "array_elem",
        Collection_array_elem
    },
    {
        "array_index_elem",
        Collection_array_index_elem
    },
    {
        "array_struct_elem",
        Collection_array_struct_elem
    },
    {
        "array_string_elem",
        Collection_array_string_elem
    },
    {
        "array_entity_elem",
        Collection_array_entity_elem
    },
    {
        "array_member_of_struct",
        Collection_array_member_of_struct
    },
    {
        "array_const_var_from_c",
        Collection_array_const_var_from_c
    },
    {
        "array_nested",
        Collection_array_nested
    },
    {
        "array_in_entity_scope",
        Collection_array_in_entity_scope
    },
    {
        "array_elem_in_if",
        Collection_array_elem_in_if
    },
    {
        "array_anonymous_entities",
        Collection_array_anonymous_entities
    },
    {
        "array_too_many_vars",
        Collection_array_too_many_vars
    },
    {
        "vector_elem",
        Collection_vector_elem
    },
    {
        "vector_index_elem",
        Collection_vector_index_elem
    },
    {
        "vector_struct_elem",
        Collection_vector_struct_elem
    },
    {
        "vector_member_elem_w_member_index",
        Collection_vector_member_elem_w_member_index
    },
    {
        "vector_string_elem",
        Collection_vector_string_elem
    },
    {
        "vector_literal_elem",
        Collection_vector_literal_elem
    },
    {
        "vector_member_w_string_elems",
        Collection_vector_member_w_string_elems
    },
    {
        "vector_empty",
        Collection_vector_empty
    },
    {
        "vector_nested",
        Collection_vector_nested
    },
    {
        "vector_too_many_vars",
        Collection_vector_too_many_vars
    },
    {
        "map_elem",
        Collection_map_elem
    },
    {
        "map_key_elem",
        Collection_map_key_elem
    },
    {
        "map_key_index_elem",
        Collection_map_key_index_elem
    },
    {
        "map_key_index_elem_w_var_in_body",
        Collection_map_key_index_elem_w_var_in_body
    },
    {
        "map_single_entry",
        Collection_map_single_entry
    },
    {
        "map_entity_key",
        Collection_map_entity_key
    },
    {
        "map_u8_key",
        Collection_map_u8_key
    },
    {
        "map_struct_value",
        Collection_map_struct_value
    },
    {
        "map_string_value",
        Collection_map_string_value
    },
    {
        "map_empty",
        Collection_map_empty
    },
    {
        "map_too_many_vars",
        Collection_map_too_many_vars
    },
    {
        "nested_struct_arrays",
        Collection_nested_struct_arrays
    },
    {
        "template_w_for_array",
        Collection_template_w_for_array
    },
    {
        "template_w_for_vector",
        Collection_template_w_for_vector
    },
    {
        "template_w_for_map",
        Collection_template_w_for_map
    },
    {
        "template_w_for_range_bracketed",
        Collection_template_w_for_range_bracketed
    },
    {
        "iterate_int_literal",
        Collection_iterate_int_literal
    },
    {
        "iterate_int_var",
        Collection_iterate_int_var
    },
    {
        "iterate_entity",
        Collection_iterate_entity
    },
    {
        "iterate_undefined_var",
        Collection_iterate_undefined_var
    },
    {
        "duplicate_loop_vars",
        Collection_duplicate_loop_vars
    },
    {
        "duplicate_loop_vars_map",
        Collection_duplicate_loop_vars_map
    },
    {
        "missing_in_keyword",
        Collection_missing_in_keyword
    },
    {
        "vector_literal_bool",
        Collection_vector_literal_bool
    },
    {
        "vector_literal_char",
        Collection_vector_literal_char
    },
    {
        "vector_literal_u8",
        Collection_vector_literal_u8
    },
    {
        "vector_literal_u16",
        Collection_vector_literal_u16
    },
    {
        "vector_literal_u32",
        Collection_vector_literal_u32
    },
    {
        "vector_literal_u64",
        Collection_vector_literal_u64
    },
    {
        "vector_literal_uptr",
        Collection_vector_literal_uptr
    },
    {
        "vector_literal_i8",
        Collection_vector_literal_i8
    },
    {
        "vector_literal_i16",
        Collection_vector_literal_i16
    },
    {
        "vector_literal_i32",
        Collection_vector_literal_i32
    },
    {
        "vector_literal_i64",
        Collection_vector_literal_i64
    },
    {
        "vector_literal_iptr",
        Collection_vector_literal_iptr
    },
    {
        "vector_literal_f32",
        Collection_vector_literal_f32
    },
    {
        "vector_literal_f64",
        Collection_vector_literal_f64
    },
    {
        "vector_literal_int",
        Collection_vector_literal_int
    },
    {
        "vector_literal_string",
        Collection_vector_literal_string
    },
    {
        "vector_literal_entity",
        Collection_vector_literal_entity
    },
    {
        "vector_literal_entity_mut",
        Collection_vector_literal_entity_mut
    },
    {
        "for_inline_array_member_of_component",
        Collection_for_inline_array_member_of_component
    },
    {
        "for_inline_array_member_of_const_var",
        Collection_for_inline_array_member_of_const_var
    },
    {
        "vector_literal_int_float",
        Collection_vector_literal_int_float
    },
    {
        "vector_literal_float_int",
        Collection_vector_literal_float_int
    },
    {
        "vector_literal_mixed_int",
        Collection_vector_literal_mixed_int
    },
    {
        "vector_literal_int_string",
        Collection_vector_literal_int_string
    },
    {
        "vector_literal_string_int",
        Collection_vector_literal_string_int
    },
    {
        "vector_literal_float_string",
        Collection_vector_literal_float_string
    },
    {
        "vector_literal_string_float",
        Collection_vector_literal_string_float
    },
    {
        "vector_literal_entity_string",
        Collection_vector_literal_entity_string
    },
    {
        "vector_literal_string_entity",
        Collection_vector_literal_string_entity
    },
    {
        "vector_literal_bool_int",
        Collection_vector_literal_bool_int
    },
    {
        "vector_literal_nested",
        Collection_vector_literal_nested
    },
    {
        "vector_literal_iterate",
        Collection_vector_literal_iterate
    },
    {
        "vector_literal_typecache_name",
        Collection_vector_literal_typecache_name
    },
    {
        "vector_literal_typecache_reuse",
        Collection_vector_literal_typecache_reuse
    },
    {
        "range_literal",
        Collection_range_literal
    },
    {
        "range_literal_no_spaces",
        Collection_range_literal_no_spaces
    },
    {
        "range_literal_empty",
        Collection_range_literal_empty
    },
    {
        "range_literal_reverse_empty",
        Collection_range_literal_reverse_empty
    },
    {
        "range_literal_negative",
        Collection_range_literal_negative
    },
    {
        "range_literal_w_vars",
        Collection_range_literal_w_vars
    },
    {
        "range_literal_w_exprs",
        Collection_range_literal_w_exprs
    },
    {
        "range_literal_iterate",
        Collection_range_literal_iterate
    },
    {
        "range_literal_typed_vector",
        Collection_range_literal_typed_vector
    },
    {
        "range_literal_typed_float_vector",
        Collection_range_literal_typed_float_vector
    },
    {
        "range_literal_non_vector_type",
        Collection_range_literal_non_vector_type
    },
    {
        "vector_init_from_vector",
        Collection_vector_init_from_vector
    },
    {
        "vector_init_from_vector_in_async",
        Collection_vector_init_from_vector_in_async
    },
    {
        "vector_assign_from_vector",
        Collection_vector_assign_from_vector
    },
    {
        "struct_vector_init_from_vector",
        Collection_struct_vector_init_from_vector
    },
    {
        "struct_vector_assign_from_vector",
        Collection_struct_vector_assign_from_vector
    },
    {
        "struct_vector_assign_from_untyped_vector",
        Collection_struct_vector_assign_from_untyped_vector
    },
    {
        "string_vector_assign_no_leak",
        Collection_string_vector_assign_no_leak
    },
    {
        "map_init_from_map",
        Collection_map_init_from_map
    },
    {
        "map_assign_from_map",
        Collection_map_assign_from_map
    },
    {
        "map_assign_from_map_literal",
        Collection_map_assign_from_map_literal
    },
    {
        "string_map_assign_no_leak",
        Collection_string_map_assign_no_leak
    },
    {
        "untyped_vector_to_vector_const",
        Collection_untyped_vector_to_vector_const
    },
    {
        "untyped_vector_to_array_const",
        Collection_untyped_vector_to_array_const
    },
    {
        "untyped_vector_to_vector_mut",
        Collection_untyped_vector_to_vector_mut
    },
    {
        "untyped_vector_to_array_mut",
        Collection_untyped_vector_to_array_mut
    },
    {
        "untyped_vector_to_typed_local_const",
        Collection_untyped_vector_to_typed_local_const
    },
    {
        "untyped_vector_to_vector_in_async",
        Collection_untyped_vector_to_vector_in_async
    },
    {
        "untyped_vector_to_array_in_async",
        Collection_untyped_vector_to_array_in_async
    },
    {
        "untyped_vector_to_float_vector",
        Collection_untyped_vector_to_float_vector
    },
    {
        "untyped_vector_to_array_no_leak",
        Collection_untyped_vector_to_array_no_leak
    },
    {
        "vector_assign_from_untyped_vector",
        Collection_vector_assign_from_untyped_vector
    },
    {
        "error_untyped_vector_to_vector_elem_type",
        Collection_error_untyped_vector_to_vector_elem_type
    },
    {
        "error_untyped_vector_to_array_size",
        Collection_error_untyped_vector_to_array_size
    },
    {
        "error_vector_to_array_size_in_async",
        Collection_error_vector_to_array_size_in_async
    },
    {
        "error_array_to_array_size",
        Collection_error_array_to_array_size
    },
    {
        "error_map_to_vector",
        Collection_error_map_to_vector
    },
    {
        "map_init_from_other_map_type",
        Collection_map_init_from_other_map_type
    },
    {
        "map_assign_from_other_map_type",
        Collection_map_assign_from_other_map_type
    },
    {
        "map_init_from_other_map_type_in_async",
        Collection_map_init_from_other_map_type_in_async
    },
    {
        "string_map_from_other_map_type_no_leak",
        Collection_string_map_from_other_map_type_no_leak
    },
    {
        "error_map_value_type_mismatch",
        Collection_error_map_value_type_mismatch
    },
    {
        "error_map_key_type_mismatch",
        Collection_error_map_key_type_mismatch
    },
    {
        "const_vector_to_component_vector_member",
        Collection_const_vector_to_component_vector_member
    },
    {
        "untyped_const_vector_to_component_vector_member",
        Collection_untyped_const_vector_to_component_vector_member
    },
    {
        "const_vector_to_c_component_vector_member",
        Collection_const_vector_to_c_component_vector_member
    },
    {
        "untyped_const_vector_to_c_component_vector_member",
        Collection_untyped_const_vector_to_c_component_vector_member
    },
    {
        "untyped_vector_to_array_in_fn",
        Collection_untyped_vector_to_array_in_fn
    },
    {
        "array_size_from_const",
        Collection_array_size_from_const
    },
    {
        "array_size_from_export_const",
        Collection_array_size_from_export_const
    },
    {
        "array_size_from_const_expr",
        Collection_array_size_from_const_expr
    },
    {
        "array_size_from_const_in_fn",
        Collection_array_size_from_const_in_fn
    },
    {
        "array_size_from_mut",
        Collection_array_size_from_mut
    },
    {
        "array_size_zero",
        Collection_array_size_zero
    },
    {
        "array_size_not_integer",
        Collection_array_size_not_integer
    },
    {
        "nested_vector_var_type",
        Collection_nested_vector_var_type
    },
    {
        "vector_of_array_var_type",
        Collection_vector_of_array_var_type
    },
    {
        "array_of_vector_var_type_w_const_size",
        Collection_array_of_vector_var_type_w_const_size
    },
    {
        "nested_type_fn_param_and_return",
        Collection_nested_type_fn_param_and_return
    },
    {
        "nested_type_template_prop",
        Collection_nested_type_template_prop
    },
    {
        "too_many_type_dims",
        Collection_too_many_type_dims
    },
    {
        "nested_type_to_str",
        Collection_nested_type_to_str
    },
    {
        "array_of_vectors_initializer_too_many_elements",
        Collection_array_of_vectors_initializer_too_many_elements
    }
};

bake_test_case Await_testcases[] = {
    {
        "task_new_w_deleted_entity",
        Await_task_new_w_deleted_entity
    },
    {
        "delete_scope_parent_while_suspended",
        Await_delete_scope_parent_while_suspended
    },
    {
        "fini_w_alive_task",
        Await_fini_w_alive_task
    },
    {
        "free_script_w_alive_task",
        Await_free_script_w_alive_task
    },
    {
        "parse_await_const",
        Await_parse_await_const
    },
    {
        "parse_await_stmt",
        Await_parse_await_stmt
    },
    {
        "register_async",
        Await_register_async
    },
    {
        "register_async_publishes_complete_function",
        Await_register_async_publishes_complete_function
    },
    {
        "replace_async_function_with_sync",
        Await_replace_async_function_with_sync
    },
    {
        "await_const_suspend_resume",
        Await_await_const_suspend_resume
    },
    {
        "await_stmt_sequence",
        Await_await_stmt_sequence
    },
    {
        "reject",
        Await_reject
    },
    {
        "cancel",
        Await_cancel
    },
    {
        "preserve_const_and_using",
        Await_preserve_const_and_using
    },
    {
        "await_in_if",
        Await_await_in_if
    },
    {
        "await_in_for",
        Await_await_in_for
    },
    {
        "await_in_with",
        Await_await_in_with
    },
    {
        "await_in_entity",
        Await_await_in_entity
    },
    {
        "await_in_pair_scope",
        Await_await_in_pair_scope
    },
    {
        "preserve_string_const",
        Await_preserve_string_const
    },
    {
        "owner_context",
        Await_owner_context
    },
    {
        "qualified_call",
        Await_qualified_call
    },
    {
        "haul_single",
        Await_haul_single
    },
    {
        "haul_loop_3",
        Await_haul_loop_3
    },
    {
        "haul_loop_count",
        Await_haul_loop_count
    },
    {
        "haul_loop_forever",
        Await_haul_loop_forever
    },
    {
        "haul_multiple_owners",
        Await_haul_multiple_owners
    },
    {
        "loop_once",
        Await_loop_once
    },
    {
        "loop_count_multiple_owners",
        Await_loop_count_multiple_owners
    },
    {
        "loop_count_resets_state",
        Await_loop_count_resets_state
    },
    {
        "loop_count_invalid",
        Await_loop_count_invalid
    },
    {
        "loop_error_is_terminal",
        Await_loop_error_is_terminal
    },
    {
        "loop_sync_yields",
        Await_loop_sync_yields
    },
    {
        "entity_enter_error_restores_state",
        Await_entity_enter_error_restores_state
    },
    {
        "with_enter_error_restores_state",
        Await_with_enter_error_restores_state
    },
    {
        "cancel_nested_frames",
        Await_cancel_nested_frames
    },
    {
        "reject_nested_frames",
        Await_reject_nested_frames
    },
    {
        "cancel_is_terminal",
        Await_cancel_is_terminal
    },
    {
        "immediate_resolve",
        Await_immediate_resolve
    },
    {
        "await_export_const",
        Await_await_export_const
    },
    {
        "await_export_mut",
        Await_await_export_mut
    },
    {
        "interleaved_tasks",
        Await_interleaved_tasks
    },
    {
        "await_method_receiver",
        Await_await_method_receiver
    },
    {
        "await_async_method_init",
        Await_await_async_method_init
    },
    {
        "task_component_added_on_task_new",
        Await_task_component_added_on_task_new
    },
    {
        "task_component_not_added_without_entity",
        Await_task_component_not_added_without_entity
    },
    {
        "task_component_two_tasks",
        Await_task_component_two_tasks
    },
    {
        "task_component_entity_delete_cancels_task",
        Await_task_component_entity_delete_cancels_task
    },
    {
        "task_component_serialize",
        Await_task_component_serialize
    },
    {
        "task_component_deferred_one_task",
        Await_task_component_deferred_one_task
    },
    {
        "task_component_deferred_three_tasks",
        Await_task_component_deferred_three_tasks
    },
    {
        "task_component_deferred_w_existing_task",
        Await_task_component_deferred_w_existing_task
    },
    {
        "second_task_same_script_while_suspended",
        Await_second_task_same_script_while_suspended
    },
    {
        "loop_forever_recreate_deleted_entity",
        Await_loop_forever_recreate_deleted_entity
    },
    {
        "task_component_deferred_new_then_free",
        Await_task_component_deferred_new_then_free
    },
    {
        "loop_forever_counts_iterations",
        Await_loop_forever_counts_iterations
    },
    {
        "cancel_task_from_async_callback",
        Await_cancel_task_from_async_callback
    },
    {
        "resume_from_async_callback",
        Await_resume_from_async_callback
    },
    {
        "free_task_from_async_callback",
        Await_free_task_from_async_callback
    },
    {
        "await_in_template_body_fails_task",
        Await_await_in_template_body_fails_task
    },
    {
        "deep_scope_resume",
        Await_deep_scope_resume
    },
    {
        "deep_scope_cancel",
        Await_deep_scope_cancel
    },
    {
        "many_live_strings_resume_and_cancel",
        Await_many_live_strings_resume_and_cancel
    },
    {
        "eval_after_task_removes_stale_components",
        Await_eval_after_task_removes_stale_components
    },
    {
        "call_async_immediate_resolve",
        Await_call_async_immediate_resolve
    },
    {
        "call_async_deferred_resolve",
        Await_call_async_deferred_resolve
    },
    {
        "call_async_reject",
        Await_call_async_reject
    },
    {
        "call_async_reject_id",
        Await_call_async_reject_id
    },
    {
        "call_async_cancel",
        Await_call_async_cancel
    },
    {
        "call_async_cancel_after_resolve",
        Await_call_async_cancel_after_resolve
    },
    {
        "call_async_release_before_resolve",
        Await_call_async_release_before_resolve
    },
    {
        "call_async_function_ctx",
        Await_call_async_function_ctx
    },
    {
        "call_async_w_sync_function",
        Await_call_async_w_sync_function
    },
    {
        "call_sync_w_async_function",
        Await_call_sync_w_async_function
    },
    {
        "call_async_invalid_arg_count",
        Await_call_async_invalid_arg_count
    },
    {
        "call_async_invalid_arg_type",
        Await_call_async_invalid_arg_type
    },
    {
        "await_future_status_resolved",
        Await_await_future_status_resolved
    },
    {
        "serialize_task_after_state_type_renamed",
        Await_serialize_task_after_state_type_renamed
    }
};

bake_test_case AsyncBlock_testcases[] = {
    {
        "template_outer_capture_restarts_block",
        AsyncBlock_template_outer_capture_restarts_block
    },
    {
        "template_mut_string_external_update",
        AsyncBlock_template_mut_string_external_update
    },
    {
        "template_sixty_four_muts_manual_restart",
        AsyncBlock_template_sixty_four_muts_manual_restart
    },
    {
        "template_unrelated_prop_keeps_blocks_running",
        AsyncBlock_template_unrelated_prop_keeps_blocks_running
    },
    {
        "template_prop_change_before_progress",
        AsyncBlock_template_prop_change_before_progress
    },
    {
        "template_static_ref_restarts_block",
        AsyncBlock_template_static_ref_restarts_block
    },
    {
        "template_dynamic_ref_restarts_block",
        AsyncBlock_template_dynamic_ref_restarts_block
    },
    {
        "template_mut_shared_between_blocks",
        AsyncBlock_template_mut_shared_between_blocks
    },
    {
        "template_mut_incremented_by_two_blocks",
        AsyncBlock_template_mut_incremented_by_two_blocks
    },
    {
        "template_child_mut_after_reset",
        AsyncBlock_template_child_mut_after_reset
    },
    {
        "template_mut_sparse_external_update",
        AsyncBlock_template_mut_sparse_external_update
    },
    {
        "template_resolved_block_cancelled_before_resume",
        AsyncBlock_template_resolved_block_cancelled_before_resume
    },
    {
        "parse_async_block",
        AsyncBlock_parse_async_block
    },
    {
        "parse_async_block_no_space_before_scope",
        AsyncBlock_parse_async_block_no_space_before_scope
    },
    {
        "parse_while",
        AsyncBlock_parse_while
    },
    {
        "script_block_runs_on_progress",
        AsyncBlock_script_block_runs_on_progress
    },
    {
        "script_two_blocks",
        AsyncBlock_script_two_blocks
    },
    {
        "script_no_blocks",
        AsyncBlock_script_no_blocks
    },
    {
        "script_block_no_await",
        AsyncBlock_script_block_no_await
    },
    {
        "script_block_captures_const",
        AsyncBlock_script_block_captures_const
    },
    {
        "script_block_for_loop",
        AsyncBlock_script_block_for_loop
    },
    {
        "script_block_if",
        AsyncBlock_script_block_if
    },
    {
        "script_block_try_catch",
        AsyncBlock_script_block_try_catch
    },
    {
        "script_update_cancels_block",
        AsyncBlock_script_update_cancels_block
    },
    {
        "script_delete_cancels_block",
        AsyncBlock_script_delete_cancels_block
    },
    {
        "unmanaged_script_eval",
        AsyncBlock_unmanaged_script_eval
    },
    {
        "script_run_frees_block",
        AsyncBlock_script_run_frees_block
    },
    {
        "script_progress_from_pipeline",
        AsyncBlock_script_progress_from_pipeline
    },
    {
        "template_block_assign_mut",
        AsyncBlock_template_block_assign_mut
    },
    {
        "template_block_this",
        AsyncBlock_template_block_this
    },
    {
        "template_child_this",
        AsyncBlock_template_child_this
    },
    {
        "template_child_scopes_and_instances",
        AsyncBlock_template_child_scopes_and_instances
    },
    {
        "template_child_assign_mut",
        AsyncBlock_template_child_assign_mut
    },
    {
        "template_child_delete_cancels",
        AsyncBlock_template_child_delete_cancels
    },
    {
        "template_child_instance_delete_cancels",
        AsyncBlock_template_child_instance_delete_cancels
    },
    {
        "template_child_remove_cancels",
        AsyncBlock_template_child_remove_cancels
    },
    {
        "template_child_update_cancels",
        AsyncBlock_template_child_update_cancels
    },
    {
        "template_child_delete_before_progress",
        AsyncBlock_template_child_delete_before_progress
    },
    {
        "template_child_prop_change_restarts_block",
        AsyncBlock_template_child_prop_change_restarts_block
    },
    {
        "template_child_condition",
        AsyncBlock_template_child_condition
    },
    {
        "template_child_loop",
        AsyncBlock_template_child_loop
    },
    {
        "template_child_completed_block_restarts",
        AsyncBlock_template_child_completed_block_restarts
    },
    {
        "template_child_nested_template_owner",
        AsyncBlock_template_child_nested_template_owner
    },
    {
        "template_child_anonymous",
        AsyncBlock_template_child_anonymous
    },
    {
        "template_child_branch_keeps_entity",
        AsyncBlock_template_child_branch_keeps_entity
    },
    {
        "template_child_delete_from_callback",
        AsyncBlock_template_child_delete_from_callback
    },
    {
        "template_child_script_update_cancels",
        AsyncBlock_template_child_script_update_cancels
    },
    {
        "template_child_computed_name",
        AsyncBlock_template_child_computed_name
    },
    {
        "template_child_this_shadows_local",
        AsyncBlock_template_child_this_shadows_local
    },
    {
        "template_child_assign_removes_self",
        AsyncBlock_template_child_assign_removes_self
    },
    {
        "template_block_reads_component_via_this",
        AsyncBlock_template_block_reads_component_via_this
    },
    {
        "template_block_captures_consts",
        AsyncBlock_template_block_captures_consts
    },
    {
        "template_two_blocks",
        AsyncBlock_template_two_blocks
    },
    {
        "template_two_instances",
        AsyncBlock_template_two_instances
    },
    {
        "template_no_block",
        AsyncBlock_template_no_block
    },
    {
        "template_instance_delete_cancels",
        AsyncBlock_template_instance_delete_cancels
    },
    {
        "template_remove_cancels",
        AsyncBlock_template_remove_cancels
    },
    {
        "template_script_update_cancels",
        AsyncBlock_template_script_update_cancels
    },
    {
        "template_update_restarts_block",
        AsyncBlock_template_update_restarts_block
    },
    {
        "template_prop_change_restarts_block",
        AsyncBlock_template_prop_change_restarts_block
    },
    {
        "template_block_while",
        AsyncBlock_template_block_while
    },
    {
        "template_block_while_no_await",
        AsyncBlock_template_block_while_no_await
    },
    {
        "template_block_while_continue",
        AsyncBlock_template_block_while_continue
    },
    {
        "template_block_while_false",
        AsyncBlock_template_block_while_false
    },
    {
        "template_block_try_catch_assign",
        AsyncBlock_template_block_try_catch_assign
    },
    {
        "template_block_assign_updates_local",
        AsyncBlock_template_block_assign_updates_local
    },
    {
        "template_instance_reactive_after_block_done",
        AsyncBlock_template_instance_reactive_after_block_done
    },
    {
        "template_nested_in_template_instance",
        AsyncBlock_template_nested_in_template_instance
    },
    {
        "template_block_error_frees_task",
        AsyncBlock_template_block_error_frees_task
    },
    {
        "script_block_error_stops_block",
        AsyncBlock_script_block_error_stops_block
    },
    {
        "template_block_deletes_own_instance",
        AsyncBlock_template_block_deletes_own_instance
    },
    {
        "error_while_outside_async",
        AsyncBlock_error_while_outside_async
    },
    {
        "error_while_in_script_root",
        AsyncBlock_error_while_in_script_root
    },
    {
        "error_assign_outside_async",
        AsyncBlock_error_assign_outside_async
    },
    {
        "error_assign_to_prop",
        AsyncBlock_error_assign_to_prop
    },
    {
        "error_assign_to_const",
        AsyncBlock_error_assign_to_const
    },
    {
        "error_assign_in_script_block",
        AsyncBlock_error_assign_in_script_block
    },
    {
        "error_assign_unknown_var",
        AsyncBlock_error_assign_unknown_var
    },
    {
        "error_assign_type_mismatch",
        AsyncBlock_error_assign_type_mismatch
    },
    {
        "error_nested_async",
        AsyncBlock_error_nested_async
    },
    {
        "error_async_in_entity_scope",
        AsyncBlock_error_async_in_entity_scope
    },
    {
        "error_async_in_if",
        AsyncBlock_error_async_in_if
    },
    {
        "error_entity_in_async",
        AsyncBlock_error_entity_in_async
    },
    {
        "error_component_in_async",
        AsyncBlock_error_component_in_async
    },
    {
        "error_mut_in_async",
        AsyncBlock_error_mut_in_async
    },
    {
        "error_parse_async_missing_scope",
        AsyncBlock_error_parse_async_missing_scope
    },
    {
        "error_parse_while_missing_scope",
        AsyncBlock_error_parse_while_missing_scope
    },
    {
        "delete_script_from_await_callback",
        AsyncBlock_delete_script_from_await_callback
    },
    {
        "update_script_from_await_callback",
        AsyncBlock_update_script_from_await_callback
    },
    {
        "script_reads_mut_assigned_by_template_block",
        AsyncBlock_script_reads_mut_assigned_by_template_block
    },
    {
        "assign_export_mut",
        AsyncBlock_assign_export_mut
    },
    {
        "assign_export_mut_from_template",
        AsyncBlock_assign_export_mut_from_template
    },
    {
        "assign_extern_mut_var",
        AsyncBlock_assign_extern_mut_var
    },
    {
        "error_assign_to_export_const",
        AsyncBlock_error_assign_to_export_const
    },
    {
        "compound_assign_export_mut",
        AsyncBlock_compound_assign_export_mut
    },
    {
        "compound_assign_template_mut_notifies",
        AsyncBlock_compound_assign_template_mut_notifies
    },
    {
        "error_compound_assign_outside_async",
        AsyncBlock_error_compound_assign_outside_async
    },
    {
        "error_compound_assign_incompatible_type",
        AsyncBlock_error_compound_assign_incompatible_type
    },
    {
        "break_for",
        AsyncBlock_break_for
    },
    {
        "break_while_in_async",
        AsyncBlock_break_while_in_async
    },
    {
        "break_innermost_loop",
        AsyncBlock_break_innermost_loop
    },
    {
        "error_break_outside_loop",
        AsyncBlock_error_break_outside_loop
    },
    {
        "error_break_async_in_loop",
        AsyncBlock_error_break_async_in_loop
    },
    {
        "local_mut",
        AsyncBlock_local_mut
    },
    {
        "local_mut_across_await",
        AsyncBlock_local_mut_across_await
    },
    {
        "local_mut_await_initializer",
        AsyncBlock_local_mut_await_initializer
    },
    {
        "local_mut_resets_in_loop",
        AsyncBlock_local_mut_resets_in_loop
    },
    {
        "local_mut_per_task",
        AsyncBlock_local_mut_per_task
    },
    {
        "local_mut_not_reactive",
        AsyncBlock_local_mut_not_reactive
    },
    {
        "local_mut_array_from_array",
        AsyncBlock_local_mut_array_from_array
    },
    {
        "error_local_mut_outside_block",
        AsyncBlock_error_local_mut_outside_block
    },
    {
        "restart_only_block_reading_prop",
        AsyncBlock_restart_only_block_reading_prop
    },
    {
        "surviving_block_keeps_position",
        AsyncBlock_surviving_block_keeps_position
    },
    {
        "restart_follows_const_chain",
        AsyncBlock_restart_follows_const_chain
    },
    {
        "block_in_removed_if_branch_stops",
        AsyncBlock_block_in_removed_if_branch_stops
    },
    {
        "block_on_deleted_entity_stops",
        AsyncBlock_block_on_deleted_entity_stops
    },
    {
        "block_restarts_for_loop_var",
        AsyncBlock_block_restarts_for_loop_var
    },
    {
        "export_mut_read_does_not_restart",
        AsyncBlock_export_mut_read_does_not_restart
    },
    {
        "export_mut_via_template_const_restarts",
        AsyncBlock_export_mut_via_template_const_restarts
    },
    {
        "assign_struct_member",
        AsyncBlock_assign_struct_member
    },
    {
        "assign_nested_struct_member",
        AsyncBlock_assign_nested_struct_member
    },
    {
        "assign_array_element",
        AsyncBlock_assign_array_element
    },
    {
        "assign_vector_element",
        AsyncBlock_assign_vector_element
    },
    {
        "assign_element_member",
        AsyncBlock_assign_element_member
    },
    {
        "assign_member_element_member",
        AsyncBlock_assign_member_element_member
    },
    {
        "assign_template_mut_element_notifies",
        AsyncBlock_assign_template_mut_element_notifies
    },
    {
        "assign_export_mut_element_notifies",
        AsyncBlock_assign_export_mut_element_notifies
    },
    {
        "assign_local_mut_element",
        AsyncBlock_assign_local_mut_element
    },
    {
        "assign_index_evaluated_before_value",
        AsyncBlock_assign_index_evaluated_before_value
    },
    {
        "assign_index_out_of_range",
        AsyncBlock_assign_index_out_of_range
    },
    {
        "assign_string_element",
        AsyncBlock_assign_string_element
    },
    {
        "declare_array_w_type",
        AsyncBlock_declare_array_w_type
    },
    {
        "struct_reset_w_empty_initializer",
        AsyncBlock_struct_reset_w_empty_initializer
    },
    {
        "error_assign_target",
        AsyncBlock_error_assign_target
    },
    {
        "assign_template_and_parent_mut_member",
        AsyncBlock_assign_template_and_parent_mut_member
    },
    {
        "assign_component",
        AsyncBlock_assign_component
    },
    {
        "assign_component_member",
        AsyncBlock_assign_component_member
    },
    {
        "compound_assign_component_member",
        AsyncBlock_compound_assign_component_member
    },
    {
        "assign_component_member_element",
        AsyncBlock_assign_component_member_element
    },
    {
        "assign_component_from_entity_var",
        AsyncBlock_assign_component_from_entity_var
    },
    {
        "assign_component_this",
        AsyncBlock_assign_component_this
    },
    {
        "assign_component_inherited",
        AsyncBlock_assign_component_inherited
    },
    {
        "assign_component_notifies",
        AsyncBlock_assign_component_notifies
    },
    {
        "template_async_toggle_removes_if_component",
        AsyncBlock_template_async_toggle_removes_if_component
    },
    {
        "assign_component_missing",
        AsyncBlock_assign_component_missing
    },
    {
        "error_assign_component_unresolved",
        AsyncBlock_error_assign_component_unresolved
    },
    {
        "error_assign_component_unresolved_entity",
        AsyncBlock_error_assign_component_unresolved_entity
    },
    {
        "next_frame",
        AsyncBlock_next_frame
    },
    {
        "delay",
        AsyncBlock_delay
    },
    {
        "delay_large_step",
        AsyncBlock_delay_large_step
    },
    {
        "delay_zero_and_negative",
        AsyncBlock_delay_zero_and_negative
    },
    {
        "delay_time_scale",
        AsyncBlock_delay_time_scale
    },
    {
        "delay_time_scale_speedup",
        AsyncBlock_delay_time_scale_speedup
    },
    {
        "delay_cancel_on_restart",
        AsyncBlock_delay_cancel_on_restart
    },
    {
        "delay_cancel_on_delete",
        AsyncBlock_delay_cancel_on_delete
    },
    {
        "delay_pending_at_fini",
        AsyncBlock_delay_pending_at_fini
    },
    {
        "delay_cancel_on_script_delete",
        AsyncBlock_delay_cancel_on_script_delete
    },
    {
        "event_emit_await",
        AsyncBlock_event_emit_await
    },
    {
        "event_listener_after_emitter",
        AsyncBlock_event_listener_after_emitter
    },
    {
        "event_emit_does_not_pause",
        AsyncBlock_event_emit_does_not_pause
    },
    {
        "event_no_listeners",
        AsyncBlock_event_no_listeners
    },
    {
        "event_queued_in_order",
        AsyncBlock_event_queued_in_order
    },
    {
        "event_busy_block_receives_queued",
        AsyncBlock_event_busy_block_receives_queued
    },
    {
        "event_to_template_blocks",
        AsyncBlock_event_to_template_blocks
    },
    {
        "event_from_template_block",
        AsyncBlock_event_from_template_block
    },
    {
        "event_string_payload",
        AsyncBlock_event_string_payload
    },
    {
        "event_no_members",
        AsyncBlock_event_no_members
    },
    {
        "event_self_emit_does_not_hang",
        AsyncBlock_event_self_emit_does_not_hang
    },
    {
        "event_queue_limit",
        AsyncBlock_event_queue_limit
    },
    {
        "event_cancel_drops_queue",
        AsyncBlock_event_cancel_drops_queue
    },
    {
        "event_cancel_while_waiting",
        AsyncBlock_event_cancel_while_waiting
    },
    {
        "event_emit_from_c",
        AsyncBlock_event_emit_from_c
    },
    {
        "event_observe_from_c",
        AsyncBlock_event_observe_from_c
    },
    {
        "event_no_members_from_c",
        AsyncBlock_event_no_members_from_c
    },
    {
        "event_from_c_without_value",
        AsyncBlock_event_from_c_without_value
    },
    {
        "event_script_update_delivers_once",
        AsyncBlock_event_script_update_delivers_once
    },
    {
        "event_no_members_await_value",
        AsyncBlock_event_no_members_await_value
    },
    {
        "error_event",
        AsyncBlock_error_event
    },
    {
        "fn_call_stmt",
        AsyncBlock_fn_call_stmt
    },
    {
        "fn_call_stmt_no_args",
        AsyncBlock_fn_call_stmt_no_args
    },
    {
        "fn_control_flow",
        AsyncBlock_fn_control_flow
    },
    {
        "fn_call_fn",
        AsyncBlock_fn_call_fn
    },
    {
        "fn_recursion",
        AsyncBlock_fn_recursion
    },
    {
        "fn_infinite_recursion",
        AsyncBlock_fn_infinite_recursion
    },
    {
        "fn_error_stops_caller",
        AsyncBlock_fn_error_stops_caller
    },
    {
        "fn_from_template_block",
        AsyncBlock_fn_from_template_block
    },
    {
        "fn_mut_return_value",
        AsyncBlock_fn_mut_return_value
    },
    {
        "fn_pure_call_stmt",
        AsyncBlock_fn_pure_call_stmt
    },
    {
        "event_from_fn",
        AsyncBlock_event_from_fn
    },
    {
        "local_mut_array_from_array_in_fn",
        AsyncBlock_local_mut_array_from_array_in_fn
    },
    {
        "error_fn",
        AsyncBlock_error_fn
    },
    {
        "progress_resumes_only_resolved",
        AsyncBlock_progress_resumes_only_resolved
    },
    {
        "resolve_after_delete_while_awaiting",
        AsyncBlock_resolve_after_delete_while_awaiting
    },
    {
        "delete_keeps_resolved_block_ready",
        AsyncBlock_delete_keeps_resolved_block_ready
    },
    {
        "finished_block_keeps_resolved_block_ready",
        AsyncBlock_finished_block_keeps_resolved_block_ready
    },
    {
        "to_str_emit_call_break",
        AsyncBlock_to_str_emit_call_break
    },
    {
        "error_assign_index_not_number",
        AsyncBlock_error_assign_index_not_number
    },
    {
        "error_assign_tag",
        AsyncBlock_error_assign_tag
    },
    {
        "error_assign_dead_entity",
        AsyncBlock_error_assign_dead_entity
    },
    {
        "error_assign_index_eval",
        AsyncBlock_error_assign_index_eval
    },
    {
        "slice_assign_after_index",
        AsyncBlock_slice_assign_after_index
    },
    {
        "call_fn_returning_string",
        AsyncBlock_call_fn_returning_string
    },
    {
        "error_emit_value_eval",
        AsyncBlock_error_emit_value_eval
    },
    {
        "disable_script_pauses_block",
        AsyncBlock_disable_script_pauses_block
    },
    {
        "enable_script_w_pending_future",
        AsyncBlock_enable_script_w_pending_future
    },
    {
        "disable_script_before_first_resume",
        AsyncBlock_disable_script_before_first_resume
    },
    {
        "disabled_script_creates_no_blocks",
        AsyncBlock_disabled_script_creates_no_blocks
    },
    {
        "update_disabled_script_creates_no_blocks",
        AsyncBlock_update_disabled_script_creates_no_blocks
    },
    {
        "disable_script_pauses_template_block",
        AsyncBlock_disable_script_pauses_template_block
    },
    {
        "disabled_script_creates_no_template_blocks",
        AsyncBlock_disabled_script_creates_no_template_blocks
    },
    {
        "disable_script_keeps_other_script_blocks",
        AsyncBlock_disable_script_keeps_other_script_blocks
    },
    {
        "delete_disabled_script_cancels_block",
        AsyncBlock_delete_disabled_script_cancels_block
    },
    {
        "disabled_script_keeps_app_tasks",
        AsyncBlock_disabled_script_keeps_app_tasks
    },
    {
        "assign_element_w_enum_index",
        AsyncBlock_assign_element_w_enum_index
    },
    {
        "remove_w_enum_index",
        AsyncBlock_remove_w_enum_index
    },
    {
        "assign_enum_to_int_var",
        AsyncBlock_assign_enum_to_int_var
    },
    {
        "assign_int_to_enum_var",
        AsyncBlock_assign_int_to_enum_var
    },
    {
        "assign_enum_to_other_enum_var",
        AsyncBlock_assign_enum_to_other_enum_var
    },
    {
        "assign_float_to_enum_var",
        AsyncBlock_assign_float_to_enum_var
    },
    {
        "assign_float_var_to_enum_var",
        AsyncBlock_assign_float_var_to_enum_var
    },
    {
        "assign_enum_to_float_var",
        AsyncBlock_assign_enum_to_float_var
    },
    {
        "assign_float_to_bitmask_var",
        AsyncBlock_assign_float_to_bitmask_var
    },
    {
        "template_script_delete_cancels",
        AsyncBlock_template_script_delete_cancels
    },
    {
        "template_script_delete_cancels_instance_of_other_script",
        AsyncBlock_template_script_delete_cancels_instance_of_other_script
    },
    {
        "error_assign_unresolved_entity",
        AsyncBlock_error_assign_unresolved_entity
    },
    {
        "error_await_deleted_event",
        AsyncBlock_error_await_deleted_event
    },
    {
        "assign_non_copyable_component",
        AsyncBlock_assign_non_copyable_component
    },
    {
        "error_push_non_copyable_type_to_vector",
        AsyncBlock_error_push_non_copyable_type_to_vector
    },
    {
        "assign_type_deleted_while_suspended",
        AsyncBlock_assign_type_deleted_while_suspended
    },
    {
        "assign_mut_non_copyable_type",
        AsyncBlock_assign_mut_non_copyable_type
    },
    {
        "query_loop_type_deleted_while_suspended",
        AsyncBlock_query_loop_type_deleted_while_suspended
    },
    {
        "error_await_var_in_query_loop",
        AsyncBlock_error_await_var_in_query_loop
    },
    {
        "error_await_in_nested_loop_in_query_loop",
        AsyncBlock_error_await_in_nested_loop_in_query_loop
    },
    {
        "update_script_w_queued_event_of_deleted_type",
        AsyncBlock_update_script_w_queued_event_of_deleted_type
    },
    {
        "assign_mut_of_template_redefined_w_other_mut_order",
        AsyncBlock_assign_mut_of_template_redefined_w_other_mut_order
    }
};

bake_test_case Input_testcases[] = {
    {
        "click_count_double",
        Input_click_count_double
    },
    {
        "click_count_other_target",
        Input_click_count_other_target
    },
    {
        "click_count_moved",
        Input_click_count_moved
    },
    {
        "click_count_other_button",
        Input_click_count_other_button
    },
    {
        "click_count_timeout",
        Input_click_count_timeout
    },
    {
        "click_count_within_time",
        Input_click_count_within_time
    },
    {
        "click_count_zero_on_move",
        Input_click_count_zero_on_move
    },
    {
        "click_count_in_script",
        Input_click_count_in_script
    },
    {
        "import",
        Input_import
    },
    {
        "press",
        Input_press
    },
    {
        "press_other_target",
        Input_press_other_target
    },
    {
        "press_no_target",
        Input_press_no_target
    },
    {
        "press_bubbles_to_parent",
        Input_press_bubbles_to_parent
    },
    {
        "press_two_listeners",
        Input_press_two_listeners
    },
    {
        "press_two_widgets",
        Input_press_two_widgets
    },
    {
        "press_while_other_button_held",
        Input_press_while_other_button_held
    },
    {
        "drag",
        Input_drag
    },
    {
        "no_drag_without_button",
        Input_no_drag_without_button
    },
    {
        "release",
        Input_release
    },
    {
        "click",
        Input_click
    },
    {
        "no_click_when_released_elsewhere",
        Input_no_click_when_released_elsewhere
    },
    {
        "move",
        Input_move
    },
    {
        "delta_from_event",
        Input_delta_from_event
    },
    {
        "button_and_modifiers",
        Input_button_and_modifiers
    },
    {
        "key_down_up",
        Input_key_down_up
    },
    {
        "key_modifiers",
        Input_key_modifiers
    },
    {
        "key_focus_follows_press",
        Input_key_focus_follows_press
    },
    {
        "key_bubbles_to_parent",
        Input_key_bubbles_to_parent
    },
    {
        "slider",
        Input_slider
    },
    {
        "wrong_arg_fails",
        Input_wrong_arg_fails
    },
    {
        "delete_listener",
        Input_delete_listener
    },
    {
        "delete_listener_while_pressed",
        Input_delete_listener_while_pressed
    },
    {
        "fini_w_pending_listener",
        Input_fini_w_pending_listener
    },
    {
        "script_update_w_pending_listener",
        Input_script_update_w_pending_listener
    },
    {
        "mouse_event_w_stage",
        Input_mouse_event_w_stage
    },
    {
        "mouse_event_in_progress",
        Input_mouse_event_in_progress
    },
    {
        "enter_leave",
        Input_enter_leave
    },
    {
        "enter_leave_between_children",
        Input_enter_leave_between_children
    },
    {
        "enter_leave_children_listen",
        Input_enter_leave_children_listen
    },
    {
        "enter_leave_while_dragging",
        Input_enter_leave_while_dragging
    },
    {
        "leave_deleted_hover_target",
        Input_leave_deleted_hover_target
    },
    {
        "propagation_translates_coordinates",
        Input_propagation_translates_coordinates
    },
    {
        "propagation_keeps_deltas",
        Input_propagation_keeps_deltas
    },
    {
        "propagation_press_once_per_level",
        Input_propagation_press_once_per_level
    },
    {
        "drag_not_propagated_to_unrelated_target",
        Input_drag_not_propagated_to_unrelated_target
    },
    {
        "propagation_screen_coords_without_to_local",
        Input_propagation_screen_coords_without_to_local
    },
    {
        "stop_propagation_press",
        Input_stop_propagation_press
    },
    {
        "stop_propagation_same_level",
        Input_stop_propagation_same_level
    },
    {
        "stop_propagation_once",
        Input_stop_propagation_once
    },
    {
        "stop_propagation_result",
        Input_stop_propagation_result
    },
    {
        "stop_propagation_key",
        Input_stop_propagation_key
    },
    {
        "stop_propagation_keeps_enter",
        Input_stop_propagation_keeps_enter
    },
    {
        "stop_propagation_stale_event",
        Input_stop_propagation_stale_event
    },
    {
        "stop_propagation_enter_event",
        Input_stop_propagation_enter_event
    },
    {
        "set_get_focus",
        Input_set_get_focus
    },
    {
        "get_focus_after_press",
        Input_get_focus_after_press
    },
    {
        "key_to_set_focus",
        Input_key_to_set_focus
    },
    {
        "focus_blur_on_press",
        Input_focus_blur_on_press
    },
    {
        "focus_blur_on_set_focus",
        Input_focus_blur_on_set_focus
    },
    {
        "focus_unchanged_no_events",
        Input_focus_unchanged_no_events
    },
    {
        "focus_between_children_reaches_parent",
        Input_focus_between_children_reaches_parent
    },
    {
        "stop_propagation_focus",
        Input_stop_propagation_focus
    },
    {
        "to_focus_reject_press",
        Input_to_focus_reject_press
    },
    {
        "to_focus_redirect",
        Input_to_focus_redirect
    },
    {
        "to_focus_not_invoked_when_unchanged",
        Input_to_focus_not_invoked_when_unchanged
    },
    {
        "remove_event_hooks",
        Input_remove_event_hooks
    },
    {
        "script_focus",
        Input_script_focus
    },
    {
        "script_focus_returns_to_focus_result",
        Input_script_focus_returns_to_focus_result
    },
    {
        "script_focus_clear",
        Input_script_focus_clear
    },
    {
        "script_focus_resumes_listeners",
        Input_script_focus_resumes_listeners
    },
    {
        "delete_focus",
        Input_delete_focus
    },
    {
        "activate_click",
        Input_activate_click
    },
    {
        "no_activate_when_released_elsewhere",
        Input_no_activate_when_released_elsewhere
    },
    {
        "activate_enter",
        Input_activate_enter
    },
    {
        "activate_space_on_release",
        Input_activate_space_on_release
    },
    {
        "no_activate_without_focus",
        Input_no_activate_without_focus
    },
    {
        "no_activate_space_focus_changed",
        Input_no_activate_space_focus_changed
    },
    {
        "no_activate_enter_repeat",
        Input_no_activate_enter_repeat
    },
    {
        "activate_bubbles_to_parent",
        Input_activate_bubbles_to_parent
    },
    {
        "activate_once_per_activation",
        Input_activate_once_per_activation
    },
    {
        "activate_modifiers",
        Input_activate_modifiers
    },
    {
        "activate_and_click",
        Input_activate_and_click
    },
    {
        "stop_propagation_activate",
        Input_stop_propagation_activate
    },
    {
        "get_mouse_state",
        Input_get_mouse_state
    },
    {
        "listeners",
        Input_listeners
    },
    {
        "emit_result",
        Input_emit_result
    },
    {
        "emit_result_stopped",
        Input_emit_result_stopped
    },
    {
        "click_not_lost_when_template_input_changes",
        Input_click_not_lost_when_template_input_changes
    },
    {
        "click_not_lost_after_native_mut_var_modified",
        Input_click_not_lost_after_native_mut_var_modified
    },
    {
        "keyboard_event_set_copies_key",
        Input_keyboard_event_set_copies_key
    },
    {
        "key_down_event_owns_key",
        Input_key_down_event_owns_key
    },
    {
        "keyboard_event_component_no_leak",
        Input_keyboard_event_component_no_leak
    },
    {
        "keyboard_event_var_no_leak",
        Input_keyboard_event_var_no_leak
    },
    {
        "get_mouse_state_after_state_removed",
        Input_get_mouse_state_after_state_removed
    },
    {
        "mouse_event_after_state_removed",
        Input_mouse_event_after_state_removed
    },
    {
        "keyboard_event_after_state_removed",
        Input_keyboard_event_after_state_removed
    },
    {
        "delete_module_w_pending_listener",
        Input_delete_module_w_pending_listener
    },
    {
        "delete_state_w_pending_listener",
        Input_delete_state_w_pending_listener
    }
};

bake_test_case TryCatch_testcases[] = {
    {
        "parse_try_catch_all",
        TryCatch_parse_try_catch_all
    },
    {
        "parse_try_catch_no_space_before_scope",
        TryCatch_parse_try_catch_no_space_before_scope
    },
    {
        "parse_try_catch_typed",
        TryCatch_parse_try_catch_typed
    },
    {
        "parse_try_multiple_catch",
        TryCatch_parse_try_multiple_catch
    },
    {
        "parse_try_missing_catch",
        TryCatch_parse_try_missing_catch
    },
    {
        "parse_try_missing_scope",
        TryCatch_parse_try_missing_scope
    },
    {
        "parse_catch_missing_scope",
        TryCatch_parse_catch_missing_scope
    },
    {
        "parse_catch_unclosed_paren",
        TryCatch_parse_catch_unclosed_paren
    },
    {
        "parse_catch_var_error",
        TryCatch_parse_catch_var_error
    },
    {
        "try_in_plain_eval",
        TryCatch_try_in_plain_eval
    },
    {
        "catch_all_reject",
        TryCatch_catch_all_reject
    },
    {
        "catch_typed_match",
        TryCatch_catch_typed_match
    },
    {
        "catch_typed_no_match_propagates",
        TryCatch_catch_typed_no_match_propagates
    },
    {
        "catch_typed_falls_through_to_catch_all",
        TryCatch_catch_typed_falls_through_to_catch_all
    },
    {
        "catch_first_match_wins",
        TryCatch_catch_first_match_wins
    },
    {
        "plain_reject_not_caught_by_typed",
        TryCatch_plain_reject_not_caught_by_typed
    },
    {
        "runtime_error_not_caught",
        TryCatch_runtime_error_not_caught
    },
    {
        "runtime_error_is_terminal",
        TryCatch_runtime_error_is_terminal
    },
    {
        "await_in_catch",
        TryCatch_await_in_catch
    },
    {
        "reject_in_catch_propagates",
        TryCatch_reject_in_catch_propagates
    },
    {
        "nested_try_inner_catches",
        TryCatch_nested_try_inner_catches
    },
    {
        "nested_try_outer_catches",
        TryCatch_nested_try_outer_catches
    },
    {
        "try_in_entity_scope",
        TryCatch_try_in_entity_scope
    },
    {
        "error_in_with_scope_unwinds",
        TryCatch_error_in_with_scope_unwinds
    },
    {
        "error_in_for_unwinds",
        TryCatch_error_in_for_unwinds
    },
    {
        "loop_forever_catch_resets",
        TryCatch_loop_forever_catch_resets
    },
    {
        "loop_count_catch",
        TryCatch_loop_count_catch
    },
    {
        "loop_uncaught_error_is_terminal",
        TryCatch_loop_uncaught_error_is_terminal
    },
    {
        "cancel_not_caught",
        TryCatch_cancel_not_caught
    },
    {
        "resolve_skips_catch",
        TryCatch_resolve_skips_catch
    },
    {
        "catch_error_from_using_scope",
        TryCatch_catch_error_from_using_scope
    },
    {
        "reject_id_twice_fails",
        TryCatch_reject_id_twice_fails
    },
    {
        "reject_id_null_msg",
        TryCatch_reject_id_null_msg
    },
    {
        "vars_preserved_across_catch",
        TryCatch_vars_preserved_across_catch
    },
    {
        "free_while_pending_in_try",
        TryCatch_free_while_pending_in_try
    },
    {
        "free_while_pending_in_catch",
        TryCatch_free_while_pending_in_catch
    },
    {
        "this_var_in_catch",
        TryCatch_this_var_in_catch
    },
    {
        "parse_catch_on_next_line",
        TryCatch_parse_catch_on_next_line
    }
};

bake_test_case Function_testcases[] = {
    {
        "simple",
        Function_simple
    },
    {
        "newline_before_scope",
        Function_newline_before_scope
    },
    {
        "newline_before_return_type_operator",
        Function_newline_before_return_type_operator
    },
    {
        "newline_after_return_type_operator",
        Function_newline_after_return_type_operator
    },
    {
        "no_args",
        Function_no_args
    },
    {
        "with_locals",
        Function_with_locals
    },
    {
        "called_multiple_times",
        Function_called_multiple_times
    },
    {
        "missing_return_expr",
        Function_missing_return_expr
    },
    {
        "nested",
        Function_nested
    },
    {
        "string_arg",
        Function_string_arg
    },
    {
        "string_return",
        Function_string_return
    },
    {
        "string_arg_and_return",
        Function_string_arg_and_return
    },
    {
        "struct_arg",
        Function_struct_arg
    },
    {
        "struct_return",
        Function_struct_return
    },
    {
        "struct_arg_and_return",
        Function_struct_arg_and_return
    },
    {
        "match_expr",
        Function_match_expr
    },
    {
        "match_no_space_before_paren",
        Function_match_no_space_before_paren
    },
    {
        "recursion",
        Function_recursion
    },
    {
        "undefined_var_in_body",
        Function_undefined_var_in_body
    },
    {
        "runtime_error_propagation",
        Function_runtime_error_propagation
    },
    {
        "missing_arrow",
        Function_missing_arrow
    },
    {
        "missing_return_type",
        Function_missing_return_type
    },
    {
        "missing_colon_in_param",
        Function_missing_colon_in_param
    },
    {
        "missing_close_paren",
        Function_missing_close_paren
    },
    {
        "trailing_comma_in_params",
        Function_trailing_comma_in_params
    },
    {
        "unclosed_body",
        Function_unclosed_body
    },
    {
        "empty_body",
        Function_empty_body
    },
    {
        "non_const_stmt_in_body",
        Function_non_const_stmt_in_body
    },
    {
        "fn_as_identifier",
        Function_fn_as_identifier
    },
    {
        "fn_in_entity_scope",
        Function_fn_in_entity_scope
    },
    {
        "fn_in_template",
        Function_fn_in_template
    },
    {
        "unresolved_param_type",
        Function_unresolved_param_type
    },
    {
        "unresolved_return_type",
        Function_unresolved_return_type
    },
    {
        "duplicate_param",
        Function_duplicate_param
    },
    {
        "const_missing_initializer",
        Function_const_missing_initializer
    },
    {
        "const_unresolved_type",
        Function_const_unresolved_type
    },
    {
        "const_redeclared",
        Function_const_redeclared
    },
    {
        "too_many_params",
        Function_too_many_params
    },
    {
        "too_few_args",
        Function_too_few_args
    },
    {
        "too_many_args",
        Function_too_many_args
    },
    {
        "wrong_arg_type",
        Function_wrong_arg_type
    },
    {
        "undefined_fn",
        Function_undefined_fn
    },
    {
        "forward_reference",
        Function_forward_reference
    },
    {
        "fn_in_module",
        Function_fn_in_module
    },
    {
        "fn_in_module_qualified_call",
        Function_fn_in_module_qualified_call
    },
    {
        "fn_in_module_w_using",
        Function_fn_in_module_w_using
    },
    {
        "fn_in_namespace_called_from_fn_w_using",
        Function_fn_in_namespace_called_from_fn_w_using
    },
    {
        "fn_in_nested_namespace_called_from_fn_w_using",
        Function_fn_in_nested_namespace_called_from_fn_w_using
    },
    {
        "f32_arg_and_return",
        Function_f32_arg_and_return
    },
    {
        "f64_arg_and_return",
        Function_f64_arg_and_return
    },
    {
        "bool_arg_and_return",
        Function_bool_arg_and_return
    },
    {
        "entity_arg_and_return",
        Function_entity_arg_and_return
    },
    {
        "enum_arg_and_return",
        Function_enum_arg_and_return
    },
    {
        "bitmask_arg_and_return",
        Function_bitmask_arg_and_return
    },
    {
        "mixed_int_arg_float_return",
        Function_mixed_int_arg_float_return
    },
    {
        "nested_struct_arg",
        Function_nested_struct_arg
    },
    {
        "array_arg",
        Function_array_arg
    },
    {
        "struct_with_string_return",
        Function_struct_with_string_return
    },
    {
        "call_in_arithmetic",
        Function_call_in_arithmetic
    },
    {
        "call_in_match_value",
        Function_call_in_match_value
    },
    {
        "call_in_if_condition",
        Function_call_in_if_condition
    },
    {
        "call_in_for_body",
        Function_call_in_for_body
    },
    {
        "call_in_const_rhs",
        Function_call_in_const_rhs
    },
    {
        "call_via_expr_run",
        Function_call_via_expr_run
    },
    {
        "call",
        Function_call
    },
    {
        "call_w_using",
        Function_call_w_using
    },
    {
        "call_w_using_nested",
        Function_call_w_using_nested
    },
    {
        "call_w_using_wildcard",
        Function_call_w_using_wildcard
    },
    {
        "call_from_stage",
        Function_call_from_stage
    },
    {
        "call_w_new_w_different_args",
        Function_call_w_new_w_different_args
    },
    {
        "call_w_result",
        Function_call_w_result
    },
    {
        "method_call",
        Function_method_call
    },
    {
        "method_call_from_stage",
        Function_method_call_from_stage
    },
    {
        "to_str_roundtrip",
        Function_to_str_roundtrip
    },
    {
        "arrow_no_spaces",
        Function_arrow_no_spaces
    },
    {
        "arrow_split_dash_gt",
        Function_arrow_split_dash_gt
    },
    {
        "nested_runtime_error",
        Function_nested_runtime_error
    },
    {
        "const_runtime_error",
        Function_const_runtime_error
    },
    {
        "fn_w_hoisted_var",
        Function_fn_w_hoisted_var
    },
    {
        "memoized_against_args_ignores_hidden_state",
        Function_memoized_against_args_ignores_hidden_state
    },
    {
        "fn_w_large_struct_param_no_leak",
        Function_fn_w_large_struct_param_no_leak
    },
    {
        "entity_lookup_w_null_path",
        Function_entity_lookup_w_null_path
    },
    {
        "redeclare_function_no_leak",
        Function_redeclare_function_no_leak
    },
    {
        "redeclare_method_no_leak",
        Function_redeclare_method_no_leak
    },
    {
        "repeated_nested_calls_with_strings",
        Function_repeated_nested_calls_with_strings
    },
    {
        "repeated_calls_after_error",
        Function_repeated_calls_after_error
    },
    {
        "semicolon_separated_body",
        Function_semicolon_separated_body
    },
    {
        "member_of_call_result",
        Function_member_of_call_result
    },
    {
        "fn_after_nested_template_in_scope",
        Function_fn_after_nested_template_in_scope
    },
    {
        "fn_body_unresolved_const",
        Function_fn_body_unresolved_const
    },
    {
        "fn_return_unresolved",
        Function_fn_return_unresolved
    },
    {
        "method_call_collection_count",
        Function_method_call_collection_count
    },
    {
        "struct_return_w_dtor_no_move",
        Function_struct_return_w_dtor_no_move
    },
    {
        "struct_component_from_fn_w_dtor_no_move",
        Function_struct_component_from_fn_w_dtor_no_move
    },
    {
        "match_struct_w_dtor_no_move",
        Function_match_struct_w_dtor_no_move
    },
    {
        "struct_member_from_fn_w_dtor_no_move",
        Function_struct_member_from_fn_w_dtor_no_move
    },
    {
        "optional_params",
        Function_optional_params
    },
    {
        "optional_params_missing_required",
        Function_optional_params_missing_required
    },
    {
        "optional_params_call",
        Function_optional_params_call
    },
    {
        "param_brief",
        Function_param_brief
    },
    {
        "void_return_call",
        Function_void_return_call
    },
    {
        "void_call_statement",
        Function_void_call_statement
    },
    {
        "void_return_in_expr",
        Function_void_return_in_expr
    },
    {
        "query_as_bool_arg",
        Function_query_as_bool_arg
    },
    {
        "query_in_fn_body",
        Function_query_in_fn_body
    },
    {
        "control_flow_w_return",
        Function_control_flow_w_return
    },
    {
        "return_local_from_if",
        Function_return_local_from_if
    },
    {
        "read_mut_var_is_not_mut",
        Function_read_mut_var_is_not_mut
    },
    {
        "assign_mut_var_is_mut",
        Function_assign_mut_var_is_mut
    },
    {
        "assign_component_is_mut",
        Function_assign_component_is_mut
    },
    {
        "call_mut_fn_is_mut",
        Function_call_mut_fn_is_mut
    },
    {
        "emit_is_mut",
        Function_emit_is_mut
    },
    {
        "no_return_type",
        Function_no_return_type
    },
    {
        "no_return_type_in_expr",
        Function_no_return_type_in_expr
    },
    {
        "native_mut",
        Function_native_mut
    },
    {
        "redeclare_fn",
        Function_redeclare_fn
    },
    {
        "redeclare_native_fn",
        Function_redeclare_native_fn
    },
    {
        "redeclare_fn_in_scope",
        Function_redeclare_fn_in_scope
    },
    {
        "same_fn_name_in_different_scopes",
        Function_same_fn_name_in_different_scopes
    },
    {
        "update_script_w_fn",
        Function_update_script_w_fn
    },
    {
        "update_script_w_fn_twice",
        Function_update_script_w_fn_twice
    },
    {
        "match_case_w_multiline_binary_expr",
        Function_match_case_w_multiline_binary_expr
    },
    {
        "vector_param",
        Function_vector_param
    },
    {
        "array_param",
        Function_array_param
    },
    {
        "struct_vector_param",
        Function_struct_vector_param
    },
    {
        "vector_return",
        Function_vector_return
    },
    {
        "array_return",
        Function_array_return
    },
    {
        "vector_param_no_leak",
        Function_vector_param_no_leak
    },
    {
        "type_args_param",
        Function_type_args_param
    },
    {
        "type_args_param_w_const",
        Function_type_args_param_w_const
    },
    {
        "type_args_param_w_dims",
        Function_type_args_param_w_dims
    },
    {
        "type_args_return",
        Function_type_args_return
    },
    {
        "type_args_invalid_param_type",
        Function_type_args_invalid_param_type
    },
    {
        "type_args_to_str",
        Function_type_args_to_str
    },
    {
        "copy_preserves_is_mut_is_event",
        Function_copy_preserves_is_mut_is_event
    },
    {
        "error_fails_script",
        Function_error_fails_script
    },
    {
        "error_in_script_function",
        Function_error_in_script_function
    },
    {
        "error_skips_rest_of_function",
        Function_error_skips_rest_of_function
    },
    {
        "error_call_after_error",
        Function_error_call_after_error
    },
    {
        "function_shadowed_by_root_entity",
        Function_function_shadowed_by_root_entity
    },
    {
        "function_shadowed_by_parent_scope_entity_qualified",
        Function_function_shadowed_by_parent_scope_entity_qualified
    },
    {
        "export_const_from_call",
        Function_export_const_from_call
    },
    {
        "call_component_wo_callback",
        Function_call_component_wo_callback
    },
    {
        "fn_param_non_copyable_type",
        Function_fn_param_non_copyable_type
    },
    {
        "fn_param_type_not_a_type",
        Function_fn_param_type_not_a_type
    },
    {
        "error_return_out_of_range_int",
        Function_error_return_out_of_range_int
    },
    {
        "error_assign_out_of_range_int",
        Function_error_assign_out_of_range_int
    },
    {
        "call_result_component_assigned_in_function",
        Function_call_result_component_assigned_in_function
    },
    {
        "component_assigned_in_function_called_from_system",
        Function_component_assigned_in_function_called_from_system
    },
    {
        "call_result_nested_struct_assigned_in_function",
        Function_call_result_nested_struct_assigned_in_function
    },
    {
        "error_for_range_out_of_i32_range",
        Function_error_for_range_out_of_i32_range
    },
    {
        "component_operand_before_call_that_creates_entities",
        Function_component_operand_before_call_that_creates_entities
    },
    {
        "element_operand_before_call_that_replaces_vector",
        Function_element_operand_before_call_that_replaces_vector
    },
    {
        "slice_to_call_that_replaces_vector",
        Function_slice_to_call_that_replaces_vector
    }
};

bake_test_case Template_testcases[] = {
    {
        "manual_instantiation",
        Template_manual_instantiation
    },
    {
        "manual_update_and_remove",
        Template_manual_update_and_remove
    },
    {
        "manual_managed_script_clear",
        Template_manual_managed_script_clear
    },
    {
        "instantiate_w_string_prop_no_leak",
        Template_instantiate_w_string_prop_no_leak
    },
    {
        "template_no_scope",
        Template_template_no_scope
    },
    {
        "template_no_props",
        Template_template_no_props
    },
    {
        "template_no_props_as_tag",
        Template_template_no_props_as_tag
    },
    {
        "template_no_props_add_deferred",
        Template_template_no_props_add_deferred
    },
    {
        "template_w_props_as_tag",
        Template_template_w_props_as_tag
    },
    {
        "template_w_props_as_tag_from_c",
        Template_template_w_props_as_tag_from_c
    },
    {
        "template_w_props_as_tag_from_c_deferred",
        Template_template_w_props_as_tag_from_c_deferred
    },
    {
        "template_w_props_add_twice",
        Template_template_w_props_add_twice
    },
    {
        "template_w_props_add_then_set",
        Template_template_w_props_add_then_set
    },
    {
        "template_w_props_set_after_add_deferred",
        Template_template_w_props_set_after_add_deferred
    },
    {
        "template_newline_before_scope",
        Template_template_newline_before_scope
    },
    {
        "template_prop",
        Template_template_prop
    },
    {
        "template_props_no_member_entities",
        Template_template_props_no_member_entities
    },
    {
        "template_2_props",
        Template_template_2_props
    },
    {
        "template_w_using",
        Template_template_w_using
    },
    {
        "template_instance_w_default_values",
        Template_template_instance_w_default_values
    },
    {
        "template_instance_w_assign_default_values",
        Template_template_instance_w_assign_default_values
    },
    {
        "template_instance_w_overridden_values",
        Template_template_instance_w_overridden_values
    },
    {
        "template_w_prop_implicit_type",
        Template_template_w_prop_implicit_type
    },
    {
        "template_w_child",
        Template_template_w_child
    },
    {
        "template_w_child_parse_script",
        Template_template_w_child_parse_script
    },
    {
        "template_w_child_parse_script_twice",
        Template_template_w_child_parse_script_twice
    },
    {
        "template_w_child_update_after_parse",
        Template_template_w_child_update_after_parse
    },
    {
        "template_w_nested_child",
        Template_template_w_nested_child
    },
    {
        "template_w_prefab",
        Template_template_w_prefab
    },
    {
        "template_w_prefab_tree",
        Template_template_w_prefab_tree
    },
    {
        "template_w_nested_template",
        Template_template_w_nested_template
    },
    {
        "instantiate_prefab_w_template",
        Template_instantiate_prefab_w_template
    },
    {
        "template_w_prefab_w_template",
        Template_template_w_prefab_w_template
    },
    {
        "3_templates",
        Template_3_templates
    },
    {
        "template_nested_w_default_var",
        Template_template_nested_w_default_var
    },
    {
        "template_w_anonymous",
        Template_template_w_anonymous
    },
    {
        "template_w_anonymous_parse_again",
        Template_template_w_anonymous_parse_again
    },
    {
        "template_w_composite_prop",
        Template_template_w_composite_prop
    },
    {
        "template_with_with",
        Template_template_with_with
    },
    {
        "module_w_template",
        Template_module_w_template
    },
    {
        "module_w_nested_template",
        Template_module_w_nested_template
    },
    {
        "template_w_pair_w_this_var",
        Template_template_w_pair_w_this_var
    },
    {
        "template_w_pair_w_prop_var",
        Template_template_w_pair_w_prop_var
    },
    {
        "template_w_pair_w_const_var",
        Template_template_w_pair_w_const_var
    },
    {
        "template_w_pair_scope_w_this_var",
        Template_template_w_pair_scope_w_this_var
    },
    {
        "template_w_pair_scope_w_prop_var",
        Template_template_w_pair_scope_w_prop_var
    },
    {
        "template_w_pair_scope_w_const_var",
        Template_template_w_pair_scope_w_const_var
    },
    {
        "template_w_this_var_assigned_to_entity_field",
        Template_template_w_this_var_assigned_to_entity_field
    },
    {
        "template_w_this_var_in_component_expr",
        Template_template_w_this_var_in_component_expr
    },
    {
        "template_w_const_w_this_kw_in_component_expr",
        Template_template_w_const_w_this_kw_in_component_expr
    },
    {
        "template_w_pair_w_unresolved_var_first",
        Template_template_w_pair_w_unresolved_var_first
    },
    {
        "template_w_pair_w_unresolved_var_second",
        Template_template_w_pair_w_unresolved_var_second
    },
    {
        "template_w_pair_scope_w_unresolved_var_first",
        Template_template_w_pair_scope_w_unresolved_var_first
    },
    {
        "template_w_pair_scope_w_unresolved_var_second",
        Template_template_w_pair_scope_w_unresolved_var_second
    },
    {
        "prop_without_using_meta",
        Template_prop_without_using_meta
    },
    {
        "hoisted_var_from_outer_scope",
        Template_hoisted_var_from_outer_scope
    },
    {
        "hoisted_var_from_outer_scopes",
        Template_hoisted_var_from_outer_scopes
    },
    {
        "hoisted_masked_var_from_outer_scope",
        Template_hoisted_masked_var_from_outer_scope
    },
    {
        "hoisted_var_instantiate_after_run",
        Template_hoisted_var_instantiate_after_run
    },
    {
        "hoisted_var_w_script_entity",
        Template_hoisted_var_w_script_entity
    },
    {
        "hoist_var",
        Template_hoist_var
    },
    {
        "hoist_non_folded_var",
        Template_hoist_non_folded_var
    },
    {
        "hoist_component_var",
        Template_hoist_component_var
    },
    {
        "hoist_vars_nested",
        Template_hoist_vars_nested
    },
    {
        "hoist_vars_nested_w_masked",
        Template_hoist_vars_nested_w_masked
    },
    {
        "anonymous_template_instance",
        Template_anonymous_template_instance
    },
    {
        "anonymous_template_instance_no_scope",
        Template_anonymous_template_instance_no_scope
    },
    {
        "anonymous_template_instance_w_prop",
        Template_anonymous_template_instance_w_prop
    },
    {
        "anonymous_template_instance_w_prop_no_scope",
        Template_anonymous_template_instance_w_prop_no_scope
    },
    {
        "with_after_template",
        Template_with_after_template
    },
    {
        "with_in_scope_after_template",
        Template_with_in_scope_after_template
    },
    {
        "prefab_w_template",
        Template_prefab_w_template
    },
    {
        "template_in_scope",
        Template_template_in_scope
    },
    {
        "nested_templates_in_prefab",
        Template_nested_templates_in_prefab
    },
    {
        "entity_w_2_template_instances",
        Template_entity_w_2_template_instances
    },
    {
        "template_w_prefab_and_instance",
        Template_template_w_prefab_and_instance
    },
    {
        "template_w_child_w_var",
        Template_template_w_child_w_var
    },
    {
        "template_w_child_w_prop",
        Template_template_w_child_w_prop
    },
    {
        "fold_const",
        Template_fold_const
    },
    {
        "bulk_create_template",
        Template_bulk_create_template
    },
    {
        "template_w_expr_w_self_ref",
        Template_template_w_expr_w_self_ref
    },
    {
        "entity_w_assign_with_nested_template",
        Template_entity_w_assign_with_nested_template
    },
    {
        "template_w_for",
        Template_template_w_for
    },
    {
        "template_w_component_w_undefined_identifier",
        Template_template_w_component_w_undefined_identifier
    },
    {
        "template_w_child_component_w_undefined_identifier",
        Template_template_w_child_component_w_undefined_identifier
    },
    {
        "template_w_anonymous_child_component_w_undefined_identifier",
        Template_template_w_anonymous_child_component_w_undefined_identifier
    },
    {
        "clear_script_w_template_w_on_remove_observer",
        Template_clear_script_w_template_w_on_remove_observer
    },
    {
        "clear_script_w_template_w_on_remove_observer_added_after",
        Template_clear_script_w_template_w_on_remove_observer_added_after
    },
    {
        "delete_instance_in_observer_while_updating",
        Template_delete_instance_in_observer_while_updating
    },
    {
        "prop_after_const",
        Template_prop_after_const
    },
    {
        "const_from_prop",
        Template_const_from_prop
    },
    {
        "redefine_nested_template_w_prefab",
        Template_redefine_nested_template_w_prefab
    },
    {
        "redefine_nested_template_w_prefab_2",
        Template_redefine_nested_template_w_prefab_2
    },
    {
        "redefine_nested_template_w_prefab_3",
        Template_redefine_nested_template_w_prefab_3
    },
    {
        "template_w_script_component",
        Template_template_w_script_component
    },
    {
        "template_w_script_pair_component",
        Template_template_w_script_pair_component
    },
    {
        "template_w_prop_and_pair",
        Template_template_w_prop_and_pair
    },
    {
        "template_w_name_annotation",
        Template_template_w_name_annotation
    },
    {
        "template_w_name_annotation_update_script",
        Template_template_w_name_annotation_update_script
    },
    {
        "template_w_tree_parent",
        Template_template_w_tree_parent
    },
    {
        "template_w_tree_parent_change_value",
        Template_template_w_tree_parent_change_value
    },
    {
        "template_default_tree_parent",
        Template_template_default_tree_parent
    },
    {
        "template_w_tree_childof",
        Template_template_w_tree_childof
    },
    {
        "template_default_tree_parent_nested_childof",
        Template_template_default_tree_parent_nested_childof
    },
    {
        "template_w_nested_template_w_with",
        Template_template_w_nested_template_w_with
    },
    {
        "template_w_nested_template_w_with_kind_value",
        Template_template_w_nested_template_w_with_kind_value
    },
    {
        "pair_component_w_entity_prop_target",
        Template_pair_component_w_entity_prop_target
    },
    {
        "child_name_from_string_prop",
        Template_child_name_from_string_prop
    },
    {
        "template_w_new_expr_in_const",
        Template_template_w_new_expr_in_const
    },
    {
        "template_w_new_expr_w_const_in_const",
        Template_template_w_new_expr_w_const_in_const
    },
    {
        "template_w_existing_observer",
        Template_template_w_existing_observer
    },
    {
        "change_string_prop_in_observer_while_updating",
        Template_change_string_prop_in_observer_while_updating
    },
    {
        "computed_const_skips_dependents_when_unchanged",
        Template_computed_const_skips_dependents_when_unchanged
    },
    {
        "computed_const_prop_change",
        Template_computed_const_prop_change
    },
    {
        "computed_const_in_entity_scope",
        Template_computed_const_in_entity_scope
    },
    {
        "computed_const_not_cached_in_branch",
        Template_computed_const_not_cached_in_branch
    },
    {
        "computed_const_string",
        Template_computed_const_string
    },
    {
        "computed_const_instance_deleted",
        Template_computed_const_instance_deleted
    },
    {
        "deferred_updates_batched",
        Template_deferred_updates_batched
    },
    {
        "deferred_update_nested_template",
        Template_deferred_update_nested_template
    },
    {
        "deferred_update_from_system",
        Template_deferred_update_from_system
    },
    {
        "pair_on_set_observer_exact",
        Template_pair_on_set_observer_exact
    },
    {
        "pair_on_set_observer_rel_wildcard",
        Template_pair_on_set_observer_rel_wildcard
    },
    {
        "pair_on_set_observer_tgt_wildcard",
        Template_pair_on_set_observer_tgt_wildcard
    },
    {
        "pair_on_set_observer_wildcard_pair",
        Template_pair_on_set_observer_wildcard_pair
    },
    {
        "component_on_set_observer_any",
        Template_component_on_set_observer_any
    },
    {
        "template_w_prop_w_value_name",
        Template_template_w_prop_w_value_name
    },
    {
        "template_w_var_w_value_name",
        Template_template_w_var_w_value_name
    },
    {
        "eval_twice_w_failed_method_call_in_body",
        Template_eval_twice_w_failed_method_call_in_body
    },
    {
        "eval_twice_w_failed_method_call_in_prop_default",
        Template_eval_twice_w_failed_method_call_in_prop_default
    },
    {
        "singleton_scope_w_template",
        Template_singleton_scope_w_template
    },
    {
        "annotation_in_template",
        Template_annotation_in_template
    },
    {
        "annotation_in_for_in_template",
        Template_annotation_in_for_in_template
    },
    {
        "annotation_in_if_in_template",
        Template_annotation_in_if_in_template
    },
    {
        "multiple_templates_dont_leak_child_names",
        Template_multiple_templates_dont_leak_child_names
    },
    {
        "template_w_module_qualified_entity_ref",
        Template_template_w_module_qualified_entity_ref
    },
    {
        "injected_child_order_w_ordered_children",
        Template_injected_child_order_w_ordered_children
    },
    {
        "remove_template_w_ordered_children",
        Template_remove_template_w_ordered_children
    },
    {
        "remove_template_after_delete_child_of_two_templates",
        Template_remove_template_after_delete_child_of_two_templates
    },
    {
        "template_prop_default_from_const",
        Template_template_prop_default_from_const
    },
    {
        "template_root_component_w_string_mut",
        Template_template_root_component_w_string_mut
    },
    {
        "template_string_w_escape_and_interpolation",
        Template_template_string_w_escape_and_interpolation
    },
    {
        "template_root_component_after_component_w_mut",
        Template_template_root_component_after_component_w_mut
    },
    {
        "template_root_component_w_string_mut_in_nested_if",
        Template_template_root_component_w_string_mut_in_nested_if
    },
    {
        "template_root_component_w_string_mut_in_match_in_if",
        Template_template_root_component_w_string_mut_in_match_in_if
    },
    {
        "template_props_set_on_multiple_entities_w_bulk_init",
        Template_template_props_set_on_multiple_entities_w_bulk_init
    },
    {
        "template_in_singleton_scope",
        Template_template_in_singleton_scope
    },
    {
        "template_instantiated_on_itself",
        Template_template_instantiated_on_itself
    },
    {
        "template_prop_large_struct_no_leak",
        Template_template_prop_large_struct_no_leak
    },
    {
        "many_templates_w_props_in_script",
        Template_many_templates_w_props_in_script
    },
    {
        "tree_parent_prefab_before_template",
        Template_tree_parent_prefab_before_template
    },
    {
        "template_prop_struct_assign_whole_component",
        Template_template_prop_struct_assign_whole_component
    },
    {
        "template_prop_struct_assign_whole_component_no_dollar",
        Template_template_prop_struct_assign_whole_component_no_dollar
    },
    {
        "template_prop_struct_assign_whole_component_default",
        Template_template_prop_struct_assign_whole_component_default
    },
    {
        "template_prop_struct_in_nested_struct_literal",
        Template_template_prop_struct_in_nested_struct_literal
    },
    {
        "template_prop_struct_in_nested_struct_literal_default",
        Template_template_prop_struct_in_nested_struct_literal_default
    },
    {
        "template_prop_struct_in_nested_struct_literal_partial_args",
        Template_template_prop_struct_in_nested_struct_literal_partial_args
    },
    {
        "template_prop_struct_f32_members_in_nested_struct_literal",
        Template_template_prop_struct_f32_members_in_nested_struct_literal
    },
    {
        "template_prop_struct_in_struct_literal_same_scope",
        Template_template_prop_struct_in_struct_literal_same_scope
    },
    {
        "template_prop_struct_in_deeply_nested_child",
        Template_template_prop_struct_in_deeply_nested_child
    },
    {
        "template_prop_struct_forwarded_to_nested_template",
        Template_template_prop_struct_forwarded_to_nested_template
    },
    {
        "template_prop_struct_no_default",
        Template_template_prop_struct_no_default
    },
    {
        "template_prop_typed_no_default_ctor",
        Template_template_prop_typed_no_default_ctor
    },
    {
        "template_prop_typed_no_default_override",
        Template_template_prop_typed_no_default_override
    },
    {
        "template_prop_no_default_missing_type",
        Template_template_prop_no_default_missing_type
    },
    {
        "template_prop_struct_in_nested_struct_literal_w_using",
        Template_template_prop_struct_in_nested_struct_literal_w_using
    },
    {
        "template_prop_struct_member_expr_in_struct_literal",
        Template_template_prop_struct_member_expr_in_struct_literal
    },
    {
        "template_prop_w_component_type_in_use",
        Template_template_prop_w_component_type_in_use
    },
    {
        "template_prop_w_array_of_component_type_in_use",
        Template_template_prop_w_array_of_component_type_in_use
    },
    {
        "template_prop_w_inline_array_member_in_use",
        Template_template_prop_w_inline_array_member_in_use
    },
    {
        "template_base_w_inline_array_member_elem_in_if",
        Template_template_base_w_inline_array_member_elem_in_if
    },
    {
        "template_base_w_inline_array_member_elem_in_for",
        Template_template_base_w_inline_array_member_elem_in_for
    },
    {
        "template_base_w_inline_array_member_reassign",
        Template_template_base_w_inline_array_member_reassign
    },
    {
        "template_base_w_inline_array_member_reassign_no_index",
        Template_template_base_w_inline_array_member_reassign_no_index
    },
    {
        "template_instantiates_itself",
        Template_template_instantiates_itself
    },
    {
        "template_instantiates_itself_w_stop_condition",
        Template_template_instantiates_itself_w_stop_condition
    },
    {
        "prop_as_isa_pair_target",
        Template_prop_as_isa_pair_target
    },
    {
        "prop_as_pair_target",
        Template_prop_as_pair_target
    },
    {
        "prop_as_pair_target_update",
        Template_prop_as_pair_target_update
    },
    {
        "prop_as_component",
        Template_prop_as_component
    },
    {
        "instance_w_props_scope_same_line",
        Template_instance_w_props_scope_same_line
    },
    {
        "instance_w_props_scope_newline",
        Template_instance_w_props_scope_newline
    },
    {
        "instance_wo_props_scope_newline",
        Template_instance_wo_props_scope_newline
    },
    {
        "anonymous_instance_w_props_scope_newline",
        Template_anonymous_instance_w_props_scope_newline
    },
    {
        "template_w_vector_prop_set_deferred",
        Template_template_w_vector_prop_set_deferred
    },
    {
        "template_w_vector_prop_add_set_deferred",
        Template_template_w_vector_prop_add_set_deferred
    },
    {
        "template_w_vector_prop_script_kind_deferred",
        Template_template_w_vector_prop_script_kind_deferred
    },
    {
        "template_w_vector_prop_script_component_deferred",
        Template_template_w_vector_prop_script_component_deferred
    },
    {
        "template_add_deferred_instantiates_once",
        Template_template_add_deferred_instantiates_once
    },
    {
        "template_add_remove_deferred_no_instantiate",
        Template_template_add_remove_deferred_no_instantiate
    },
    {
        "template_in_scope_instantiates_once",
        Template_template_in_scope_instantiates_once
    },
    {
        "template_in_scope_instantiates_once_deferred",
        Template_template_in_scope_instantiates_once_deferred
    },
    {
        "template_w_prop_in_scope_instantiates_once",
        Template_template_w_prop_in_scope_instantiates_once
    },
    {
        "template_as_tag_in_scope_instantiates_once",
        Template_template_as_tag_in_scope_instantiates_once
    },
    {
        "template_interface_prop_in_scope_instantiates_once",
        Template_template_interface_prop_in_scope_instantiates_once
    },
    {
        "template_interface_prop_in_scope_instantiates_once_deferred",
        Template_template_interface_prop_in_scope_instantiates_once_deferred
    },
    {
        "template_vector_interface_prop_in_scope_instantiates_once",
        Template_template_vector_interface_prop_in_scope_instantiates_once
    },
    {
        "for_entity_w_child_w_template",
        Template_for_entity_w_child_w_template
    },
    {
        "for_entity_w_child_w_template_after",
        Template_for_entity_w_child_w_template_after
    },
    {
        "for_entity_w_named_child_w_template_after",
        Template_for_entity_w_named_child_w_template_after
    },
    {
        "for_entity_w_child_in_scope_w_template_after",
        Template_for_entity_w_child_in_scope_w_template_after
    },
    {
        "for_entity_w_child_in_template_w_template_after",
        Template_for_entity_w_child_in_template_w_template_after
    },
    {
        "on_add_instantiates_other_entity",
        Template_on_add_instantiates_other_entity
    },
    {
        "on_add_instantiates_other_entity_w_props",
        Template_on_add_instantiates_other_entity_w_props
    },
    {
        "on_add_instantiates_other_entity_in_scope",
        Template_on_add_instantiates_other_entity_in_scope
    },
    {
        "typed_prop_single_line",
        Template_typed_prop_single_line
    },
    {
        "typed_prop_w_semicolon",
        Template_typed_prop_w_semicolon
    },
    {
        "typed_prop_w_trailing_comment",
        Template_typed_prop_w_trailing_comment
    },
    {
        "redefine_w_ref_observer",
        Template_redefine_w_ref_observer
    },
    {
        "redefine_w_ref_observer_add_remove_instance",
        Template_redefine_w_ref_observer_add_remove_instance
    },
    {
        "for_removed_component_is_reapplied",
        Template_for_removed_component_is_reapplied
    },
    {
        "redefine_w_conditional_existing_instance",
        Template_redefine_w_conditional_existing_instance
    },
    {
        "manual_derived_base_ref_change",
        Template_manual_derived_base_ref_change
    },
    {
        "manual_base_derived_base_ref_change",
        Template_manual_base_derived_base_ref_change
    },
    {
        "ref_change_readds_annotation_w_shared_table",
        Template_ref_change_readds_annotation_w_shared_table
    },
    {
        "template_in_entity_scope",
        Template_template_in_entity_scope
    },
    {
        "template_in_entity_scope_w_props",
        Template_template_in_entity_scope_w_props
    },
    {
        "template_in_entity_scope_w_children",
        Template_template_in_entity_scope_w_children
    },
    {
        "template_in_nested_entity_scope",
        Template_template_in_nested_entity_scope
    },
    {
        "template_in_entity_scope_newline_before_scope",
        Template_template_in_entity_scope_newline_before_scope
    },
    {
        "template_in_kind_entity_scope",
        Template_template_in_kind_entity_scope
    },
    {
        "template_in_root_scope_no_name",
        Template_template_in_root_scope_no_name
    },
    {
        "template_in_anonymous_entity_scope",
        Template_template_in_anonymous_entity_scope
    },
    {
        "template_in_interpolated_entity_scope",
        Template_template_in_interpolated_entity_scope
    },
    {
        "template_in_if_scope_in_entity_scope",
        Template_template_in_if_scope_in_entity_scope
    },
    {
        "template_prop_runtime_enum",
        Template_template_prop_runtime_enum
    },
    {
        "template_prop_runtime_bitmask",
        Template_template_prop_runtime_bitmask
    },
    {
        "read_component_of_nested_instance",
        Template_read_component_of_nested_instance
    },
    {
        "template_w_other_base_in_other_script",
        Template_template_w_other_base_in_other_script
    },
    {
        "redefine_template_w_other_base_in_same_script",
        Template_redefine_template_w_other_base_in_same_script
    },
    {
        "define_template_used_by_other_script",
        Template_define_template_used_by_other_script
    },
    {
        "define_template_w_run_used_by_other_script",
        Template_define_template_w_run_used_by_other_script
    },
    {
        "define_template_w_type_error_used_by_other_script",
        Template_define_template_w_type_error_used_by_other_script
    },
    {
        "template_in_dynamic_scope_in_for",
        Template_template_in_dynamic_scope_in_for
    },
    {
        "using_entity_deleted_by_template_reinstance",
        Template_using_entity_deleted_by_template_reinstance
    },
    {
        "using_wildcard_child_deleted_by_template_reinstance",
        Template_using_wildcard_child_deleted_by_template_reinstance
    },
    {
        "script_entity_same_as_template_failed_eval",
        Template_script_entity_same_as_template_failed_eval
    },
    {
        "script_entity_same_as_template",
        Template_script_entity_same_as_template
    },
    {
        "failed_update_deletes_template_and_prop_type",
        Template_failed_update_deletes_template_and_prop_type
    },
    {
        "redeclare_base_template_w_prop",
        Template_redeclare_base_template_w_prop
    },
    {
        "redefine_template_in_use_by_other_script",
        Template_redefine_template_in_use_by_other_script
    },
    {
        "redefine_template_in_use_by_other_script_same_size",
        Template_redefine_template_in_use_by_other_script_same_size
    },
    {
        "template_adds_singleton_pair_to_instance",
        Template_template_adds_singleton_pair_to_instance
    },
    {
        "template_instantiates_itself_exceeds_hierarchy_depth",
        Template_template_instantiates_itself_exceeds_hierarchy_depth
    },
    {
        "redefine_base_template_in_use_by_other_script",
        Template_redefine_base_template_in_use_by_other_script
    },
    {
        "template_named_as_builtin_variable_entity",
        Template_template_named_as_builtin_variable_entity
    },
    {
        "redefine_template_in_use_by_other_script_add_mut",
        Template_redefine_template_in_use_by_other_script_add_mut
    },
    {
        "redefine_template_in_use_by_unmanaged_script_add_mut",
        Template_redefine_template_in_use_by_unmanaged_script_add_mut
    },
    {
        "template_on_entity_of_other_script",
        Template_template_on_entity_of_other_script
    },
    {
        "redefine_template_of_other_script",
        Template_redefine_template_of_other_script
    },
    {
        "redefine_template_of_managed_script_from_unmanaged_script",
        Template_redefine_template_of_managed_script_from_unmanaged_script
    },
    {
        "template_inherits_queried_component",
        Template_template_inherits_queried_component
    },
    {
        "ast_to_str_after_template_updated",
        Template_ast_to_str_after_template_updated
    },
    {
        "eval_parsed_script_after_template_updated",
        Template_eval_parsed_script_after_template_updated
    },
    {
        "error_prop_default_value_out_of_range_int",
        Template_error_prop_default_value_out_of_range_int
    },
    {
        "error_prop_value_out_of_range_int",
        Template_error_prop_value_out_of_range_int
    },
    {
        "delete_type_of_prop",
        Template_delete_type_of_prop
    },
    {
        "change_prop_after_delete_type",
        Template_change_prop_after_delete_type
    },
    {
        "change_mut_after_delete_type_of_const",
        Template_change_mut_after_delete_type_of_const
    },
    {
        "redefine_w_other_mut_order_and_type",
        Template_redefine_w_other_mut_order_and_type
    },
    {
        "redefine_w_other_prop_order_and_smaller_type",
        Template_redefine_w_other_prop_order_and_smaller_type
    },
    {
        "redefine_w_other_prop_order",
        Template_redefine_w_other_prop_order
    },
    {
        "redefine_w_other_prop_order_set_props",
        Template_redefine_w_other_prop_order_set_props
    },
    {
        "redefine_w_other_prop_order_w_string",
        Template_redefine_w_other_prop_order_w_string
    },
    {
        "derive_from_template_redefined_w_other_prop_order",
        Template_derive_from_template_redefined_w_other_prop_order
    },
    {
        "add_prop_to_template_used_by_other_template",
        Template_add_prop_to_template_used_by_other_template
    },
    {
        "change_type_of_prop_w_struct_add_member",
        Template_change_type_of_prop_w_struct_add_member
    },
    {
        "struct_redefined_after_initializer",
        Template_struct_redefined_after_initializer
    },
    {
        "set_pair_w_mut_component",
        Template_set_pair_w_mut_component
    },
    {
        "set_mut_w_value_rejected_by_on_validate",
        Template_set_mut_w_value_rejected_by_on_validate
    }
};

bake_test_case Mut_testcases[] = {
    {
        "declaration",
        Mut_declaration
    },
    {
        "two_members",
        Mut_two_members
    },
    {
        "implicit_type",
        Mut_implicit_type
    },
    {
        "instance_w_default",
        Mut_instance_w_default
    },
    {
        "instance_w_props_and_mut",
        Mut_instance_w_props_and_mut
    },
    {
        "value_in_template_body",
        Mut_value_in_template_body
    },
    {
        "value_w_prop_in_template_body",
        Mut_value_w_prop_in_template_body
    },
    {
        "modified_reinstantiates",
        Mut_modified_reinstantiates
    },
    {
        "set_reinstantiates",
        Mut_set_reinstantiates
    },
    {
        "modified_reinstantiates_only_instance",
        Mut_modified_reinstantiates_only_instance
    },
    {
        "deferred_modified_reinstantiates",
        Mut_deferred_modified_reinstantiates
    },
    {
        "bulk_create",
        Mut_bulk_create
    },
    {
        "prop_update_preserves_mut",
        Mut_prop_update_preserves_mut
    },
    {
        "mut_component_without_template",
        Mut_mut_component_without_template
    },
    {
        "string_default",
        Mut_string_default
    },
    {
        "const_from_mut",
        Mut_const_from_mut
    },
    {
        "script_update_reinstantiates",
        Mut_script_update_reinstantiates
    },
    {
        "not_exposed_as_prop",
        Mut_not_exposed_as_prop
    },
    {
        "using",
        Mut_using
    },
    {
        "type_without_using_meta",
        Mut_type_without_using_meta
    },
    {
        "composite",
        Mut_composite
    },
    {
        "entity_pair",
        Mut_entity_pair
    },
    {
        "entity_pair_scope",
        Mut_entity_pair_scope
    },
    {
        "pair_component_entity_target",
        Mut_pair_component_entity_target
    },
    {
        "anonymous_instance",
        Mut_anonymous_instance
    },
    {
        "managed_script_twice",
        Mut_managed_script_twice
    },
    {
        "module",
        Mut_module
    },
    {
        "multiple_templates",
        Mut_multiple_templates
    },
    {
        "anonymous_children",
        Mut_anonymous_children
    },
    {
        "fold_const",
        Mut_fold_const
    },
    {
        "script_component",
        Mut_script_component
    },
    {
        "script_pair_component",
        Mut_script_pair_component
    },
    {
        "tree_parent",
        Mut_tree_parent
    },
    {
        "child_name_from_string",
        Mut_child_name_from_string
    },
    {
        "value_name",
        Mut_value_name
    },
    {
        "const_value_name",
        Mut_const_value_name
    },
    {
        "hoist_var",
        Mut_hoist_var
    },
    {
        "nested_template",
        Mut_nested_template
    },
    {
        "redeclare_mut_as_mut",
        Mut_redeclare_mut_as_mut
    },
    {
        "redeclare_mut_as_const",
        Mut_redeclare_mut_as_const
    },
    {
        "managed_script_twice_after_low_id_exhaustion",
        Mut_managed_script_twice_after_low_id_exhaustion
    },
    {
        "eval_error",
        Mut_eval_error
    },
    {
        "eval_error_w_runtime",
        Mut_eval_error_w_runtime
    },
    {
        "outside_template",
        Mut_outside_template
    },
    {
        "after_const",
        Mut_after_const
    },
    {
        "redeclare_prop_as_mut",
        Mut_redeclare_prop_as_mut
    },
    {
        "redeclare_mut_as_prop",
        Mut_redeclare_mut_as_prop
    },
    {
        "get_i32",
        Mut_get_i32
    },
    {
        "get_string",
        Mut_get_string
    },
    {
        "get_string_is_owned",
        Mut_get_string_is_owned
    },
    {
        "get_struct",
        Mut_get_struct
    },
    {
        "get_from_script",
        Mut_get_from_script
    },
    {
        "get_not_found",
        Mut_get_not_found
    },
    {
        "get_not_a_mut_var",
        Mut_get_not_a_mut_var
    },
    {
        "get_w_invalid_size",
        Mut_get_w_invalid_size
    },
    {
        "get_w_invalid_type",
        Mut_get_w_invalid_type
    },
    {
        "get_i32_as_i64",
        Mut_get_i32_as_i64
    },
    {
        "set_i32",
        Mut_set_i32
    },
    {
        "set_string",
        Mut_set_string
    },
    {
        "set_string_is_copied",
        Mut_set_string_is_copied
    },
    {
        "set_struct",
        Mut_set_struct
    },
    {
        "set_not_found",
        Mut_set_not_found
    },
    {
        "set_not_a_mut_var",
        Mut_set_not_a_mut_var
    },
    {
        "set_w_invalid_size",
        Mut_set_w_invalid_size
    },
    {
        "set_w_invalid_type",
        Mut_set_w_invalid_type
    },
    {
        "set_i32_w_i64",
        Mut_set_i32_w_i64
    },
    {
        "set_reevaluates_script",
        Mut_set_reevaluates_script
    },
    {
        "get_from_stage",
        Mut_get_from_stage
    },
    {
        "get_struct_from_stage",
        Mut_get_struct_from_stage
    },
    {
        "set_from_stage",
        Mut_set_from_stage
    },
    {
        "set_struct_from_stage",
        Mut_set_struct_from_stage
    },
    {
        "modified_from_stage",
        Mut_modified_from_stage
    },
    {
        "typed_mut_single_line",
        Mut_typed_mut_single_line
    },
    {
        "typed_mut_w_semicolon",
        Mut_typed_mut_w_semicolon
    },
    {
        "export_mut_script_struct_update",
        Mut_export_mut_script_struct_update
    },
    {
        "delete_global_var_read_by_async",
        Mut_delete_global_var_read_by_async
    },
    {
        "named_as_builtin_any_entity",
        Mut_named_as_builtin_any_entity
    }
};

bake_test_case Error_testcases[] = {
    {
        "missing_separator_between_components",
        Error_missing_separator_between_components
    },
    {
        "pair_scope_isa_entity_creates_cycle",
        Error_pair_scope_isa_entity_creates_cycle
    },
    {
        "unexpected_mod_token",
        Error_unexpected_mod_token
    },
    {
        "missing_separator_between_component_and_tag",
        Error_missing_separator_between_component_and_tag
    },
    {
        "missing_separator_between_component_and_pair",
        Error_missing_separator_between_component_and_pair
    },
    {
        "missing_separator_after_scope",
        Error_missing_separator_after_scope
    },
    {
        "missing_separator_between_const",
        Error_missing_separator_between_const
    },
    {
        "long_binary_expression",
        Error_long_binary_expression
    },
    {
        "deeply_chained_else_if",
        Error_deeply_chained_else_if
    },
    {
        "multi_line_comment_after_newline_before_newline_scope_open",
        Error_multi_line_comment_after_newline_before_newline_scope_open
    },
    {
        "unterminated_multi_line_comment_after_line_comment",
        Error_unterminated_multi_line_comment_after_line_comment
    },
    {
        "missing_end_of_scope",
        Error_missing_end_of_scope
    },
    {
        "with_n_tags_2_levels_invalid_tag",
        Error_with_n_tags_2_levels_invalid_tag
    },
    {
        "assignment_to_non_component",
        Error_assignment_to_non_component
    },
    {
        "struct_w_member_w_assignment_to_nothing",
        Error_struct_w_member_w_assignment_to_nothing
    },
    {
        "struct_w_member_w_assignment_to_empty_scope",
        Error_struct_w_member_w_assignment_to_empty_scope
    },
    {
        "invalid_nested_assignment",
        Error_invalid_nested_assignment
    },
    {
        "invalid_partial_pair_assignment",
        Error_invalid_partial_pair_assignment
    },
    {
        "empty_assignment",
        Error_empty_assignment
    },
    {
        "empty_assignment_before_end_of_scope",
        Error_empty_assignment_before_end_of_scope
    },
    {
        "invalid_oneof",
        Error_invalid_oneof
    },
    {
        "unterminated_multiline_string",
        Error_unterminated_multiline_string
    },
    {
        "unterminated_string_ending_with_backslash",
        Error_unterminated_string_ending_with_backslash
    },
    {
        "invalid_assign_multiline_string",
        Error_invalid_assign_multiline_string
    },
    {
        "const_var_redeclare",
        Error_const_var_redeclare
    },
    {
        "typed_const_w_composite_type_invalid_assignment",
        Error_typed_const_w_composite_type_invalid_assignment
    },
    {
        "unterminated_multi_line_comment_in_value",
        Error_unterminated_multi_line_comment_in_value
    },
    {
        "pair_w_rel_var_invalid_type",
        Error_pair_w_rel_var_invalid_type
    },
    {
        "pair_w_tgt_var_invalid_type",
        Error_pair_w_tgt_var_invalid_type
    },
    {
        "with_value_not_a_component",
        Error_with_value_not_a_component
    },
    {
        "component_in_with_scope",
        Error_component_in_with_scope
    },
    {
        "component_in_with_scope_nested",
        Error_component_in_with_scope_nested
    },
    {
        "assign_after_with_in_scope",
        Error_assign_after_with_in_scope
    },
    {
        "not_an_array_component",
        Error_not_an_array_component
    },
    {
        "array_component_w_curly_brackets",
        Error_array_component_w_curly_brackets
    },
    {
        "unknown_identifier",
        Error_unknown_identifier
    },
    {
        "unknown_identifier_for_int_field",
        Error_unknown_identifier_for_int_field
    },
    {
        "tag_not_found",
        Error_tag_not_found
    },
    {
        "component_not_found",
        Error_component_not_found
    },
    {
        "pair_first_not_found",
        Error_pair_first_not_found
    },
    {
        "pair_second_not_found",
        Error_pair_second_not_found
    },
    {
        "kind_not_found",
        Error_kind_not_found
    },
    {
        "base_not_found",
        Error_base_not_found
    },
    {
        "entity_w_anonymous_tag",
        Error_entity_w_anonymous_tag
    },
    {
        "member_expr_without_value_end_of_scope",
        Error_member_expr_without_value_end_of_scope
    },
    {
        "member_expr_without_value_comma",
        Error_member_expr_without_value_comma
    },
    {
        "member_expr_without_value_newline",
        Error_member_expr_without_value_newline
    },
    {
        "2_member_expr_without_value",
        Error_2_member_expr_without_value
    },
    {
        "expr_junk_after_number",
        Error_expr_junk_after_number
    },
    {
        "expr_junk_after_unary_minus",
        Error_expr_junk_after_unary_minus
    },
    {
        "expr_comma_after_nothing",
        Error_expr_comma_after_nothing
    },
    {
        "expr_digit_with_two_dots",
        Error_expr_digit_with_two_dots
    },
    {
        "template_empty",
        Error_template_empty
    },
    {
        "template_unresolved_tag",
        Error_template_unresolved_tag
    },
    {
        "template_unresolved_component",
        Error_template_unresolved_component
    },
    {
        "template_unresolved_pair_relationship",
        Error_template_unresolved_pair_relationship
    },
    {
        "template_unresolved_pair_target",
        Error_template_unresolved_pair_target
    },
    {
        "template_unresolved_with_tag",
        Error_template_unresolved_with_tag
    },
    {
        "template_unresolved_with_pair_relationship",
        Error_template_unresolved_with_pair_relationship
    },
    {
        "template_unresolved_with_pair_target",
        Error_template_unresolved_with_pair_target
    },
    {
        "template_unresolved_tag_in_child",
        Error_template_unresolved_tag_in_child
    },
    {
        "template_prop_no_type",
        Error_template_prop_no_type
    },
    {
        "template_w_composite_prop_invalid_assignment",
        Error_template_w_composite_prop_invalid_assignment
    },
    {
        "template_redeclare_prop_as_const",
        Error_template_redeclare_prop_as_const
    },
    {
        "template_redeclare_prop_as_prop",
        Error_template_redeclare_prop_as_prop
    },
    {
        "template_redeclare_const_as_const",
        Error_template_redeclare_const_as_const
    },
    {
        "template_w_invalid_var_in_expr",
        Error_template_w_invalid_var_in_expr
    },
    {
        "run_template_after_error",
        Error_run_template_after_error
    },
    {
        "update_template_after_error",
        Error_update_template_after_error
    },
    {
        "template_in_template",
        Error_template_in_template
    },
    {
        "unterminated_binary",
        Error_unterminated_binary
    },
    {
        "tag_in_with_scope",
        Error_tag_in_with_scope
    },
    {
        "tag_in_with_scope_2",
        Error_tag_in_with_scope_2
    },
    {
        "pair_tag_in_with_scope_2",
        Error_pair_tag_in_with_scope_2
    },
    {
        "component_in_with_scope",
        Error_component_in_with_scope
    },
    {
        "component_in_with_scope_2",
        Error_component_in_with_scope_2
    },
    {
        "component_in_with_scope_3",
        Error_component_in_with_scope_3
    },
    {
        "component_in_with_scope_4",
        Error_component_in_with_scope_4
    },
    {
        "component_in_with_scope_5",
        Error_component_in_with_scope_5
    },
    {
        "component_in_with_scope_nested",
        Error_component_in_with_scope_nested
    },
    {
        "component_in_with_scope_after_entity",
        Error_component_in_with_scope_after_entity
    },
    {
        "component_in_with_in_template",
        Error_component_in_with_in_template
    },
    {
        "reload_script_w_component_w_error",
        Error_reload_script_w_component_w_error
    },
    {
        "reload_script_w_component_w_error_again",
        Error_reload_script_w_component_w_error_again
    },
    {
        "initializer_w_int_to_struct",
        Error_initializer_w_int_to_struct
    },
    {
        "script_initializer_w_int_to_struct",
        Error_script_initializer_w_int_to_struct
    },
    {
        "capture_error",
        Error_capture_error
    },
    {
        "invalid_hex_number_prefix",
        Error_invalid_hex_number_prefix
    },
    {
        "invalid_binary_number_prefix",
        Error_invalid_binary_number_prefix
    },
    {
        "unterminated_multiline_string_capture_error",
        Error_unterminated_multiline_string_capture_error
    },
    {
        "invalid_char_literal_two_chars",
        Error_invalid_char_literal_two_chars
    },
    {
        "const_w_old_typed_syntax",
        Error_const_w_old_typed_syntax
    },
    {
        "struct_member_negative_count",
        Error_struct_member_negative_count
    },
    {
        "struct_member_huge_count",
        Error_struct_member_huge_count
    },
    {
        "struct_member_wo_name",
        Error_struct_member_wo_name
    },
    {
        "enum_constant_w_invalid_expr",
        Error_enum_constant_w_invalid_expr
    },
    {
        "const_w_old_untyped_syntax",
        Error_const_w_old_untyped_syntax
    },
    {
        "assign_component_to_entity_syntax",
        Error_assign_component_to_entity_syntax
    },
    {
        "typed_const_w_await",
        Error_typed_const_w_await
    },
    {
        "match_operator_without_equals_capture_error",
        Error_match_operator_without_equals_capture_error
    },
    {
        "eval_root_var_component_capture_error",
        Error_eval_root_var_component_capture_error
    },
    {
        "string_tag_with_gt_capture_error",
        Error_string_tag_with_gt_capture_error
    },
    {
        "unresolved_component_error_w_script_run",
        Error_unresolved_component_error_w_script_run
    },
    {
        "unresolved_component_error_w_script_init",
        Error_unresolved_component_error_w_script_init
    },
    {
        "unresolved_component_error_w_script_init_existing",
        Error_unresolved_component_error_w_script_init_existing
    },
    {
        "unresolved_component_error_w_script_eval",
        Error_unresolved_component_error_w_script_eval
    },
    {
        "unresolved_component_error_w_script_eval_multiple_times",
        Error_unresolved_component_error_w_script_eval_multiple_times
    },
    {
        "annotation_without_newline",
        Error_annotation_without_newline
    },
    {
        "annotation_at_end_of_script",
        Error_annotation_at_end_of_script
    },
    {
        "annotation_without_entity",
        Error_annotation_without_entity
    },
    {
        "annotation_to_unresolved_identifier",
        Error_annotation_to_unresolved_identifier
    },
    {
        "annotation_to_unresolved_identifier_managed_parse_twice",
        Error_annotation_to_unresolved_identifier_managed_parse_twice
    },
    {
        "annotation_to_unresolved_identifier_managed_parse_twice_2",
        Error_annotation_to_unresolved_identifier_managed_parse_twice_2
    },
    {
        "annotation_to_tag",
        Error_annotation_to_tag
    },
    {
        "parse_error_logged",
        Error_parse_error_logged
    },
    {
        "eval_error_logged",
        Error_eval_error_logged
    },
    {
        "on_set_error_logged",
        Error_on_set_error_logged
    },
    {
        "template_unresolved_var_in_entity_name",
        Error_template_unresolved_var_in_entity_name
    },
    {
        "parse_error_line_column",
        Error_parse_error_line_column
    },
    {
        "parse_error_first_line_column",
        Error_parse_error_first_line_column
    },
    {
        "eval_error_line_column",
        Error_eval_error_line_column
    },
    {
        "eval_error_line_column_after_blank_lines",
        Error_eval_error_line_column_after_blank_lines
    },
    {
        "eval_error_line_column_after_multiline_string",
        Error_eval_error_line_column_after_multiline_string
    },
    {
        "interpolated_expr_error_line_column",
        Error_interpolated_expr_error_line_column
    },
    {
        "interpolated_var_error_line_column",
        Error_interpolated_var_error_line_column
    },
    {
        "interpolated_parse_error_line_column",
        Error_interpolated_parse_error_line_column
    },
    {
        "template_eval_error_line_column",
        Error_template_eval_error_line_column
    },
    {
        "expr_error_line_column",
        Error_expr_error_line_column
    },
    {
        "division_by_zero_error_line",
        Error_division_by_zero_error_line
    },
    {
        "division_by_zero_error_in_template_from_other_script",
        Error_division_by_zero_error_in_template_from_other_script
    },
    {
        "division_by_zero_error_in_nested_include",
        Error_division_by_zero_error_in_nested_include
    },
    {
        "const_redeclaration_error_line",
        Error_const_redeclaration_error_line
    },
    {
        "function_unresolved_const_type_error_line",
        Error_function_unresolved_const_type_error_line
    },
    {
        "function_duplicate_param_error_line",
        Error_function_duplicate_param_error_line
    },
    {
        "function_unresolved_param_type_error_line",
        Error_function_unresolved_param_type_error_line
    },
    {
        "function_unresolved_return_type_error_line",
        Error_function_unresolved_return_type_error_line
    },
    {
        "multiple_unresolved_refs",
        Error_multiple_unresolved_refs
    },
    {
        "multiple_unresolved_refs_w_unresolved_const_type",
        Error_multiple_unresolved_refs_w_unresolved_const_type
    },
    {
        "unresolved_component_ref",
        Error_unresolved_component_ref
    },
    {
        "no_unresolved_component_ref_when_component_exists",
        Error_no_unresolved_component_ref_when_component_exists
    },
    {
        "multiple_unresolved_component_refs",
        Error_multiple_unresolved_component_refs
    },
    {
        "unresolved_component_ref_w_unresolved_component",
        Error_unresolved_component_ref_w_unresolved_component
    },
    {
        "unresolved_component_ref_w_unresolved_entity",
        Error_unresolved_component_ref_w_unresolved_entity
    },
    {
        "unresolved_component_ref_w_unresolved_entity_and_component",
        Error_unresolved_component_ref_w_unresolved_entity_and_component
    },
    {
        "no_error_line_column",
        Error_no_error_line_column
    },
    {
        "script_parse_line_column",
        Error_script_parse_line_column
    },
    {
        "script_eval_line_column",
        Error_script_eval_line_column
    },
    {
        "using_in_scope",
        Error_using_in_scope
    },
    {
        "using_after_other_stmt",
        Error_using_after_other_stmt
    },
    {
        "using_script_defined_entity",
        Error_using_script_defined_entity
    },
    {
        "using_wildcard_script_defined_entity",
        Error_using_wildcard_script_defined_entity
    },
    {
        "module_after_other_stmt",
        Error_module_after_other_stmt
    },
    {
        "module_in_scope",
        Error_module_in_scope
    },
    {
        "module_after_using",
        Error_module_after_using
    },
    {
        "include_after_using",
        Error_include_after_using
    },
    {
        "include_after_other_stmt",
        Error_include_after_other_stmt
    },
    {
        "using_unresolved_path",
        Error_using_unresolved_path
    },
    {
        "entity_path_w_scope",
        Error_entity_path_w_scope
    },
    {
        "entity_path_w_kind_w_scope",
        Error_entity_path_w_kind_w_scope
    },
    {
        "entity_path_w_scope_on_newline",
        Error_entity_path_w_scope_on_newline
    },
    {
        "entity_path_w_inherit_w_scope",
        Error_entity_path_w_inherit_w_scope
    },
    {
        "entity_path_w_kind",
        Error_entity_path_w_kind
    },
    {
        "entity_path_w_inherit",
        Error_entity_path_w_inherit
    },
    {
        "entity_path_w_comma",
        Error_entity_path_w_comma
    },
    {
        "entity_path_after_comma",
        Error_entity_path_after_comma
    },
    {
        "entity_path_w_string_name",
        Error_entity_path_w_string_name
    },
    {
        "entity_comma_list",
        Error_entity_comma_list
    },
    {
        "entity_comma_list_in_scope",
        Error_entity_comma_list_in_scope
    },
    {
        "entity_comma_list_w_trailing_comma",
        Error_entity_comma_list_w_trailing_comma
    },
    {
        "oneof_pair_target_shadowed_by_script_entity",
        Error_oneof_pair_target_shadowed_by_script_entity
    },
    {
        "any_as_pair_first",
        Error_any_as_pair_first
    },
    {
        "any_as_pair_second",
        Error_any_as_pair_second
    },
    {
        "any_as_pair_first_from_template_prop",
        Error_any_as_pair_first_from_template_prop
    },
    {
        "any_as_tag_from_template_prop",
        Error_any_as_tag_from_template_prop
    },
    {
        "any_as_with_tag_from_template_prop",
        Error_any_as_with_tag_from_template_prop
    },
    {
        "any_from_interpolated_pair_first",
        Error_any_from_interpolated_pair_first
    },
    {
        "zero_entity_var_as_pair_second",
        Error_zero_entity_var_as_pair_second
    },
    {
        "zero_entity_var_as_pair_first_from_template_prop",
        Error_zero_entity_var_as_pair_first_from_template_prop
    },
    {
        "zero_entity_var_as_with_tag_from_template_prop",
        Error_zero_entity_var_as_with_tag_from_template_prop
    },
    {
        "unresolved_interpolated_pair_first",
        Error_unresolved_interpolated_pair_first
    },
    {
        "any_from_interpolated_pair_component",
        Error_any_from_interpolated_pair_component
    },
    {
        "runtime_any_as_with_tag_from_template_prop",
        Error_runtime_any_as_with_tag_from_template_prop
    },
    {
        "runtime_any_as_with_component_from_template_prop",
        Error_runtime_any_as_with_component_from_template_prop
    },
    {
        "runtime_any_as_pair_scope_target",
        Error_runtime_any_as_pair_scope_target
    },
    {
        "has_question_space_bracket",
        Error_has_question_space_bracket
    },
    {
        "has_unresolved_component",
        Error_has_unresolved_component
    },
    {
        "has_unresolved_pair_first",
        Error_has_unresolved_pair_first
    },
    {
        "has_unresolved_pair_second",
        Error_has_unresolved_pair_second
    },
    {
        "has_on_non_entity_type",
        Error_has_on_non_entity_type
    },
    {
        "has_unterminated",
        Error_has_unterminated
    },
    {
        "has_pair_missing_paren_close",
        Error_has_pair_missing_paren_close
    },
    {
        "has_pair_missing_second",
        Error_has_pair_missing_second
    },
    {
        "script_update_failure_is_reported",
        Error_script_update_failure_is_reported
    },
    {
        "script_init_eval_error_sets_error",
        Error_script_init_eval_error_sets_error
    },
    {
        "script_init_parse_error_sets_error",
        Error_script_init_parse_error_sets_error
    },
    {
        "script_init_from_missing_file_returns_0",
        Error_script_init_from_missing_file_returns_0
    },
    {
        "script_update_clears_error",
        Error_script_update_clears_error
    },
    {
        "script_init_success_has_no_error",
        Error_script_init_success_has_no_error
    },
    {
        "script_declares_entity_named_after_script",
        Error_script_declares_entity_named_after_script
    },
    {
        "if_component_presence_check_on_non_singleton",
        Error_if_component_presence_check_on_non_singleton
    },
    {
        "this_at_plain_scope_kills_file",
        Error_this_at_plain_scope_kills_file
    },
    {
        "doc_detail_not_readable_from_script",
        Error_doc_detail_not_readable_from_script
    },
    {
        "script_declares_entity_named_after_script_w_child",
        Error_script_declares_entity_named_after_script_w_child
    },
    {
        "component_ref_via_var_entity_zero",
        Error_component_ref_via_var_entity_zero
    },
    {
        "component_ref_via_var_entity_deleted",
        Error_component_ref_via_var_entity_deleted
    },
    {
        "failing_script_does_not_delete_shared_module",
        Error_failing_script_does_not_delete_shared_module
    },
    {
        "failing_script_update_does_not_delete_shared_module",
        Error_failing_script_update_does_not_delete_shared_module
    },
    {
        "deleted_script_does_not_delete_shared_module",
        Error_deleted_script_does_not_delete_shared_module
    },
    {
        "failing_script_does_not_delete_shared_scope",
        Error_failing_script_does_not_delete_shared_scope
    },
    {
        "parse_error_in_large_script_reports_position",
        Error_parse_error_in_large_script_reports_position
    },
    {
        "function_w_too_many_params",
        Error_function_w_too_many_params
    },
    {
        "struct_member_count_size_overflow",
        Error_struct_member_count_size_overflow
    },
    {
        "member_of_tag_component_in_function",
        Error_member_of_tag_component_in_function
    },
    {
        "collection_literal_for_struct_type_reports_type_name",
        Error_collection_literal_for_struct_type_reports_type_name
    },
    {
        "template_instantiated_on_own_entity_as_kind",
        Error_template_instantiated_on_own_entity_as_kind
    },
    {
        "template_instantiated_on_own_entity_as_bare_kind",
        Error_template_instantiated_on_own_entity_as_bare_kind
    },
    {
        "unary_not_on_struct_value",
        Error_unary_not_on_struct_value
    },
    {
        "binary_left_operand_struct_vs_entity",
        Error_binary_left_operand_struct_vs_entity
    },
    {
        "binary_right_operand_struct_vs_entity",
        Error_binary_right_operand_struct_vs_entity
    },
    {
        "collection_literal_enum_element_vs_entity",
        Error_collection_literal_enum_element_vs_entity
    },
    {
        "function_argument_struct_value",
        Error_function_argument_struct_value
    },
    {
        "match_case_enum_vs_entity",
        Error_match_case_enum_vs_entity
    },
    {
        "match_case_value_struct_vs_entity",
        Error_match_case_value_struct_vs_entity
    },
    {
        "range_from_struct_value",
        Error_range_from_struct_value
    },
    {
        "range_to_struct_value",
        Error_range_to_struct_value
    },
    {
        "component_member_on_missing_entity",
        Error_component_member_on_missing_entity
    },
    {
        "component_on_missing_entity",
        Error_component_on_missing_entity
    },
    {
        "component_member_on_entity_without_component",
        Error_component_member_on_entity_without_component
    },
    {
        "component_member_on_var_w_missing_entity",
        Error_component_member_on_var_w_missing_entity
    },
    {
        "component_member_on_missing_entity_in_template",
        Error_component_member_on_missing_entity_in_template
    },
    {
        "typed_var_expected_newline_message",
        Error_typed_var_expected_newline_message
    },
    {
        "missing_comma_between_named_members",
        Error_missing_comma_between_named_members
    },
    {
        "missing_comma_between_positional_members",
        Error_missing_comma_between_positional_members
    },
    {
        "missing_comma_between_entity_members",
        Error_missing_comma_between_entity_members
    },
    {
        "missing_comma_in_typed_var",
        Error_missing_comma_in_typed_var
    },
    {
        "missing_comma_in_typed_var_wo_braces",
        Error_missing_comma_in_typed_var_wo_braces
    },
    {
        "missing_comma_after_typed_scalar_var",
        Error_missing_comma_after_typed_scalar_var
    },
    {
        "missing_comma_in_vector",
        Error_missing_comma_in_vector
    },
    {
        "missing_comma_in_template_args",
        Error_missing_comma_in_template_args
    },
    {
        "missing_comma_in_struct_definition",
        Error_missing_comma_in_struct_definition
    },
    {
        "missing_comma_in_enum_definition",
        Error_missing_comma_in_enum_definition
    },
    {
        "unterminated_string_after_if_reported_once",
        Error_unterminated_string_after_if_reported_once
    },
    {
        "nested_index_exceeds_max_depth",
        Error_nested_index_exceeds_max_depth
    },
    {
        "match_missing_scope_open_no_leak",
        Error_match_missing_scope_open_no_leak
    },
    {
        "new_non_entity_stmt_no_leak",
        Error_new_non_entity_stmt_no_leak
    },
    {
        "new_in_component_value_error_column",
        Error_new_in_component_value_error_column
    },
    {
        "nested_script_error_line",
        Error_nested_script_error_line
    },
    {
        "nested_script_error_line_w_using",
        Error_nested_script_error_line_w_using
    },
    {
        "nested_script_eval_error_line",
        Error_nested_script_eval_error_line
    },
    {
        "unsigned_literal_out_of_range",
        Error_unsigned_literal_out_of_range
    },
    {
        "signed_literal_out_of_range",
        Error_signed_literal_out_of_range
    },
    {
        "unary_minus_string",
        Error_unary_minus_string
    },
    {
        "prop_any_template_non_template_value",
        Error_prop_any_template_non_template_value
    },
    {
        "number_literal_w_suffix",
        Error_number_literal_w_suffix
    },
    {
        "pair_scope_unresolved_first",
        Error_pair_scope_unresolved_first
    },
    {
        "pair_scope_unresolved_second",
        Error_pair_scope_unresolved_second
    },
    {
        "compare_vector_types",
        Error_compare_vector_types
    },
    {
        "divide_strings",
        Error_divide_strings
    },
    {
        "invalid_char_escape",
        Error_invalid_char_escape
    },
    {
        "call_literal",
        Error_call_literal
    },
    {
        "fn_body_scope_too_deep",
        Error_fn_body_scope_too_deep
    },
    {
        "nested_script_too_deep",
        Error_nested_script_too_deep
    },
    {
        "expr_freed_on_parse_error",
        Error_expr_freed_on_parse_error
    },
    {
        "nested_script_w_escaped_using",
        Error_nested_script_w_escaped_using
    },
    {
        "script_init_w_wildcard_entity",
        Error_script_init_w_wildcard_entity
    },
    {
        "script_init_w_any_entity",
        Error_script_init_w_any_entity
    },
    {
        "entity_name_entity_var",
        Error_entity_name_entity_var
    },
    {
        "entity_name_string_var",
        Error_entity_name_string_var
    },
    {
        "entity_name_var_w_kind",
        Error_entity_name_var_w_kind
    },
    {
        "entity_name_var_w_base",
        Error_entity_name_var_w_base
    },
    {
        "set_script_component",
        Error_set_script_component
    },
    {
        "parse_error_on_other_thread_not_captured",
        Error_parse_error_on_other_thread_not_captured
    },
    {
        "interpolated_string_w_script_expr",
        Error_interpolated_string_w_script_expr
    },
    {
        "serialize_ast_initializer_var_not_member",
        Error_serialize_ast_initializer_var_not_member
    }
};

bake_test_case Format_testcases[] = {
    {
        "precision_f32_literal",
        Format_precision_f32_literal
    },
    {
        "precision_f32_variable",
        Format_precision_f32_variable
    },
    {
        "precision_f32_expression",
        Format_precision_f32_expression
    },
    {
        "precision_f64_literal",
        Format_precision_f64_literal
    },
    {
        "precision_f64_variable",
        Format_precision_f64_variable
    },
    {
        "precision_f64_expression",
        Format_precision_f64_expression
    },
    {
        "min_width_f32_literal",
        Format_min_width_f32_literal
    },
    {
        "min_width_f32_variable",
        Format_min_width_f32_variable
    },
    {
        "min_width_f32_expression",
        Format_min_width_f32_expression
    },
    {
        "min_width_f64_literal",
        Format_min_width_f64_literal
    },
    {
        "min_width_f64_variable",
        Format_min_width_f64_variable
    },
    {
        "min_width_f64_expression",
        Format_min_width_f64_expression
    },
    {
        "align_left_f32_literal",
        Format_align_left_f32_literal
    },
    {
        "align_left_f32_variable",
        Format_align_left_f32_variable
    },
    {
        "align_left_f32_expression",
        Format_align_left_f32_expression
    },
    {
        "align_left_f64_literal",
        Format_align_left_f64_literal
    },
    {
        "align_left_f64_variable",
        Format_align_left_f64_variable
    },
    {
        "align_left_f64_expression",
        Format_align_left_f64_expression
    },
    {
        "align_center_f32_literal",
        Format_align_center_f32_literal
    },
    {
        "align_center_f32_variable",
        Format_align_center_f32_variable
    },
    {
        "align_center_f32_expression",
        Format_align_center_f32_expression
    },
    {
        "align_center_f64_literal",
        Format_align_center_f64_literal
    },
    {
        "align_center_f64_variable",
        Format_align_center_f64_variable
    },
    {
        "align_center_f64_expression",
        Format_align_center_f64_expression
    },
    {
        "align_right_f32_literal",
        Format_align_right_f32_literal
    },
    {
        "align_right_f32_variable",
        Format_align_right_f32_variable
    },
    {
        "align_right_f32_expression",
        Format_align_right_f32_expression
    },
    {
        "align_right_f64_literal",
        Format_align_right_f64_literal
    },
    {
        "align_right_f64_variable",
        Format_align_right_f64_variable
    },
    {
        "align_right_f64_expression",
        Format_align_right_f64_expression
    },
    {
        "fill_left_f32_literal",
        Format_fill_left_f32_literal
    },
    {
        "fill_left_f32_variable",
        Format_fill_left_f32_variable
    },
    {
        "fill_left_f32_expression",
        Format_fill_left_f32_expression
    },
    {
        "fill_left_f64_literal",
        Format_fill_left_f64_literal
    },
    {
        "fill_left_f64_variable",
        Format_fill_left_f64_variable
    },
    {
        "fill_left_f64_expression",
        Format_fill_left_f64_expression
    },
    {
        "fill_center_f32_literal",
        Format_fill_center_f32_literal
    },
    {
        "fill_center_f32_variable",
        Format_fill_center_f32_variable
    },
    {
        "fill_center_f32_expression",
        Format_fill_center_f32_expression
    },
    {
        "fill_center_f64_literal",
        Format_fill_center_f64_literal
    },
    {
        "fill_center_f64_variable",
        Format_fill_center_f64_variable
    },
    {
        "fill_center_f64_expression",
        Format_fill_center_f64_expression
    },
    {
        "fill_right_f32_literal",
        Format_fill_right_f32_literal
    },
    {
        "fill_right_f32_variable",
        Format_fill_right_f32_variable
    },
    {
        "fill_right_f32_expression",
        Format_fill_right_f32_expression
    },
    {
        "fill_right_f64_literal",
        Format_fill_right_f64_literal
    },
    {
        "fill_right_f64_variable",
        Format_fill_right_f64_variable
    },
    {
        "fill_right_f64_expression",
        Format_fill_right_f64_expression
    },
    {
        "leading_zeros_f32_literal",
        Format_leading_zeros_f32_literal
    },
    {
        "leading_zeros_f32_variable",
        Format_leading_zeros_f32_variable
    },
    {
        "leading_zeros_f32_expression",
        Format_leading_zeros_f32_expression
    },
    {
        "leading_zeros_f64_literal",
        Format_leading_zeros_f64_literal
    },
    {
        "leading_zeros_f64_variable",
        Format_leading_zeros_f64_variable
    },
    {
        "leading_zeros_f64_expression",
        Format_leading_zeros_f64_expression
    },
    {
        "always_sign_f32_literal",
        Format_always_sign_f32_literal
    },
    {
        "always_sign_f32_variable",
        Format_always_sign_f32_variable
    },
    {
        "always_sign_f32_expression",
        Format_always_sign_f32_expression
    },
    {
        "always_sign_f64_literal",
        Format_always_sign_f64_literal
    },
    {
        "always_sign_f64_variable",
        Format_always_sign_f64_variable
    },
    {
        "always_sign_f64_expression",
        Format_always_sign_f64_expression
    },
    {
        "scientific_lower_f32_literal",
        Format_scientific_lower_f32_literal
    },
    {
        "scientific_lower_f32_variable",
        Format_scientific_lower_f32_variable
    },
    {
        "scientific_lower_f32_expression",
        Format_scientific_lower_f32_expression
    },
    {
        "scientific_lower_f64_literal",
        Format_scientific_lower_f64_literal
    },
    {
        "scientific_lower_f64_variable",
        Format_scientific_lower_f64_variable
    },
    {
        "scientific_lower_f64_expression",
        Format_scientific_lower_f64_expression
    },
    {
        "scientific_upper_f32_literal",
        Format_scientific_upper_f32_literal
    },
    {
        "scientific_upper_f32_variable",
        Format_scientific_upper_f32_variable
    },
    {
        "scientific_upper_f32_expression",
        Format_scientific_upper_f32_expression
    },
    {
        "scientific_upper_f64_literal",
        Format_scientific_upper_f64_literal
    },
    {
        "scientific_upper_f64_variable",
        Format_scientific_upper_f64_variable
    },
    {
        "scientific_upper_f64_expression",
        Format_scientific_upper_f64_expression
    },
    {
        "literal_value_precision",
        Format_literal_value_precision
    },
    {
        "literal_value_min_width",
        Format_literal_value_min_width
    },
    {
        "literal_value_align_left",
        Format_literal_value_align_left
    },
    {
        "literal_value_align_center",
        Format_literal_value_align_center
    },
    {
        "literal_value_align_right",
        Format_literal_value_align_right
    },
    {
        "literal_value_fill_left",
        Format_literal_value_fill_left
    },
    {
        "literal_value_fill_center",
        Format_literal_value_fill_center
    },
    {
        "literal_value_fill_right",
        Format_literal_value_fill_right
    },
    {
        "literal_value_leading_zeros",
        Format_literal_value_leading_zeros
    },
    {
        "literal_value_always_sign",
        Format_literal_value_always_sign
    },
    {
        "literal_value_scientific_lower",
        Format_literal_value_scientific_lower
    },
    {
        "literal_value_scientific_upper",
        Format_literal_value_scientific_upper
    },
    {
        "literal_value_combined_width_precision",
        Format_literal_value_combined_width_precision
    },
    {
        "fold_literal",
        Format_fold_literal
    },
    {
        "fold_const_expression",
        Format_fold_const_expression
    },
    {
        "dont_fold_dynamic_expression",
        Format_dont_fold_dynamic_expression
    },
    {
        "reproducer_precision_variable_ending_in_e",
        Format_reproducer_precision_variable_ending_in_e
    },
    {
        "reproducer_width_variable_named_e",
        Format_reproducer_width_variable_named_e
    },
    {
        "boundary_precision_zero_f32_literal",
        Format_boundary_precision_zero_f32_literal
    },
    {
        "boundary_precision_zero_f32_variable",
        Format_boundary_precision_zero_f32_variable
    },
    {
        "boundary_precision_zero_f32_expression",
        Format_boundary_precision_zero_f32_expression
    },
    {
        "boundary_precision_zero_f64_literal",
        Format_boundary_precision_zero_f64_literal
    },
    {
        "boundary_precision_zero_f64_variable",
        Format_boundary_precision_zero_f64_variable
    },
    {
        "boundary_precision_zero_f64_expression",
        Format_boundary_precision_zero_f64_expression
    },
    {
        "boundary_precision_negative_f32_literal",
        Format_boundary_precision_negative_f32_literal
    },
    {
        "boundary_precision_negative_f32_variable",
        Format_boundary_precision_negative_f32_variable
    },
    {
        "boundary_precision_negative_f32_expression",
        Format_boundary_precision_negative_f32_expression
    },
    {
        "boundary_precision_negative_f64_literal",
        Format_boundary_precision_negative_f64_literal
    },
    {
        "boundary_precision_negative_f64_variable",
        Format_boundary_precision_negative_f64_variable
    },
    {
        "boundary_precision_negative_f64_expression",
        Format_boundary_precision_negative_f64_expression
    },
    {
        "boundary_precision_large_f32_literal",
        Format_boundary_precision_large_f32_literal
    },
    {
        "boundary_precision_large_f32_variable",
        Format_boundary_precision_large_f32_variable
    },
    {
        "boundary_precision_large_f32_expression",
        Format_boundary_precision_large_f32_expression
    },
    {
        "boundary_precision_large_f64_literal",
        Format_boundary_precision_large_f64_literal
    },
    {
        "boundary_precision_large_f64_variable",
        Format_boundary_precision_large_f64_variable
    },
    {
        "boundary_precision_large_f64_expression",
        Format_boundary_precision_large_f64_expression
    },
    {
        "boundary_width_zero_f32_literal",
        Format_boundary_width_zero_f32_literal
    },
    {
        "boundary_width_zero_f32_variable",
        Format_boundary_width_zero_f32_variable
    },
    {
        "boundary_width_zero_f32_expression",
        Format_boundary_width_zero_f32_expression
    },
    {
        "boundary_width_zero_f64_literal",
        Format_boundary_width_zero_f64_literal
    },
    {
        "boundary_width_zero_f64_variable",
        Format_boundary_width_zero_f64_variable
    },
    {
        "boundary_width_zero_f64_expression",
        Format_boundary_width_zero_f64_expression
    },
    {
        "boundary_width_negative_f32_literal",
        Format_boundary_width_negative_f32_literal
    },
    {
        "boundary_width_negative_f32_variable",
        Format_boundary_width_negative_f32_variable
    },
    {
        "boundary_width_negative_f32_expression",
        Format_boundary_width_negative_f32_expression
    },
    {
        "boundary_width_negative_f64_literal",
        Format_boundary_width_negative_f64_literal
    },
    {
        "boundary_width_negative_f64_variable",
        Format_boundary_width_negative_f64_variable
    },
    {
        "boundary_width_negative_f64_expression",
        Format_boundary_width_negative_f64_expression
    },
    {
        "boundary_width_large_f32_literal",
        Format_boundary_width_large_f32_literal
    },
    {
        "boundary_width_large_f32_variable",
        Format_boundary_width_large_f32_variable
    },
    {
        "boundary_width_large_f32_expression",
        Format_boundary_width_large_f32_expression
    },
    {
        "boundary_width_large_f64_literal",
        Format_boundary_width_large_f64_literal
    },
    {
        "boundary_width_large_f64_variable",
        Format_boundary_width_large_f64_variable
    },
    {
        "boundary_width_large_f64_expression",
        Format_boundary_width_large_f64_expression
    },
    {
        "boundary_precision_zero_literal_value",
        Format_boundary_precision_zero_literal_value
    },
    {
        "boundary_precision_negative_literal_value",
        Format_boundary_precision_negative_literal_value
    },
    {
        "boundary_precision_large_literal_value",
        Format_boundary_precision_large_literal_value
    },
    {
        "boundary_width_zero_literal_value",
        Format_boundary_width_zero_literal_value
    },
    {
        "boundary_width_negative_literal_value",
        Format_boundary_width_negative_literal_value
    },
    {
        "boundary_width_large_literal_value",
        Format_boundary_width_large_literal_value
    },
    {
        "boundary_precision_max_literal_value",
        Format_boundary_precision_max_literal_value
    },
    {
        "boundary_width_max_literal_value",
        Format_boundary_width_max_literal_value
    },
    {
        "component_member_expression_value_precision",
        Format_component_member_expression_value_precision
    },
    {
        "component_member_ratio_value_precision",
        Format_component_member_ratio_value_precision
    },
    {
        "leading_zeros_i32_variable",
        Format_leading_zeros_i32_variable
    },
    {
        "min_width_i32_variable",
        Format_min_width_i32_variable
    },
    {
        "min_width_i64_variable",
        Format_min_width_i64_variable
    },
    {
        "min_width_u32_variable",
        Format_min_width_u32_variable
    },
    {
        "align_left_string_variable",
        Format_align_left_string_variable
    },
    {
        "align_left_string_member",
        Format_align_left_string_member
    },
    {
        "min_width_i32_component_member",
        Format_min_width_i32_component_member
    },
    {
        "precision_i32_variable_fails",
        Format_precision_i32_variable_fails
    },
    {
        "scientific_i32_variable_fails",
        Format_scientific_i32_variable_fails
    },
    {
        "always_sign_i32_variable",
        Format_always_sign_i32_variable
    },
    {
        "min_width_bool_variable",
        Format_min_width_bool_variable
    },
    {
        "min_width_char_variable",
        Format_min_width_char_variable
    }
};

bake_test_case Expr_testcases[] = {
    {
        "count_w_arguments",
        Expr_count_w_arguments
    },
    {
        "count_non_collection",
        Expr_count_non_collection
    },
    {
        "count_array",
        Expr_count_array
    },
    {
        "count_inline_array",
        Expr_count_inline_array
    },
    {
        "count_vector_empty",
        Expr_count_vector_empty
    },
    {
        "count_vector",
        Expr_count_vector
    },
    {
        "count_collection_literal",
        Expr_count_collection_literal
    },
    {
        "count_map_empty",
        Expr_count_map_empty
    },
    {
        "count_map",
        Expr_count_map
    },
    {
        "add_2_int_literals",
        Expr_add_2_int_literals
    },
    {
        "add_2_int_literals_twice",
        Expr_add_2_int_literals_twice
    },
    {
        "sub_2_int_literals",
        Expr_sub_2_int_literals
    },
    {
        "mul_2_int_literals",
        Expr_mul_2_int_literals
    },
    {
        "div_2_int_literals",
        Expr_div_2_int_literals
    },
    {
        "add_3_int_literals",
        Expr_add_3_int_literals
    },
    {
        "add_3_int_literals_dec_hex_bin",
        Expr_add_3_int_literals_dec_hex_bin
    },
    {
        "add_3_int_literals_twice",
        Expr_add_3_int_literals_twice
    },
    {
        "sub_3_int_literals",
        Expr_sub_3_int_literals
    },
    {
        "mul_3_int_literals",
        Expr_mul_3_int_literals
    },
    {
        "div_3_int_literals",
        Expr_div_3_int_literals
    },
    {
        "mod_2_int_literals",
        Expr_mod_2_int_literals
    },
    {
        "mod_2_flt_literals",
        Expr_mod_2_flt_literals
    },
    {
        "mod_flt_by_int_literal",
        Expr_mod_flt_by_int_literal
    },
    {
        "mod_int_by_flt_literal",
        Expr_mod_int_by_flt_literal
    },
    {
        "mod_negative_flt",
        Expr_mod_negative_flt
    },
    {
        "mod_f32_var",
        Expr_mod_f32_var
    },
    {
        "mod_flt_by_0_var",
        Expr_mod_flt_by_0_var
    },
    {
        "mod_flt_component_member",
        Expr_mod_flt_component_member
    },
    {
        "add_no_space",
        Expr_add_no_space
    },
    {
        "sub_no_space",
        Expr_sub_no_space
    },
    {
        "div_no_space",
        Expr_div_no_space
    },
    {
        "mul_no_space",
        Expr_mul_no_space
    },
    {
        "add_no_space_var",
        Expr_add_no_space_var
    },
    {
        "sub_no_space_var",
        Expr_sub_no_space_var
    },
    {
        "div_no_space_var",
        Expr_div_no_space_var
    },
    {
        "mul_no_space_var",
        Expr_mul_no_space_var
    },
    {
        "add_no_space_var_reverse",
        Expr_add_no_space_var_reverse
    },
    {
        "sub_no_space_var_reverse",
        Expr_sub_no_space_var_reverse
    },
    {
        "sub_space_before_operator",
        Expr_sub_space_before_operator
    },
    {
        "sub_space_before_operator_var",
        Expr_sub_space_before_operator_var
    },
    {
        "div_no_space_var_reverse",
        Expr_div_no_space_var_reverse
    },
    {
        "mul_no_space_var_reverse",
        Expr_mul_no_space_var_reverse
    },
    {
        "div_by_0",
        Expr_div_by_0
    },
    {
        "div_by_0_var",
        Expr_div_by_0_var
    },
    {
        "mod_by_0",
        Expr_mod_by_0
    },
    {
        "mod_by_0_var",
        Expr_mod_by_0_var
    },
    {
        "int_to_bool",
        Expr_int_to_bool
    },
    {
        "bool_to_int",
        Expr_bool_to_int
    },
    {
        "bool_to_uint",
        Expr_bool_to_uint
    },
    {
        "bool_to_entity",
        Expr_bool_to_entity
    },
    {
        "float_to_entity",
        Expr_float_to_entity
    },
    {
        "char",
        Expr_char
    },
    {
        "char_to_int",
        Expr_char_to_int
    },
    {
        "add_mul_3_int_literals",
        Expr_add_mul_3_int_literals
    },
    {
        "sub_mul_3_int_literals",
        Expr_sub_mul_3_int_literals
    },
    {
        "div_mul_3_int_literals",
        Expr_div_mul_3_int_literals
    },
    {
        "add_div_3_int_literals",
        Expr_add_div_3_int_literals
    },
    {
        "sub_div_3_int_literals",
        Expr_sub_div_3_int_literals
    },
    {
        "mul_div_3_int_literals",
        Expr_mul_div_3_int_literals
    },
    {
        "mul_add_mul_add_int_literals",
        Expr_mul_add_mul_add_int_literals
    },
    {
        "mul_sub_mul_sub_int_literals",
        Expr_mul_sub_mul_sub_int_literals
    },
    {
        "mul_div_mul_div_int_literals",
        Expr_mul_div_mul_div_int_literals
    },
    {
        "div_add_div_add_int_literals",
        Expr_div_add_div_add_int_literals
    },
    {
        "div_sub_div_sub_int_literals",
        Expr_div_sub_div_sub_int_literals
    },
    {
        "div_sub_div_mul_int_literals",
        Expr_div_sub_div_mul_int_literals
    },
    {
        "div_mul_div_mul_int_literals",
        Expr_div_mul_div_mul_int_literals
    },
    {
        "add_2_flt_literals",
        Expr_add_2_flt_literals
    },
    {
        "sub_2_flt_literals",
        Expr_sub_2_flt_literals
    },
    {
        "mul_2_flt_literals",
        Expr_mul_2_flt_literals
    },
    {
        "div_2_flt_literals",
        Expr_div_2_flt_literals
    },
    {
        "add_2_int_neg_literals",
        Expr_add_2_int_neg_literals
    },
    {
        "sub_2_int_neg_literals",
        Expr_sub_2_int_neg_literals
    },
    {
        "mul_2_int_neg_literals",
        Expr_mul_2_int_neg_literals
    },
    {
        "div_2_int_neg_literals",
        Expr_div_2_int_neg_literals
    },
    {
        "mul_lparen_add_add_rparen_int_literals",
        Expr_mul_lparen_add_add_rparen_int_literals
    },
    {
        "mul_lparen_add_add_add_rparen_int_literals",
        Expr_mul_lparen_add_add_add_rparen_int_literals
    },
    {
        "mul_lparen_add_add_rparen_add_int_literals",
        Expr_mul_lparen_add_add_rparen_add_int_literals
    },
    {
        "lparen_add_add_rparen_mul_int_literals",
        Expr_lparen_add_add_rparen_mul_int_literals
    },
    {
        "lparen_add_add_add_rparen_mul_int_literals",
        Expr_lparen_add_add_add_rparen_mul_int_literals
    },
    {
        "double_paren_add_add",
        Expr_double_paren_add_add
    },
    {
        "double_paren_literal",
        Expr_double_paren_literal
    },
    {
        "lparen_add_add_rparen_mul_lparen_add_add_rparen",
        Expr_lparen_add_add_rparen_mul_lparen_add_add_rparen
    },
    {
        "float_result_add_2_int_literals",
        Expr_float_result_add_2_int_literals
    },
    {
        "struct_result_implicit_members",
        Expr_struct_result_implicit_members
    },
    {
        "struct_result_explicit_members",
        Expr_struct_result_explicit_members
    },
    {
        "struct_result_explicit_members_reverse",
        Expr_struct_result_explicit_members_reverse
    },
    {
        "struct_result_nested_implicit_members",
        Expr_struct_result_nested_implicit_members
    },
    {
        "struct_result_nested_explicit_members",
        Expr_struct_result_nested_explicit_members
    },
    {
        "struct_result_nested_explicit_members_reverse",
        Expr_struct_result_nested_explicit_members_reverse
    },
    {
        "struct_result_nested_explicit_dotmembers",
        Expr_struct_result_nested_explicit_dotmembers
    },
    {
        "struct_result_add_2_int_literals",
        Expr_struct_result_add_2_int_literals
    },
    {
        "struct_result_add_2_2_fields_int_literals",
        Expr_struct_result_add_2_2_fields_int_literals
    },
    {
        "struct_result_add_3_int_literals",
        Expr_struct_result_add_3_int_literals
    },
    {
        "struct_result_lparen_int_rparen",
        Expr_struct_result_lparen_int_rparen
    },
    {
        "add_to_var",
        Expr_add_to_var
    },
    {
        "add_var_to",
        Expr_add_var_to
    },
    {
        "var_member",
        Expr_var_member
    },
    {
        "var_member_member",
        Expr_var_member_member
    },
    {
        "var_member_w_dtor_member",
        Expr_var_member_w_dtor_member
    },
    {
        "var_element",
        Expr_var_element
    },
    {
        "var_element_out_of_range",
        Expr_var_element_out_of_range
    },
    {
        "element_on_non_collection",
        Expr_element_on_non_collection
    },
    {
        "var_element_w_var_index",
        Expr_var_element_w_var_index
    },
    {
        "var_element_w_i64_var_index",
        Expr_var_element_w_i64_var_index
    },
    {
        "var_member_element_w_var_member_index",
        Expr_var_member_element_w_var_member_index
    },
    {
        "var_vector_member_element_w_var_member_index",
        Expr_var_vector_member_element_w_var_member_index
    },
    {
        "var_element_element",
        Expr_var_element_element
    },
    {
        "var_member_element",
        Expr_var_member_element
    },
    {
        "var_member_element_inline",
        Expr_var_member_element_inline
    },
    {
        "var_element_member",
        Expr_var_element_member
    },
    {
        "var_element_map_i64_i32",
        Expr_var_element_map_i64_i32
    },
    {
        "var_element_map_entity_i32",
        Expr_var_element_map_entity_i32
    },
    {
        "var_element_map_enum_i32",
        Expr_var_element_map_enum_i32
    },
    {
        "var_element_map_bitmask_i32",
        Expr_var_element_map_bitmask_i32
    },
    {
        "var_element_map_expr_key",
        Expr_var_element_map_expr_key
    },
    {
        "var_element_map_struct",
        Expr_var_element_map_struct
    },
    {
        "var_element_map_struct_member",
        Expr_var_element_map_struct_member
    },
    {
        "var_element_map_missing_key",
        Expr_var_element_map_missing_key
    },
    {
        "bool_cond_and_bool",
        Expr_bool_cond_and_bool
    },
    {
        "bool_cond_or_bool",
        Expr_bool_cond_or_bool
    },
    {
        "int_cond_and_int",
        Expr_int_cond_and_int
    },
    {
        "int_cond_or_int",
        Expr_int_cond_or_int
    },
    {
        "bool_cond_and_int",
        Expr_bool_cond_and_int
    },
    {
        "int_cond_and_bool",
        Expr_int_cond_and_bool
    },
    {
        "bool_cond_or_int",
        Expr_bool_cond_or_int
    },
    {
        "int_cond_or_bool",
        Expr_int_cond_or_bool
    },
    {
        "cond_and_short_circuit",
        Expr_cond_and_short_circuit
    },
    {
        "cond_or_short_circuit",
        Expr_cond_or_short_circuit
    },
    {
        "cond_chained_short_circuit",
        Expr_cond_chained_short_circuit
    },
    {
        "cond_no_short_circuit_error",
        Expr_cond_no_short_circuit_error
    },
    {
        "cond_eq_bool",
        Expr_cond_eq_bool
    },
    {
        "cond_eq_int",
        Expr_cond_eq_int
    },
    {
        "cond_eq_enum",
        Expr_cond_eq_enum
    },
    {
        "cond_eq_enum_literal",
        Expr_cond_eq_enum_literal
    },
    {
        "cond_eq_string",
        Expr_cond_eq_string
    },
    {
        "cond_eq_entity",
        Expr_cond_eq_entity
    },
    {
        "cond_neq_bool",
        Expr_cond_neq_bool
    },
    {
        "cond_neq_int",
        Expr_cond_neq_int
    },
    {
        "cond_neq_enum",
        Expr_cond_neq_enum
    },
    {
        "cond_neq_enum_literal",
        Expr_cond_neq_enum_literal
    },
    {
        "cond_neq_string",
        Expr_cond_neq_string
    },
    {
        "cond_neq_entity",
        Expr_cond_neq_entity
    },
    {
        "cond_eq_bool_int",
        Expr_cond_eq_bool_int
    },
    {
        "cond_eq_int_flt",
        Expr_cond_eq_int_flt
    },
    {
        "cond_eq_flt",
        Expr_cond_eq_flt
    },
    {
        "cond_eq_cond_and",
        Expr_cond_eq_cond_and
    },
    {
        "cond_eq_cond_or",
        Expr_cond_eq_cond_or
    },
    {
        "cond_gt_bool",
        Expr_cond_gt_bool
    },
    {
        "cond_gt_int",
        Expr_cond_gt_int
    },
    {
        "cond_gt_flt",
        Expr_cond_gt_flt
    },
    {
        "cond_gt_enum",
        Expr_cond_gt_enum
    },
    {
        "cond_gt_enum_literal",
        Expr_cond_gt_enum_literal
    },
    {
        "cond_gteq_bool",
        Expr_cond_gteq_bool
    },
    {
        "cond_gteq_int",
        Expr_cond_gteq_int
    },
    {
        "cond_gteq_flt",
        Expr_cond_gteq_flt
    },
    {
        "cond_gteq_enum",
        Expr_cond_gteq_enum
    },
    {
        "cond_gteq_enum_literal",
        Expr_cond_gteq_enum_literal
    },
    {
        "cond_lt_bool",
        Expr_cond_lt_bool
    },
    {
        "cond_lt_int",
        Expr_cond_lt_int
    },
    {
        "cond_lt_flt",
        Expr_cond_lt_flt
    },
    {
        "cond_lt_enum",
        Expr_cond_lt_enum
    },
    {
        "cond_lt_enum_literal",
        Expr_cond_lt_enum_literal
    },
    {
        "cond_lteq_bool",
        Expr_cond_lteq_bool
    },
    {
        "cond_lteq_int",
        Expr_cond_lteq_int
    },
    {
        "cond_lteq_flt",
        Expr_cond_lteq_flt
    },
    {
        "cond_lteq_enum",
        Expr_cond_lteq_enum
    },
    {
        "cond_lteq_enum_literal",
        Expr_cond_lteq_enum_literal
    },
    {
        "cond_gt_entity",
        Expr_cond_gt_entity
    },
    {
        "cond_gt_string",
        Expr_cond_gt_string
    },
    {
        "cond_gt_large_uint_bool",
        Expr_cond_gt_large_uint_bool
    },
    {
        "min_lparen_int_rparen",
        Expr_min_lparen_int_rparen
    },
    {
        "min_lparen_int_add_int_rparen",
        Expr_min_lparen_int_add_int_rparen
    },
    {
        "min_number_hex",
        Expr_min_number_hex
    },
    {
        "min_number_bin",
        Expr_min_number_bin
    },
    {
        "number_hex_w_fraction",
        Expr_number_hex_w_fraction
    },
    {
        "number_bin_w_fraction",
        Expr_number_bin_w_fraction
    },
    {
        "min_var",
        Expr_min_var
    },
    {
        "min_lparen_int_rparen_to_i64",
        Expr_min_lparen_int_rparen_to_i64
    },
    {
        "min_lparen_int_rparen_to_i32",
        Expr_min_lparen_int_rparen_to_i32
    },
    {
        "min_var_add",
        Expr_min_var_add
    },
    {
        "min_var_sub",
        Expr_min_var_sub
    },
    {
        "min_var_mul",
        Expr_min_var_mul
    },
    {
        "min_var_div",
        Expr_min_var_div
    },
    {
        "struct_w_min_var",
        Expr_struct_w_min_var
    },
    {
        "struct_w_min_lparen_int_rparen",
        Expr_struct_w_min_lparen_int_rparen
    },
    {
        "struct_w_min_lparen_var_rparen",
        Expr_struct_w_min_lparen_var_rparen
    },
    {
        "not_bool",
        Expr_not_bool
    },
    {
        "not_int",
        Expr_not_int
    },
    {
        "not_paren_int",
        Expr_not_paren_int
    },
    {
        "not_paren_expr",
        Expr_not_paren_expr
    },
    {
        "not_var",
        Expr_not_var
    },
    {
        "shift_left_int",
        Expr_shift_left_int
    },
    {
        "shift_right_int",
        Expr_shift_right_int
    },
    {
        "shift_left_int_add_int",
        Expr_shift_left_int_add_int
    },
    {
        "shift_left_int_mul_int",
        Expr_shift_left_int_mul_int
    },
    {
        "add_int_shift_left_int",
        Expr_add_int_shift_left_int
    },
    {
        "mul_int_shift_left_int",
        Expr_mul_int_shift_left_int
    },
    {
        "add_int_shift_left_int_add_int",
        Expr_add_int_shift_left_int_add_int
    },
    {
        "mul_int_shift_left_int_mul_int",
        Expr_mul_int_shift_left_int_mul_int
    },
    {
        "entity_expr",
        Expr_entity_expr
    },
    {
        "entity_0_expr",
        Expr_entity_0_expr
    },
    {
        "entity_path_expr",
        Expr_entity_path_expr
    },
    {
        "root_lookup_func",
        Expr_root_lookup_func
    },
    {
        "root_lookup_func_not_found",
        Expr_root_lookup_func_not_found
    },
    {
        "root_lookup_func_w_entity_arg",
        Expr_root_lookup_func_w_entity_arg
    },
    {
        "entity_lookup_func",
        Expr_entity_lookup_func
    },
    {
        "entity_lookup_func_w_path",
        Expr_entity_lookup_func_w_path
    },
    {
        "entity_lookup_func_not_found",
        Expr_entity_lookup_func_not_found
    },
    {
        "entity_lookup_func_w_entity_arg",
        Expr_entity_lookup_func_w_entity_arg
    },
    {
        "entity_parent_func",
        Expr_entity_parent_func
    },
    {
        "entity_target_func",
        Expr_entity_target_func
    },
    {
        "entity_target_func_no_target",
        Expr_entity_target_func_no_target
    },
    {
        "entity_target_func_childof",
        Expr_entity_target_func_childof
    },
    {
        "entity_name_func",
        Expr_entity_name_func
    },
    {
        "entity_has_func",
        Expr_entity_has_func
    },
    {
        "entity_has_func_w_pair",
        Expr_entity_has_func_w_pair
    },
    {
        "entity_has_func_w_pair_pair_invalid",
        Expr_entity_has_func_w_pair_pair_invalid
    },
    {
        "entity_doc_name_func",
        Expr_entity_doc_name_func
    },
    {
        "entity_doc_uuid_func",
        Expr_entity_doc_uuid_func
    },
    {
        "entity_doc_brief_func",
        Expr_entity_doc_brief_func
    },
    {
        "entity_doc_detail_func",
        Expr_entity_doc_detail_func
    },
    {
        "entity_doc_link_func",
        Expr_entity_doc_link_func
    },
    {
        "entity_doc_color_func",
        Expr_entity_doc_color_func
    },
    {
        "entity_path_func",
        Expr_entity_path_func
    },
    {
        "entity_chain_func",
        Expr_entity_chain_func
    },
    {
        "var_parent_func",
        Expr_var_parent_func
    },
    {
        "var_name_func",
        Expr_var_name_func
    },
    {
        "var_doc_name_func",
        Expr_var_doc_name_func
    },
    {
        "var_chain_func",
        Expr_var_chain_func
    },
    {
        "root_func_void_return",
        Expr_root_func_void_return
    },
    {
        "root_func",
        Expr_root_func
    },
    {
        "scoped_func",
        Expr_scoped_func
    },
    {
        "root_func_w_1_arg",
        Expr_root_func_w_1_arg
    },
    {
        "root_func_w_1_arg_expr",
        Expr_root_func_w_1_arg_expr
    },
    {
        "root_func_w_2_args",
        Expr_root_func_w_2_args
    },
    {
        "root_func_w_enum_arg",
        Expr_root_func_w_enum_arg
    },
    {
        "root_func_w_struct_arg",
        Expr_root_func_w_struct_arg
    },
    {
        "root_func_w_array_arg",
        Expr_root_func_w_array_arg
    },
    {
        "root_func_mismatching_args",
        Expr_root_func_mismatching_args
    },
    {
        "method_w_1_arg",
        Expr_method_w_1_arg
    },
    {
        "vector_func_sum_w_int_literal",
        Expr_vector_func_sum_w_int_literal
    },
    {
        "vector_func_sum_w_float_literal",
        Expr_vector_func_sum_w_float_literal
    },
    {
        "vector_func_sum_w_i32",
        Expr_vector_func_sum_w_i32
    },
    {
        "vector_func_sum_w_i64",
        Expr_vector_func_sum_w_i64
    },
    {
        "vector_func_sum_w_int_literal_no_int_callback",
        Expr_vector_func_sum_w_int_literal_no_int_callback
    },
    {
        "vector_func_sum_w_i32_no_int_callback",
        Expr_vector_func_sum_w_i32_no_int_callback
    },
    {
        "vector_func_sum_w_i64_no_int_callback",
        Expr_vector_func_sum_w_i64_no_int_callback
    },
    {
        "vector_func_sum_w_struct",
        Expr_vector_func_sum_w_struct
    },
    {
        "vector_func_sum_w_array",
        Expr_vector_func_sum_w_array
    },
    {
        "vector_func_sum_w_vector",
        Expr_vector_func_sum_w_vector
    },
    {
        "vector_func_add_w_int_literal",
        Expr_vector_func_add_w_int_literal
    },
    {
        "vector_func_add_w_float_literal",
        Expr_vector_func_add_w_float_literal
    },
    {
        "vector_func_add_w_i32",
        Expr_vector_func_add_w_i32
    },
    {
        "vector_func_add_w_i64",
        Expr_vector_func_add_w_i64
    },
    {
        "vector_func_add_w_i32_w_literal",
        Expr_vector_func_add_w_i32_w_literal
    },
    {
        "vector_func_add_w_i64_w_literal",
        Expr_vector_func_add_w_i64_w_literal
    },
    {
        "vector_func_add_w_f32_w_literal",
        Expr_vector_func_add_w_f32_w_literal
    },
    {
        "vector_func_add_w_f64_w_literal",
        Expr_vector_func_add_w_f64_w_literal
    },
    {
        "vector_func_add_w_struct",
        Expr_vector_func_add_w_struct
    },
    {
        "vector_func_add_w_vector",
        Expr_vector_func_add_w_vector
    },
    {
        "vector_func_add_w_vector_different_lengths",
        Expr_vector_func_add_w_vector_different_lengths
    },
    {
        "vector_add_struct_int_literal",
        Expr_vector_add_struct_int_literal
    },
    {
        "vector_add_struct_float_literal",
        Expr_vector_add_struct_float_literal
    },
    {
        "vector_add_struct_i32",
        Expr_vector_add_struct_i32
    },
    {
        "vector_add_struct_i64",
        Expr_vector_add_struct_i64
    },
    {
        "vector_add_struct_f32",
        Expr_vector_add_struct_f32
    },
    {
        "vector_add_struct_f64",
        Expr_vector_add_struct_f64
    },
    {
        "vector_add_struct_struct",
        Expr_vector_add_struct_struct
    },
    {
        "vector_add_struct_struct_const_vars",
        Expr_vector_add_struct_struct_const_vars
    },
    {
        "vector_shift_struct_int",
        Expr_vector_shift_struct_int
    },
    {
        "vector_add_struct_incompatible_struct",
        Expr_vector_add_struct_incompatible_struct
    },
    {
        "interpolate_string_w_i32_var",
        Expr_interpolate_string_w_i32_var
    },
    {
        "interpolate_string_w_f32_struct_var",
        Expr_interpolate_string_w_f32_struct_var
    },
    {
        "interpolate_string_w_string_var",
        Expr_interpolate_string_w_string_var
    },
    {
        "interpolate_string_w_null_string_var",
        Expr_interpolate_string_w_null_string_var
    },
    {
        "interpolate_string_w_null_string_member",
        Expr_interpolate_string_w_null_string_member
    },
    {
        "interpolate_string_w_entity_var",
        Expr_interpolate_string_w_entity_var
    },
    {
        "interpolate_string_w_id_var",
        Expr_interpolate_string_w_id_var
    },
    {
        "interpolate_string_w_var_not_found",
        Expr_interpolate_string_w_var_not_found
    },
    {
        "interpolate_string_w_entity_var_0",
        Expr_interpolate_string_w_entity_var_0
    },
    {
        "interpolate_string_w_var_special_chars",
        Expr_interpolate_string_w_var_special_chars
    },
    {
        "interpolate_string_w_var_before_after_text",
        Expr_interpolate_string_w_var_before_after_text
    },
    {
        "interpolate_string_w_curly_brackets_var",
        Expr_interpolate_string_w_curly_brackets_var
    },
    {
        "interpolate_string_w_curly_brackets_expr",
        Expr_interpolate_string_w_curly_brackets_expr
    },
    {
        "interpolate_string_w_curly_brackets_expr_w_var",
        Expr_interpolate_string_w_curly_brackets_expr_w_var
    },
    {
        "interpolate_string_w_curly_brackets_expr_w_composite_var",
        Expr_interpolate_string_w_curly_brackets_expr_w_composite_var
    },
    {
        "interpolate_string_w_escape_var_operator",
        Expr_interpolate_string_w_escape_var_operator
    },
    {
        "interpolate_string_w_escape_curly_brackets",
        Expr_interpolate_string_w_escape_curly_brackets
    },
    {
        "interpolate_string_w_escape_var_operator_and_var",
        Expr_interpolate_string_w_escape_var_operator_and_var
    },
    {
        "interpolate_string_w_escape_curly_brackets_and_expr",
        Expr_interpolate_string_w_escape_curly_brackets_and_expr
    },
    {
        "interpolate_string_w_escape_sequence_and_expr",
        Expr_interpolate_string_w_escape_sequence_and_expr
    },
    {
        "interpolate_string_w_escaped_backslash_and_expr",
        Expr_interpolate_string_w_escaped_backslash_and_expr
    },
    {
        "interpolate_string_w_func",
        Expr_interpolate_string_w_func
    },
    {
        "interpolate_string_w_func_chain",
        Expr_interpolate_string_w_func_chain
    },
    {
        "interpolate_string_w_var_followed_by_curly_var",
        Expr_interpolate_string_w_var_followed_by_curly_var
    },
    {
        "interpolate_string_w_adjacent_curly_vars",
        Expr_interpolate_string_w_adjacent_curly_vars
    },
    {
        "interpolate_string_w_adjacent_curly_exprs",
        Expr_interpolate_string_w_adjacent_curly_exprs
    },
    {
        "interpolate_string_w_adjacent_curly_vars_w_trailing_text",
        Expr_interpolate_string_w_adjacent_curly_vars_w_trailing_text
    },
    {
        "interpolate_string_w_string_parts",
        Expr_interpolate_string_w_string_parts
    },
    {
        "interpolate_string_w_part_boundary_special_chars",
        Expr_interpolate_string_w_part_boundary_special_chars
    },
    {
        "interpolate_string_w_300_expressions",
        Expr_interpolate_string_w_300_expressions
    },
    {
        "interpolate_in_expr_var_name",
        Expr_interpolate_in_expr_var_name
    },
    {
        "interpolate_in_expr_var_name_w_pre",
        Expr_interpolate_in_expr_var_name_w_pre
    },
    {
        "interpolate_in_expr_var_name_w_post",
        Expr_interpolate_in_expr_var_name_w_post
    },
    {
        "interpolate_in_expr_var_name_w_pre_post",
        Expr_interpolate_in_expr_var_name_w_pre_post
    },
    {
        "interpolate_in_expr_var_name_bool",
        Expr_interpolate_in_expr_var_name_bool
    },
    {
        "interpolate_in_expr_var_name_char",
        Expr_interpolate_in_expr_var_name_char
    },
    {
        "interpolate_in_expr_var_name_i32",
        Expr_interpolate_in_expr_var_name_i32
    },
    {
        "interpolate_in_expr_var_name_u32",
        Expr_interpolate_in_expr_var_name_u32
    },
    {
        "interpolate_in_expr_var_name_f32",
        Expr_interpolate_in_expr_var_name_f32
    },
    {
        "interpolate_in_expr_var_name_entity",
        Expr_interpolate_in_expr_var_name_entity
    },
    {
        "interpolate_in_expr_w_curly_brackets",
        Expr_interpolate_in_expr_w_curly_brackets
    },
    {
        "interpolate_in_expr_w_curly_brackets_w_var",
        Expr_interpolate_in_expr_w_curly_brackets_w_var
    },
    {
        "iter_to_vars_no_data",
        Expr_iter_to_vars_no_data
    },
    {
        "iter_to_vars_1_comp",
        Expr_iter_to_vars_1_comp
    },
    {
        "iter_to_vars_2_comps",
        Expr_iter_to_vars_2_comps
    },
    {
        "iter_to_vars_1_comp_1_tag",
        Expr_iter_to_vars_1_comp_1_tag
    },
    {
        "iter_to_vars_w_1_query_var",
        Expr_iter_to_vars_w_1_query_var
    },
    {
        "iter_to_vars_w_2_query_vars",
        Expr_iter_to_vars_w_2_query_vars
    },
    {
        "component_expr",
        Expr_component_expr
    },
    {
        "component_member_expr",
        Expr_component_member_expr
    },
    {
        "component_elem_expr",
        Expr_component_elem_expr
    },
    {
        "component_expr_string",
        Expr_component_expr_string
    },
    {
        "component_expr_pair",
        Expr_component_expr_pair
    },
    {
        "null_string_var_eq_neq",
        Expr_null_string_var_eq_neq
    },
    {
        "null_string_member_eq_neq",
        Expr_null_string_member_eq_neq
    },
    {
        "null_string_eq_matches_type_hooks",
        Expr_null_string_eq_matches_type_hooks
    },
    {
        "null_string_member_eq_matches_type_hooks",
        Expr_null_string_member_eq_matches_type_hooks
    },
    {
        "component_member_expr_string",
        Expr_component_member_expr_string
    },
    {
        "component_elem_expr_string",
        Expr_component_elem_expr_string
    },
    {
        "component_inline_elem_expr_string",
        Expr_component_inline_elem_expr_string
    },
    {
        "component_member_inline_elem_member_expr",
        Expr_component_member_inline_elem_member_expr
    },
    {
        "component_member_inline_elem_member_expr_string",
        Expr_component_member_inline_elem_member_expr_string
    },
    {
        "component_member_inline_elem_member_elem_member_expr",
        Expr_component_member_inline_elem_member_elem_member_expr
    },
    {
        "var_member_inline_elem_member_expr",
        Expr_var_member_inline_elem_member_expr
    },
    {
        "component_expr_in_object",
        Expr_component_expr_in_object
    },
    {
        "component_member_expr_in_object",
        Expr_component_member_expr_in_object
    },
    {
        "var_expr",
        Expr_var_expr
    },
    {
        "var_member_expr",
        Expr_var_member_expr
    },
    {
        "var_elem_expr",
        Expr_var_elem_expr
    },
    {
        "var_expr_string",
        Expr_var_expr_string
    },
    {
        "var_member_expr_string",
        Expr_var_member_expr_string
    },
    {
        "var_elem_expr_string",
        Expr_var_elem_expr_string
    },
    {
        "var_inline_elem_expr_string",
        Expr_var_inline_elem_expr_string
    },
    {
        "var_expr_no_desc",
        Expr_var_expr_no_desc
    },
    {
        "var_expr_desc_w_no_vars",
        Expr_var_expr_desc_w_no_vars
    },
    {
        "parse_eval",
        Expr_parse_eval
    },
    {
        "parse_eval_multiple_times",
        Expr_parse_eval_multiple_times
    },
    {
        "parse_error",
        Expr_parse_error
    },
    {
        "parse_eval_error",
        Expr_parse_eval_error
    },
    {
        "remainder_after_number",
        Expr_remainder_after_number
    },
    {
        "remainder_after_string",
        Expr_remainder_after_string
    },
    {
        "remainder_after_unary",
        Expr_remainder_after_unary
    },
    {
        "remainder_after_binary",
        Expr_remainder_after_binary
    },
    {
        "remainder_after_parens",
        Expr_remainder_after_parens
    },
    {
        "remainder_after_initializer",
        Expr_remainder_after_initializer
    },
    {
        "remainder_after_collection_initializer",
        Expr_remainder_after_collection_initializer
    },
    {
        "remainder_after_initializer_w_newlines",
        Expr_remainder_after_initializer_w_newlines
    },
    {
        "remainder_after_initializer_w_crlf",
        Expr_remainder_after_initializer_w_crlf
    },
    {
        "remainder_after_initializer_before_parens",
        Expr_remainder_after_initializer_before_parens
    },
    {
        "space_at_start",
        Expr_space_at_start
    },
    {
        "newline_at_start",
        Expr_newline_at_start
    },
    {
        "crlf_at_start",
        Expr_crlf_at_start
    },
    {
        "global_const_var",
        Expr_global_const_var
    },
    {
        "global_mut_var",
        Expr_global_mut_var
    },
    {
        "scoped_global_const_var",
        Expr_scoped_global_const_var
    },
    {
        "scoped_global_mut_var",
        Expr_scoped_global_mut_var
    },
    {
        "escape_newline",
        Expr_escape_newline
    },
    {
        "match_i32_1_i_case",
        Expr_match_i32_1_i_case
    },
    {
        "match_i32_2_i_cases",
        Expr_match_i32_2_i_cases
    },
    {
        "match_i32_2_i_f_cases",
        Expr_match_i32_2_i_f_cases
    },
    {
        "match_i32_2_f_i_cases",
        Expr_match_i32_2_f_i_cases
    },
    {
        "match_i32_3_i_cases",
        Expr_match_i32_3_i_cases
    },
    {
        "match_i32_3_i_i_f_cases",
        Expr_match_i32_3_i_i_f_cases
    },
    {
        "match_i32_3_i_f_i_cases",
        Expr_match_i32_3_i_f_i_cases
    },
    {
        "match_i32_3_f_i_i_cases",
        Expr_match_i32_3_f_i_i_cases
    },
    {
        "match_i32_1_struct_case",
        Expr_match_i32_1_struct_case
    },
    {
        "match_i32_2_struct_cases",
        Expr_match_i32_2_struct_cases
    },
    {
        "match_i32_3_struct_cases",
        Expr_match_i32_3_struct_cases
    },
    {
        "match_i32_empty_struct_cases",
        Expr_match_i32_empty_struct_cases
    },
    {
        "match_i32_struct_cases_unknown_type",
        Expr_match_i32_struct_cases_unknown_type
    },
    {
        "match_i32_1_collection_case",
        Expr_match_i32_1_collection_case
    },
    {
        "match_i32_1_collection_case_crlf",
        Expr_match_i32_1_collection_case_crlf
    },
    {
        "match_i32_2_collection_cases",
        Expr_match_i32_2_collection_cases
    },
    {
        "match_i32_3_collection_cases",
        Expr_match_i32_3_collection_cases
    },
    {
        "match_i32_empty_collection_case",
        Expr_match_i32_empty_collection_case
    },
    {
        "match_i32_collection_case_unknown_type",
        Expr_match_i32_collection_case_unknown_type
    },
    {
        "match_i32_struct_invalid_case_type",
        Expr_match_i32_struct_invalid_case_type
    },
    {
        "match_i32_collection_invalid_case_type",
        Expr_match_i32_collection_invalid_case_type
    },
    {
        "match_i32_string",
        Expr_match_i32_string
    },
    {
        "match_enum_string",
        Expr_match_enum_string
    },
    {
        "match_string_i",
        Expr_match_string_i
    },
    {
        "match_w_any",
        Expr_match_w_any
    },
    {
        "match_w_any_not_last",
        Expr_match_w_any_not_last
    },
    {
        "match_w_any_first",
        Expr_match_w_any_first
    },
    {
        "match_w_any_mismatching_type",
        Expr_match_w_any_mismatching_type
    },
    {
        "match_i_w_any_f",
        Expr_match_i_w_any_f
    },
    {
        "match_case_expr_runtime_error",
        Expr_match_case_expr_runtime_error
    },
    {
        "match_f64_i_cases",
        Expr_match_f64_i_cases
    },
    {
        "match_f32_i_cases",
        Expr_match_f32_i_cases
    },
    {
        "match_f64_i_cases_no_match",
        Expr_match_f64_i_cases_no_match
    },
    {
        "match_f64_literal_i_cases",
        Expr_match_f64_literal_i_cases
    },
    {
        "identifier_as_var",
        Expr_identifier_as_var
    },
    {
        "member_w_identifier_as_var",
        Expr_member_w_identifier_as_var
    },
    {
        "member_w_identifier_as_var_and_entity",
        Expr_member_w_identifier_as_var_and_entity
    },
    {
        "nested_member_w_identifier_as_var_and_entity",
        Expr_nested_member_w_identifier_as_var_and_entity
    },
    {
        "identifier_as_const_var",
        Expr_identifier_as_const_var
    },
    {
        "identifier_as_mut_var",
        Expr_identifier_as_mut_var
    },
    {
        "expr_w_identifier_as_var",
        Expr_expr_w_identifier_as_var
    },
    {
        "initializer_w_identifier_as_var",
        Expr_initializer_w_identifier_as_var
    },
    {
        "new_entity",
        Expr_new_entity
    },
    {
        "new_entity_w_component_w_on_replace",
        Expr_new_entity_w_component_w_on_replace
    },
    {
        "new_entity_w_component",
        Expr_new_entity_w_component
    },
    {
        "new_entity_w_component_w_newline",
        Expr_new_entity_w_component_w_newline
    },
    {
        "new_entity_w_kind",
        Expr_new_entity_w_kind
    },
    {
        "new_entity_w_component_w_vars",
        Expr_new_entity_w_component_w_vars
    },
    {
        "new_named_entity",
        Expr_new_named_entity
    },
    {
        "new_named_entity_w_component",
        Expr_new_named_entity_w_component
    },
    {
        "new_named_entity_w_kind",
        Expr_new_named_entity_w_kind
    },
    {
        "new_name_expr_entity",
        Expr_new_name_expr_entity
    },
    {
        "new_name_expr_entity_w_component",
        Expr_new_name_expr_entity_w_component
    },
    {
        "new_name_expr_entity_w_kind",
        Expr_new_name_expr_entity_w_kind
    },
    {
        "new_entity_w_unterminated_scope",
        Expr_new_entity_w_unterminated_scope
    },
    {
        "has_component",
        Expr_has_component
    },
    {
        "has_tag",
        Expr_has_tag
    },
    {
        "has_pair",
        Expr_has_pair
    },
    {
        "has_singleton",
        Expr_has_singleton
    },
    {
        "has_singleton_pair",
        Expr_has_singleton_pair
    },
    {
        "has_not",
        Expr_has_not
    },
    {
        "has_w_space_before",
        Expr_has_w_space_before
    },
    {
        "has_question_space_bracket_not_has",
        Expr_has_question_space_bracket_not_has
    },
    {
        "has_pair_w_enum_constant_target",
        Expr_has_pair_w_enum_constant_target
    },
    {
        "has_w_entity_var",
        Expr_has_w_entity_var
    },
    {
        "has_in_binary_expr",
        Expr_has_in_binary_expr
    },
    {
        "member_of_large_struct_var_no_leak",
        Expr_member_of_large_struct_var_no_leak
    },
    {
        "match_i32_1_i_case_one_line",
        Expr_match_i32_1_i_case_one_line
    },
    {
        "match_i32_2_i_cases_one_line",
        Expr_match_i32_2_i_cases_one_line
    },
    {
        "platform_consts",
        Expr_platform_consts
    },
    {
        "match_bool_enum_const_var",
        Expr_match_bool_enum_const_var
    },
    {
        "match_bool_enum_const_var_to_mut_var",
        Expr_match_bool_enum_const_var_to_mut_var
    },
    {
        "enum_const_var_to_mut_var",
        Expr_enum_const_var_to_mut_var
    },
    {
        "bool_mul_flt",
        Expr_bool_mul_flt
    },
    {
        "flt_mul_bool",
        Expr_flt_mul_bool
    },
    {
        "bool_add_flt",
        Expr_bool_add_flt
    },
    {
        "bool_sub_flt",
        Expr_bool_sub_flt
    },
    {
        "bool_div_flt",
        Expr_bool_div_flt
    },
    {
        "flt_div_bool",
        Expr_flt_div_bool
    },
    {
        "bool_mul_int",
        Expr_bool_mul_int
    },
    {
        "bool_mul_bool",
        Expr_bool_mul_bool
    },
    {
        "bool_var_mul_flt",
        Expr_bool_var_mul_flt
    },
    {
        "bool_var_mul_flt_lvalue",
        Expr_bool_var_mul_flt_lvalue
    },
    {
        "iptr_var_mul_flt",
        Expr_iptr_var_mul_flt
    },
    {
        "uptr_var_mul_flt",
        Expr_uptr_var_mul_flt
    },
    {
        "uptr_var_add_uptr_var",
        Expr_uptr_var_add_uptr_var
    },
    {
        "iptr_var_add_iptr_var",
        Expr_iptr_var_add_iptr_var
    },
    {
        "byte_var_eq_byte_var",
        Expr_byte_var_eq_byte_var
    },
    {
        "id_var_eq_id_var",
        Expr_id_var_eq_id_var
    },
    {
        "entity_var_add_entity_var",
        Expr_entity_var_add_entity_var
    },
    {
        "match_w_large_var_case",
        Expr_match_w_large_var_case
    },
    {
        "match_w_string_var_case",
        Expr_match_w_string_var_case
    },
    {
        "initializer_w_many_var_elements",
        Expr_initializer_w_many_var_elements
    },
    {
        "dynamic_initializer_w_many_var_elements",
        Expr_dynamic_initializer_w_many_var_elements
    },
    {
        "method_into_existing_string",
        Expr_method_into_existing_string
    },
    {
        "interpolated_string_into_existing_string",
        Expr_interpolated_string_into_existing_string
    },
    {
        "entity_method_on_0_entity",
        Expr_entity_method_on_0_entity
    },
    {
        "entity_method_on_dead_entity",
        Expr_entity_method_on_dead_entity
    },
    {
        "collection_literal_types_w_same_short_name",
        Expr_collection_literal_types_w_same_short_name
    },
    {
        "id_var_eq_literal",
        Expr_id_var_eq_literal
    },
    {
        "vector_func_array_of_struct_error_type_name",
        Expr_vector_func_array_of_struct_error_type_name
    },
    {
        "partial_initializer",
        Expr_partial_initializer
    },
    {
        "partial_nested_initializer",
        Expr_partial_nested_initializer
    },
    {
        "conditional",
        Expr_conditional
    },
    {
        "conditional_nested",
        Expr_conditional_nested
    },
    {
        "conditional_non_bool_condition",
        Expr_conditional_non_bool_condition
    },
    {
        "conditional_evaluates_one_branch",
        Expr_conditional_evaluates_one_branch
    },
    {
        "conditional_unify_types",
        Expr_conditional_unify_types
    },
    {
        "error_conditional",
        Expr_error_conditional
    },
    {
        "conditional_collection_branches",
        Expr_conditional_collection_branches
    },
    {
        "bitwise_xor",
        Expr_bitwise_xor
    },
    {
        "bitwise_xor_precedence",
        Expr_bitwise_xor_precedence
    },
    {
        "bitwise_xor_var",
        Expr_bitwise_xor_var
    },
    {
        "bitwise_not",
        Expr_bitwise_not
    },
    {
        "bitwise_not_precedence",
        Expr_bitwise_not_precedence
    },
    {
        "bitwise_not_var",
        Expr_bitwise_not_var
    },
    {
        "bitwise_not_literal",
        Expr_bitwise_not_literal
    },
    {
        "error_bitwise_invalid_type",
        Expr_error_bitwise_invalid_type
    },
    {
        "match_multiple_patterns",
        Expr_match_multiple_patterns
    },
    {
        "match_multiple_patterns_const",
        Expr_match_multiple_patterns_const
    },
    {
        "match_multiple_patterns_enum",
        Expr_match_multiple_patterns_enum
    },
    {
        "match_multiple_patterns_no_match",
        Expr_match_multiple_patterns_no_match
    },
    {
        "error_match_multiple_patterns",
        Expr_error_match_multiple_patterns
    },
    {
        "match_multiple_patterns_to_str",
        Expr_match_multiple_patterns_to_str
    },
    {
        "conditional_vector_w_strings",
        Expr_conditional_vector_w_strings
    },
    {
        "bitwise_not_uptr",
        Expr_bitwise_not_uptr
    },
    {
        "interpolate_var_f32_shortest",
        Expr_interpolate_var_f32_shortest
    },
    {
        "interpolate_member_f32_shortest",
        Expr_interpolate_member_f32_shortest
    },
    {
        "long_binary_chain",
        Expr_long_binary_chain
    },
    {
        "interpolated_string_w_script_and_query",
        Expr_interpolated_string_w_script_and_query
    },
    {
        "index_vector_of_interpolated_strings",
        Expr_index_vector_of_interpolated_strings
    },
    {
        "string_w_escaped_single_quote",
        Expr_string_w_escaped_single_quote
    },
    {
        "conditional_w_comment_in_vector",
        Expr_conditional_w_comment_in_vector
    },
    {
        "entity_has_func_w_0",
        Expr_entity_has_func_w_0
    },
    {
        "parse_eval_var_type_changed",
        Expr_parse_eval_var_type_changed
    },
    {
        "int_overflow_shift_and_division",
        Expr_int_overflow_shift_and_division
    },
    {
        "cast_int_literal_to_narrower_int",
        Expr_cast_int_literal_to_narrower_int
    },
    {
        "cast_out_of_range_float_to_int",
        Expr_cast_out_of_range_float_to_int
    },
    {
        "cast_float_literal_to_int_saturate_max",
        Expr_cast_float_literal_to_int_saturate_max
    },
    {
        "cast_float_literal_to_int_saturate_min",
        Expr_cast_float_literal_to_int_saturate_min
    },
    {
        "cast_float_literal_to_int_in_range",
        Expr_cast_float_literal_to_int_in_range
    },
    {
        "cast_f32_var_to_int_saturate",
        Expr_cast_f32_var_to_int_saturate
    },
    {
        "cast_f64_var_to_int_saturate",
        Expr_cast_f64_var_to_int_saturate
    },
    {
        "cast_nan_to_int",
        Expr_cast_nan_to_int
    },
    {
        "cast_float_const_to_int_saturate",
        Expr_cast_float_const_to_int_saturate
    },
    {
        "cast_int_literal_to_int_limits",
        Expr_cast_int_literal_to_int_limits
    },
    {
        "cast_int_literal_out_of_range_signed",
        Expr_cast_int_literal_out_of_range_signed
    },
    {
        "cast_int_literal_out_of_range_unsigned",
        Expr_cast_int_literal_out_of_range_unsigned
    },
    {
        "math_vector_var_arg",
        Expr_math_vector_var_arg
    },
    {
        "math_vector_type_arg",
        Expr_math_vector_type_arg
    },
    {
        "math_perlin2_large_coordinate",
        Expr_math_perlin2_large_coordinate
    },
    {
        "math_clamp_out_of_range_bounds",
        Expr_math_clamp_out_of_range_bounds
    },
    {
        "math_rng_self_copy",
        Expr_math_rng_self_copy
    },
    {
        "swizzle_string_members",
        Expr_swizzle_string_members
    },
    {
        "swizzle_string_members_no_initializer",
        Expr_swizzle_string_members_no_initializer
    },
    {
        "swizzle_string_members_component",
        Expr_swizzle_string_members_component
    },
    {
        "swizzle_string_members_array",
        Expr_swizzle_string_members_array
    },
    {
        "error_assign_value_to_unreflected_component",
        Expr_error_assign_value_to_unreflected_component
    },
    {
        "error_copy_non_copyable_component",
        Expr_error_copy_non_copyable_component
    },
    {
        "error_copy_non_copyable_lambda_or_match_result",
        Expr_error_copy_non_copyable_lambda_or_match_result
    },
    {
        "error_cast_to_type_wo_reflection",
        Expr_error_cast_to_type_wo_reflection
    },
    {
        "error_empty_initializer_type_wo_type_info",
        Expr_error_empty_initializer_type_wo_type_info
    },
    {
        "equality_on_custom_primitive",
        Expr_equality_on_custom_primitive
    },
    {
        "error_vector_func_w_id_arg",
        Expr_error_vector_func_w_id_arg
    },
    {
        "error_nested_paren_binary_chain_depth",
        Expr_error_nested_paren_binary_chain_depth
    },
    {
        "error_nested_right_operand_binary_chain_depth",
        Expr_error_nested_right_operand_binary_chain_depth
    },
    {
        "error_vector_expr_to_map_output",
        Expr_error_vector_expr_to_map_output
    },
    {
        "map_var_enum_key_to_int_key_map",
        Expr_map_var_enum_key_to_int_key_map
    },
    {
        "map_var_int_key_to_enum_key_map",
        Expr_map_var_int_key_to_enum_key_map
    },
    {
        "push_args_alias_vector",
        Expr_push_args_alias_vector
    },
    {
        "insert_args_alias_vector",
        Expr_insert_args_alias_vector
    },
    {
        "error_slice_non_copyable_elements",
        Expr_error_slice_non_copyable_elements
    },
    {
        "error_slice_non_copyable_member_elements",
        Expr_error_slice_non_copyable_member_elements
    },
    {
        "error_vector_concat_result_too_large",
        Expr_error_vector_concat_result_too_large
    },
    {
        "has_on_custom_entity_primitive",
        Expr_has_on_custom_entity_primitive
    },
    {
        "has_on_custom_id_primitive",
        Expr_has_on_custom_id_primitive
    },
    {
        "error_collection_method_non_copyable_elements",
        Expr_error_collection_method_non_copyable_elements
    },
    {
        "error_string_concat_result_too_large",
        Expr_error_string_concat_result_too_large
    },
    {
        "error_iterate_collection_mutated_by_lambda",
        Expr_error_iterate_collection_mutated_by_lambda
    },
    {
        "error_iterate_collection_mutated_by_function_in_lambda",
        Expr_error_iterate_collection_mutated_by_function_in_lambda
    },
    {
        "new_w_vars_in_nested_scope",
        Expr_new_w_vars_in_nested_scope
    }
};

bake_test_case ExprAst_testcases[] = {
    {
        "binary_f32_var_add_f32_var",
        ExprAst_binary_f32_var_add_f32_var
    },
    {
        "binary_f32_var_add_int",
        ExprAst_binary_f32_var_add_int
    },
    {
        "binary_f32_var_div_int",
        ExprAst_binary_f32_var_div_int
    },
    {
        "binary_i32_var_mod_int",
        ExprAst_binary_i32_var_mod_int
    },
    {
        "binary_f32_var_add_flt",
        ExprAst_binary_f32_var_add_flt
    },
    {
        "binary_f32_var_div_by_int_sub_int",
        ExprAst_binary_f32_var_div_by_int_sub_int
    },
    {
        "interpolated_string_var",
        ExprAst_interpolated_string_var
    },
    {
        "interpolated_string_curly_brackets",
        ExprAst_interpolated_string_curly_brackets
    },
    {
        "interpolated_string_curly_brackets_w_var",
        ExprAst_interpolated_string_curly_brackets_w_var
    },
    {
        "template_w_foldable_const",
        ExprAst_template_w_foldable_const
    }
};

bake_test_case Vars_testcases[] = {
    {
        "declare_1_var",
        Vars_declare_1_var
    },
    {
        "declare_2_vars",
        Vars_declare_2_vars
    },
    {
        "declare_vars_nested_scope",
        Vars_declare_vars_nested_scope
    },
    {
        "declare_vars_2_scopes",
        Vars_declare_vars_2_scopes
    },
    {
        "redeclare_var",
        Vars_redeclare_var
    },
    {
        "i32_expr_w_i32_var",
        Vars_i32_expr_w_i32_var
    },
    {
        "i32_expr_w_f32_var",
        Vars_i32_expr_w_f32_var
    },
    {
        "i32_expr_w_string_var",
        Vars_i32_expr_w_string_var
    },
    {
        "string_expr_w_string_var",
        Vars_string_expr_w_string_var
    },
    {
        "struct_expr_w_i32_vars",
        Vars_struct_expr_w_i32_vars
    },
    {
        "struct_expr_w_struct_var",
        Vars_struct_expr_w_struct_var
    },
    {
        "nested_struct_expr_w_struct_var",
        Vars_nested_struct_expr_w_struct_var
    },
    {
        "redeclare_in_scope",
        Vars_redeclare_in_scope
    },
    {
        "init_fini_vars",
        Vars_init_fini_vars
    },
    {
        "from_iter_17_fields",
        Vars_from_iter_17_fields
    },
    {
        "define_large_type_no_leak",
        Vars_define_large_type_no_leak
    },
    {
        "from_iter_w_derived_component",
        Vars_from_iter_w_derived_component
    },
    {
        "from_iter_w_pair",
        Vars_from_iter_w_pair
    },
    {
        "from_iter_w_pair_wildcard",
        Vars_from_iter_w_pair_wildcard
    },
    {
        "from_iter_w_sparse",
        Vars_from_iter_w_sparse
    },
    {
        "from_iter_w_sparse_up",
        Vars_from_iter_w_sparse_up
    }
};

bake_test_case Serialize_testcases[] = {
    {
        "bool",
        Serialize_bool
    },
    {
        "byte",
        Serialize_byte
    },
    {
        "char",
        Serialize_char
    },
    {
        "i8",
        Serialize_i8
    },
    {
        "i16",
        Serialize_i16
    },
    {
        "i32",
        Serialize_i32
    },
    {
        "i64",
        Serialize_i64
    },
    {
        "iptr",
        Serialize_iptr
    },
    {
        "u8",
        Serialize_u8
    },
    {
        "u16",
        Serialize_u16
    },
    {
        "u32",
        Serialize_u32
    },
    {
        "u64",
        Serialize_u64
    },
    {
        "uptr",
        Serialize_uptr
    },
    {
        "float",
        Serialize_float
    },
    {
        "double",
        Serialize_double
    },
    {
        "string",
        Serialize_string
    },
    {
        "entity",
        Serialize_entity
    },
    {
        "entity_10k",
        Serialize_entity_10k
    },
    {
        "id",
        Serialize_id
    },
    {
        "enum",
        Serialize_enum
    },
    {
        "enum_underlying_i8",
        Serialize_enum_underlying_i8
    },
    {
        "enum_underlying_i16",
        Serialize_enum_underlying_i16
    },
    {
        "enum_underlying_i32",
        Serialize_enum_underlying_i32
    },
    {
        "enum_underlying_iptr",
        Serialize_enum_underlying_iptr
    },
    {
        "enum_underlying_i64",
        Serialize_enum_underlying_i64
    },
    {
        "enum_underlying_u8",
        Serialize_enum_underlying_u8
    },
    {
        "enum_underlying_u16",
        Serialize_enum_underlying_u16
    },
    {
        "enum_underlying_u32",
        Serialize_enum_underlying_u32
    },
    {
        "enum_underlying_uptr",
        Serialize_enum_underlying_uptr
    },
    {
        "enum_underlying_u64",
        Serialize_enum_underlying_u64
    },
    {
        "bitmask",
        Serialize_bitmask
    },
    {
        "float_nan",
        Serialize_float_nan
    },
    {
        "float_inf",
        Serialize_float_inf
    },
    {
        "double_nan",
        Serialize_double_nan
    },
    {
        "double_inf",
        Serialize_double_inf
    },
    {
        "float_shortest",
        Serialize_float_shortest
    },
    {
        "double_shortest",
        Serialize_double_shortest
    },
    {
        "float_roundtrip",
        Serialize_float_roundtrip
    },
    {
        "double_roundtrip",
        Serialize_double_roundtrip
    },
    {
        "struct_enum",
        Serialize_struct_enum
    },
    {
        "struct_bitmask",
        Serialize_struct_bitmask
    },
    {
        "struct_i32",
        Serialize_struct_i32
    },
    {
        "struct_i32_i32",
        Serialize_struct_i32_i32
    },
    {
        "struct_entity",
        Serialize_struct_entity
    },
    {
        "struct_id",
        Serialize_struct_id
    },
    {
        "array_i32_3",
        Serialize_array_i32_3
    },
    {
        "array_struct_i32_i32",
        Serialize_array_struct_i32_i32
    },
    {
        "array_array_i32_3",
        Serialize_array_array_i32_3
    },
    {
        "vector_i32_3",
        Serialize_vector_i32_3
    },
    {
        "vector_struct_i32_i32",
        Serialize_vector_struct_i32_i32
    },
    {
        "vector_array_i32_3",
        Serialize_vector_array_i32_3
    },
    {
        "entity_entity_after_float",
        Serialize_entity_entity_after_float
    },
    {
        "struct_nested_i32",
        Serialize_struct_nested_i32
    },
    {
        "struct_nested_i32_i32",
        Serialize_struct_nested_i32_i32
    },
    {
        "struct_2_nested_i32_i32",
        Serialize_struct_2_nested_i32_i32
    },
    {
        "struct_i32_array_3",
        Serialize_struct_i32_array_3
    },
    {
        "struct_struct_i32_array_3",
        Serialize_struct_struct_i32_array_3
    },
    {
        "struct_struct_i32_i32_array_3",
        Serialize_struct_struct_i32_i32_array_3
    },
    {
        "struct_w_array_type_i32_i32",
        Serialize_struct_w_array_type_i32_i32
    },
    {
        "struct_w_array_type_struct",
        Serialize_struct_w_array_type_struct
    },
    {
        "struct_w_2_array_type_i32_i32",
        Serialize_struct_w_2_array_type_i32_i32
    },
    {
        "struct_w_2_array_type_struct",
        Serialize_struct_w_2_array_type_struct
    },
    {
        "struct_partial",
        Serialize_struct_partial
    },
    {
        "escape_simple_string",
        Serialize_escape_simple_string
    },
    {
        "escape_newline",
        Serialize_escape_newline
    },
    {
        "escape_2_newlines",
        Serialize_escape_2_newlines
    },
    {
        "escape_string_w_trailing_newline",
        Serialize_escape_string_w_trailing_newline
    },
    {
        "escape_string_w_2_trailing_newlines",
        Serialize_escape_string_w_2_trailing_newlines
    },
    {
        "escape_string_w_delim",
        Serialize_escape_string_w_delim
    },
    {
        "opaque_i32",
        Serialize_opaque_i32
    },
    {
        "opaque_string",
        Serialize_opaque_string
    },
    {
        "opaque_struct",
        Serialize_opaque_struct
    },
    {
        "opaque_array",
        Serialize_opaque_array
    },
    {
        "opaque_vector",
        Serialize_opaque_vector
    },
    {
        "opaque_string_vector",
        Serialize_opaque_string_vector
    },
    {
        "map_i64_i32_1",
        Serialize_map_i64_i32_1
    },
    {
        "map_i64_i32_3",
        Serialize_map_i64_i32_3
    },
    {
        "map_i64_string",
        Serialize_map_i64_string
    },
    {
        "map_entity_i32",
        Serialize_map_entity_i32
    },
    {
        "map_i64_struct",
        Serialize_map_i64_struct
    },
    {
        "map_empty",
        Serialize_map_empty
    },
    {
        "map_bool_i32",
        Serialize_map_bool_i32
    },
    {
        "map_char_i32",
        Serialize_map_char_i32
    },
    {
        "map_i32_i32_negative_key",
        Serialize_map_i32_i32_negative_key
    },
    {
        "map_u64_i32",
        Serialize_map_u64_i32
    },
    {
        "map_enum_i32",
        Serialize_map_enum_i32
    },
    {
        "map_bitmask_i32",
        Serialize_map_bitmask_i32
    },
    {
        "value_i64",
        Serialize_value_i64
    },
    {
        "value_u16",
        Serialize_value_u16
    },
    {
        "value_f64",
        Serialize_value_f64
    },
    {
        "value_string",
        Serialize_value_string
    },
    {
        "value_entity",
        Serialize_value_entity
    },
    {
        "value_struct",
        Serialize_value_struct
    },
    {
        "struct_w_value",
        Serialize_struct_w_value
    },
    {
        "value_roundtrip",
        Serialize_value_roundtrip
    },
    {
        "string_w_interpolation_escaped",
        Serialize_string_w_interpolation_escaped
    },
    {
        "string_w_curly_brace_escaped",
        Serialize_string_w_curly_brace_escaped
    },
    {
        "string_w_braces_script_roundtrip",
        Serialize_string_w_braces_script_roundtrip
    },
    {
        "char_w_curly_brace_escaped",
        Serialize_char_w_curly_brace_escaped
    }
};

bake_test_case Deserialize_testcases[] = {
    {
        "bool",
        Deserialize_bool
    },
    {
        "byte",
        Deserialize_byte
    },
    {
        "char",
        Deserialize_char
    },
    {
        "char_literal",
        Deserialize_char_literal
    },
    {
        "i8",
        Deserialize_i8
    },
    {
        "i16",
        Deserialize_i16
    },
    {
        "i32",
        Deserialize_i32
    },
    {
        "i64",
        Deserialize_i64
    },
    {
        "iptr",
        Deserialize_iptr
    },
    {
        "u8",
        Deserialize_u8
    },
    {
        "u16",
        Deserialize_u16
    },
    {
        "u32",
        Deserialize_u32
    },
    {
        "u64",
        Deserialize_u64
    },
    {
        "uptr",
        Deserialize_uptr
    },
    {
        "float",
        Deserialize_float
    },
    {
        "double",
        Deserialize_double
    },
    {
        "negative_int",
        Deserialize_negative_int
    },
    {
        "negative_float",
        Deserialize_negative_float
    },
    {
        "invalid_i8",
        Deserialize_invalid_i8
    },
    {
        "invalid_i16",
        Deserialize_invalid_i16
    },
    {
        "invalid_i32",
        Deserialize_invalid_i32
    },
    {
        "invalid_i64",
        Deserialize_invalid_i64
    },
    {
        "invalid_iptr",
        Deserialize_invalid_iptr
    },
    {
        "invalid_u8",
        Deserialize_invalid_u8
    },
    {
        "invalid_u16",
        Deserialize_invalid_u16
    },
    {
        "invalid_u32",
        Deserialize_invalid_u32
    },
    {
        "invalid_u64",
        Deserialize_invalid_u64
    },
    {
        "invalid_uptr",
        Deserialize_invalid_uptr
    },
    {
        "invalid_float",
        Deserialize_invalid_float
    },
    {
        "invalid_double",
        Deserialize_invalid_double
    },
    {
        "string",
        Deserialize_string
    },
    {
        "entity",
        Deserialize_entity
    },
    {
        "id",
        Deserialize_id
    },
    {
        "enum",
        Deserialize_enum
    },
    {
        "bitmask",
        Deserialize_bitmask
    },
    {
        "struct_enum",
        Deserialize_struct_enum
    },
    {
        "struct_bitmask",
        Deserialize_struct_bitmask
    },
    {
        "struct_i32",
        Deserialize_struct_i32
    },
    {
        "struct_i32_neg",
        Deserialize_struct_i32_neg
    },
    {
        "struct_i32_i32",
        Deserialize_struct_i32_i32
    },
    {
        "struct_string",
        Deserialize_struct_string
    },
    {
        "struct_string_from_name",
        Deserialize_struct_string_from_name
    },
    {
        "struct_string_from_path",
        Deserialize_struct_string_from_path
    },
    {
        "struct_string_from_var",
        Deserialize_struct_string_from_var
    },
    {
        "struct_entity",
        Deserialize_struct_entity
    },
    {
        "struct_id",
        Deserialize_struct_id
    },
    {
        "struct_nested_i32",
        Deserialize_struct_nested_i32
    },
    {
        "struct_nested_i32_i32",
        Deserialize_struct_nested_i32_i32
    },
    {
        "struct_2_nested_i32_i32",
        Deserialize_struct_2_nested_i32_i32
    },
    {
        "struct_nested_empty",
        Deserialize_struct_nested_empty
    },
    {
        "struct_member_i32",
        Deserialize_struct_member_i32
    },
    {
        "struct_member_i32_neg",
        Deserialize_struct_member_i32_neg
    },
    {
        "struct_member_i32_i32",
        Deserialize_struct_member_i32_i32
    },
    {
        "struct_member_nested_i32",
        Deserialize_struct_member_nested_i32
    },
    {
        "struct_member_nested_i32_i32",
        Deserialize_struct_member_nested_i32_i32
    },
    {
        "struct_member_2_nested_i32_i32",
        Deserialize_struct_member_2_nested_i32_i32
    },
    {
        "struct_member_2_nested_i32_i32_reverse",
        Deserialize_struct_member_2_nested_i32_i32_reverse
    },
    {
        "struct_from_var",
        Deserialize_struct_from_var
    },
    {
        "struct_member_from_var",
        Deserialize_struct_member_from_var
    },
    {
        "struct_member_auto_var",
        Deserialize_struct_member_auto_var
    },
    {
        "struct_member_auto_vars",
        Deserialize_struct_member_auto_vars
    },
    {
        "struct_nested_member_auto_var",
        Deserialize_struct_nested_member_auto_var
    },
    {
        "struct_nested_member_auto_vars",
        Deserialize_struct_nested_member_auto_vars
    },
    {
        "struct_auto_vars",
        Deserialize_struct_auto_vars
    },
    {
        "struct_i32_array_3",
        Deserialize_struct_i32_array_3
    },
    {
        "struct_i32_array_3_empty",
        Deserialize_struct_i32_array_3_empty
    },
    {
        "struct_struct_i32_array_3",
        Deserialize_struct_struct_i32_array_3
    },
    {
        "struct_struct_i32_i32_array_3",
        Deserialize_struct_struct_i32_i32_array_3
    },
    {
        "struct_w_array_type_i32_i32",
        Deserialize_struct_w_array_type_i32_i32
    },
    {
        "struct_w_array_type_struct",
        Deserialize_struct_w_array_type_struct
    },
    {
        "struct_w_2_array_type_i32_i32",
        Deserialize_struct_w_2_array_type_i32_i32
    },
    {
        "struct_w_2_array_type_struct",
        Deserialize_struct_w_2_array_type_struct
    },
    {
        "struct_w_newline",
        Deserialize_struct_w_newline
    },
    {
        "struct_w_members_newline",
        Deserialize_struct_w_members_newline
    },
    {
        "struct_w_trailing_comma",
        Deserialize_struct_w_trailing_comma
    },
    {
        "array_w_trailing_comma",
        Deserialize_array_w_trailing_comma
    },
    {
        "array_i32_2",
        Deserialize_array_i32_2
    },
    {
        "array_string_2",
        Deserialize_array_string_2
    },
    {
        "vector_i32_0",
        Deserialize_vector_i32_0
    },
    {
        "vector_i32_2",
        Deserialize_vector_i32_2
    },
    {
        "vector_i32_0_into_2",
        Deserialize_vector_i32_0_into_2
    },
    {
        "vector_i32_1_into_2",
        Deserialize_vector_i32_1_into_2
    },
    {
        "vector_string_0",
        Deserialize_vector_string_0
    },
    {
        "vector_string_2",
        Deserialize_vector_string_2
    },
    {
        "vector_string_0_into_2",
        Deserialize_vector_string_0_into_2
    },
    {
        "vector_string_1_into_2",
        Deserialize_vector_string_1_into_2
    },
    {
        "vector_struct_0",
        Deserialize_vector_struct_0
    },
    {
        "vector_struct_2",
        Deserialize_vector_struct_2
    },
    {
        "vector_struct_2_empty",
        Deserialize_vector_struct_2_empty
    },
    {
        "vector_struct_0_into_2",
        Deserialize_vector_struct_0_into_2
    },
    {
        "vector_struct_1_into_2",
        Deserialize_vector_struct_1_into_2
    },
    {
        "discover_type_int",
        Deserialize_discover_type_int
    },
    {
        "discover_type_negative_int",
        Deserialize_discover_type_negative_int
    },
    {
        "discover_type_float",
        Deserialize_discover_type_float
    },
    {
        "discover_type_negative_float",
        Deserialize_discover_type_negative_float
    },
    {
        "discover_type_string",
        Deserialize_discover_type_string
    },
    {
        "discover_type_multiline_string",
        Deserialize_discover_type_multiline_string
    },
    {
        "discover_type_entity",
        Deserialize_discover_type_entity
    },
    {
        "discover_type_bool",
        Deserialize_discover_type_bool
    },
    {
        "discover_type_unknown",
        Deserialize_discover_type_unknown
    },
    {
        "discover_type_invalid",
        Deserialize_discover_type_invalid
    },
    {
        "opaque_struct",
        Deserialize_opaque_struct
    },
    {
        "opaque_struct_w_member",
        Deserialize_opaque_struct_w_member
    },
    {
        "opaque_struct_w_member_reverse",
        Deserialize_opaque_struct_w_member_reverse
    },
    {
        "struct_w_opaque_member",
        Deserialize_struct_w_opaque_member
    },
    {
        "opaque_string",
        Deserialize_opaque_string
    },
    {
        "opaque_entity",
        Deserialize_opaque_entity
    },
    {
        "struct_w_opaque_entity_member",
        Deserialize_struct_w_opaque_entity_member
    },
    {
        "opaque_vector_i32_0",
        Deserialize_opaque_vector_i32_0
    },
    {
        "opaque_vector_i32_2",
        Deserialize_opaque_vector_i32_2
    },
    {
        "opaque_vector_i32_0_into_2",
        Deserialize_opaque_vector_i32_0_into_2
    },
    {
        "opaque_vector_i32_1_into_2",
        Deserialize_opaque_vector_i32_1_into_2
    },
    {
        "opaque_vector_string_0",
        Deserialize_opaque_vector_string_0
    },
    {
        "opaque_vector_string_2",
        Deserialize_opaque_vector_string_2
    },
    {
        "opaque_vector_string_0_into_2",
        Deserialize_opaque_vector_string_0_into_2
    },
    {
        "opaque_vector_string_1_into_2",
        Deserialize_opaque_vector_string_1_into_2
    },
    {
        "opaque_vector_opaque_string_0",
        Deserialize_opaque_vector_opaque_string_0
    },
    {
        "opaque_vector_opaque_string_2",
        Deserialize_opaque_vector_opaque_string_2
    },
    {
        "opaque_vector_opaque_string_0_into_2",
        Deserialize_opaque_vector_opaque_string_0_into_2
    },
    {
        "opaque_vector_opaque_string_1_into_2",
        Deserialize_opaque_vector_opaque_string_1_into_2
    },
    {
        "opaque_vector_struct_0",
        Deserialize_opaque_vector_struct_0
    },
    {
        "opaque_vector_struct_2",
        Deserialize_opaque_vector_struct_2
    },
    {
        "opaque_vector_struct_0_into_2",
        Deserialize_opaque_vector_struct_0_into_2
    },
    {
        "opaque_vector_struct_1_into_2",
        Deserialize_opaque_vector_struct_1_into_2
    },
    {
        "map_i64_i32_0",
        Deserialize_map_i64_i32_0
    },
    {
        "map_i64_i32_2",
        Deserialize_map_i64_i32_2
    },
    {
        "map_i64_i32_2_into_2",
        Deserialize_map_i64_i32_2_into_2
    },
    {
        "map_i64_string_2",
        Deserialize_map_i64_string_2
    },
    {
        "map_entity_i32_2",
        Deserialize_map_entity_i32_2
    },
    {
        "map_i64_struct_2",
        Deserialize_map_i64_struct_2
    },
    {
        "struct_w_map_i64_i32",
        Deserialize_struct_w_map_i64_i32
    },
    {
        "map_bool_i32_2",
        Deserialize_map_bool_i32_2
    },
    {
        "map_char_i32_2",
        Deserialize_map_char_i32_2
    },
    {
        "map_i64_i32_negative_key",
        Deserialize_map_i64_i32_negative_key
    },
    {
        "map_u64_i32_2",
        Deserialize_map_u64_i32_2
    },
    {
        "map_enum_i32_2",
        Deserialize_map_enum_i32_2
    },
    {
        "map_bitmask_i32_2",
        Deserialize_map_bitmask_i32_2
    },
    {
        "map_bitmask_i32_multi_flag_key",
        Deserialize_map_bitmask_i32_multi_flag_key
    },
    {
        "map_i64_i32_expr_key",
        Deserialize_map_i64_i32_expr_key
    },
    {
        "map_i64_i32_var_key",
        Deserialize_map_i64_i32_var_key
    },
    {
        "vector_i32_w_key",
        Deserialize_vector_i32_w_key
    },
    {
        "value_i64",
        Deserialize_value_i64
    },
    {
        "value_negative_i64",
        Deserialize_value_negative_i64
    },
    {
        "value_f64",
        Deserialize_value_f64
    },
    {
        "value_bool",
        Deserialize_value_bool
    },
    {
        "value_string",
        Deserialize_value_string
    },
    {
        "value_entity",
        Deserialize_value_entity
    },
    {
        "value_expr",
        Deserialize_value_expr
    },
    {
        "value_w_type_u16",
        Deserialize_value_w_type_u16
    },
    {
        "value_w_type_f32",
        Deserialize_value_w_type_f32
    },
    {
        "value_w_type_string",
        Deserialize_value_w_type_string
    },
    {
        "value_w_type_struct",
        Deserialize_value_w_type_struct
    },
    {
        "value_w_type_vector",
        Deserialize_value_w_type_vector
    },
    {
        "value_assign_same_type",
        Deserialize_value_assign_same_type
    },
    {
        "value_assign_different_type",
        Deserialize_value_assign_different_type
    },
    {
        "struct_w_value",
        Deserialize_struct_w_value
    },
    {
        "struct_w_value_w_type",
        Deserialize_struct_w_value_w_type
    },
    {
        "struct_w_value_string",
        Deserialize_struct_w_value_string
    },
    {
        "value_unknown_type",
        Deserialize_value_unknown_type
    }
};

bake_test_case Include_testcases[] = {
    {
        "include_simple",
        Include_include_simple
    },
    {
        "include_cycle",
        Include_include_cycle
    },
    {
        "include_subdir",
        Include_include_subdir
    },
    {
        "include_missing_file",
        Include_include_missing_file
    },
    {
        "include_parent_dir_not_allowed",
        Include_include_parent_dir_not_allowed
    },
    {
        "include_relative_to_current_script",
        Include_include_relative_to_current_script
    },
    {
        "include_nested",
        Include_include_nested
    },
    {
        "include_managed_creates_script_entity",
        Include_include_managed_creates_script_entity
    },
    {
        "include_managed_skips_existing",
        Include_include_managed_skips_existing
    },
    {
        "include_managed_nested",
        Include_include_managed_nested
    },
    {
        "include_managed_unloaded_when_no_longer_included",
        Include_include_managed_unloaded_when_no_longer_included
    },
    {
        "include_managed_nested_unloaded_when_no_longer_included",
        Include_include_managed_nested_unloaded_when_no_longer_included
    },
    {
        "include_managed_removed_include_of_two",
        Include_include_managed_removed_include_of_two
    },
    {
        "include_managed_shared_kept_while_included",
        Include_include_managed_shared_kept_while_included
    },
    {
        "include_managed_loaded_directly_kept",
        Include_include_managed_loaded_directly_kept
    },
    {
        "include_managed_released_last_first",
        Include_include_managed_released_last_first
    },
    {
        "include_inline_does_not_create_script_entity",
        Include_include_inline_does_not_create_script_entity
    },
    {
        "include_rejects_absolute_unix_path",
        Include_include_rejects_absolute_unix_path
    },
    {
        "include_rejects_windows_drive_letter",
        Include_include_rejects_windows_drive_letter
    },
    {
        "include_with_line_comment",
        Include_include_with_line_comment
    },
    {
        "include_with_block_comment",
        Include_include_with_block_comment
    },
    {
        "include_not_allowed_in_template",
        Include_include_not_allowed_in_template
    },
    {
        "include_not_allowed_in_entity_scope",
        Include_include_not_allowed_in_entity_scope
    },
    {
        "include_not_allowed_in_with_scope",
        Include_include_not_allowed_in_with_scope
    },
    {
        "include_not_allowed_in_if_scope",
        Include_include_not_allowed_in_if_scope
    },
    {
        "include_not_allowed_in_for_scope",
        Include_include_not_allowed_in_for_scope
    },
    {
        "include_auto_appends_extension",
        Include_include_auto_appends_extension
    },
    {
        "include_auto_appends_extension_subdir",
        Include_include_auto_appends_extension_subdir
    },
    {
        "include_keeps_explicit_extension",
        Include_include_keeps_explicit_extension
    },
    {
        "include_auto_appends_extension_managed",
        Include_include_auto_appends_extension_managed
    },
    {
        "fopen_override_remaps_filename",
        Include_fopen_override_remaps_filename
    },
    {
        "include_managed_eval_error_logged",
        Include_include_managed_eval_error_logged
    },
    {
        "include_managed_eval_error_set_on_script",
        Include_include_managed_eval_error_set_on_script
    },
    {
        "include_using_not_visible_in_parent",
        Include_include_using_not_visible_in_parent
    },
    {
        "include_managed_using_not_visible_in_parent",
        Include_include_managed_using_not_visible_in_parent
    },
    {
        "include_managed_keeps_implicit_meta_in_parent",
        Include_include_managed_keeps_implicit_meta_in_parent
    },
    {
        "include_keeps_implicit_meta_in_parent",
        Include_include_keeps_implicit_meta_in_parent
    },
    {
        "include_forward_ref_to_later_include_is_retried",
        Include_include_forward_ref_to_later_include_is_retried
    },
    {
        "const_does_not_cross_include",
        Include_const_does_not_cross_include
    },
    {
        "export_const_in_scope_crosses_include",
        Include_export_const_in_scope_crosses_include
    },
    {
        "include_forward_ref_to_later_include_inline",
        Include_include_forward_ref_to_later_include_inline
    },
    {
        "include_forward_ref_to_nested_later_include",
        Include_include_forward_ref_to_nested_later_include
    },
    {
        "include_forward_ref_from_nested_include",
        Include_include_forward_ref_from_nested_include
    },
    {
        "include_forward_ref_chain_requires_multiple_passes",
        Include_include_forward_ref_chain_requires_multiple_passes
    },
    {
        "include_forward_ref_never_resolved_reports_error",
        Include_include_forward_ref_never_resolved_reports_error
    },
    {
        "include_mutually_recursive_fns_reports_error",
        Include_include_mutually_recursive_fns_reports_error
    },
    {
        "include_forward_ref_never_resolved_inline_reports_error",
        Include_include_forward_ref_never_resolved_inline_reports_error
    },
    {
        "include_diamond_evaluates_shared_once",
        Include_include_diamond_evaluates_shared_once
    },
    {
        "include_diamond_forward_ref_is_retried",
        Include_include_diamond_forward_ref_is_retried
    },
    {
        "include_forward_ref_to_struct_in_later_include",
        Include_include_forward_ref_to_struct_in_later_include
    },
    {
        "include_forward_ref_to_const_in_later_include",
        Include_include_forward_ref_to_const_in_later_include
    },
    {
        "include_forward_ref_to_entity_in_later_include",
        Include_include_forward_ref_to_entity_in_later_include
    },
    {
        "include_retried_script_keeps_scope_and_components",
        Include_include_retried_script_keeps_scope_and_components
    },
    {
        "include_error_reports_failing_file",
        Include_include_error_reports_failing_file
    },
    {
        "include_parse_error_sets_error_on_parent",
        Include_include_parse_error_sets_error_on_parent
    },
    {
        "include_parse_error_logs_error",
        Include_include_parse_error_logs_error
    },
    {
        "include_eval_error_sets_error_on_parent",
        Include_include_eval_error_sets_error_on_parent
    },
    {
        "include_nested_parse_error_sets_error_on_parent",
        Include_include_nested_parse_error_sets_error_on_parent
    },
    {
        "include_parse_error_run_file_fails",
        Include_include_parse_error_run_file_fails
    },
    {
        "include_nested_index_parse_error_sets_error_on_parent",
        Include_include_nested_index_parse_error_sets_error_on_parent
    },
    {
        "include_nested_error_reports_position",
        Include_include_nested_error_reports_position
    },
    {
        "include_error_in_large_file_reports_position",
        Include_include_error_in_large_file_reports_position
    },
    {
        "include_missing_file_managed_sets_error_on_parent",
        Include_include_missing_file_managed_sets_error_on_parent
    },
    {
        "include_nested_manifest_w_cross_file_refs",
        Include_include_nested_manifest_w_cross_file_refs
    },
    {
        "include_diamond_absolute_path_evaluates_shared_once",
        Include_include_diamond_absolute_path_evaluates_shared_once
    },
    {
        "include_absolute_path_template_from_shared_include",
        Include_include_absolute_path_template_from_shared_include
    },
    {
        "include_absolute_path_unresolved_refs_no_infinite_loop",
        Include_include_absolute_path_unresolved_refs_no_infinite_loop
    },
    {
        "include_w_semicolon",
        Include_include_w_semicolon
    },
    {
        "include_wo_trailing_newline",
        Include_include_wo_trailing_newline
    },
    {
        "include_managed_named_after_script_entity",
        Include_include_managed_named_after_script_entity
    },
    {
        "include_managed_missing_file_no_orphan_entity",
        Include_include_managed_missing_file_no_orphan_entity
    },
    {
        "include_managed_missing_file_w_other_include_sets_error",
        Include_include_managed_missing_file_w_other_include_sets_error
    },
    {
        "include_managed_same_relative_path_different_dir",
        Include_include_managed_same_relative_path_different_dir
    },
    {
        "include_template_waits_for_component_on_entity",
        Include_include_template_waits_for_component_on_entity
    },
    {
        "include_waits_for_component_on_entity",
        Include_include_waits_for_component_on_entity
    },
    {
        "include_error_not_masked_by_forward_ref",
        Include_include_error_not_masked_by_forward_ref
    },
    {
        "include_managed_reload_include_reevaluates_sibling",
        Include_include_managed_reload_include_reevaluates_sibling
    },
    {
        "include_managed_reload_parent_keeps_loaded_include",
        Include_include_managed_reload_parent_keeps_loaded_include
    },
    {
        "include_managed_reload_include_restores_children_of_sibling",
        Include_include_managed_reload_include_restores_children_of_sibling
    },
    {
        "include_managed_unloaded_when_includer_deleted",
        Include_include_managed_unloaded_when_includer_deleted
    },
    {
        "include_managed_shared_kept_while_other_includer_alive",
        Include_include_managed_shared_kept_while_other_includer_alive
    },
    {
        "include_managed_invalid_entity_path_fails",
        Include_include_managed_invalid_entity_path_fails
    },
    {
        "include_managed_builtin_scope_fails",
        Include_include_managed_builtin_scope_fails
    }
};

bake_test_case Fuzzing_testcases[] = {
    {
        "1",
        Fuzzing_1
    },
    {
        "2",
        Fuzzing_2
    },
    {
        "3",
        Fuzzing_3
    },
    {
        "4",
        Fuzzing_4
    },
    {
        "5",
        Fuzzing_5
    },
    {
        "6",
        Fuzzing_6
    },
    {
        "7",
        Fuzzing_7
    },
    {
        "8",
        Fuzzing_8
    },
    {
        "9",
        Fuzzing_9
    },
    {
        "10",
        Fuzzing_10
    },
    {
        "11",
        Fuzzing_11
    },
    {
        "12",
        Fuzzing_12
    },
    {
        "13",
        Fuzzing_13
    },
    {
        "14",
        Fuzzing_14
    },
    {
        "15",
        Fuzzing_15
    },
    {
        "16",
        Fuzzing_16
    },
    {
        "17",
        Fuzzing_17
    },
    {
        "18",
        Fuzzing_18
    },
    {
        "19",
        Fuzzing_19
    },
    {
        "20",
        Fuzzing_20
    },
    {
        "21",
        Fuzzing_21
    },
    {
        "22",
        Fuzzing_22
    },
    {
        "23",
        Fuzzing_23
    },
    {
        "24",
        Fuzzing_24
    },
    {
        "25",
        Fuzzing_25
    },
    {
        "26",
        Fuzzing_26
    },
    {
        "27",
        Fuzzing_27
    },
    {
        "28",
        Fuzzing_28
    },
    {
        "29",
        Fuzzing_29
    },
    {
        "30",
        Fuzzing_30
    },
    {
        "31",
        Fuzzing_31
    },
    {
        "32",
        Fuzzing_32
    },
    {
        "33",
        Fuzzing_33
    },
    {
        "34",
        Fuzzing_34
    },
    {
        "35",
        Fuzzing_35
    },
    {
        "36",
        Fuzzing_36
    },
    {
        "37",
        Fuzzing_37
    },
    {
        "38",
        Fuzzing_38
    },
    {
        "39",
        Fuzzing_39
    },
    {
        "40",
        Fuzzing_40
    },
    {
        "41",
        Fuzzing_41
    },
    {
        "42",
        Fuzzing_42
    },
    {
        "43",
        Fuzzing_43
    },
    {
        "44",
        Fuzzing_44
    },
    {
        "45",
        Fuzzing_45
    },
    {
        "46",
        Fuzzing_46
    },
    {
        "47",
        Fuzzing_47
    },
    {
        "48",
        Fuzzing_48
    },
    {
        "49",
        Fuzzing_49
    },
    {
        "50",
        Fuzzing_50
    },
    {
        "51",
        Fuzzing_51
    },
    {
        "52",
        Fuzzing_52
    },
    {
        "53",
        Fuzzing_53
    },
    {
        "54",
        Fuzzing_54
    },
    {
        "55",
        Fuzzing_55
    },
    {
        "56",
        Fuzzing_56
    },
    {
        "57",
        Fuzzing_57
    },
    {
        "58",
        Fuzzing_58
    },
    {
        "59",
        Fuzzing_59
    },
    {
        "60",
        Fuzzing_60
    },
    {
        "61",
        Fuzzing_61
    },
    {
        "62",
        Fuzzing_62
    },
    {
        "63",
        Fuzzing_63
    },
    {
        "64",
        Fuzzing_64
    },
    {
        "65",
        Fuzzing_65
    },
    {
        "66",
        Fuzzing_66
    },
    {
        "67",
        Fuzzing_67
    },
    {
        "68",
        Fuzzing_68
    },
    {
        "69",
        Fuzzing_69
    },
    {
        "70",
        Fuzzing_70
    },
    {
        "71",
        Fuzzing_71
    },
    {
        "72",
        Fuzzing_72
    },
    {
        "73",
        Fuzzing_73
    },
    {
        "74",
        Fuzzing_74
    },
    {
        "75",
        Fuzzing_75
    },
    {
        "76",
        Fuzzing_76
    },
    {
        "77",
        Fuzzing_77
    },
    {
        "78",
        Fuzzing_78
    },
    {
        "79",
        Fuzzing_79
    },
    {
        "80",
        Fuzzing_80
    },
    {
        "81",
        Fuzzing_81
    },
    {
        "82",
        Fuzzing_82
    },
    {
        "83",
        Fuzzing_83
    },
    {
        "84",
        Fuzzing_84
    },
    {
        "85",
        Fuzzing_85
    },
    {
        "86",
        Fuzzing_86
    },
    {
        "87",
        Fuzzing_87
    },
    {
        "88",
        Fuzzing_88
    },
    {
        "89",
        Fuzzing_89
    },
    {
        "90",
        Fuzzing_90
    },
    {
        "91",
        Fuzzing_91
    },
    {
        "92",
        Fuzzing_92
    },
    {
        "93",
        Fuzzing_93
    },
    {
        "94",
        Fuzzing_94
    },
    {
        "95",
        Fuzzing_95
    },
    {
        "96",
        Fuzzing_96
    },
    {
        "97",
        Fuzzing_97
    },
    {
        "98",
        Fuzzing_98
    },
    {
        "99",
        Fuzzing_99
    },
    {
        "100",
        Fuzzing_100
    },
    {
        "101",
        Fuzzing_101
    },
    {
        "102",
        Fuzzing_102
    },
    {
        "103",
        Fuzzing_103
    },
    {
        "104",
        Fuzzing_104
    },
    {
        "105",
        Fuzzing_105
    },
    {
        "106",
        Fuzzing_106
    },
    {
        "107",
        Fuzzing_107
    },
    {
        "108",
        Fuzzing_108
    },
    {
        "109",
        Fuzzing_109
    },
    {
        "110",
        Fuzzing_110
    },
    {
        "111",
        Fuzzing_111
    },
    {
        "112",
        Fuzzing_112
    },
    {
        "113",
        Fuzzing_113
    },
    {
        "114",
        Fuzzing_114
    },
    {
        "115",
        Fuzzing_115
    },
    {
        "116",
        Fuzzing_116
    },
    {
        "117",
        Fuzzing_117
    },
    {
        "118",
        Fuzzing_118
    },
    {
        "119",
        Fuzzing_119
    },
    {
        "120",
        Fuzzing_120
    },
    {
        "121",
        Fuzzing_121
    },
    {
        "122",
        Fuzzing_122
    },
    {
        "123",
        Fuzzing_123
    },
    {
        "124",
        Fuzzing_124
    },
    {
        "125",
        Fuzzing_125
    },
    {
        "126",
        Fuzzing_126
    },
    {
        "127",
        Fuzzing_127
    },
    {
        "128",
        Fuzzing_128
    },
    {
        "129",
        Fuzzing_129
    },
    {
        "130",
        Fuzzing_130
    },
    {
        "131",
        Fuzzing_131
    },
    {
        "132",
        Fuzzing_132
    },
    {
        "133",
        Fuzzing_133
    },
    {
        "134",
        Fuzzing_134
    },
    {
        "135",
        Fuzzing_135
    },
    {
        "136",
        Fuzzing_136
    },
    {
        "137",
        Fuzzing_137
    },
    {
        "138",
        Fuzzing_138
    },
    {
        "140",
        Fuzzing_140
    },
    {
        "141",
        Fuzzing_141
    },
    {
        "144",
        Fuzzing_144
    },
    {
        "145",
        Fuzzing_145
    },
    {
        "146",
        Fuzzing_146
    },
    {
        "147",
        Fuzzing_147
    },
    {
        "149",
        Fuzzing_149
    },
    {
        "150",
        Fuzzing_150
    },
    {
        "rerun_empty_struct_in_use",
        Fuzzing_rerun_empty_struct_in_use
    },
    {
        "rerun_derived_template_in_use",
        Fuzzing_rerun_derived_template_in_use
    },
    {
        "rerun_derived_template_w_prop_override_in_use",
        Fuzzing_rerun_derived_template_w_prop_override_in_use
    },
    {
        "template_prop_w_default_of_non_type",
        Fuzzing_template_prop_w_default_of_non_type
    },
    {
        "struct_member_w_integer_type",
        Fuzzing_struct_member_w_integer_type
    },
    {
        "struct_member_w_integer_type_generation",
        Fuzzing_struct_member_w_integer_type_generation
    },
    {
        "struct_member_initializer_w_integer_type",
        Fuzzing_struct_member_initializer_w_integer_type
    },
    {
        "enum_w_integer_underlying_type",
        Fuzzing_enum_w_integer_underlying_type
    },
    {
        "entity_w_wildcard_kind",
        Fuzzing_entity_w_wildcard_kind
    },
    {
        "ast_to_str_empty_quoted_identifier",
        Fuzzing_ast_to_str_empty_quoted_identifier
    },
    {
        "struct_member_w_alive_non_type",
        Fuzzing_struct_member_w_alive_non_type
    },
    {
        "set_component_on_entity_id_zero",
        Fuzzing_set_component_on_entity_id_zero
    },
    {
        "set_member_on_invalid_anonymous_id",
        Fuzzing_set_member_on_invalid_anonymous_id
    },
    {
        "entity_kind_parent",
        Fuzzing_entity_kind_parent
    },
    {
        "enum_duplicate_constant_w_underlying_type",
        Fuzzing_enum_duplicate_constant_w_underlying_type
    },
    {
        "export_const_new_w_unresolved_var",
        Fuzzing_export_const_new_w_unresolved_var
    },
    {
        "export_mut_new_w_unresolved_var",
        Fuzzing_export_mut_new_w_unresolved_var
    },
    {
        "export_const_new_w_unresolved_var_in_child",
        Fuzzing_export_const_new_w_unresolved_var_in_child
    },
    {
        "export_const_new_w_unresolved_pair_var",
        Fuzzing_export_const_new_w_unresolved_pair_var
    }
};

bake_test_case Refs_testcases[] = {
    {
        "ref_in_component_initializer",
        Refs_ref_in_component_initializer
    },
    {
        "ref_in_const_var",
        Refs_ref_in_const_var
    },
    {
        "ref_in_with_initializer",
        Refs_ref_in_with_initializer
    },
    {
        "ref_in_match_expr",
        Refs_ref_in_match_expr
    },
    {
        "ref_in_if_expr",
        Refs_ref_in_if_expr
    },
    {
        "ref_in_for_expr",
        Refs_ref_in_for_expr
    },
    {
        "non_managed_script_no_update",
        Refs_non_managed_script_no_update
    },
    {
        "set_after_managed_script_deleted",
        Refs_set_after_managed_script_deleted
    },
    {
        "global_mut_var_in_component_initializer",
        Refs_global_mut_var_in_component_initializer
    },
    {
        "global_mut_var_in_with_initializer",
        Refs_global_mut_var_in_with_initializer
    },
    {
        "global_mut_var_in_match_expr",
        Refs_global_mut_var_in_match_expr
    },
    {
        "global_mut_var_in_if_expr",
        Refs_global_mut_var_in_if_expr
    },
    {
        "global_mut_var_in_for_expr",
        Refs_global_mut_var_in_for_expr
    },
    {
        "global_const_var_non_managed_script_no_update",
        Refs_global_const_var_non_managed_script_no_update
    },
    {
        "global_mut_var_non_managed_script_no_update",
        Refs_global_mut_var_non_managed_script_no_update
    },
    {
        "global_mut_var_set_after_managed_script_deleted",
        Refs_global_mut_var_set_after_managed_script_deleted
    },
    {
        "global_mut_var_modified",
        Refs_global_mut_var_modified
    },
    {
        "ref_in_function",
        Refs_ref_in_function
    },
    {
        "global_mut_var_in_function",
        Refs_global_mut_var_in_function
    },
    {
        "ref_in_new_expr",
        Refs_ref_in_new_expr
    },
    {
        "global_mut_var_in_new_expr",
        Refs_global_mut_var_in_new_expr
    },
    {
        "ref_in_function_in_new_expr",
        Refs_ref_in_function_in_new_expr
    },
    {
        "global_mut_var_in_function_in_new_expr",
        Refs_global_mut_var_in_function_in_new_expr
    },
    {
        "ref_in_script_function_body",
        Refs_ref_in_script_function_body
    },
    {
        "global_mut_var_in_script_function_body",
        Refs_global_mut_var_in_script_function_body
    },
    {
        "ref_assigned_to_component",
        Refs_ref_assigned_to_component
    },
    {
        "global_mut_var_assigned_to_component",
        Refs_global_mut_var_assigned_to_component
    },
    {
        "reeval_hierarchy",
        Refs_reeval_hierarchy
    },
    {
        "reeval_prefab_in_branch",
        Refs_reeval_prefab_in_branch
    },
    {
        "progress_reeval_prefab_w_isa_observer",
        Refs_progress_reeval_prefab_w_isa_observer
    },
    {
        "reeval_prefab_delete_with_inherited_component",
        Refs_reeval_prefab_delete_with_inherited_component
    },
    {
        "ref_in_template_not_instantiated",
        Refs_ref_in_template_not_instantiated
    },
    {
        "template_ref_observer_lifecycle",
        Refs_template_ref_observer_lifecycle
    },
    {
        "ref_in_template_component_initializer",
        Refs_ref_in_template_component_initializer
    },
    {
        "multiple_refs_in_template_initializer_dont_reeval_others",
        Refs_multiple_refs_in_template_initializer_dont_reeval_others
    },
    {
        "multiple_refs_in_template_const_dont_reeval_others",
        Refs_multiple_refs_in_template_const_dont_reeval_others
    },
    {
        "multiple_refs_in_template_const_dont_reeval_others_deferred",
        Refs_multiple_refs_in_template_const_dont_reeval_others_deferred
    },
    {
        "ref_in_template_with_initializer",
        Refs_ref_in_template_with_initializer
    },
    {
        "ref_in_template_match_expr",
        Refs_ref_in_template_match_expr
    },
    {
        "ref_in_template_if_expr",
        Refs_ref_in_template_if_expr
    },
    {
        "ref_in_template_for_expr",
        Refs_ref_in_template_for_expr
    },
    {
        "ref_in_template_function",
        Refs_ref_in_template_function
    },
    {
        "ref_in_template_new_expr",
        Refs_ref_in_template_new_expr
    },
    {
        "ref_in_template_function_in_new_expr",
        Refs_ref_in_template_function_in_new_expr
    },
    {
        "ref_in_template_script_function_body",
        Refs_ref_in_template_script_function_body
    },
    {
        "ref_in_template_assigned_to_component",
        Refs_ref_in_template_assigned_to_component
    },
    {
        "global_const_var_in_template_component_initializer",
        Refs_global_const_var_in_template_component_initializer
    },
    {
        "global_mut_var_in_template_component_initializer",
        Refs_global_mut_var_in_template_component_initializer
    },
    {
        "global_const_var_in_template_with_initializer",
        Refs_global_const_var_in_template_with_initializer
    },
    {
        "global_mut_var_in_template_with_initializer",
        Refs_global_mut_var_in_template_with_initializer
    },
    {
        "global_const_var_in_template_match_expr",
        Refs_global_const_var_in_template_match_expr
    },
    {
        "global_mut_var_in_template_match_expr",
        Refs_global_mut_var_in_template_match_expr
    },
    {
        "global_const_var_in_template_if_expr",
        Refs_global_const_var_in_template_if_expr
    },
    {
        "global_mut_var_in_template_if_expr",
        Refs_global_mut_var_in_template_if_expr
    },
    {
        "global_const_var_in_template_for_expr",
        Refs_global_const_var_in_template_for_expr
    },
    {
        "global_mut_var_in_template_for_expr",
        Refs_global_mut_var_in_template_for_expr
    },
    {
        "global_const_var_in_template_function",
        Refs_global_const_var_in_template_function
    },
    {
        "global_mut_var_in_template_function",
        Refs_global_mut_var_in_template_function
    },
    {
        "global_const_var_in_template_new_expr",
        Refs_global_const_var_in_template_new_expr
    },
    {
        "global_mut_var_in_template_new_expr",
        Refs_global_mut_var_in_template_new_expr
    },
    {
        "global_const_var_in_template_function_in_new_expr",
        Refs_global_const_var_in_template_function_in_new_expr
    },
    {
        "global_mut_var_in_template_function_in_new_expr",
        Refs_global_mut_var_in_template_function_in_new_expr
    },
    {
        "global_mut_var_in_template_script_function_body",
        Refs_global_mut_var_in_template_script_function_body
    },
    {
        "global_const_var_in_template_assigned_to_component",
        Refs_global_const_var_in_template_assigned_to_component
    },
    {
        "global_mut_var_in_template_assigned_to_component",
        Refs_global_mut_var_in_template_assigned_to_component
    },
    {
        "this_ref_in_template_component_initializer",
        Refs_this_ref_in_template_component_initializer
    },
    {
        "this_ref_in_template_with_initializer",
        Refs_this_ref_in_template_with_initializer
    },
    {
        "this_ref_in_template_match_expr",
        Refs_this_ref_in_template_match_expr
    },
    {
        "this_ref_in_template_if_expr",
        Refs_this_ref_in_template_if_expr
    },
    {
        "this_ref_in_template_for_expr",
        Refs_this_ref_in_template_for_expr
    },
    {
        "this_ref_in_template_function",
        Refs_this_ref_in_template_function
    },
    {
        "this_ref_in_template_new_expr",
        Refs_this_ref_in_template_new_expr
    },
    {
        "this_ref_in_template_function_in_new_expr",
        Refs_this_ref_in_template_function_in_new_expr
    },
    {
        "this_ref_in_template_assigned_to_component",
        Refs_this_ref_in_template_assigned_to_component
    },
    {
        "template_this_ref_observer_lifecycle",
        Refs_template_this_ref_observer_lifecycle
    },
    {
        "prop_ref_in_template_component_initializer",
        Refs_prop_ref_in_template_component_initializer
    },
    {
        "prop_ref_in_template_with_initializer",
        Refs_prop_ref_in_template_with_initializer
    },
    {
        "prop_ref_in_template_match_expr",
        Refs_prop_ref_in_template_match_expr
    },
    {
        "prop_ref_in_template_if_expr",
        Refs_prop_ref_in_template_if_expr
    },
    {
        "prop_ref_in_template_for_expr",
        Refs_prop_ref_in_template_for_expr
    },
    {
        "prop_ref_in_template_function",
        Refs_prop_ref_in_template_function
    },
    {
        "prop_ref_in_template_new_expr",
        Refs_prop_ref_in_template_new_expr
    },
    {
        "prop_ref_in_template_function_in_new_expr",
        Refs_prop_ref_in_template_function_in_new_expr
    },
    {
        "prop_ref_in_template_assigned_to_component",
        Refs_prop_ref_in_template_assigned_to_component
    },
    {
        "template_prop_ref_observer_lifecycle",
        Refs_template_prop_ref_observer_lifecycle
    },
    {
        "template_prop_ref_retarget",
        Refs_template_prop_ref_retarget
    },
    {
        "global_const_var_declared_in_same_script",
        Refs_global_const_var_declared_in_same_script
    },
    {
        "global_mut_var_declared_in_same_script",
        Refs_global_mut_var_declared_in_same_script
    },
    {
        "global_const_var_declared_in_same_script_w_fn",
        Refs_global_const_var_declared_in_same_script_w_fn
    },
    {
        "global_mut_var_declared_in_same_script_w_fn",
        Refs_global_mut_var_declared_in_same_script_w_fn
    },
    {
        "global_mut_var_declared_in_same_script_w_fn_other_script",
        Refs_global_mut_var_declared_in_same_script_w_fn_other_script
    },
    {
        "global_mut_var_declared_in_same_script_w_fn_other_script_w_implicit_var",
        Refs_global_mut_var_declared_in_same_script_w_fn_other_script_w_implicit_var
    },
    {
        "global_mut_var_declared_in_same_script_w_fn_other_scripts",
        Refs_global_mut_var_declared_in_same_script_w_fn_other_scripts
    },
    {
        "global_mut_var_declared_in_same_script_w_fn_other_scripts_w_implicit_var",
        Refs_global_mut_var_declared_in_same_script_w_fn_other_scripts_w_implicit_var
    },
    {
        "global_mut_var_in_scoped_function_other_script",
        Refs_global_mut_var_in_scoped_function_other_script
    },
    {
        "ref_declared_in_same_script",
        Refs_ref_declared_in_same_script
    },
    {
        "ref_declared_in_same_script_w_fn",
        Refs_ref_declared_in_same_script_w_fn
    },
    {
        "ref_declared_in_same_script_w_fn_other_script",
        Refs_ref_declared_in_same_script_w_fn_other_script
    },
    {
        "ref_declared_in_same_script_w_fn_other_scripts",
        Refs_ref_declared_in_same_script_w_fn_other_scripts
    },
    {
        "global_const_var_declared_in_same_script_w_template",
        Refs_global_const_var_declared_in_same_script_w_template
    },
    {
        "global_mut_var_declared_in_same_script_w_template",
        Refs_global_mut_var_declared_in_same_script_w_template
    },
    {
        "reeval_instantiates_template_w_global_mut_var_ref",
        Refs_reeval_instantiates_template_w_global_mut_var_ref
    },
    {
        "global_mut_var_modified_twice",
        Refs_global_mut_var_modified_twice
    },
    {
        "global_const_var_and_mut_var_in_same_expr",
        Refs_global_const_var_and_mut_var_in_same_expr
    },
    {
        "global_mut_var_declared_in_same_script_modified",
        Refs_global_mut_var_declared_in_same_script_modified
    },
    {
        "global_mut_var_declared_in_same_script_reacts",
        Refs_global_mut_var_declared_in_same_script_reacts
    },
    {
        "two_global_mut_vars_declared_in_same_script",
        Refs_two_global_mut_vars_declared_in_same_script
    },
    {
        "global_mut_var_declared_in_same_script_modified_deferred",
        Refs_global_mut_var_declared_in_same_script_modified_deferred
    },
    {
        "global_mut_var_declared_in_same_script_modified_in_system",
        Refs_global_mut_var_declared_in_same_script_modified_in_system
    },
    {
        "global_mut_var_modified_in_system_other_script",
        Refs_global_mut_var_modified_in_system_other_script
    },
    {
        "reeval_during_script_preserves_using",
        Refs_reeval_during_script_preserves_using
    },
    {
        "has_component_ref",
        Refs_has_component_ref
    },
    {
        "has_tag_ref",
        Refs_has_tag_ref
    },
    {
        "has_pair_ref",
        Refs_has_pair_ref
    },
    {
        "has_singleton_ref",
        Refs_has_singleton_ref
    },
    {
        "has_singleton_pair_ref",
        Refs_has_singleton_pair_ref
    },
    {
        "has_ref_in_const_var",
        Refs_has_ref_in_const_var
    },
    {
        "has_ref_in_template_component_initializer",
        Refs_has_ref_in_template_component_initializer
    },
    {
        "has_ref_and_value_ref_same_component",
        Refs_has_ref_and_value_ref_same_component
    },
    {
        "wait_for_unresolved_tag",
        Refs_wait_for_unresolved_tag
    },
    {
        "wait_for_unresolved_component",
        Refs_wait_for_unresolved_component
    },
    {
        "wait_for_component_on_entity",
        Refs_wait_for_component_on_entity
    },
    {
        "wait_for_unresolved_entity_then_component",
        Refs_wait_for_unresolved_entity_then_component
    },
    {
        "wait_for_unresolved_entity_w_component_set_before_name",
        Refs_wait_for_unresolved_entity_w_component_set_before_name
    },
    {
        "wait_for_unresolved_const_type",
        Refs_wait_for_unresolved_const_type
    },
    {
        "wait_for_multiple_unresolved_refs",
        Refs_wait_for_multiple_unresolved_refs
    },
    {
        "wait_for_unresolved_component_entity_named_first",
        Refs_wait_for_unresolved_component_entity_named_first
    },
    {
        "delete_script_while_waiting",
        Refs_delete_script_while_waiting
    },
    {
        "wait_for_has_unresolved_component",
        Refs_wait_for_has_unresolved_component
    },
    {
        "wait_for_has_unresolved_entity",
        Refs_wait_for_has_unresolved_entity
    },
    {
        "has_ref_resolve_observer_on_add",
        Refs_has_ref_resolve_observer_on_add
    },
    {
        "update_script_during_ref_eval",
        Refs_update_script_during_ref_eval
    },
    {
        "delete_script_during_ref_eval",
        Refs_delete_script_during_ref_eval
    },
    {
        "interpolated_string_w_query_unresolved_identifier",
        Refs_interpolated_string_w_query_unresolved_identifier
    },
    {
        "error_ref_to_component_of_failed_script",
        Refs_error_ref_to_component_of_failed_script
    }
};

bake_test_case Query_testcases[] = {
    {
        "one_term",
        Query_one_term
    },
    {
        "multiple_terms",
        Query_multiple_terms
    },
    {
        "multiline",
        Query_multiline
    },
    {
        "pair",
        Query_pair
    },
    {
        "not_term",
        Query_not_term
    },
    {
        "optional_term_present",
        Query_optional_term_present
    },
    {
        "optional_term_absent",
        Query_optional_term_absent
    },
    {
        "malformed_expr",
        Query_malformed_expr
    },
    {
        "missing_scope_close",
        Query_missing_scope_close
    },
    {
        "empty_expr",
        Query_empty_expr
    },
    {
        "unresolved_name",
        Query_unresolved_name
    },
    {
        "wait_for_unresolved_name",
        Query_wait_for_unresolved_name
    },
    {
        "update_w_partial_name",
        Query_update_w_partial_name
    },
    {
        "query_as_member_name",
        Query_query_as_member_name
    },
    {
        "query_as_entity_name",
        Query_query_as_entity_name
    },
    {
        "for_entity_and_two_fields",
        Query_for_entity_and_two_fields
    },
    {
        "for_two_fields",
        Query_for_two_fields
    },
    {
        "for_tag_query",
        Query_for_tag_query
    },
    {
        "for_paren_vars",
        Query_for_paren_vars
    },
    {
        "for_wrong_var_count",
        Query_for_wrong_var_count
    },
    {
        "for_tag_query_wrong_var_count",
        Query_for_tag_query_wrong_var_count
    },
    {
        "for_assign_to_value",
        Query_for_assign_to_value
    },
    {
        "for_assign_to_member",
        Query_for_assign_to_member
    },
    {
        "for_continue",
        Query_for_continue
    },
    {
        "for_break",
        Query_for_break
    },
    {
        "for_body_adds_to_iterated_table",
        Query_for_body_adds_to_iterated_table
    },
    {
        "for_paren_vars_many",
        Query_for_paren_vars_many
    },
    {
        "for_bracket_vars",
        Query_for_bracket_vars
    },
    {
        "unbound_var",
        Query_unbound_var
    },
    {
        "if_true",
        Query_if_true
    },
    {
        "if_false",
        Query_if_false
    },
    {
        "if_not",
        Query_if_not
    },
    {
        "if_and_or",
        Query_if_and_or
    },
    {
        "const_from_query",
        Query_const_from_query
    },
    {
        "if_in_template",
        Query_if_in_template
    },
    {
        "scope",
        Query_scope
    },
    {
        "redeclare",
        Query_redeclare
    },
    {
        "identifier_name",
        Query_identifier_name
    },
    {
        "using",
        Query_using
    },
    {
        "ast_to_str",
        Query_ast_to_str
    },
    {
        "bind_const",
        Query_bind_const
    },
    {
        "bind_prop",
        Query_bind_prop
    },
    {
        "bind_loop_var",
        Query_bind_loop_var
    },
    {
        "bind_src",
        Query_bind_src
    },
    {
        "bind_unset",
        Query_bind_unset
    },
    {
        "bind_not_entity",
        Query_bind_not_entity
    },
    {
        "bind_var_twice",
        Query_bind_var_twice
    },
    {
        "bind_too_many_vars",
        Query_bind_too_many_vars
    },
    {
        "reactive_bind_src",
        Query_reactive_bind_src
    },
    {
        "reactive_bind_first",
        Query_reactive_bind_first
    },
    {
        "comments_and_strings",
        Query_comments_and_strings
    },
    {
        "nested_braces",
        Query_nested_braces
    },
    {
        "for_member_value_term",
        Query_for_member_value_term
    },
    {
        "for_member_value_term_and_component",
        Query_for_member_value_term_and_component
    },
    {
        "update_script_w_query",
        Query_update_script_w_query
    },
    {
        "update_script_w_query_template_and_child",
        Query_update_script_w_query_template_and_child
    },
    {
        "query_stmt_in_interpolated_string_w_traversal",
        Query_query_stmt_in_interpolated_string_w_traversal
    },
    {
        "self_up_traversal",
        Query_self_up_traversal
    },
    {
        "var_set_to_wildcard_matches_non_fragmenting_target",
        Query_var_set_to_wildcard_matches_non_fragmenting_target
    },
    {
        "auto_override_term_cached_table_delete",
        Query_auto_override_term_cached_table_delete
    },
    {
        "not_toggle_term_cached_table_delete",
        Query_not_toggle_term_cached_table_delete
    },
    {
        "for_field_after_body_grows_table",
        Query_for_field_after_body_grows_table
    },
    {
        "for_bind_non_copyable_field",
        Query_for_bind_non_copyable_field
    },
    {
        "childof_term_cached_parent_table_delete",
        Query_childof_term_cached_parent_table_delete
    }
};

bake_test_case Reactivity_testcases[] = {
    {
        "template_rerun_by_other_script_keeps_children",
        Reactivity_template_rerun_by_other_script_keeps_children
    },
    {
        "template_rerun_of_deleted_entity_row",
        Reactivity_template_rerun_of_deleted_entity_row
    },
    {
        "count_array_is_reactive",
        Reactivity_count_array_is_reactive
    },
    {
        "count_inline_array_is_reactive",
        Reactivity_count_inline_array_is_reactive
    },
    {
        "count_range_is_reactive",
        Reactivity_count_range_is_reactive
    },
    {
        "count_vector_is_reactive",
        Reactivity_count_vector_is_reactive
    },
    {
        "count_map_is_reactive",
        Reactivity_count_map_is_reactive
    },
    {
        "count_template_prop_is_reactive",
        Reactivity_count_template_prop_is_reactive
    },
    {
        "external_inputs_are_isolated",
        Reactivity_external_inputs_are_isolated
    },
    {
        "script_update_recreates_observers",
        Reactivity_script_update_recreates_observers
    },
    {
        "annotation_follows_dependent_statement",
        Reactivity_annotation_follows_dependent_statement
    },
    {
        "reentrant_input_change_is_reevaluated",
        Reactivity_reentrant_input_change_is_reevaluated
    },
    {
        "failed_update_is_atomic",
        Reactivity_failed_update_is_atomic
    },
    {
        "extern_variables_are_isolated",
        Reactivity_extern_variables_are_isolated
    },
    {
        "const_dependency_is_transitive",
        Reactivity_const_dependency_is_transitive
    },
    {
        "if_inherits_branch_dependencies",
        Reactivity_if_inherits_branch_dependencies
    },
    {
        "if_cleans_up_entities",
        Reactivity_if_cleans_up_entities
    },
    {
        "if_branch_flip_same_entity",
        Reactivity_if_branch_flip_same_entity
    },
    {
        "mutual_component_refs_converge",
        Reactivity_mutual_component_refs_converge
    },
    {
        "cross_referencing_templates_resolve",
        Reactivity_cross_referencing_templates_resolve
    },
    {
        "if_cleans_up_components",
        Reactivity_if_cleans_up_components
    },
    {
        "if_cleans_up_singleton_component",
        Reactivity_if_cleans_up_singleton_component
    },
    {
        "mutually_exclusive_component_owner",
        Reactivity_mutually_exclusive_component_owner
    },
    {
        "mutually_exclusive_component_owner_three_branches",
        Reactivity_mutually_exclusive_component_owner_three_branches
    },
    {
        "non_exclusive_component_owner_fails",
        Reactivity_non_exclusive_component_owner_fails
    },
    {
        "template_non_exclusive_component_owner_fails",
        Reactivity_template_non_exclusive_component_owner_fails
    },
    {
        "component_in_static_and_interpolated_named_children",
        Reactivity_component_in_static_and_interpolated_named_children
    },
    {
        "component_in_two_interpolated_named_children",
        Reactivity_component_in_two_interpolated_named_children
    },
    {
        "component_in_matching_interpolated_named_children_fails",
        Reactivity_component_in_matching_interpolated_named_children_fails
    },
    {
        "component_in_interpolated_named_children_w_different_suffix",
        Reactivity_component_in_interpolated_named_children_w_different_suffix
    },
    {
        "component_in_interpolated_named_children_w_leading_interpolation",
        Reactivity_component_in_interpolated_named_children_w_leading_interpolation
    },
    {
        "component_in_template_interpolated_named_children_w_different_suffix",
        Reactivity_component_in_template_interpolated_named_children_w_different_suffix
    },
    {
        "component_in_interpolated_named_children_w_longer_prefix",
        Reactivity_component_in_interpolated_named_children_w_longer_prefix
    },
    {
        "component_in_template_interpolated_named_children_w_longer_prefix",
        Reactivity_component_in_template_interpolated_named_children_w_longer_prefix
    },
    {
        "component_in_interpolated_named_children_w_different_middle",
        Reactivity_component_in_interpolated_named_children_w_different_middle
    },
    {
        "partial_assignment_does_not_own_component",
        Reactivity_partial_assignment_does_not_own_component
    },
    {
        "same_entity_in_two_non_exclusive_scopes",
        Reactivity_same_entity_in_two_non_exclusive_scopes
    },
    {
        "partial_component_in_two_non_exclusive_scopes",
        Reactivity_partial_component_in_two_non_exclusive_scopes
    },
    {
        "for_preserves_named_entities",
        Reactivity_for_preserves_named_entities
    },
    {
        "nested_for_clears_previous_entities",
        Reactivity_nested_for_clears_previous_entities
    },
    {
        "inactive_for_cleans_up_entities",
        Reactivity_inactive_for_cleans_up_entities
    },
    {
        "new_entity_survives_reevaluation",
        Reactivity_new_entity_survives_reevaluation
    },
    {
        "new_entity_not_duplicated_on_reevaluation",
        Reactivity_new_entity_not_duplicated_on_reevaluation
    },
    {
        "new_entity_child_reclaimed_on_reevaluation",
        Reactivity_new_entity_child_reclaimed_on_reevaluation
    },
    {
        "new_entity_survives_skipped_statement",
        Reactivity_new_entity_survives_skipped_statement
    },
    {
        "with_scope_is_reactive",
        Reactivity_with_scope_is_reactive
    },
    {
        "with_expression_is_reactive",
        Reactivity_with_expression_is_reactive
    },
    {
        "pair_scope_is_reactive",
        Reactivity_pair_scope_is_reactive
    },
    {
        "nested_template_is_reactive",
        Reactivity_nested_template_is_reactive
    },
    {
        "template_with_scope_is_reactive",
        Reactivity_template_with_scope_is_reactive
    },
    {
        "try_in_managed_script_fails",
        Reactivity_try_in_managed_script_fails
    },
    {
        "try_catch_scope_dependencies",
        Reactivity_try_catch_scope_dependencies
    },
    {
        "await_expression_dependencies",
        Reactivity_await_expression_dependencies
    },
    {
        "element_expr_is_reactive",
        Reactivity_element_expr_is_reactive
    },
    {
        "range_expr_is_reactive",
        Reactivity_range_expr_is_reactive
    },
    {
        "swizzle_expr_is_reactive",
        Reactivity_swizzle_expr_is_reactive
    },
    {
        "has_expr_is_reactive",
        Reactivity_has_expr_is_reactive
    },
    {
        "method_expr_is_reactive",
        Reactivity_method_expr_is_reactive
    },
    {
        "interpolated_string_width_is_reactive",
        Reactivity_interpolated_string_width_is_reactive
    },
    {
        "interpolated_string_precision_is_reactive",
        Reactivity_interpolated_string_precision_is_reactive
    },
    {
        "parse_failure_keeps_observers",
        Reactivity_parse_failure_keeps_observers
    },
    {
        "script_deleted_while_evaluating",
        Reactivity_script_deleted_while_evaluating
    },
    {
        "template_props_are_isolated",
        Reactivity_template_props_are_isolated
    },
    {
        "template_same_prop_value_skips",
        Reactivity_template_same_prop_value_skips
    },
    {
        "template_muts_are_isolated",
        Reactivity_template_muts_are_isolated
    },
    {
        "template_const_dependency_is_transitive",
        Reactivity_template_const_dependency_is_transitive
    },
    {
        "template_if_cleans_up_entities",
        Reactivity_template_if_cleans_up_entities
    },
    {
        "template_if_cleans_up_components",
        Reactivity_template_if_cleans_up_components
    },
    {
        "template_owner_cleans_up_instance_state",
        Reactivity_template_owner_cleans_up_instance_state
    },
    {
        "template_entity_delete_cleans_up_instance_state",
        Reactivity_template_entity_delete_cleans_up_instance_state
    },
    {
        "template_for_preserves_named_entities",
        Reactivity_template_for_preserves_named_entities
    },
    {
        "template_inactive_for_cleans_up_entities",
        Reactivity_template_inactive_for_cleans_up_entities
    },
    {
        "template_instances_have_private_slots",
        Reactivity_template_instances_have_private_slots
    },
    {
        "template_capture_is_reactive",
        Reactivity_template_capture_is_reactive
    },
    {
        "sixty_four_inputs",
        Reactivity_sixty_four_inputs
    },
    {
        "sixty_five_inputs_fail",
        Reactivity_sixty_five_inputs_fail
    },
    {
        "new_entity_survives_skipped_statement_in_nested_initializer",
        Reactivity_new_entity_survives_skipped_statement_in_nested_initializer
    },
    {
        "new_entity_survives_skipped_statement_in_function_arg",
        Reactivity_new_entity_survives_skipped_statement_in_function_arg
    },
    {
        "new_entity_survives_skipped_statement_in_interpolated_string",
        Reactivity_new_entity_survives_skipped_statement_in_interpolated_string
    },
    {
        "new_entity_survives_skipped_statement_in_component_expr",
        Reactivity_new_entity_survives_skipped_statement_in_component_expr
    },
    {
        "new_entity_survives_skipped_statement_in_template_prop",
        Reactivity_new_entity_survives_skipped_statement_in_template_prop
    },
    {
        "new_entity_survives_skipped_statement_in_entity_name",
        Reactivity_new_entity_survives_skipped_statement_in_entity_name
    },
    {
        "new_entity_survives_skipped_statement_in_if_condition",
        Reactivity_new_entity_survives_skipped_statement_in_if_condition
    },
    {
        "for_preserves_unchanged_entities",
        Reactivity_for_preserves_unchanged_entities
    },
    {
        "for_keyed_entity_survives_collection_change",
        Reactivity_for_keyed_entity_survives_collection_change
    },
    {
        "for_keyed_external_component_survives",
        Reactivity_for_keyed_external_component_survives
    },
    {
        "for_keyed_removed_key_is_deleted",
        Reactivity_for_keyed_removed_key_is_deleted
    },
    {
        "for_keyed_new_key_is_added",
        Reactivity_for_keyed_new_key_is_added
    },
    {
        "for_keyed_reorder_preserves_identity",
        Reactivity_for_keyed_reorder_preserves_identity
    },
    {
        "for_keyed_unkeyed_entity_is_kept",
        Reactivity_for_keyed_unkeyed_entity_is_kept
    },
    {
        "for_keyed_mixed_external_components",
        Reactivity_for_keyed_mixed_external_components
    },
    {
        "for_keyed_multiple_keys_per_iteration",
        Reactivity_for_keyed_multiple_keys_per_iteration
    },
    {
        "for_keyed_multiple_keys_removed_together",
        Reactivity_for_keyed_multiple_keys_removed_together
    },
    {
        "for_unkeyed_only_entities_are_kept",
        Reactivity_for_unkeyed_only_entities_are_kept
    },
    {
        "for_keyed_outer_condition_toggles_rows",
        Reactivity_for_keyed_outer_condition_toggles_rows
    },
    {
        "for_keyed_per_item_condition_toggles_row",
        Reactivity_for_keyed_per_item_condition_toggles_row
    },
    {
        "conditional_component_on_named_entity",
        Reactivity_conditional_component_on_named_entity
    },
    {
        "conditional_component_on_keyed_for_entity",
        Reactivity_conditional_component_on_keyed_for_entity
    },
    {
        "conditional_component_on_template_instance",
        Reactivity_conditional_component_on_template_instance
    },
    {
        "two_conditional_components_toggle_independently",
        Reactivity_two_conditional_components_toggle_independently
    },
    {
        "conditional_component_on_child_entity",
        Reactivity_conditional_component_on_child_entity
    },
    {
        "interpolated_name_w_indexed_expr",
        Reactivity_interpolated_name_w_indexed_expr
    },
    {
        "interpolated_name_w_indexed_expr_in_for",
        Reactivity_interpolated_name_w_indexed_expr_in_for
    },
    {
        "template_for_keyed_entity_survives_collection_change",
        Reactivity_template_for_keyed_entity_survives_collection_change
    },
    {
        "template_for_keyed_external_component_survives",
        Reactivity_template_for_keyed_external_component_survives
    },
    {
        "template_for_keyed_removed_key_is_deleted",
        Reactivity_template_for_keyed_removed_key_is_deleted
    },
    {
        "template_for_keyed_new_key_is_added",
        Reactivity_template_for_keyed_new_key_is_added
    },
    {
        "template_for_keyed_reorder_preserves_identity",
        Reactivity_template_for_keyed_reorder_preserves_identity
    },
    {
        "template_for_keyed_unkeyed_entity_is_kept",
        Reactivity_template_for_keyed_unkeyed_entity_is_kept
    },
    {
        "template_for_keyed_mixed_external_components",
        Reactivity_template_for_keyed_mixed_external_components
    },
    {
        "template_for_keyed_multiple_keys_per_iteration",
        Reactivity_template_for_keyed_multiple_keys_per_iteration
    },
    {
        "template_for_keyed_multiple_keys_removed_together",
        Reactivity_template_for_keyed_multiple_keys_removed_together
    },
    {
        "template_for_unkeyed_only_entities_are_kept",
        Reactivity_template_for_unkeyed_only_entities_are_kept
    },
    {
        "template_for_keyed_outer_condition_toggles_rows",
        Reactivity_template_for_keyed_outer_condition_toggles_rows
    },
    {
        "template_for_keyed_per_item_condition_toggles_row",
        Reactivity_template_for_keyed_per_item_condition_toggles_row
    },
    {
        "template_conditional_component_on_keyed_for_entity",
        Reactivity_template_conditional_component_on_keyed_for_entity
    },
    {
        "component_ref_via_loop_var_entity_is_reactive",
        Reactivity_component_ref_via_loop_var_entity_is_reactive
    },
    {
        "component_ref_via_var_entity_is_reactive",
        Reactivity_component_ref_via_var_entity_is_reactive
    },
    {
        "component_ref_via_for_elem_var_entity_is_reactive",
        Reactivity_component_ref_via_for_elem_var_entity_is_reactive
    },
    {
        "component_presence_via_var_entity_is_reactive",
        Reactivity_component_presence_via_var_entity_is_reactive
    },
    {
        "component_ref_via_var_entity_in_if_is_reactive",
        Reactivity_component_ref_via_var_entity_in_if_is_reactive
    },
    {
        "for_keyed_reorders_children",
        Reactivity_for_keyed_reorders_children
    },
    {
        "base_component_w_conditional_override",
        Reactivity_base_component_w_conditional_override
    },
    {
        "two_dyn_refs_alternating_updates",
        Reactivity_two_dyn_refs_alternating_updates
    },
    {
        "three_dyn_refs_alternating_updates",
        Reactivity_three_dyn_refs_alternating_updates
    },
    {
        "static_ref_and_dyn_ref_in_same_script",
        Reactivity_static_ref_and_dyn_ref_in_same_script
    },
    {
        "dyn_ref_in_nested_scope_is_independent",
        Reactivity_dyn_ref_in_nested_scope_is_independent
    },
    {
        "dyn_ref_var_retargeting",
        Reactivity_dyn_ref_var_retargeting
    },
    {
        "dyn_ref_in_if_condition_flips_both_ways",
        Reactivity_dyn_ref_in_if_condition_flips_both_ways
    },
    {
        "dyn_ref_guarded_by_static_if",
        Reactivity_dyn_ref_guarded_by_static_if
    },
    {
        "dyn_ref_in_for_rows_are_independent",
        Reactivity_dyn_ref_in_for_rows_are_independent
    },
    {
        "dyn_ref_in_nested_for",
        Reactivity_dyn_ref_in_nested_for
    },
    {
        "dyn_ref_in_template_instance_and_script",
        Reactivity_dyn_ref_in_template_instance_and_script
    },
    {
        "dyn_ref_presence_two_independent_refs",
        Reactivity_dyn_ref_presence_two_independent_refs
    },
    {
        "dyn_ref_recovers_after_invalid_entity",
        Reactivity_dyn_ref_recovers_after_invalid_entity
    },
    {
        "template_prop_change_keeps_for_entities",
        Reactivity_template_prop_change_keeps_for_entities
    },
    {
        "template_prop_change_keeps_for_entities_in_child_scope",
        Reactivity_template_prop_change_keeps_for_entities_in_child_scope
    },
    {
        "template_for_range_change_keeps_named_and_anonymous",
        Reactivity_template_for_range_change_keeps_named_and_anonymous
    },
    {
        "for_keyed_template_instance_survives_collection_change",
        Reactivity_for_keyed_template_instance_survives_collection_change
    },
    {
        "component_ref_set_from_system_reevaluates",
        Reactivity_component_ref_set_from_system_reevaluates
    },
    {
        "template_prop_ensure_modified_from_system_reevaluates",
        Reactivity_template_prop_ensure_modified_from_system_reevaluates
    },
    {
        "template_prop_set_from_system_reevaluates",
        Reactivity_template_prop_set_from_system_reevaluates
    },
    {
        "template_ref_modified_on_world_from_system_reevaluates",
        Reactivity_template_ref_modified_on_world_from_system_reevaluates
    },
    {
        "template_first_stmt_conditional_component_on_child",
        Reactivity_template_first_stmt_conditional_component_on_child
    },
    {
        "template_first_stmt_conditional_pair_on_child",
        Reactivity_template_first_stmt_conditional_pair_on_child
    },
    {
        "template_first_stmt_conditional_tag_on_child",
        Reactivity_template_first_stmt_conditional_tag_on_child
    },
    {
        "template_first_stmt_conditional_component_on_root",
        Reactivity_template_first_stmt_conditional_component_on_root
    },
    {
        "template_after_stmt_conditional_component_on_child",
        Reactivity_template_after_stmt_conditional_component_on_child
    },
    {
        "conditional_component_w_named_initializer_toggles",
        Reactivity_conditional_component_w_named_initializer_toggles
    },
    {
        "conditional_pair_w_named_initializer_toggles",
        Reactivity_conditional_pair_w_named_initializer_toggles
    },
    {
        "conditional_component_w_named_initializer_on_entity",
        Reactivity_conditional_component_w_named_initializer_on_entity
    },
    {
        "branch_cleanup_deletes_entity_w_child",
        Reactivity_branch_cleanup_deletes_entity_w_child
    },
    {
        "sparse_blocks_preserve_ownership",
        Reactivity_sparse_blocks_preserve_ownership
    },
    {
        "sparse_blocks_restore_cached_constants",
        Reactivity_sparse_blocks_restore_cached_constants
    },
    {
        "computed_const_skips_unchanged",
        Reactivity_computed_const_skips_unchanged
    },
    {
        "computed_const_capture_skips_unchanged",
        Reactivity_computed_const_capture_skips_unchanged
    },
    {
        "computed_const_cache_restored_and_reset",
        Reactivity_computed_const_cache_restored_and_reset
    },
    {
        "component_in_interpolated_children_w_string_prefix_collision",
        Reactivity_component_in_interpolated_children_w_string_prefix_collision
    },
    {
        "component_in_interpolated_children_w_string_suffix_collision",
        Reactivity_component_in_interpolated_children_w_string_suffix_collision
    },
    {
        "component_in_interpolated_children_w_string_middle_collision",
        Reactivity_component_in_interpolated_children_w_string_middle_collision
    },
    {
        "component_in_interpolated_children_w_numeric_boundary_collision",
        Reactivity_component_in_interpolated_children_w_numeric_boundary_collision
    },
    {
        "component_in_interpolated_children_w_formatted_integer",
        Reactivity_component_in_interpolated_children_w_formatted_integer
    },
    {
        "component_in_interpolated_children_w_fill_collision",
        Reactivity_component_in_interpolated_children_w_fill_collision
    },
    {
        "template_switch_keeps_child_of_same_name",
        Reactivity_template_switch_keeps_child_of_same_name
    },
    {
        "template_switch_in_for_keeps_child_of_same_name",
        Reactivity_template_switch_in_for_keeps_child_of_same_name
    },
    {
        "template_switch_keeps_tag_both_templates_add",
        Reactivity_template_switch_keeps_tag_both_templates_add
    },
    {
        "template_this_has_ref_add_tag_reinstantiates",
        Reactivity_template_this_has_ref_add_tag_reinstantiates
    },
    {
        "template_switch_keeps_child_created_in_for_of_new_template",
        Reactivity_template_switch_keeps_child_created_in_for_of_new_template
    },
    {
        "template_switch_keeps_child_created_in_for_of_old_template",
        Reactivity_template_switch_keeps_child_created_in_for_of_old_template
    },
    {
        "template_switch_keeps_shared_base_template_state",
        Reactivity_template_switch_keeps_shared_base_template_state
    },
    {
        "template_switch_keeps_tag_added_by_script",
        Reactivity_template_switch_keeps_tag_added_by_script
    },
    {
        "fini_w_instance_of_derived_template",
        Reactivity_fini_w_instance_of_derived_template
    },
    {
        "template_update_reads_own_component",
        Reactivity_template_update_reads_own_component
    },
    {
        "template_reeval_error_stored_on_template",
        Reactivity_template_reeval_error_stored_on_template
    },
    {
        "template_reeval_error_in_other_script_eval",
        Reactivity_template_reeval_error_in_other_script_eval
    },
    {
        "template_first_instantiation_error_from_c",
        Reactivity_template_first_instantiation_error_from_c
    },
    {
        "script_reeval_error_in_other_script_eval",
        Reactivity_script_reeval_error_in_other_script_eval
    },
    {
        "if_else_switch_keeps_component_w_fewer_members",
        Reactivity_if_else_switch_keeps_component_w_fewer_members
    },
    {
        "partial_after_conditional_owner_reapplied",
        Reactivity_partial_after_conditional_owner_reapplied
    },
    {
        "component_in_literal_and_interpolated_named_children_w_disjoint_range",
        Reactivity_component_in_literal_and_interpolated_named_children_w_disjoint_range
    },
    {
        "component_in_literal_and_interpolated_named_children_w_overlapping_range_fails",
        Reactivity_component_in_literal_and_interpolated_named_children_w_overlapping_range_fails
    },
    {
        "component_in_same_literal_named_children_fails",
        Reactivity_component_in_same_literal_named_children_fails
    },
    {
        "template_instance_scope_assigns_template_component_fails",
        Reactivity_template_instance_scope_assigns_template_component_fails
    },
    {
        "template_instance_scope_assigns_template_component_w_const_prop_fails",
        Reactivity_template_instance_scope_assigns_template_component_w_const_prop_fails
    },
    {
        "template_instance_scope_assigns_template_component_after_template_fails",
        Reactivity_template_instance_scope_assigns_template_component_after_template_fails
    },
    {
        "template_instance_scope_assigns_template_component_before_template_fails",
        Reactivity_template_instance_scope_assigns_template_component_before_template_fails
    },
    {
        "template_instance_scope_assigns_base_template_component_fails",
        Reactivity_template_instance_scope_assigns_base_template_component_fails
    },
    {
        "template_instance_scope_partial_assigns_template_component",
        Reactivity_template_instance_scope_partial_assigns_template_component
    },
    {
        "template_instance_scope_assigns_other_component",
        Reactivity_template_instance_scope_assigns_other_component
    },
    {
        "template_instance_scope_assigns_template_component_from_other_script_fails",
        Reactivity_template_instance_scope_assigns_template_component_from_other_script_fails
    },
    {
        "query_loop_entity_created",
        Reactivity_query_loop_entity_created
    },
    {
        "query_loop_component_added",
        Reactivity_query_loop_component_added
    },
    {
        "query_loop_component_removed",
        Reactivity_query_loop_component_removed
    },
    {
        "query_loop_entity_deleted",
        Reactivity_query_loop_entity_deleted
    },
    {
        "query_loop_value_set",
        Reactivity_query_loop_value_set
    },
    {
        "query_loop_childof_child_added",
        Reactivity_query_loop_childof_child_added
    },
    {
        "query_loop_childof_child_deleted",
        Reactivity_query_loop_childof_child_deleted
    },
    {
        "query_loop_childof_reparent_away",
        Reactivity_query_loop_childof_reparent_away
    },
    {
        "query_loop_childof_reparent_in",
        Reactivity_query_loop_childof_reparent_in
    },
    {
        "query_loop_childof_nonfragmenting",
        Reactivity_query_loop_childof_nonfragmenting
    },
    {
        "query_loop_outside_not_rerun",
        Reactivity_query_loop_outside_not_rerun
    },
    {
        "query_instance_delete_deletes_observers",
        Reactivity_query_instance_delete_deletes_observers
    },
    {
        "query_script_update_deletes_observers",
        Reactivity_query_script_update_deletes_observers
    },
    {
        "query_if_first_match",
        Reactivity_query_if_first_match
    },
    {
        "query_if_last_match",
        Reactivity_query_if_last_match
    },
    {
        "query_if_second_match_no_rerun",
        Reactivity_query_if_second_match_no_rerun
    },
    {
        "query_if_in_template_reactive",
        Reactivity_query_if_in_template_reactive
    },
    {
        "query_loop_named_instance_kept",
        Reactivity_query_loop_named_instance_kept
    },
    {
        "query_loop_rename",
        Reactivity_query_loop_rename
    },
    {
        "query_loop_root_entities",
        Reactivity_query_loop_root_entities
    },
    {
        "query_loop_exclude_name",
        Reactivity_query_loop_exclude_name
    },
    {
        "query_bind_child_added",
        Reactivity_query_bind_child_added
    },
    {
        "query_bind_child_deleted",
        Reactivity_query_bind_child_deleted
    },
    {
        "query_bind_prop_changed",
        Reactivity_query_bind_prop_changed
    },
    {
        "query_bind_if",
        Reactivity_query_bind_if
    },
    {
        "query_bind_optional_prefab",
        Reactivity_query_bind_optional_prefab
    },
    {
        "query_bind_recursive_template",
        Reactivity_query_bind_recursive_template
    },
    {
        "query_no_update_at_fini",
        Reactivity_query_no_update_at_fini
    },
    {
        "for_range_anonymous_shrink",
        Reactivity_for_range_anonymous_shrink
    },
    {
        "for_array_anonymous_kept",
        Reactivity_for_array_anonymous_kept
    },
    {
        "for_map_anonymous_kept",
        Reactivity_for_map_anonymous_kept
    },
    {
        "for_query_anonymous_kept",
        Reactivity_for_query_anonymous_kept
    },
    {
        "for_nested_anonymous_kept",
        Reactivity_for_nested_anonymous_kept
    },
    {
        "for_anonymous_child_kept",
        Reactivity_for_anonymous_child_kept
    },
    {
        "for_query_duplicate_anonymous_kept",
        Reactivity_for_query_duplicate_anonymous_kept
    },
    {
        "for_new_expr_kept",
        Reactivity_for_new_expr_kept
    },
    {
        "template_for_query_anonymous_kept",
        Reactivity_template_for_query_anonymous_kept
    },
    {
        "template_query_batch_single_update",
        Reactivity_template_query_batch_single_update
    },
    {
        "remove_sibling_template_w_for",
        Reactivity_remove_sibling_template_w_for
    },
    {
        "for_range_from_var",
        Reactivity_for_range_from_var
    },
    {
        "for_unchanged_component_keeps_external_value",
        Reactivity_for_unchanged_component_keeps_external_value
    },
    {
        "for_array_unchanged_component_keeps_external_value",
        Reactivity_for_array_unchanged_component_keeps_external_value
    },
    {
        "for_query_unchanged_component_keeps_external_value",
        Reactivity_for_query_unchanged_component_keeps_external_value
    },
    {
        "for_anonymous_unchanged_component_keeps_external_value",
        Reactivity_for_anonymous_unchanged_component_keeps_external_value
    },
    {
        "for_nested_unchanged_component_keeps_external_value",
        Reactivity_for_nested_unchanged_component_keeps_external_value
    },
    {
        "for_child_unchanged_component_keeps_external_value",
        Reactivity_for_child_unchanged_component_keeps_external_value
    },
    {
        "for_partial_unchanged_component_keeps_external_value",
        Reactivity_for_partial_unchanged_component_keeps_external_value
    },
    {
        "for_if_unchanged_component_keeps_external_value",
        Reactivity_for_if_unchanged_component_keeps_external_value
    },
    {
        "for_with_unchanged_component_keeps_external_value",
        Reactivity_for_with_unchanged_component_keeps_external_value
    },
    {
        "for_pair_unchanged_component_keeps_external_value",
        Reactivity_for_pair_unchanged_component_keeps_external_value
    },
    {
        "for_range_grow_keeps_external_value",
        Reactivity_for_range_grow_keeps_external_value
    },
    {
        "for_removed_component_is_reapplied",
        Reactivity_for_removed_component_is_reapplied
    },
    {
        "change_vector_in_observer_while_looping",
        Reactivity_change_vector_in_observer_while_looping
    },
    {
        "template_for_unchanged_component_keeps_external_value",
        Reactivity_template_for_unchanged_component_keeps_external_value
    },
    {
        "with_interpolated_name_unchanged_component_keeps_external_value",
        Reactivity_with_interpolated_name_unchanged_component_keeps_external_value
    },
    {
        "external_set_on_entity_declared_in_same_script",
        Reactivity_external_set_on_entity_declared_in_same_script
    },
    {
        "external_set_on_entity_declared_in_same_script_component_value",
        Reactivity_external_set_on_entity_declared_in_same_script_component_value
    },
    {
        "external_set_on_entity_declared_in_same_script_loop",
        Reactivity_external_set_on_entity_declared_in_same_script_loop
    },
    {
        "external_set_on_entity_declared_in_same_script_deferred",
        Reactivity_external_set_on_entity_declared_in_same_script_deferred
    },
    {
        "external_set_on_entity_declared_in_same_script_with_input",
        Reactivity_external_set_on_entity_declared_in_same_script_with_input
    },
    {
        "external_set_on_entity_declared_in_same_script_self_ref",
        Reactivity_external_set_on_entity_declared_in_same_script_self_ref
    },
    {
        "for_var_change_skips_unrelated_dependents",
        Reactivity_for_var_change_skips_unrelated_dependents
    },
    {
        "script_update_keeps_export_mut_value",
        Reactivity_script_update_keeps_export_mut_value
    },
    {
        "script_update_keeps_export_mut_value_used_in_same_script",
        Reactivity_script_update_keeps_export_mut_value_used_in_same_script
    },
    {
        "script_update_w_changed_initializer_resets_export_mut_value",
        Reactivity_script_update_w_changed_initializer_resets_export_mut_value
    },
    {
        "script_update_w_changed_type_resets_export_mut_value",
        Reactivity_script_update_w_changed_type_resets_export_mut_value
    },
    {
        "for_swap_reorders_named_children",
        Reactivity_for_swap_reorders_named_children
    },
    {
        "for_swap_reorders_anonymous_children",
        Reactivity_for_swap_reorders_anonymous_children
    },
    {
        "for_swap_reorders_w_static_siblings",
        Reactivity_for_swap_reorders_w_static_siblings
    },
    {
        "for_swap_reorders_nested_for",
        Reactivity_for_swap_reorders_nested_for
    },
    {
        "for_swap_reorders_nested_for_same_parent",
        Reactivity_for_swap_reorders_nested_for_same_parent
    },
    {
        "for_swap_reorders_template_instances",
        Reactivity_for_swap_reorders_template_instances
    },
    {
        "for_swap_reorders_in_script_scope",
        Reactivity_for_swap_reorders_in_script_scope
    },
    {
        "for_swap_wo_ordered_children",
        Reactivity_for_swap_wo_ordered_children
    },
    {
        "for_from_empty_keeps_declaration_order",
        Reactivity_for_from_empty_keeps_declaration_order
    },
    {
        "if_branch_keeps_declaration_order",
        Reactivity_if_branch_keeps_declaration_order
    },
    {
        "pair_component_read",
        Reactivity_pair_component_read
    },
    {
        "query_loop_pair_read_child_created_w_name",
        Reactivity_query_loop_pair_read_child_created_w_name
    },
    {
        "template_more_than_64_consts_memoized",
        Reactivity_template_more_than_64_consts_memoized
    },
    {
        "template_more_than_64_consts_chain",
        Reactivity_template_more_than_64_consts_chain
    },
    {
        "more_than_64_consts_memoized",
        Reactivity_more_than_64_consts_memoized
    },
    {
        "reactive_function_call",
        Reactivity_reactive_function_call
    },
    {
        "non_reactive_function_call_not_reevaluated",
        Reactivity_non_reactive_function_call_not_reevaluated
    },
    {
        "reactive_function_call_only_reevaluates_call",
        Reactivity_reactive_function_call_only_reevaluates_call
    },
    {
        "reactive_function_call_follows_argument",
        Reactivity_reactive_function_call_follows_argument
    },
    {
        "reactive_function_read_any_entity",
        Reactivity_reactive_function_read_any_entity
    },
    {
        "reactive_function_read_pair_target_deleted",
        Reactivity_reactive_function_read_pair_target_deleted
    },
    {
        "reactive_function_read_has_wildcard",
        Reactivity_reactive_function_read_has_wildcard
    },
    {
        "user_function_dynamic_read",
        Reactivity_user_function_dynamic_read
    },
    {
        "user_function_calls_reactive_function",
        Reactivity_user_function_calls_reactive_function
    },
    {
        "user_function_static_read_not_dynamic",
        Reactivity_user_function_static_read_not_dynamic
    },
    {
        "has_method_w_id_var",
        Reactivity_has_method_w_id_var
    },
    {
        "name_method_follows_rename",
        Reactivity_name_method_follows_rename
    },
    {
        "path_method_follows_parent_rename",
        Reactivity_path_method_follows_parent_rename
    },
    {
        "reactive_function_call_in_template",
        Reactivity_reactive_function_call_in_template
    },
    {
        "reactive_function_call_in_for",
        Reactivity_reactive_function_call_in_for
    },
    {
        "reactive_function_call_in_async_not_tracked",
        Reactivity_reactive_function_call_in_async_not_tracked
    },
    {
        "instance_updates_after_parent_instance",
        Reactivity_instance_updates_after_parent_instance
    },
    {
        "dyn_has_reads_same_entity",
        Reactivity_dyn_has_reads_same_entity
    },
    {
        "dyn_has_and_value_reads_same_entity",
        Reactivity_dyn_has_and_value_reads_same_entity
    },
    {
        "dyn_reads_share_observers",
        Reactivity_dyn_reads_share_observers
    },
    {
        "dyn_reads_instance_delete_releases_observers",
        Reactivity_dyn_reads_instance_delete_releases_observers
    },
    {
        "dyn_reads_script_delete_releases_observers",
        Reactivity_dyn_reads_script_delete_releases_observers
    },
    {
        "dyn_reads_prop_retarget",
        Reactivity_dyn_reads_prop_retarget
    },
    {
        "dyn_reads_observed_entity_deleted",
        Reactivity_dyn_reads_observed_entity_deleted
    },
    {
        "dyn_has_read_inherited",
        Reactivity_dyn_has_read_inherited
    },
    {
        "dyn_has_read_pair_wildcard_shared",
        Reactivity_dyn_has_read_pair_wildcard_shared
    },
    {
        "dyn_reads_template_delete_removes_observers",
        Reactivity_dyn_reads_template_delete_removes_observers
    },
    {
        "dyn_reads_template_redefine",
        Reactivity_dyn_reads_template_redefine
    },
    {
        "dyn_reads_script_update_error",
        Reactivity_dyn_reads_script_update_error
    },
    {
        "dyn_reads_two_templates_same_entity",
        Reactivity_dyn_reads_two_templates_same_entity
    },
    {
        "query_member_value_term",
        Reactivity_query_member_value_term
    },
    {
        "query_member_value_term_bound_loop_var",
        Reactivity_query_member_value_term_bound_loop_var
    },
    {
        "lookup_root_entity",
        Reactivity_lookup_root_entity
    },
    {
        "lookup_child_entity",
        Reactivity_lookup_child_entity
    },
    {
        "lookup_from_entity",
        Reactivity_lookup_from_entity
    },
    {
        "nested_lookup_after_reparent",
        Reactivity_nested_lookup_after_reparent
    },
    {
        "lookup_in_function",
        Reactivity_lookup_in_function
    },
    {
        "root_query_loop_not_reevaluated_by_own_observers",
        Reactivity_root_query_loop_not_reevaluated_by_own_observers
    },
    {
        "function_reads_query",
        Reactivity_function_reads_query
    },
    {
        "query_loop_read_component_set_later",
        Reactivity_query_loop_read_component_set_later
    },
    {
        "template_prop_has_component_added_later",
        Reactivity_template_prop_has_component_added_later
    },
    {
        "script_reload_keeps_export_mut_value",
        Reactivity_script_reload_keeps_export_mut_value
    },
    {
        "script_reset_resets_export_mut_value",
        Reactivity_script_reset_resets_export_mut_value
    },
    {
        "for_entity_vector_insert_keeps_items",
        Reactivity_for_entity_vector_insert_keeps_items
    },
    {
        "for_entity_vector_reorder_moves_items",
        Reactivity_for_entity_vector_reorder_moves_items
    },
    {
        "for_entity_array_reorder_moves_items",
        Reactivity_for_entity_array_reorder_moves_items
    },
    {
        "for_entity_vector_replace_deletes_item",
        Reactivity_for_entity_vector_replace_deletes_item
    },
    {
        "for_entity_vector_duplicate_entities",
        Reactivity_for_entity_vector_duplicate_entities
    },
    {
        "for_entity_vector_null_element_uses_index",
        Reactivity_for_entity_vector_null_element_uses_index
    },
    {
        "for_vector_insert_keys_by_index",
        Reactivity_for_vector_insert_keys_by_index
    },
    {
        "for_vector_remove_keeps_children_of_named_parent",
        Reactivity_for_vector_remove_keeps_children_of_named_parent
    },
    {
        "for_vector_remove_keeps_first_child_of_repeated_named_parent",
        Reactivity_for_vector_remove_keeps_first_child_of_repeated_named_parent
    },
    {
        "for_struct_w_entity_vector_insert_keys_by_index",
        Reactivity_for_struct_w_entity_vector_insert_keys_by_index
    },
    {
        "template_for_entity_vector_insert_keeps_items",
        Reactivity_template_for_entity_vector_insert_keeps_items
    },
    {
        "template_of_other_script_runs_once_per_update",
        Reactivity_template_of_other_script_runs_once_per_update
    },
    {
        "delete_component_used_by_script",
        Reactivity_delete_component_used_by_script
    },
    {
        "delete_tag_used_by_script",
        Reactivity_delete_tag_used_by_script
    },
    {
        "delete_pair_target_used_by_script",
        Reactivity_delete_pair_target_used_by_script
    },
    {
        "delete_relationship_of_entity_pair_used_by_script",
        Reactivity_delete_relationship_of_entity_pair_used_by_script
    },
    {
        "delete_target_of_entity_pair_used_by_script",
        Reactivity_delete_target_of_entity_pair_used_by_script
    },
    {
        "new_expr_children_kept_when_branch_changes",
        Reactivity_new_expr_children_kept_when_branch_changes
    },
    {
        "partial_assign_before_full_assign",
        Reactivity_partial_assign_before_full_assign
    }
};

bake_test_case ConstVar_testcases[] = {
    {
        "get_bool",
        ConstVar_get_bool
    },
    {
        "get_char",
        ConstVar_get_char
    },
    {
        "get_byte",
        ConstVar_get_byte
    },
    {
        "get_u8",
        ConstVar_get_u8
    },
    {
        "get_u16",
        ConstVar_get_u16
    },
    {
        "get_u32",
        ConstVar_get_u32
    },
    {
        "get_u64",
        ConstVar_get_u64
    },
    {
        "get_i8",
        ConstVar_get_i8
    },
    {
        "get_i16",
        ConstVar_get_i16
    },
    {
        "get_i32",
        ConstVar_get_i32
    },
    {
        "get_i64",
        ConstVar_get_i64
    },
    {
        "get_f32",
        ConstVar_get_f32
    },
    {
        "get_f64",
        ConstVar_get_f64
    },
    {
        "get_uptr",
        ConstVar_get_uptr
    },
    {
        "get_iptr",
        ConstVar_get_iptr
    },
    {
        "get_string",
        ConstVar_get_string
    },
    {
        "get_string_is_owned",
        ConstVar_get_string_is_owned
    },
    {
        "get_struct_w_string_is_owned",
        ConstVar_get_struct_w_string_is_owned
    },
    {
        "get_entity",
        ConstVar_get_entity
    },
    {
        "get_id",
        ConstVar_get_id
    },
    {
        "get_struct",
        ConstVar_get_struct
    },
    {
        "get_nested_struct",
        ConstVar_get_nested_struct
    },
    {
        "get_in_parent",
        ConstVar_get_in_parent
    },
    {
        "get_from_script",
        ConstVar_get_from_script
    },
    {
        "get_not_found",
        ConstVar_get_not_found
    },
    {
        "get_not_a_const_var",
        ConstVar_get_not_a_const_var
    },
    {
        "get_w_invalid_size",
        ConstVar_get_w_invalid_size
    },
    {
        "get_w_invalid_type",
        ConstVar_get_w_invalid_type
    },
    {
        "get_i32_as_i64",
        ConstVar_get_i32_as_i64
    },
    {
        "get_i32_as_f64",
        ConstVar_get_i32_as_f64
    },
    {
        "get_f64_as_i32",
        ConstVar_get_f64_as_i32
    },
    {
        "get_u32_as_u64",
        ConstVar_get_u32_as_u64
    },
    {
        "get_u8_as_i32",
        ConstVar_get_u8_as_i32
    },
    {
        "get_bool_as_i32",
        ConstVar_get_bool_as_i32
    },
    {
        "get_i32_as_string",
        ConstVar_get_i32_as_string
    },
    {
        "get_string_as_i32",
        ConstVar_get_string_as_i32
    },
    {
        "get_struct_as_i32",
        ConstVar_get_struct_as_i32
    },
    {
        "get_i32_as_struct",
        ConstVar_get_i32_as_struct
    },
    {
        "get_struct_as_other_struct",
        ConstVar_get_struct_as_other_struct
    },
    {
        "nested_const_shadows_export_const",
        ConstVar_nested_const_shadows_export_const
    },
    {
        "get_from_stage",
        ConstVar_get_from_stage
    },
    {
        "get_struct_from_stage",
        ConstVar_get_struct_from_stage
    },
    {
        "copy_string_and_set_from_json",
        ConstVar_copy_string_and_set_from_json
    },
    {
        "named_as_builtin_any_entity",
        ConstVar_named_as_builtin_any_entity
    },
    {
        "redeclare_in_scope",
        ConstVar_redeclare_in_scope
    }
};

bake_test_case SkipUnknown_testcases[] = {
    {
        "unknown_tag",
        SkipUnknown_unknown_tag
    },
    {
        "unknown_component_w_value",
        SkipUnknown_unknown_component_w_value
    },
    {
        "unknown_component_w_nested_value",
        SkipUnknown_unknown_component_w_nested_value
    },
    {
        "unknown_component_in_scope",
        SkipUnknown_unknown_component_in_scope
    },
    {
        "unknown_pair",
        SkipUnknown_unknown_pair
    },
    {
        "unknown_member_on_known_component",
        SkipUnknown_unknown_member_on_known_component
    },
    {
        "unknown_nested_member_on_known_component",
        SkipUnknown_unknown_nested_member_on_known_component
    },
    {
        "unknown_function_in_expr",
        SkipUnknown_unknown_function_in_expr
    },
    {
        "unknown_vector_in_for",
        SkipUnknown_unknown_vector_in_for
    },
    {
        "unknown_function_in_for",
        SkipUnknown_unknown_function_in_for
    },
    {
        "warn_once_per_name",
        SkipUnknown_warn_once_per_name
    },
    {
        "warn_per_distinct_name",
        SkipUnknown_warn_per_distinct_name
    },
    {
        "warn_unresolved_entity_in_value",
        SkipUnknown_warn_unresolved_entity_in_value
    },
    {
        "strict_unknown_tag_errors",
        SkipUnknown_strict_unknown_tag_errors
    },
    {
        "strict_unknown_member_errors",
        SkipUnknown_strict_unknown_member_errors
    },
    {
        "skip_unknown_disabled_after_enable",
        SkipUnknown_skip_unknown_disabled_after_enable
    },
    {
        "no_placeholder_then_strict_load",
        SkipUnknown_no_placeholder_then_strict_load
    },
    {
        "template_w_unknown_component",
        SkipUnknown_template_w_unknown_component
    },
    {
        "template_child_w_unknown_component",
        SkipUnknown_template_child_w_unknown_component
    },
    {
        "isa_unresolved_errors",
        SkipUnknown_isa_unresolved_errors
    },
    {
        "eval_desc",
        SkipUnknown_eval_desc
    },
    {
        "managed_script_desc",
        SkipUnknown_managed_script_desc
    },
    {
        "managed_script_strict_errors",
        SkipUnknown_managed_script_strict_errors
    },
    {
        "unknown_with_tag",
        SkipUnknown_unknown_with_tag
    },
    {
        "template_w_unknown_prop_type_w_default",
        SkipUnknown_template_w_unknown_prop_type_w_default
    },
    {
        "template_w_unknown_prop_type_no_default",
        SkipUnknown_template_w_unknown_prop_type_no_default
    },
    {
        "template_w_unknown_prop_type_in_for",
        SkipUnknown_template_w_unknown_prop_type_in_for
    },
    {
        "template_w_unknown_prop_type_in_expr",
        SkipUnknown_template_w_unknown_prop_type_in_expr
    },
    {
        "template_w_unknown_prop_type_set_at_instantiate",
        SkipUnknown_template_w_unknown_prop_type_set_at_instantiate
    },
    {
        "template_w_unknown_const_type",
        SkipUnknown_template_w_unknown_const_type
    },
    {
        "const_w_unresolved_function_initializer",
        SkipUnknown_const_w_unresolved_function_initializer
    },
    {
        "strict_unknown_prop_type_errors",
        SkipUnknown_strict_unknown_prop_type_errors
    },
    {
        "managed_script_skip_unknown_after_table_change",
        SkipUnknown_managed_script_skip_unknown_after_table_change
    },
    {
        "unknown_using",
        SkipUnknown_unknown_using
    },
    {
        "strict_unknown_using_errors",
        SkipUnknown_strict_unknown_using_errors
    },
    {
        "unknown_fn_param_type",
        SkipUnknown_unknown_fn_param_type
    },
    {
        "unknown_fn_return_type",
        SkipUnknown_unknown_fn_return_type
    },
    {
        "strict_unknown_fn_param_type_errors",
        SkipUnknown_strict_unknown_fn_param_type_errors
    },
    {
        "unknown_component_read_member_in_expr",
        SkipUnknown_unknown_component_read_member_in_expr
    },
    {
        "unknown_component_read_member_in_interpolated_string",
        SkipUnknown_unknown_component_read_member_in_interpolated_string
    },
    {
        "unknown_component_read_member_in_binary_expr",
        SkipUnknown_unknown_component_read_member_in_binary_expr
    },
    {
        "unknown_component_read_member_in_fn_arg",
        SkipUnknown_unknown_component_read_member_in_fn_arg
    },
    {
        "unknown_component_read_member_in_if",
        SkipUnknown_unknown_component_read_member_in_if
    },
    {
        "unknown_component_read_member_in_for",
        SkipUnknown_unknown_component_read_member_in_for
    },
    {
        "unknown_component_read_member_in_template",
        SkipUnknown_unknown_component_read_member_in_template
    },
    {
        "template_w_unknown_prop_type_member_in_interpolated_string",
        SkipUnknown_template_w_unknown_prop_type_member_in_interpolated_string
    },
    {
        "unknown_component_on_known_entity_member",
        SkipUnknown_unknown_component_on_known_entity_member
    },
    {
        "unknown_component_on_known_entity_member_in_string",
        SkipUnknown_unknown_component_on_known_entity_member_in_string
    },
    {
        "unknown_member_on_known_component_read",
        SkipUnknown_unknown_member_on_known_component_read
    },
    {
        "unknown_member_on_known_component_read_in_string",
        SkipUnknown_unknown_member_on_known_component_read_in_string
    },
    {
        "known_component_read_member_in_string",
        SkipUnknown_known_component_read_member_in_string
    },
    {
        "strict_unknown_member_on_known_component_read_errors",
        SkipUnknown_strict_unknown_member_on_known_component_read_errors
    },
    {
        "template_unresolved_base_errors",
        SkipUnknown_template_unresolved_base_errors
    },
    {
        "warn_once_for_unknown_using",
        SkipUnknown_warn_once_for_unknown_using
    },
    {
        "unknown_fn_body_const",
        SkipUnknown_unknown_fn_body_const
    },
    {
        "unknown_fn_body_const_type",
        SkipUnknown_unknown_fn_body_const_type
    },
    {
        "unknown_fn_return_expr",
        SkipUnknown_unknown_fn_return_expr
    },
    {
        "unknown_emit_value_in_async",
        SkipUnknown_unknown_emit_value_in_async
    },
    {
        "unknown_assign_expr_in_async",
        SkipUnknown_unknown_assign_expr_in_async
    },
    {
        "unknown_assign_entity_in_async",
        SkipUnknown_unknown_assign_entity_in_async
    },
    {
        "unknown_assign_index_in_async",
        SkipUnknown_unknown_assign_index_in_async
    },
    {
        "call_function_registered_after_failed_eval",
        SkipUnknown_call_function_registered_after_failed_eval
    },
    {
        "const_w_type_registered_after_eval",
        SkipUnknown_const_w_type_registered_after_eval
    },
    {
        "component_registered_after_eval",
        SkipUnknown_component_registered_after_eval
    },
    {
        "template_w_value_for_non_component",
        SkipUnknown_template_w_value_for_non_component
    }
};

bake_test_case StructInheritance_testcases[] = {
    {
        "paren_syntax",
        StructInheritance_paren_syntax
    },
    {
        "paren_syntax_space_before_paren",
        StructInheritance_paren_syntax_space_before_paren
    },
    {
        "no_own_members",
        StructInheritance_no_own_members
    },
    {
        "no_own_members_newline_before_scope",
        StructInheritance_no_own_members_newline_before_scope
    },
    {
        "chain",
        StructInheritance_chain
    },
    {
        "chain_w_padding",
        StructInheritance_chain_w_padding
    },
    {
        "two_derived",
        StructInheritance_two_derived
    },
    {
        "base_w_padding",
        StructInheritance_base_w_padding
    },
    {
        "set_component",
        StructInheritance_set_component
    },
    {
        "set_component_partial",
        StructInheritance_set_component_partial
    },
    {
        "set_component_positional",
        StructInheritance_set_component_positional
    },
    {
        "set_base_and_derived",
        StructInheritance_set_base_and_derived
    },
    {
        "entity_to_json",
        StructInheritance_entity_to_json
    },
    {
        "expr_run",
        StructInheritance_expr_run
    },
    {
        "add_member_to_base_w_derived",
        StructInheritance_add_member_to_base_w_derived
    },
    {
        "base_defined_in_c",
        StructInheritance_base_defined_in_c
    },
    {
        "derived_defined_in_c",
        StructInheritance_derived_defined_in_c
    },
    {
        "base_in_module",
        StructInheritance_base_in_module
    },
    {
        "base_w_using",
        StructInheritance_base_w_using
    },
    {
        "derived_as_member",
        StructInheritance_derived_as_member
    },
    {
        "base_w_string_member",
        StructInheritance_base_w_string_member
    },
    {
        "base_w_array_member",
        StructInheritance_base_w_array_member
    },
    {
        "duplicate_member_paren",
        StructInheritance_duplicate_member_paren
    },
    {
        "duplicate_member_block",
        StructInheritance_duplicate_member_block
    },
    {
        "base_not_a_struct",
        StructInheritance_base_not_a_struct
    },
    {
        "self_inherit",
        StructInheritance_self_inherit
    },
    {
        "inheritance_cycle",
        StructInheritance_inheritance_cycle
    },
    {
        "base_is_prefab",
        StructInheritance_base_is_prefab
    },
    {
        "base_is_enum",
        StructInheritance_base_is_enum
    },
    {
        "base_is_primitive",
        StructInheritance_base_is_primitive
    },
    {
        "base_unresolved",
        StructInheritance_base_unresolved
    },
    {
        "base_declared_after_derived",
        StructInheritance_base_declared_after_derived
    },
    {
        "run_script_twice",
        StructInheritance_run_script_twice
    },
    {
        "managed_script_update",
        StructInheritance_managed_script_update
    },
    {
        "managed_script_update_add_member",
        StructInheritance_managed_script_update_add_member
    },
    {
        "query_derived",
        StructInheritance_query_derived
    },
    {
        "derived_in_nested_scope",
        StructInheritance_derived_in_nested_scope
    },
    {
        "derived_member_access_in_expr",
        StructInheritance_derived_member_access_in_expr
    },
    {
        "multiple_bases",
        StructInheritance_multiple_bases
    },
    {
        "assign_derived_to_base_const",
        StructInheritance_assign_derived_to_base_const
    },
    {
        "assign_derived_to_base_const_member_access",
        StructInheritance_assign_derived_to_base_const_member_access
    },
    {
        "assign_derived_to_base_const_chain",
        StructInheritance_assign_derived_to_base_const_chain
    },
    {
        "assign_derived_to_base_const_w_string",
        StructInheritance_assign_derived_to_base_const_w_string
    },
    {
        "assign_derived_to_base_prop",
        StructInheritance_assign_derived_to_base_prop
    },
    {
        "assign_derived_to_base_prop_at_instantiate",
        StructInheritance_assign_derived_to_base_prop_at_instantiate
    },
    {
        "assign_derived_to_base_mut",
        StructInheritance_assign_derived_to_base_mut
    },
    {
        "assign_derived_to_base_component",
        StructInheritance_assign_derived_to_base_component
    },
    {
        "assign_derived_to_base_component_in_template",
        StructInheritance_assign_derived_to_base_component_in_template
    },
    {
        "assign_derived_to_base_nested_member",
        StructInheritance_assign_derived_to_base_nested_member
    },
    {
        "assign_derived_to_base_nested_member_const",
        StructInheritance_assign_derived_to_base_nested_member_const
    },
    {
        "assign_derived_to_base_with",
        StructInheritance_assign_derived_to_base_with
    },
    {
        "assign_derived_to_base_expr_run",
        StructInheritance_assign_derived_to_base_expr_run
    },
    {
        "assign_base_to_derived_fails",
        StructInheritance_assign_base_to_derived_fails
    },
    {
        "assign_base_to_derived_component_fails",
        StructInheritance_assign_base_to_derived_component_fails
    },
    {
        "assign_unrelated_struct_fails",
        StructInheritance_assign_unrelated_struct_fails
    },
    {
        "assign_unrelated_struct_prop_fails",
        StructInheritance_assign_unrelated_struct_prop_fails
    },
    {
        "empty_base",
        StructInheritance_empty_base
    },
    {
        "empty_base_empty_derived",
        StructInheritance_empty_base_empty_derived
    }
};

bake_test_case TemplateParent_testcases[] = {
    {
        "props",
        TemplateParent_props
    },
    {
        "muts",
        TemplateParent_muts
    },
    {
        "mut_from_prop",
        TemplateParent_mut_from_prop
    },
    {
        "masking",
        TemplateParent_masking
    },
    {
        "inheritance",
        TemplateParent_inheritance
    },
    {
        "inherited_constraint",
        TemplateParent_inherited_constraint
    },
    {
        "radio_group",
        TemplateParent_radio_group
    },
    {
        "missing_parent",
        TemplateParent_missing_parent
    },
    {
        "wrong_parent",
        TemplateParent_wrong_parent
    },
    {
        "invalid_constraint",
        TemplateParent_invalid_constraint
    },
    {
        "duplicate_constraint",
        TemplateParent_duplicate_constraint
    },
    {
        "empty_base",
        TemplateParent_empty_base
    },
    {
        "parent_before_base",
        TemplateParent_parent_before_base
    },
    {
        "nested_members",
        TemplateParent_nested_members
    },
    {
        "multiple_instances",
        TemplateParent_multiple_instances
    },
    {
        "qualified_assignment",
        TemplateParent_qualified_assignment
    },
    {
        "async_mut_read",
        TemplateParent_async_mut_read
    },
    {
        "assign_prop",
        TemplateParent_assign_prop
    },
    {
        "assign_masked_const",
        TemplateParent_assign_masked_const
    },
    {
        "conflicting_constraint",
        TemplateParent_conflicting_constraint
    },
    {
        "unknown_constraint",
        TemplateParent_unknown_constraint
    },
    {
        "parent_is_immediate",
        TemplateParent_parent_is_immediate
    },
    {
        "radio_events",
        TemplateParent_radio_events
    },
    {
        "anonymous_instances",
        TemplateParent_anonymous_instances
    },
    {
        "native_instantiation",
        TemplateParent_native_instantiation
    },
    {
        "non_fragmenting_parent",
        TemplateParent_non_fragmenting_parent
    },
    {
        "missing_constraint_name",
        TemplateParent_missing_constraint_name
    },
    {
        "unknown_member",
        TemplateParent_unknown_member
    },
    {
        "assign_unknown_member",
        TemplateParent_assign_unknown_member
    }
};

bake_test_case TemplateInheritance_testcases[] = {
    {
        "base_template_prop",
        TemplateInheritance_base_template_prop
    },
    {
        "base_template_two_props",
        TemplateInheritance_base_template_two_props
    },
    {
        "base_template_no_own_props",
        TemplateInheritance_base_template_no_own_props
    },
    {
        "base_template_prop_default",
        TemplateInheritance_base_template_prop_default
    },
    {
        "base_template_prop_default_in_body",
        TemplateInheritance_base_template_prop_default_in_body
    },
    {
        "base_template_prop_set_at_instantiate",
        TemplateInheritance_base_template_prop_set_at_instantiate
    },
    {
        "base_template_prop_w_expr_default",
        TemplateInheritance_base_template_prop_w_expr_default
    },
    {
        "base_template_body",
        TemplateInheritance_base_template_body
    },
    {
        "base_template_string_prop",
        TemplateInheritance_base_template_string_prop
    },
    {
        "base_template_entity_prop",
        TemplateInheritance_base_template_entity_prop
    },
    {
        "base_struct",
        TemplateInheritance_base_struct
    },
    {
        "base_component_defined_in_c",
        TemplateInheritance_base_component_defined_in_c
    },
    {
        "chain",
        TemplateInheritance_chain
    },
    {
        "chain_props_in_body",
        TemplateInheritance_chain_props_in_body
    },
    {
        "chain_partial_defaults",
        TemplateInheritance_chain_partial_defaults
    },
    {
        "chain_defaults_in_body",
        TemplateInheritance_chain_defaults_in_body
    },
    {
        "two_derived",
        TemplateInheritance_two_derived
    },
    {
        "base_prop_change_updates_instance",
        TemplateInheritance_base_prop_change_updates_instance
    },
    {
        "base_prop_used_by_derived_prop_default",
        TemplateInheritance_base_prop_used_by_derived_prop_default
    },
    {
        "base_w_mut",
        TemplateInheritance_base_w_mut
    },
    {
        "derived_w_mut",
        TemplateInheritance_derived_w_mut
    },
    {
        "derived_prop_same_name_as_base",
        TemplateInheritance_derived_prop_same_name_as_base
    },
    {
        "base_not_a_struct",
        TemplateInheritance_base_not_a_struct
    },
    {
        "delete_base_template",
        TemplateInheritance_delete_base_template
    },
    {
        "mut_shadows_base_prop",
        TemplateInheritance_mut_shadows_base_prop
    },
    {
        "base_w_anonymous_array_member",
        TemplateInheritance_base_w_anonymous_array_member
    },
    {
        "base_w_count_one_array_member",
        TemplateInheritance_base_w_count_one_array_member
    },
    {
        "base_is_prefab",
        TemplateInheritance_base_is_prefab
    },
    {
        "base_is_enum",
        TemplateInheritance_base_is_enum
    },
    {
        "base_unresolved",
        TemplateInheritance_base_unresolved
    },
    {
        "base_declared_after_derived",
        TemplateInheritance_base_declared_after_derived
    },
    {
        "self_inherit",
        TemplateInheritance_self_inherit
    },
    {
        "missing_base_name",
        TemplateInheritance_missing_base_name
    },
    {
        "newline_before_scope",
        TemplateInheritance_newline_before_scope
    },
    {
        "no_space_around_colon",
        TemplateInheritance_no_space_around_colon
    },
    {
        "base_in_module",
        TemplateInheritance_base_in_module
    },
    {
        "base_in_module_path",
        TemplateInheritance_base_in_module_path
    },
    {
        "base_in_separate_script",
        TemplateInheritance_base_in_separate_script
    },
    {
        "run_script_twice",
        TemplateInheritance_run_script_twice
    },
    {
        "managed_script_update",
        TemplateInheritance_managed_script_update
    },
    {
        "managed_script_update_base_default",
        TemplateInheritance_managed_script_update_base_default
    },
    {
        "ast_to_str",
        TemplateInheritance_ast_to_str
    },
    {
        "derived_instance_json",
        TemplateInheritance_derived_instance_json
    },
    {
        "derived_instance_set_from_c",
        TemplateInheritance_derived_instance_set_from_c
    },
    {
        "const_before_prop_in_derived",
        TemplateInheritance_const_before_prop_in_derived
    },
    {
        "const_after_prop_in_derived",
        TemplateInheritance_const_after_prop_in_derived
    },
    {
        "derived_from_template_w_captured_const",
        TemplateInheritance_derived_from_template_w_captured_const
    },
    {
        "derived_prop_override_base_default",
        TemplateInheritance_derived_prop_override_base_default
    },
    {
        "derived_prop_override_struct_default",
        TemplateInheritance_derived_prop_override_struct_default
    },
    {
        "derived_prop_override_used_in_body",
        TemplateInheritance_derived_prop_override_used_in_body
    },
    {
        "derived_prop_override_chain",
        TemplateInheritance_derived_prop_override_chain
    },
    {
        "derived_prop_override_wrong_type_fails",
        TemplateInheritance_derived_prop_override_wrong_type_fails
    },
    {
        "derived_prop_override_no_default_fails",
        TemplateInheritance_derived_prop_override_no_default_fails
    },
    {
        "base_body_default_props",
        TemplateInheritance_base_body_default_props
    },
    {
        "base_body_partial_props",
        TemplateInheritance_base_body_partial_props
    },
    {
        "base_body_and_derived_body",
        TemplateInheritance_base_body_and_derived_body
    },
    {
        "base_body_multi_level",
        TemplateInheritance_base_body_multi_level
    },
    {
        "base_body_multi_level_default_props",
        TemplateInheritance_base_body_multi_level_default_props
    },
    {
        "base_body_prop_override",
        TemplateInheritance_base_body_prop_override
    },
    {
        "base_body_prop_override_provided_value",
        TemplateInheritance_base_body_prop_override_provided_value
    },
    {
        "base_body_prop_override_multi_level",
        TemplateInheritance_base_body_prop_override_multi_level
    },
    {
        "base_body_prop_override_multi_level_provided_value",
        TemplateInheritance_base_body_prop_override_multi_level_provided_value
    },
    {
        "base_body_prop_change",
        TemplateInheritance_base_body_prop_change
    },
    {
        "base_body_prop_change_multi_level",
        TemplateInheritance_base_body_prop_change_multi_level
    },
    {
        "derived_body_overrides_base_component",
        TemplateInheritance_derived_body_overrides_base_component
    },
    {
        "base_body_children",
        TemplateInheritance_base_body_children
    },
    {
        "remove_derived_cleans_up_base_body",
        TemplateInheritance_remove_derived_cleans_up_base_body
    },
    {
        "base_mut_in_derived_body",
        TemplateInheritance_base_mut_in_derived_body
    },
    {
        "base_mut_and_derived_mut",
        TemplateInheritance_base_mut_and_derived_mut
    },
    {
        "base_mut_multi_level",
        TemplateInheritance_base_mut_multi_level
    },
    {
        "base_mut_init_w_prop_override",
        TemplateInheritance_base_mut_init_w_prop_override
    },
    {
        "base_mut_set_from_c",
        TemplateInheritance_base_mut_set_from_c
    },
    {
        "mut_shadows_base_mut",
        TemplateInheritance_mut_shadows_base_mut
    },
    {
        "prop_shadows_base_mut",
        TemplateInheritance_prop_shadows_base_mut
    },
    {
        "base_async_block",
        TemplateInheritance_base_async_block
    },
    {
        "base_async_block_default_props",
        TemplateInheritance_base_async_block_default_props
    },
    {
        "base_async_block_multi_level",
        TemplateInheritance_base_async_block_multi_level
    },
    {
        "derived_async_block_assign_base_mut",
        TemplateInheritance_derived_async_block_assign_base_mut
    },
    {
        "base_async_block_mut_change_keeps_derived_block",
        TemplateInheritance_base_async_block_mut_change_keeps_derived_block
    },
    {
        "base_async_block_prop_change_restarts",
        TemplateInheritance_base_async_block_prop_change_restarts
    },
    {
        "base_async_block_remove_cancels",
        TemplateInheritance_base_async_block_remove_cancels
    },
    {
        "base_async_block_delete_cancels",
        TemplateInheritance_base_async_block_delete_cancels
    },
    {
        "base_async_block_two_instances",
        TemplateInheritance_base_async_block_two_instances
    },
    {
        "template_update_w_base",
        TemplateInheritance_template_update_w_base
    },
    {
        "template_in_entity_scope_w_base",
        TemplateInheritance_template_in_entity_scope_w_base
    },
    {
        "template_in_entity_scope_w_base_body",
        TemplateInheritance_template_in_entity_scope_w_base_body
    },
    {
        "template_in_kind_entity_scope_w_base",
        TemplateInheritance_template_in_kind_entity_scope_w_base
    },
    {
        "template_in_entity_scope_w_two_bases",
        TemplateInheritance_template_in_entity_scope_w_two_bases
    },
    {
        "derived_refers_to_base_child",
        TemplateInheritance_derived_refers_to_base_child
    },
    {
        "template_switch_base_async_assigns_mut_of_new_template",
        TemplateInheritance_template_switch_base_async_assigns_mut_of_new_template
    },
    {
        "template_for_derived_struct_w_base_prop",
        TemplateInheritance_template_for_derived_struct_w_base_prop
    },
    {
        "redefine_template",
        TemplateInheritance_redefine_template
    },
    {
        "inherit_from_queried_struct",
        TemplateInheritance_inherit_from_queried_struct
    },
    {
        "inherit_from_template_w_queried_mut",
        TemplateInheritance_inherit_from_template_w_queried_mut
    },
    {
        "derived_prop_override_array_w_base_elements",
        TemplateInheritance_derived_prop_override_array_w_base_elements
    },
    {
        "change_last_element_of_inherited_array",
        TemplateInheritance_change_last_element_of_inherited_array
    },
    {
        "change_prop_after_delete_type_of_other_prop",
        TemplateInheritance_change_prop_after_delete_type_of_other_prop
    }
};

bake_test_case TemplateProp_testcases[] = {
    {
        "prop_template_type",
        TemplateProp_prop_template_type
    },
    {
        "prop_template_type_default",
        TemplateProp_prop_template_type_default
    },
    {
        "use_as_tag",
        TemplateProp_use_as_tag
    },
    {
        "use_as_tag_dollar",
        TemplateProp_use_as_tag_dollar
    },
    {
        "use_as_tag_default",
        TemplateProp_use_as_tag_default
    },
    {
        "use_as_tag_on_instance",
        TemplateProp_use_as_tag_on_instance
    },
    {
        "use_w_initializer_partial",
        TemplateProp_use_w_initializer_partial
    },
    {
        "use_w_initializer_partial_dollar",
        TemplateProp_use_w_initializer_partial_dollar
    },
    {
        "use_w_initializer_full",
        TemplateProp_use_w_initializer_full
    },
    {
        "use_w_initializer_positional",
        TemplateProp_use_w_initializer_positional
    },
    {
        "use_w_initializer_expr",
        TemplateProp_use_w_initializer_expr
    },
    {
        "use_w_empty_initializer",
        TemplateProp_use_w_empty_initializer
    },
    {
        "use_in_with",
        TemplateProp_use_in_with
    },
    {
        "use_in_with_dollar",
        TemplateProp_use_in_with_dollar
    },
    {
        "use_in_with_w_initializer",
        TemplateProp_use_in_with_w_initializer
    },
    {
        "use_in_with_w_positional_initializer",
        TemplateProp_use_in_with_w_positional_initializer
    },
    {
        "member_access_in_expr",
        TemplateProp_member_access_in_expr
    },
    {
        "member_access_in_binary_expr_w_loop_var",
        TemplateProp_member_access_in_binary_expr_w_loop_var
    },
    {
        "prop_change_updates_children",
        TemplateProp_prop_change_updates_children
    },
    {
        "prop_change_from_c_updates_children",
        TemplateProp_prop_change_from_c_updates_children
    },
    {
        "multiple_template_props",
        TemplateProp_multiple_template_props
    },
    {
        "template_prop_w_other_props",
        TemplateProp_template_prop_w_other_props
    },
    {
        "template_prop_w_string_member",
        TemplateProp_template_prop_w_string_member
    },
    {
        "inherited_template_prop",
        TemplateProp_inherited_template_prop
    },
    {
        "inherited_template_prop_dollar",
        TemplateProp_inherited_template_prop_dollar
    },
    {
        "inherited_template_prop_chain",
        TemplateProp_inherited_template_prop_chain
    },
    {
        "prop_of_derived_template_type",
        TemplateProp_prop_of_derived_template_type
    },
    {
        "struct_prop_default_to_struct",
        TemplateProp_struct_prop_default_to_struct
    },
    {
        "struct_prop_explicit_struct_default",
        TemplateProp_struct_prop_explicit_struct_default
    },
    {
        "struct_prop_default_and_derived_template",
        TemplateProp_struct_prop_default_and_derived_template
    },
    {
        "nested_template_instantiation",
        TemplateProp_nested_template_instantiation
    },
    {
        "template_prop_in_for_loop",
        TemplateProp_template_prop_in_for_loop
    },
    {
        "template_prop_in_if",
        TemplateProp_template_prop_in_if
    },
    {
        "use_wo_template_keyword",
        TemplateProp_use_wo_template_keyword
    },
    {
        "prop_wo_template_keyword_as_value",
        TemplateProp_prop_wo_template_keyword_as_value
    },
    {
        "type_not_a_template",
        TemplateProp_type_not_a_template
    },
    {
        "type_is_primitive",
        TemplateProp_type_is_primitive
    },
    {
        "type_unresolved",
        TemplateProp_type_unresolved
    },
    {
        "type_is_self",
        TemplateProp_type_is_self
    },
    {
        "mut_template_type",
        TemplateProp_mut_template_type
    },
    {
        "const_template_type",
        TemplateProp_const_template_type
    },
    {
        "missing_type_name",
        TemplateProp_missing_type_name
    },
    {
        "use_as_pair_first",
        TemplateProp_use_as_pair_first
    },
    {
        "use_as_pair_second",
        TemplateProp_use_as_pair_second
    },
    {
        "use_as_pair_first_dollar",
        TemplateProp_use_as_pair_first_dollar
    },
    {
        "use_as_entity_kind",
        TemplateProp_use_as_entity_kind
    },
    {
        "use_w_wrong_member",
        TemplateProp_use_w_wrong_member
    },
    {
        "run_script_twice",
        TemplateProp_run_script_twice
    },
    {
        "managed_script_update",
        TemplateProp_managed_script_update
    },
    {
        "ast_to_str",
        TemplateProp_ast_to_str
    },
    {
        "instance_to_json",
        TemplateProp_instance_to_json
    },
    {
        "pass_to_child_template_same_type",
        TemplateProp_pass_to_child_template_same_type
    },
    {
        "pass_to_child_template_same_type_dollar",
        TemplateProp_pass_to_child_template_same_type_dollar
    },
    {
        "pass_to_child_template_positional",
        TemplateProp_pass_to_child_template_positional
    },
    {
        "pass_to_child_template_w_expr",
        TemplateProp_pass_to_child_template_w_expr
    },
    {
        "pass_to_child_template_w_with",
        TemplateProp_pass_to_child_template_w_with
    },
    {
        "pass_to_child_template_default",
        TemplateProp_pass_to_child_template_default
    },
    {
        "pass_to_child_template_update",
        TemplateProp_pass_to_child_template_update
    },
    {
        "pass_to_child_template_from_c",
        TemplateProp_pass_to_child_template_from_c
    },
    {
        "pass_to_child_template_two_levels",
        TemplateProp_pass_to_child_template_two_levels
    },
    {
        "pass_to_child_template_and_use_in_outer",
        TemplateProp_pass_to_child_template_and_use_in_outer
    },
    {
        "pass_derived_to_child_template_base",
        TemplateProp_pass_derived_to_child_template_base
    },
    {
        "pass_derived_to_child_template_base_positional",
        TemplateProp_pass_derived_to_child_template_base_positional
    },
    {
        "pass_derived_to_child_template_base_w_with",
        TemplateProp_pass_derived_to_child_template_base_w_with
    },
    {
        "pass_derived_to_child_template_base_update",
        TemplateProp_pass_derived_to_child_template_base_update
    },
    {
        "pass_derived_to_child_template_derived",
        TemplateProp_pass_derived_to_child_template_derived
    },
    {
        "pass_derived_to_child_template_base_two_levels",
        TemplateProp_pass_derived_to_child_template_base_two_levels
    },
    {
        "pass_base_to_child_template_derived_fails",
        TemplateProp_pass_base_to_child_template_derived_fails
    },
    {
        "pass_unrelated_to_child_template_fails",
        TemplateProp_pass_unrelated_to_child_template_fails
    },
    {
        "interface_prop_invalid_value",
        TemplateProp_interface_prop_invalid_value
    },
    {
        "interface_prop_unrelated_template",
        TemplateProp_interface_prop_unrelated_template
    },
    {
        "interface_prop_missing_value_defaults_to_interface",
        TemplateProp_interface_prop_missing_value_defaults_to_interface
    },
    {
        "interface_prop_empty_initializer",
        TemplateProp_interface_prop_empty_initializer
    },
    {
        "interface_prop_in_with_w_initializer",
        TemplateProp_interface_prop_in_with_w_initializer
    },
    {
        "interface_prop_dollar_initializer",
        TemplateProp_interface_prop_dollar_initializer
    },
    {
        "interface_prop_self_template",
        TemplateProp_interface_prop_self_template
    },
    {
        "interface_prop_instantiates_passed_template",
        TemplateProp_interface_prop_instantiates_passed_template
    },
    {
        "interface_prop_paren_syntax",
        TemplateProp_interface_prop_paren_syntax
    },
    {
        "interface_prop_false_branch",
        TemplateProp_interface_prop_false_branch
    },
    {
        "interface_prop_with_other_components",
        TemplateProp_interface_prop_with_other_components
    },
    {
        "interface_prop_default_template",
        TemplateProp_interface_prop_default_template
    },
    {
        "interface_prop_default_overridden",
        TemplateProp_interface_prop_default_overridden
    },
    {
        "interface_prop_default_overridden_from_c",
        TemplateProp_interface_prop_default_overridden_from_c
    },
    {
        "interface_prop_as_tag",
        TemplateProp_interface_prop_as_tag
    },
    {
        "interface_prop_as_tag_instantiates",
        TemplateProp_interface_prop_as_tag_instantiates
    },
    {
        "interface_prop_from_c",
        TemplateProp_interface_prop_from_c
    },
    {
        "interface_prop_change_template",
        TemplateProp_interface_prop_change_template
    },
    {
        "interface_prop_not_derived_fails",
        TemplateProp_interface_prop_not_derived_fails
    },
    {
        "interface_prop_not_template_fails",
        TemplateProp_interface_prop_not_template_fails
    },
    {
        "interface_prop_unset_defaults_to_interface",
        TemplateProp_interface_prop_unset_defaults_to_interface
    },
    {
        "interface_prop_unknown_member_fails",
        TemplateProp_interface_prop_unknown_member_fails
    },
    {
        "bool_prop_mul_flt_member",
        TemplateProp_bool_prop_mul_flt_member
    },
    {
        "bool_prop_in_flt_member_initializer",
        TemplateProp_bool_prop_in_flt_member_initializer
    },
    {
        "bool_prop_mul_flt_member_const",
        TemplateProp_bool_prop_mul_flt_member_const
    },
    {
        "string_prop_in_const",
        TemplateProp_string_prop_in_const
    },
    {
        "string_prop_in_2_consts",
        TemplateProp_string_prop_in_2_consts
    },
    {
        "string_prop_in_3_consts",
        TemplateProp_string_prop_in_3_consts
    },
    {
        "string_prop_in_const_w_adjacent_prop",
        TemplateProp_string_prop_in_const_w_adjacent_prop
    },
    {
        "string_prop_in_chained_consts",
        TemplateProp_string_prop_in_chained_consts
    },
    {
        "string_prop_in_consts_reassign",
        TemplateProp_string_prop_in_consts_reassign
    },
    {
        "string_prop_in_consts_deferred",
        TemplateProp_string_prop_in_consts_deferred
    },
    {
        "string_prop_in_consts_nested_template",
        TemplateProp_string_prop_in_consts_nested_template
    },
    {
        "template_ref_call_empty",
        TemplateProp_template_ref_call_empty
    },
    {
        "template_ref_call_positional",
        TemplateProp_template_ref_call_positional
    },
    {
        "template_ref_call_positional_inherited",
        TemplateProp_template_ref_call_positional_inherited
    },
    {
        "template_ref_call_named",
        TemplateProp_template_ref_call_named
    },
    {
        "template_ref_call_named_inherited_member",
        TemplateProp_template_ref_call_named_inherited_member
    },
    {
        "template_ref_call_use_site_overrides",
        TemplateProp_template_ref_call_use_site_overrides
    },
    {
        "template_ref_call_tag_form",
        TemplateProp_template_ref_call_tag_form
    },
    {
        "template_ref_call_in_with",
        TemplateProp_template_ref_call_in_with
    },
    {
        "template_ref_call_default",
        TemplateProp_template_ref_call_default
    },
    {
        "template_ref_call_w_const",
        TemplateProp_template_ref_call_w_const
    },
    {
        "template_ref_call_w_prop_expr",
        TemplateProp_template_ref_call_w_prop_expr
    },
    {
        "template_ref_call_update",
        TemplateProp_template_ref_call_update
    },
    {
        "template_ref_call_from_c_w_value",
        TemplateProp_template_ref_call_from_c_w_value
    },
    {
        "template_ref_call_too_many_args_fails",
        TemplateProp_template_ref_call_too_many_args_fails
    },
    {
        "template_ref_call_unknown_member_fails",
        TemplateProp_template_ref_call_unknown_member_fails
    },
    {
        "template_ref_call_not_derived_fails",
        TemplateProp_template_ref_call_not_derived_fails
    },
    {
        "template_ref_call_not_template_fails",
        TemplateProp_template_ref_call_not_template_fails
    },
    {
        "template_ref_call_ast_to_str",
        TemplateProp_template_ref_call_ast_to_str
    },
    {
        "template_ref_call_to_json",
        TemplateProp_template_ref_call_to_json
    },
    {
        "template_ref_nested_empty",
        TemplateProp_template_ref_nested_empty
    },
    {
        "template_ref_nested_positional",
        TemplateProp_template_ref_nested_positional
    },
    {
        "template_ref_nested_named",
        TemplateProp_template_ref_nested_named
    },
    {
        "template_ref_nested_multiple",
        TemplateProp_template_ref_nested_multiple
    },
    {
        "template_ref_nested_update",
        TemplateProp_template_ref_nested_update
    },
    {
        "template_ref_nested_default",
        TemplateProp_template_ref_nested_default
    },
    {
        "any_prop_template_value",
        TemplateProp_any_prop_template_value
    },
    {
        "any_prop_template_call_value",
        TemplateProp_any_prop_template_call_value
    },
    {
        "any_prop_struct_value",
        TemplateProp_any_prop_struct_value
    },
    {
        "any_prop_default_template",
        TemplateProp_any_prop_default_template
    },
    {
        "any_prop_default_struct",
        TemplateProp_any_prop_default_struct
    },
    {
        "any_prop_in_with",
        TemplateProp_any_prop_in_with
    },
    {
        "any_prop_update",
        TemplateProp_any_prop_update
    },
    {
        "any_prop_vector",
        TemplateProp_any_prop_vector
    },
    {
        "any_prop_from_c",
        TemplateProp_any_prop_from_c
    },
    {
        "any_prop_ast_to_str",
        TemplateProp_any_prop_ast_to_str
    },
    {
        "any_prop_missing_value_fails",
        TemplateProp_any_prop_missing_value_fails
    },
    {
        "any_prop_initializer_fails",
        TemplateProp_any_prop_initializer_fails
    },
    {
        "any_prop_with_initializer_fails",
        TemplateProp_any_prop_with_initializer_fails
    },
    {
        "any_prop_not_struct_fails",
        TemplateProp_any_prop_not_struct_fails
    },
    {
        "any_prop_mut_fails",
        TemplateProp_any_prop_mut_fails
    },
    {
        "template_ref_prop_call_as_template_arg",
        TemplateProp_template_ref_prop_call_as_template_arg
    },
    {
        "derived_template_inherits_base_defaults",
        TemplateProp_derived_template_inherits_base_defaults
    },
    {
        "template_interface_prop_default",
        TemplateProp_template_interface_prop_default
    },
    {
        "template_interface_prop_call_as_template_arg",
        TemplateProp_template_interface_prop_call_as_template_arg
    },
    {
        "empty_struct_base",
        TemplateProp_empty_struct_base
    },
    {
        "empty_struct_interface_prop",
        TemplateProp_empty_struct_interface_prop
    },
    {
        "empty_struct_interface_prop_as_template_arg",
        TemplateProp_empty_struct_interface_prop_as_template_arg
    },
    {
        "empty_struct_in_interface_scope",
        TemplateProp_empty_struct_in_interface_scope
    },
    {
        "empty_template_base",
        TemplateProp_empty_template_base
    },
    {
        "empty_template_interface_prop",
        TemplateProp_empty_template_interface_prop
    },
    {
        "empty_template_in_interface_scope",
        TemplateProp_empty_template_in_interface_scope
    },
    {
        "prop_default_from_nested_struct_const",
        TemplateProp_prop_default_from_nested_struct_const
    },
    {
        "prop_default_from_nested_struct_const_member",
        TemplateProp_prop_default_from_nested_struct_const_member
    },
    {
        "interface_prop_deleted_template",
        TemplateProp_interface_prop_deleted_template
    },
    {
        "interface_prop_as_tag_deleted_template",
        TemplateProp_interface_prop_as_tag_deleted_template
    },
    {
        "prop_w_own_template_type",
        TemplateProp_prop_w_own_template_type
    },
    {
        "prop_redeclared_in_nested_scope",
        TemplateProp_prop_redeclared_in_nested_scope
    },
    {
        "mut_redeclared_in_with_scope",
        TemplateProp_mut_redeclared_in_with_scope
    },
    {
        "interface_prop_partial_assign_existing_component",
        TemplateProp_interface_prop_partial_assign_existing_component
    }
};

bake_test_case TemplateVectorProp_testcases[] = {
    {
        "declaration_w_default",
        TemplateVectorProp_declaration_w_default
    },
    {
        "declaration_wo_default",
        TemplateVectorProp_declaration_wo_default
    },
    {
        "count",
        TemplateVectorProp_count
    },
    {
        "index_instantiate_w_initializer",
        TemplateVectorProp_index_instantiate_w_initializer
    },
    {
        "index_tag_form",
        TemplateVectorProp_index_tag_form
    },
    {
        "index_tag_form_instantiates",
        TemplateVectorProp_index_tag_form_instantiates
    },
    {
        "index_empty_initializer",
        TemplateVectorProp_index_empty_initializer
    },
    {
        "pass_element_to_interface_prop",
        TemplateVectorProp_pass_element_to_interface_prop
    },
    {
        "iterate_w_for",
        TemplateVectorProp_iterate_w_for
    },
    {
        "index_by_rng",
        TemplateVectorProp_index_by_rng
    },
    {
        "override_kind_syntax",
        TemplateVectorProp_override_kind_syntax
    },
    {
        "override_component_syntax",
        TemplateVectorProp_override_component_syntax
    },
    {
        "native_set_id",
        TemplateVectorProp_native_set_id
    },
    {
        "expr_run_props",
        TemplateVectorProp_expr_run_props
    },
    {
        "index_out_of_range_fails",
        TemplateVectorProp_index_out_of_range_fails
    },
    {
        "index_empty_vector_fails",
        TemplateVectorProp_index_empty_vector_fails
    },
    {
        "default_not_derived_fails",
        TemplateVectorProp_default_not_derived_fails
    },
    {
        "value_not_derived_fails",
        TemplateVectorProp_value_not_derived_fails
    },
    {
        "value_not_derived_from_c_fails",
        TemplateVectorProp_value_not_derived_from_c_fails
    },
    {
        "template_type_vector",
        TemplateVectorProp_template_type_vector
    },
    {
        "bare_vector_prop_as_component_fails",
        TemplateVectorProp_bare_vector_prop_as_component_fails
    },
    {
        "reactive_prop_change",
        TemplateVectorProp_reactive_prop_change
    },
    {
        "reactive_prop_change_from_script",
        TemplateVectorProp_reactive_prop_change_from_script
    },
    {
        "nested_template",
        TemplateVectorProp_nested_template
    },
    {
        "template_inheritance",
        TemplateVectorProp_template_inheritance
    },
    {
        "index_in_interpolated_string",
        TemplateVectorProp_index_in_interpolated_string
    },
    {
        "collection_value_still_parses",
        TemplateVectorProp_collection_value_still_parses
    },
    {
        "to_str",
        TemplateVectorProp_to_str
    },
    {
        "template_ref_call_default",
        TemplateVectorProp_template_ref_call_default
    },
    {
        "template_ref_call_positional",
        TemplateVectorProp_template_ref_call_positional
    },
    {
        "template_ref_call_instance",
        TemplateVectorProp_template_ref_call_instance
    },
    {
        "template_ref_call_tag_form",
        TemplateVectorProp_template_ref_call_tag_form
    },
    {
        "template_ref_call_iterate_w_for",
        TemplateVectorProp_template_ref_call_iterate_w_for
    },
    {
        "template_ref_call_pass_element_to_interface_prop",
        TemplateVectorProp_template_ref_call_pass_element_to_interface_prop
    },
    {
        "template_ref_call_index_in_interpolated_string",
        TemplateVectorProp_template_ref_call_index_in_interpolated_string
    },
    {
        "template_ref_call_update",
        TemplateVectorProp_template_ref_call_update
    },
    {
        "template_ref_from_c_w_value",
        TemplateVectorProp_template_ref_from_c_w_value
    },
    {
        "template_ref_call_nested",
        TemplateVectorProp_template_ref_call_nested
    },
    {
        "template_ref_call_nested_ref",
        TemplateVectorProp_template_ref_call_nested_ref
    },
    {
        "template_ref_call_not_derived_fails",
        TemplateVectorProp_template_ref_call_not_derived_fails
    }
};

bake_test_case Scenario_testcases[] = {
    {
        "rocket_instantiate",
        Scenario_rocket_instantiate
    },
    {
        "rocket_partial_loaded",
        Scenario_rocket_partial_loaded
    },
    {
        "rocket_partial_fuel",
        Scenario_rocket_partial_fuel
    },
    {
        "rocket_partial_engines",
        Scenario_rocket_partial_engines
    },
    {
        "rocket_partial_valid_toggle_twice",
        Scenario_rocket_partial_valid_toggle_twice
    },
    {
        "rocket_many_instances_independent",
        Scenario_rocket_many_instances_independent
    },
    {
        "bunny_partial_value",
        Scenario_bunny_partial_value
    },
    {
        "bunny_partial_branch",
        Scenario_bunny_partial_branch
    },
    {
        "gauge_partial_text_and_frac",
        Scenario_gauge_partial_text_and_frac
    },
    {
        "nested_template_reeval_keeps_children",
        Scenario_nested_template_reeval_keeps_children
    },
    {
        "template_tree_annotation_applies_to_instances",
        Scenario_template_tree_annotation_applies_to_instances
    },
    {
        "ir_and_ast_instances_coexist",
        Scenario_ir_and_ast_instances_coexist
    },
    {
        "traffic_car_blinkers",
        Scenario_traffic_car_blinkers
    },
    {
        "traffic_streetlamp_daylight",
        Scenario_traffic_streetlamp_daylight
    }
};

bake_test_case Edit_testcases[] = {
    {
        "source_entity",
        Edit_source_entity
    },
    {
        "source_entity_w_scope",
        Edit_source_entity_w_scope
    },
    {
        "source_entity_w_kind",
        Edit_source_entity_w_kind
    },
    {
        "source_entity_w_kind_scope",
        Edit_source_entity_w_kind_scope
    },
    {
        "source_entity_w_base",
        Edit_source_entity_w_base
    },
    {
        "source_entity_w_base_scope",
        Edit_source_entity_w_base_scope
    },
    {
        "source_entity_w_paren",
        Edit_source_entity_w_paren
    },
    {
        "source_entity_w_paren_scope",
        Edit_source_entity_w_paren_scope
    },
    {
        "source_anonymous_entity",
        Edit_source_anonymous_entity
    },
    {
        "source_child_entity",
        Edit_source_child_entity
    },
    {
        "source_entity_w_trailing_comment",
        Edit_source_entity_w_trailing_comment
    },
    {
        "source_entity_in_with_scope",
        Edit_source_entity_in_with_scope
    },
    {
        "source_template_instance",
        Edit_source_template_instance
    },
    {
        "source_template_body_entity",
        Edit_source_template_body_entity
    },
    {
        "source_for_loop_entity",
        Edit_source_for_loop_entity
    },
    {
        "source_foreign_entity",
        Edit_source_foreign_entity
    },
    {
        "source_unknown_entity",
        Edit_source_unknown_entity
    },
    {
        "source_entity_declared_twice",
        Edit_source_entity_declared_twice
    },
    {
        "source_include_entity",
        Edit_source_include_entity
    },
    {
        "source_managed_script",
        Edit_source_managed_script
    },
    {
        "source_line_column",
        Edit_source_line_column
    },
    {
        "source_component_stmt_ends",
        Edit_source_component_stmt_ends
    },
    {
        "set_named_initializer",
        Edit_set_named_initializer
    },
    {
        "set_positional_initializer",
        Edit_set_positional_initializer
    },
    {
        "set_positional_enum_map",
        Edit_set_positional_enum_map
    },
    {
        "set_empty_initializer",
        Edit_set_empty_initializer
    },
    {
        "set_partial_initializer",
        Edit_set_partial_initializer
    },
    {
        "set_multi_line_initializer",
        Edit_set_multi_line_initializer
    },
    {
        "set_value_form",
        Edit_set_value_form
    },
    {
        "set_collection_form",
        Edit_set_collection_form
    },
    {
        "set_paren_initializer",
        Edit_set_paren_initializer
    },
    {
        "set_preserves_comments",
        Edit_set_preserves_comments
    },
    {
        "set_preserves_blank_lines_and_indent",
        Edit_set_preserves_blank_lines_and_indent
    },
    {
        "set_tabs_indent",
        Edit_set_tabs_indent
    },
    {
        "set_append_to_existing_scope",
        Edit_set_append_to_existing_scope
    },
    {
        "set_append_to_empty_scope",
        Edit_set_append_to_empty_scope
    },
    {
        "set_append_no_scope",
        Edit_set_append_no_scope
    },
    {
        "set_append_w_using",
        Edit_set_append_w_using
    },
    {
        "set_append_w_module",
        Edit_set_append_w_module
    },
    {
        "set_expr",
        Edit_set_expr
    },
    {
        "set_expr_append",
        Edit_set_expr_append
    },
    {
        "set_nested_child",
        Edit_set_nested_child
    },
    {
        "set_anonymous_entity",
        Edit_set_anonymous_entity
    },
    {
        "set_in_with_scope",
        Edit_set_in_with_scope
    },
    {
        "set_float_roundtrip",
        Edit_set_float_roundtrip
    },
    {
        "set_template_body_entity",
        Edit_set_template_body_entity
    },
    {
        "set_for_loop_entity_fails",
        Edit_set_for_loop_entity_fails
    },
    {
        "set_foreign_entity_fails",
        Edit_set_foreign_entity_fails
    },
    {
        "set_twice_same_component",
        Edit_set_twice_same_component
    },
    {
        "remove_component",
        Edit_remove_component
    },
    {
        "remove_component_multi_line",
        Edit_remove_component_multi_line
    },
    {
        "remove_missing_component",
        Edit_remove_missing_component
    },
    {
        "remove_tag",
        Edit_remove_tag
    },
    {
        "delete_first",
        Edit_delete_first
    },
    {
        "delete_w_annotation",
        Edit_delete_w_annotation
    },
    {
        "custom_annotation",
        Edit_custom_annotation
    },
    {
        "delete_w_custom_annotation",
        Edit_delete_w_custom_annotation
    },
    {
        "function_w_annotation",
        Edit_function_w_annotation
    },
    {
        "remove_component_second_block",
        Edit_remove_component_second_block
    },
    {
        "delete_middle",
        Edit_delete_middle
    },
    {
        "delete_last",
        Edit_delete_last
    },
    {
        "delete_nested_child",
        Edit_delete_nested_child
    },
    {
        "delete_entity_w_edits_inside",
        Edit_delete_entity_w_edits_inside
    },
    {
        "delete_w_trailing_comment",
        Edit_delete_w_trailing_comment
    },
    {
        "delete_preserves_preceding_comment",
        Edit_delete_preserves_preceding_comment
    },
    {
        "multiple_edits_one_apply",
        Edit_multiple_edits_one_apply
    },
    {
        "apply_twice_same_result",
        Edit_apply_twice_same_result
    },
    {
        "apply_result_runs",
        Edit_apply_result_runs
    },
    {
        "apply_deleted_entity_gone",
        Edit_apply_deleted_entity_gone
    },
    {
        "apply_no_edits",
        Edit_apply_no_edits
    },
    {
        "set_in_module_script",
        Edit_set_in_module_script
    },
    {
        "set_replaces_tag_stmt",
        Edit_set_replaces_tag_stmt
    },
    {
        "set_f32_shortest_repr",
        Edit_set_f32_shortest_repr
    },
    {
        "set_f32_integral_no_fraction",
        Edit_set_f32_integral_no_fraction
    },
    {
        "set_f32_negative_zero",
        Edit_set_f32_negative_zero
    },
    {
        "set_f32_third",
        Edit_set_f32_third
    },
    {
        "set_f32_small_exponent",
        Edit_set_f32_small_exponent
    },
    {
        "set_f32_roundtrips_in_script",
        Edit_set_f32_roundtrips_in_script
    },
    {
        "set_f64_shortest_repr",
        Edit_set_f64_shortest_repr
    },
    {
        "delete_blank_line_before_and_after",
        Edit_delete_blank_line_before_and_after
    },
    {
        "delete_blank_line_first_in_file",
        Edit_delete_blank_line_first_in_file
    },
    {
        "delete_blank_line_last_in_file",
        Edit_delete_blank_line_last_in_file
    },
    {
        "delete_blank_line_first_in_scope",
        Edit_delete_blank_line_first_in_scope
    },
    {
        "delete_blank_line_last_in_scope",
        Edit_delete_blank_line_last_in_scope
    },
    {
        "delete_blank_line_middle_in_scope",
        Edit_delete_blank_line_middle_in_scope
    },
    {
        "delete_blank_line_only_after",
        Edit_delete_blank_line_only_after
    },
    {
        "delete_blank_line_only_before",
        Edit_delete_blank_line_only_before
    },
    {
        "source_two_managed_code_scripts",
        Edit_source_two_managed_code_scripts
    },
    {
        "edit_two_managed_code_scripts",
        Edit_edit_two_managed_code_scripts
    },
    {
        "source_two_managed_file_scripts",
        Edit_source_two_managed_file_scripts
    },
    {
        "include_creates_managed_script",
        Edit_include_creates_managed_script
    },
    {
        "include_resolves_relative_to_script_dir",
        Edit_include_resolves_relative_to_script_dir
    },
    {
        "include_edit_applies_to_included_file",
        Edit_include_edit_applies_to_included_file
    },
    {
        "include_parent_update_keeps_included_script",
        Edit_include_parent_update_keeps_included_script
    },
    {
        "include_update_included_script",
        Edit_include_update_included_script
    },
    {
        "include_clear_parent_keeps_included_script",
        Edit_include_clear_parent_keeps_included_script
    },
    {
        "entity_owner_plain",
        Edit_entity_owner_plain
    },
    {
        "entity_owner_no_script",
        Edit_entity_owner_no_script
    },
    {
        "entity_owner_unmanaged_script",
        Edit_entity_owner_unmanaged_script
    },
    {
        "entity_owner_for_loop_entity",
        Edit_entity_owner_for_loop_entity
    },
    {
        "delete_recorded_before_entity_deleted",
        Edit_delete_recorded_before_entity_deleted
    },
    {
        "clear_delete_after_entity_deleted",
        Edit_clear_delete_after_entity_deleted
    },
    {
        "clear_set",
        Edit_clear_set
    },
    {
        "clear_unknown_edit",
        Edit_clear_unknown_edit
    },
    {
        "set_after_clear",
        Edit_set_after_clear
    },
    {
        "count_edits",
        Edit_count_edits
    },
    {
        "set_for_recreated_entity_after_clear",
        Edit_set_for_recreated_entity_after_clear
    },
    {
        "from_scene_no_changes",
        Edit_from_scene_no_changes
    },
    {
        "from_scene_no_changes_float_literal",
        Edit_from_scene_no_changes_float_literal
    },
    {
        "from_scene_changed_value",
        Edit_from_scene_changed_value
    },
    {
        "from_scene_changed_value_named",
        Edit_from_scene_changed_value_named
    },
    {
        "from_scene_preserves_layout",
        Edit_from_scene_preserves_layout
    },
    {
        "from_scene_changed_child",
        Edit_from_scene_changed_child
    },
    {
        "from_scene_multiple_entities",
        Edit_from_scene_multiple_entities
    },
    {
        "from_scene_partial_initializer",
        Edit_from_scene_partial_initializer
    },
    {
        "from_scene_updates_entities",
        Edit_from_scene_updates_entities
    },
    {
        "from_scene_skip_variable_expr",
        Edit_from_scene_skip_variable_expr
    },
    {
        "from_scene_skip_removed_component",
        Edit_from_scene_skip_removed_component
    },
    {
        "from_scene_skip_added_component",
        Edit_from_scene_skip_added_component
    },
    {
        "from_scene_skip_deleted_component",
        Edit_from_scene_skip_deleted_component
    },
    {
        "from_scene_skip_template_body",
        Edit_from_scene_skip_template_body
    },
    {
        "from_scene_pair",
        Edit_from_scene_pair
    },
    {
        "from_scene_not_a_script",
        Edit_from_scene_not_a_script
    },
    {
        "save",
        Edit_save
    },
    {
        "save_no_filename",
        Edit_save_no_filename
    },
    {
        "save_not_a_script",
        Edit_save_not_a_script
    },
    {
        "set_append_no_scope_two_components",
        Edit_set_append_no_scope_two_components
    },
    {
        "set_append_no_scope_four_spaces",
        Edit_set_append_no_scope_four_spaces
    },
    {
        "set_append_no_scope_tabs",
        Edit_set_append_no_scope_tabs
    },
    {
        "set_append_to_one_line_scope_two_components",
        Edit_set_append_to_one_line_scope_two_components
    },
    {
        "set_null_entity_member",
        Edit_set_null_entity_member
    },
    {
        "set_null_entity_positional",
        Edit_set_null_entity_positional
    },
    {
        "source_entity_id_is_literal",
        Edit_source_entity_id_is_literal
    },
    {
        "source_entity_id_expr_not_literal",
        Edit_source_entity_id_expr_not_literal
    },
    {
        "set_member_of_vector_element",
        Edit_set_member_of_vector_element
    },
    {
        "set_member_through_value",
        Edit_set_member_through_value
    },
    {
        "set_long_value_one_line",
        Edit_set_long_value_one_line
    },
    {
        "set_wraps_long_value",
        Edit_set_wraps_long_value
    },
    {
        "set_wraps_nested_value",
        Edit_set_wraps_nested_value
    },
    {
        "set_member_wraps_long_value",
        Edit_set_member_wraps_long_value
    },
    {
        "set_member_wraps_in_multi_line_value",
        Edit_set_member_wraps_in_multi_line_value
    },
    {
        "set_f32_member_shortest",
        Edit_set_f32_member_shortest
    },
    {
        "set_member_newline_separated",
        Edit_set_member_newline_separated
    },
    {
        "set_member_newline_separated_positional",
        Edit_set_member_newline_separated_positional
    },
    {
        "set_member_newline_separated_array",
        Edit_set_member_newline_separated_array
    },
    {
        "set_member_newline_separated_negative",
        Edit_set_member_newline_separated_negative
    },
    {
        "set_member_newline_separated_operator",
        Edit_set_member_newline_separated_operator
    },
    {
        "set_member_newline_separated_string",
        Edit_set_member_newline_separated_string
    },
    {
        "set_member_newline_separated_nested",
        Edit_set_member_newline_separated_nested
    },
    {
        "set_member_newline_separated_comment",
        Edit_set_member_newline_separated_comment
    },
    {
        "set_member_newline_separated_add",
        Edit_set_member_newline_separated_add
    },
    {
        "set_member_add_after_comment",
        Edit_set_member_add_after_comment
    },
    {
        "set_member_newline_separated_vector_element",
        Edit_set_member_newline_separated_vector_element
    },
    {
        "set_member_newline_separated_vector_struct_element",
        Edit_set_member_newline_separated_vector_struct_element
    },
    {
        "source_char_literal",
        Edit_source_char_literal
    },
    {
        "set_member_after_char_literal",
        Edit_set_member_after_char_literal
    },
    {
        "from_scene_changed_value_w_char_literal",
        Edit_from_scene_changed_value_w_char_literal
    },
    {
        "rename_entity",
        Edit_rename_entity
    },
    {
        "rename_entity_w_kind",
        Edit_rename_entity_w_kind
    },
    {
        "rename_instance",
        Edit_rename_instance
    },
    {
        "set_member_empty_path_on_tag",
        Edit_set_member_empty_path_on_tag
    },
    {
        "lookup_in_scope",
        Edit_lookup_in_scope
    },
    {
        "id_str_in_scope",
        Edit_id_str_in_scope
    },
    {
        "set_names_component_in_scope",
        Edit_set_names_component_in_scope
    },
    {
        "add_child_to_prefab_not_owned_by_script",
        Edit_add_child_to_prefab_not_owned_by_script
    },
    {
        "set_parent_to_prefab_not_owned_by_script",
        Edit_set_parent_to_prefab_not_owned_by_script
    }
};

bake_test_case EditTemplate_testcases[] = {
    {
        "source_body_entity",
        EditTemplate_source_body_entity
    },
    {
        "source_body_entity_no_scope",
        EditTemplate_source_body_entity_no_scope
    },
    {
        "source_body_entity_nested",
        EditTemplate_source_body_entity_nested
    },
    {
        "source_body_entity_anonymous",
        EditTemplate_source_body_entity_anonymous
    },
    {
        "source_body_entity_in_with_scope",
        EditTemplate_source_body_entity_in_with_scope
    },
    {
        "source_body_entity_in_if_scope",
        EditTemplate_source_body_entity_in_if_scope
    },
    {
        "source_body_for_loop_entity",
        EditTemplate_source_body_for_loop_entity
    },
    {
        "source_body_entity_computed_name",
        EditTemplate_source_body_entity_computed_name
    },
    {
        "source_instance_stmt_has_no_template",
        EditTemplate_source_instance_stmt_has_no_template
    },
    {
        "source_body_entity_two_instances",
        EditTemplate_source_body_entity_two_instances
    },
    {
        "source_nested_template_instance",
        EditTemplate_source_nested_template_instance
    },
    {
        "source_body_entity_other_script",
        EditTemplate_source_body_entity_other_script
    },
    {
        "set_body_entity",
        EditTemplate_set_body_entity
    },
    {
        "set_body_entity_replaces_prop_expr",
        EditTemplate_set_body_entity_replaces_prop_expr
    },
    {
        "set_body_entity_empty_scope",
        EditTemplate_set_body_entity_empty_scope
    },
    {
        "set_body_entity_via_either_instance",
        EditTemplate_set_body_entity_via_either_instance
    },
    {
        "delete_body_entity",
        EditTemplate_delete_body_entity
    },
    {
        "remove_body_entity_component",
        EditTemplate_remove_body_entity_component
    },
    {
        "edit_body_for_loop_entity_fails",
        EditTemplate_edit_body_for_loop_entity_fails
    },
    {
        "apply_update_all_instances",
        EditTemplate_apply_update_all_instances
    },
    {
        "apply_update_instance_override_wins",
        EditTemplate_apply_update_instance_override_wins
    },
    {
        "apply_update_delete_removes_from_all",
        EditTemplate_apply_update_delete_removes_from_all
    },
    {
        "entity_owner_body_entity",
        EditTemplate_entity_owner_body_entity
    },
    {
        "entity_owner_body_entity_unmanaged",
        EditTemplate_entity_owner_body_entity_unmanaged
    },
    {
        "source_template_in_included_file",
        EditTemplate_source_template_in_included_file
    },
    {
        "edit_template_in_included_file",
        EditTemplate_edit_template_in_included_file
    },
    {
        "body_entity_template_pair_in_nested_scopes",
        EditTemplate_body_entity_template_pair_in_nested_scopes
    },
    {
        "source_body_entity_nested_in_if_scope",
        EditTemplate_source_body_entity_nested_in_if_scope
    },
    {
        "source_body_entity_in_else_scope",
        EditTemplate_source_body_entity_in_else_scope
    },
    {
        "source_body_entity_in_with_scope_nested",
        EditTemplate_source_body_entity_in_with_scope_nested
    },
    {
        "entity_owner_nested_template_component_assignment",
        EditTemplate_entity_owner_nested_template_component_assignment
    },
    {
        "entity_owner_body_entity_in_for_loop_rows",
        EditTemplate_entity_owner_body_entity_in_for_loop_rows
    },
    {
        "source_body_entity_not_in_scene_script",
        EditTemplate_source_body_entity_not_in_scene_script
    },
    {
        "apply_update_body_entity_in_if_scope",
        EditTemplate_apply_update_body_entity_in_if_scope
    },
    {
        "delete_body_entity_recorded_before_delete",
        EditTemplate_delete_body_entity_recorded_before_delete
    },
    {
        "clear_delete_body_entity",
        EditTemplate_clear_delete_body_entity
    },
    {
        "clear_set_body_entity",
        EditTemplate_clear_set_body_entity
    },
    {
        "apply_update_delete_body_entity_recorded_before_delete",
        EditTemplate_apply_update_delete_body_entity_recorded_before_delete
    },
    {
        "source_template",
        EditTemplate_source_template
    },
    {
        "source_template_other_script",
        EditTemplate_source_template_other_script
    },
    {
        "entity_owner_template",
        EditTemplate_entity_owner_template
    }
};

bake_test_case Reload_testcases[] = {
    {
        "added_entity",
        Reload_added_entity
    },
    {
        "changed_entity",
        Reload_changed_entity
    },
    {
        "removed_entity",
        Reload_removed_entity
    },
    {
        "removed_component",
        Reload_removed_component
    },
    {
        "parse_error_keeps_world",
        Reload_parse_error_keeps_world
    },
    {
        "parse_error_then_reload",
        Reload_parse_error_then_reload
    },
    {
        "from_file",
        Reload_from_file
    },
    {
        "from_file_removed_entity",
        Reload_from_file_removed_entity
    },
    {
        "from_file_parse_error_keeps_world",
        Reload_from_file_parse_error_keeps_world
    },
    {
        "without_filename",
        Reload_without_filename
    },
    {
        "not_a_script",
        Reload_not_a_script
    },
    {
        "keeps_entities_outside_script",
        Reload_keeps_entities_outside_script
    },
    {
        "saved_code_from_file",
        Reload_saved_code_from_file
    },
    {
        "saved_code_from_code",
        Reload_saved_code_from_code
    },
    {
        "undo",
        Reload_undo
    },
    {
        "undo_same_code",
        Reload_undo_same_code
    },
    {
        "undo_bounded",
        Reload_undo_bounded
    },
    {
        "prefab_inherited_by_entity_of_other_script",
        Reload_prefab_inherited_by_entity_of_other_script
    },
    {
        "prefab_inherited_by_entity_of_other_script_same_code",
        Reload_prefab_inherited_by_entity_of_other_script_same_code
    },
    {
        "conditional_isa_of_other_script",
        Reload_conditional_isa_of_other_script
    },
    {
        "entity_in_component_value_of_other_script",
        Reload_entity_in_component_value_of_other_script
    },
    {
        "children_of_entity_of_other_script",
        Reload_children_of_entity_of_other_script
    },
    {
        "using_scope_of_other_script",
        Reload_using_scope_of_other_script
    },
    {
        "template_of_other_script",
        Reload_template_of_other_script
    },
    {
        "exported_const_of_other_script",
        Reload_exported_const_of_other_script
    },
    {
        "function_of_other_script",
        Reload_function_of_other_script
    },
    {
        "transitive_dependents",
        Reload_transitive_dependents
    },
    {
        "dependent_evaluated_once",
        Reload_dependent_evaluated_once
    },
    {
        "diamond_dependents",
        Reload_diamond_dependents
    },
    {
        "cyclic_dependents",
        Reload_cyclic_dependents
    },
    {
        "failed_update_reevaluates_dependents",
        Reload_failed_update_reevaluates_dependents
    },
    {
        "deleted_script_keeps_dependents",
        Reload_deleted_script_keeps_dependents
    },
    {
        "dependency_dropped_after_update",
        Reload_dependency_dropped_after_update
    },
    {
        "template_body_refs_entity_of_other_script",
        Reload_template_body_refs_entity_of_other_script
    },
    {
        "template_instance_refs_entity_of_instantiating_script",
        Reload_template_instance_refs_entity_of_instantiating_script
    },
    {
        "failed_dependent_evaluated_once_after_fix",
        Reload_failed_dependent_evaluated_once_after_fix
    },
    {
        "recreate_deleted_script_w_function",
        Reload_recreate_deleted_script_w_function
    },
    {
        "redefine_function_of_deleted_script",
        Reload_redefine_function_of_deleted_script
    },
    {
        "function_of_deleted_script_is_deleted",
        Reload_function_of_deleted_script_is_deleted
    },
    {
        "redefine_function_of_other_script",
        Reload_redefine_function_of_other_script
    },
    {
        "recreate_deleted_script_w_template",
        Reload_recreate_deleted_script_w_template
    },
    {
        "redefine_template_of_deleted_script",
        Reload_redefine_template_of_deleted_script
    },
    {
        "delete_script_deletes_its_entities",
        Reload_delete_script_deletes_its_entities
    },
    {
        "update_deletes_own_script_entity",
        Reload_update_deletes_own_script_entity
    },
    {
        "delete_script_reevaluates_dependents",
        Reload_delete_script_reevaluates_dependents
    }
};

bake_test_case Command_testcases[] = {
    {
        "session_init",
        Command_session_init
    },
    {
        "session_init_w_desc",
        Command_session_init_w_desc
    },
    {
        "session_init_after_sessions_deleted",
        Command_session_init_after_sessions_deleted
    },
    {
        "get_session_outside_command",
        Command_get_session_outside_command
    },
    {
        "get_session_in_command",
        Command_get_session_in_command
    },
    {
        "custom_command_optional_args",
        Command_custom_command_optional_args
    },
    {
        "custom_command_error",
        Command_custom_command_error
    },
    {
        "history",
        Command_history
    },
    {
        "history_bounded",
        Command_history_bounded
    },
    {
        "history_results",
        Command_history_results
    },
    {
        "history_results_bounded",
        Command_history_results_bounded
    },
    {
        "history_results_deleted_scope",
        Command_history_results_deleted_scope
    },
    {
        "clear",
        Command_clear
    },
    {
        "clear_results",
        Command_clear_results
    },
    {
        "invalid_session",
        Command_invalid_session
    },
    {
        "unknown_command",
        Command_unknown_command
    },
    {
        "empty_command",
        Command_empty_command
    },
    {
        "too_many_args",
        Command_too_many_args
    },
    {
        "missing_arg",
        Command_missing_arg
    },
    {
        "invalid_arg",
        Command_invalid_arg
    },
    {
        "invalid_arg_backtick_string",
        Command_invalid_arg_backtick_string
    },
    {
        "quoted_arg",
        Command_quoted_arg
    },
    {
        "quoted_arg_w_escape",
        Command_quoted_arg_w_escape
    },
    {
        "backtick_arg",
        Command_backtick_arg
    },
    {
        "unterminated_quote",
        Command_unterminated_quote
    },
    {
        "grouped_arg",
        Command_grouped_arg
    },
    {
        "unbalanced_group",
        Command_unbalanced_group
    },
    {
        "lookup_relative_to_scope",
        Command_lookup_relative_to_scope
    },
    {
        "command_does_not_set_scope",
        Command_command_does_not_set_scope
    },
    {
        "singleton_arg",
        Command_singleton_arg
    },
    {
        "singleton_arg_no_component",
        Command_singleton_arg_no_component
    },
    {
        "pair_arg",
        Command_pair_arg
    },
    {
        "help",
        Command_help
    },
    {
        "help_command",
        Command_help_command
    },
    {
        "help_unknown",
        Command_help_unknown
    },
    {
        "ls",
        Command_ls
    },
    {
        "ls_root",
        Command_ls_root
    },
    {
        "ls_session_scope",
        Command_ls_session_scope
    },
    {
        "invalid_entity",
        Command_invalid_entity
    },
    {
        "tree",
        Command_tree
    },
    {
        "tree_root_skips_flecs",
        Command_tree_root_skips_flecs
    },
    {
        "cat",
        Command_cat
    },
    {
        "cat_exported_var",
        Command_cat_exported_var
    },
    {
        "set_exported_mut_var_value_of_other_type",
        Command_set_exported_mut_var_value_of_other_type
    },
    {
        "schema",
        Command_schema
    },
    {
        "schema_not_a_type",
        Command_schema_not_a_type
    },
    {
        "schema_value",
        Command_schema_value
    },
    {
        "set_ctor_illegal",
        Command_set_ctor_illegal
    },
    {
        "emit_ctor_illegal",
        Command_emit_ctor_illegal
    },
    {
        "emit_wildcard_event",
        Command_emit_wildcard_event
    },
    {
        "schema_value_ctor_illegal",
        Command_schema_value_ctor_illegal
    },
    {
        "cd_pwd",
        Command_cd_pwd
    },
    {
        "cd_parent",
        Command_cd_parent
    },
    {
        "cd_parent_parent",
        Command_cd_parent_parent
    },
    {
        "cd_parent_sibling",
        Command_cd_parent_sibling
    },
    {
        "cd_parent_sibling_child",
        Command_cd_parent_sibling_child
    },
    {
        "cd_parent_at_root",
        Command_cd_parent_at_root
    },
    {
        "cd_current",
        Command_cd_current
    },
    {
        "cd_relative_not_found",
        Command_cd_relative_not_found
    },
    {
        "ls_parent",
        Command_ls_parent
    },
    {
        "get",
        Command_get
    },
    {
        "get_not_present",
        Command_get_not_present
    },
    {
        "get_copy_illegal",
        Command_get_copy_illegal
    },
    {
        "get_copy_illegal_component",
        Command_get_copy_illegal_component
    },
    {
        "set",
        Command_set
    },
    {
        "set_partial",
        Command_set_partial
    },
    {
        "set_nested_partial",
        Command_set_nested_partial
    },
    {
        "set_invalid_value",
        Command_set_invalid_value
    },
    {
        "modified",
        Command_modified
    },
    {
        "modified_not_present",
        Command_modified_not_present
    },
    {
        "modified_copy_illegal",
        Command_modified_copy_illegal
    },
    {
        "modified_copy_illegal_component",
        Command_modified_copy_illegal_component
    },
    {
        "emit",
        Command_emit
    },
    {
        "emit_value",
        Command_emit_value
    },
    {
        "emit_value_no_type",
        Command_emit_value_no_type
    },
    {
        "add_remove",
        Command_add_remove
    },
    {
        "add_childof_cycle",
        Command_add_childof_cycle
    },
    {
        "add_isa_cycle",
        Command_add_isa_cycle
    },
    {
        "new",
        Command_new
    },
    {
        "new_in_scope",
        Command_new_in_scope
    },
    {
        "new_existing",
        Command_new_existing
    },
    {
        "delete",
        Command_delete
    },
    {
        "mv",
        Command_mv
    },
    {
        "mv_errors",
        Command_mv_errors
    },
    {
        "mv_wildcard_parent",
        Command_mv_wildcard_parent
    },
    {
        "man",
        Command_man
    },
    {
        "eval",
        Command_eval
    },
    {
        "eval_error",
        Command_eval_error
    },
    {
        "query",
        Command_query
    },
    {
        "query_error",
        Command_query_error
    },
    {
        "quit",
        Command_quit
    },
    {
        "find",
        Command_find
    },
    {
        "find_root_skips_flecs",
        Command_find_root_skips_flecs
    },
    {
        "grep",
        Command_grep
    },
    {
        "grep_i",
        Command_grep_i
    },
    {
        "scripts",
        Command_scripts
    },
    {
        "scripts_unsaved",
        Command_scripts_unsaved
    },
    {
        "script_read",
        Command_script_read
    },
    {
        "script_read_not_a_script",
        Command_script_read_not_a_script
    },
    {
        "script_grep",
        Command_script_grep
    },
    {
        "script_where",
        Command_script_where
    },
    {
        "script_where_not_declared",
        Command_script_where_not_declared
    },
    {
        "script_where_template",
        Command_script_where_template
    },
    {
        "script_get",
        Command_script_get
    },
    {
        "script_get_not_declared",
        Command_script_get_not_declared
    },
    {
        "script_get_member",
        Command_script_get_member
    },
    {
        "script_set_member",
        Command_script_set_member
    },
    {
        "script_set_member_multiline",
        Command_script_set_member_multiline
    },
    {
        "script_set_member_error",
        Command_script_set_member_error
    },
    {
        "script_insert",
        Command_script_insert
    },
    {
        "script_insert_in_script",
        Command_script_insert_in_script
    },
    {
        "script_insert_error",
        Command_script_insert_error
    },
    {
        "script_errors",
        Command_script_errors
    },
    {
        "script_replace",
        Command_script_replace
    },
    {
        "script_replace_not_found",
        Command_script_replace_not_found
    },
    {
        "script_replace_multiple",
        Command_script_replace_multiple
    },
    {
        "script_replace_all",
        Command_script_replace_all
    },
    {
        "script_write",
        Command_script_write
    },
    {
        "script_write_in_scope",
        Command_script_write_in_scope
    },
    {
        "script_patch",
        Command_script_patch
    },
    {
        "script_patch_anchor",
        Command_script_patch_anchor
    },
    {
        "script_patch_insert_after_anchor",
        Command_script_patch_insert_after_anchor
    },
    {
        "script_patch_multiple_hunks",
        Command_script_patch_multiple_hunks
    },
    {
        "script_patch_no_match",
        Command_script_patch_no_match
    },
    {
        "script_patch_ambiguous",
        Command_script_patch_ambiguous
    },
    {
        "script_patch_all_or_nothing",
        Command_script_patch_all_or_nothing
    },
    {
        "script_patch_anchor_not_found",
        Command_script_patch_anchor_not_found
    },
    {
        "script_edit_reload_error",
        Command_script_edit_reload_error
    },
    {
        "script_set",
        Command_script_set
    },
    {
        "script_set_not_declared",
        Command_script_set_not_declared
    },
    {
        "script_set_edit_width",
        Command_script_set_edit_width
    },
    {
        "script_set_ctor_illegal",
        Command_script_set_ctor_illegal
    },
    {
        "script_remove",
        Command_script_remove
    },
    {
        "script_remove_zero_component",
        Command_script_remove_zero_component
    },
    {
        "script_delete",
        Command_script_delete
    },
    {
        "script_sync",
        Command_script_sync
    },
    {
        "script_diff",
        Command_script_diff
    },
    {
        "script_diff_patch_roundtrip",
        Command_script_diff_patch_roundtrip
    },
    {
        "script_save",
        Command_script_save
    },
    {
        "script_save_conflict",
        Command_script_save_conflict
    },
    {
        "script_disk_changed",
        Command_script_disk_changed
    },
    {
        "script_save_as",
        Command_script_save_as
    },
    {
        "script_reload",
        Command_script_reload
    },
    {
        "script_clear",
        Command_script_clear
    },
    {
        "script_reset",
        Command_script_reset
    },
    {
        "script_check",
        Command_script_check
    },
    {
        "script_undo",
        Command_script_undo
    },
    {
        "focus_blur",
        Command_focus_blur
    },
    {
        "click",
        Command_click
    },
    {
        "press_release",
        Command_press_release
    },
    {
        "move_drag",
        Command_move_drag
    },
    {
        "move_to_screen",
        Command_move_to_screen
    },
    {
        "key",
        Command_key
    },
    {
        "key_plus",
        Command_key_plus
    },
    {
        "invalid_button",
        Command_invalid_button
    },
    {
        "mouse_keyboard_event",
        Command_mouse_keyboard_event
    },
    {
        "listeners",
        Command_listeners
    },
    {
        "call_from_script",
        Command_call_from_script
    },
    {
        "shell_singleton",
        Command_shell_singleton
    },
    {
        "custom_command_path",
        Command_custom_command_path
    },
    {
        "command_path_order",
        Command_command_path_order
    },
    {
        "help_command_modules",
        Command_help_command_modules
    },
    {
        "help_custom_command_path",
        Command_help_custom_command_path
    },
    {
        "nested_command",
        Command_nested_command
    },
    {
        "nested_command_unknown",
        Command_nested_command_unknown
    },
    {
        "help_nested_command",
        Command_help_nested_command
    },
    {
        "usage_repeated_param",
        Command_usage_repeated_param
    },
    {
        "no_command_paths",
        Command_no_command_paths
    },
    {
        "command_path_from_script",
        Command_command_path_from_script
    },
    {
        "multi_command",
        Command_multi_command
    },
    {
        "multi_command_no_whitespace",
        Command_multi_command_no_whitespace
    },
    {
        "multi_command_empty_commands",
        Command_multi_command_empty_commands
    },
    {
        "multi_command_only_separators",
        Command_multi_command_only_separators
    },
    {
        "multi_command_stop_on_error",
        Command_multi_command_stop_on_error
    },
    {
        "multi_command_stop_on_parse_error",
        Command_multi_command_stop_on_parse_error
    },
    {
        "multi_command_separator_in_argument",
        Command_multi_command_separator_in_argument
    },
    {
        "multi_command_history",
        Command_multi_command_history
    },
    {
        "multi_command_history_errors_per_command",
        Command_multi_command_history_errors_per_command
    },
    {
        "multi_command_help",
        Command_multi_command_help
    },
    {
        "query_sparse",
        Command_query_sparse
    },
    {
        "query_derived_component",
        Command_query_derived_component
    },
    {
        "script_update_emits_on_set",
        Command_script_update_emits_on_set
    },
    {
        "script_save_emits_on_set",
        Command_script_save_emits_on_set
    },
    {
        "script_reeval_error_emits_on_set",
        Command_script_reeval_error_emits_on_set
    },
    {
        "script_errors_is_reactive",
        Command_script_errors_is_reactive
    },
    {
        "scripts_is_reactive",
        Command_scripts_is_reactive
    },
    {
        "script_read_is_reactive",
        Command_script_read_is_reactive
    },
    {
        "script_get_is_reactive",
        Command_script_get_is_reactive
    },
    {
        "script_get_singleton",
        Command_script_get_singleton
    },
    {
        "script_get_singleton_not_declared",
        Command_script_get_singleton_not_declared
    },
    {
        "script_set_singleton",
        Command_script_set_singleton
    },
    {
        "script_set_singleton_second_scope",
        Command_script_set_singleton_second_scope
    },
    {
        "script_set_singleton_not_declared",
        Command_script_set_singleton_not_declared
    },
    {
        "script_set_member_singleton",
        Command_script_set_member_singleton
    },
    {
        "script_remove_singleton",
        Command_script_remove_singleton
    },
    {
        "script_remove_last_singleton",
        Command_script_remove_last_singleton
    },
    {
        "script_rename",
        Command_script_rename
    },
    {
        "script_insert_reindents",
        Command_script_insert_reindents
    },
    {
        "async_command_immediate",
        Command_async_command_immediate
    },
    {
        "async_command_run_cannot_wait",
        Command_async_command_run_cannot_wait
    },
    {
        "task_resolve",
        Command_task_resolve
    },
    {
        "task_reject",
        Command_task_reject
    },
    {
        "task_cancel",
        Command_task_cancel
    },
    {
        "task_free_pending",
        Command_task_free_pending
    },
    {
        "task_interleaved_history",
        Command_task_interleaved_history
    },
    {
        "query_none_sparse",
        Command_query_none_sparse
    },
    {
        "script_reload_parse_error",
        Command_script_reload_parse_error
    },
    {
        "cd_from_script",
        Command_cd_from_script
    },
    {
        "keyboard_event_var_arg",
        Command_keyboard_event_var_arg
    },
    {
        "rm_entity_w_on_delete_panic",
        Command_rm_entity_w_on_delete_panic
    }
};

bake_test_case CommandResource_testcases[] = {
    {
        "lookup_type",
        CommandResource_lookup_type
    },
    {
        "create",
        CommandResource_create
    },
    {
        "create_multiple",
        CommandResource_create_multiple
    },
    {
        "create_default_content_type",
        CommandResource_create_default_content_type
    },
    {
        "create_empty",
        CommandResource_create_empty
    },
    {
        "create_not_a_session",
        CommandResource_create_not_a_session
    },
    {
        "no_dir_without_resource",
        CommandResource_no_dir_without_resource
    },
    {
        "names_per_session",
        CommandResource_names_per_session
    },
    {
        "read",
        CommandResource_read
    },
    {
        "read_binary",
        CommandResource_read_binary
    },
    {
        "read_unknown",
        CommandResource_read_unknown
    },
    {
        "read_other_session",
        CommandResource_read_other_session
    },
    {
        "read_not_a_session",
        CommandResource_read_not_a_session
    },
    {
        "delete_session",
        CommandResource_delete_session
    },
    {
        "delete_session_keeps_other_session",
        CommandResource_delete_session_keeps_other_session
    },
    {
        "world_fini",
        CommandResource_world_fini
    },
    {
        "command_returns_resource",
        CommandResource_command_returns_resource
    }
};

bake_test_case SerializeType_testcases[] = {
    {
        "struct",
        SerializeType_struct
    },
    {
        "struct_w_deps",
        SerializeType_struct_w_deps
    },
    {
        "struct_w_array_member",
        SerializeType_struct_w_array_member
    },
    {
        "struct_w_unit",
        SerializeType_struct_w_unit
    },
    {
        "struct_inheritance",
        SerializeType_struct_inheritance
    },
    {
        "enum",
        SerializeType_enum
    },
    {
        "enum_underlying_type",
        SerializeType_enum_underlying_type
    },
    {
        "bitmask",
        SerializeType_bitmask
    },
    {
        "vector",
        SerializeType_vector
    },
    {
        "array",
        SerializeType_array
    },
    {
        "map",
        SerializeType_map
    },
    {
        "scoped",
        SerializeType_scoped
    },
    {
        "shared_dep",
        SerializeType_shared_dep
    },
    {
        "builtin_dep",
        SerializeType_builtin_dep
    },
    {
        "roundtrip",
        SerializeType_roundtrip
    },
    {
        "primitive",
        SerializeType_primitive
    },
    {
        "not_a_type",
        SerializeType_not_a_type
    },
    {
        "opaque_dep",
        SerializeType_opaque_dep
    },
    {
        "typecache_struct_dep",
        SerializeType_typecache_struct_dep
    },
    {
        "unnamed_parent",
        SerializeType_unnamed_parent
    },
    {
        "unnamed_type",
        SerializeType_unnamed_type
    },
    {
        "unnamed_type_w_parent",
        SerializeType_unnamed_type_w_parent
    },
    {
        "unnamed_dep",
        SerializeType_unnamed_dep
    }
};

bake_test_case ValueType_testcases[] = {
    {
        "const_primitive",
        ValueType_const_primitive
    },
    {
        "const_enum",
        ValueType_const_enum
    },
    {
        "const_string",
        ValueType_const_string
    },
    {
        "const_struct_derived",
        ValueType_const_struct_derived
    },
    {
        "const_struct_type_only",
        ValueType_const_struct_type_only
    },
    {
        "const_struct_unrelated",
        ValueType_const_struct_unrelated
    },
    {
        "const_unresolved_param",
        ValueType_const_unresolved_param
    },
    {
        "const_param_on_non_value",
        ValueType_const_param_on_non_value
    },
    {
        "const_param_value",
        ValueType_const_param_value
    },
    {
        "const_as_component_w_initializer",
        ValueType_const_as_component_w_initializer
    },
    {
        "const_member_access",
        ValueType_const_member_access
    },
    {
        "const_vector_index",
        ValueType_const_vector_index
    },
    {
        "const_vector_for",
        ValueType_const_vector_for
    },
    {
        "const_vector_unrelated",
        ValueType_const_vector_unrelated
    },
    {
        "value_type_decl",
        ValueType_value_type_decl
    },
    {
        "value_type_decl_unconstrained",
        ValueType_value_type_decl_unconstrained
    },
    {
        "value_type_decl_self",
        ValueType_value_type_decl_self
    },
    {
        "struct_member",
        ValueType_struct_member
    },
    {
        "struct_member_type_only",
        ValueType_struct_member_type_only
    },
    {
        "struct_member_unrelated",
        ValueType_struct_member_unrelated
    },
    {
        "template_prop_named_value_type",
        ValueType_template_prop_named_value_type
    },
    {
        "template_prop_primitive",
        ValueType_template_prop_primitive
    },
    {
        "template_prop_primitive_mismatch",
        ValueType_template_prop_primitive_mismatch
    },
    {
        "template_prop_enum",
        ValueType_template_prop_enum
    },
    {
        "template_prop_unconstrained_struct",
        ValueType_template_prop_unconstrained_struct
    },
    {
        "template_prop_unconstrained_primitive",
        ValueType_template_prop_unconstrained_primitive
    },
    {
        "template_inherit_value_member_from_struct",
        ValueType_template_inherit_value_member_from_struct
    },
    {
        "interpolate",
        ValueType_interpolate
    },
    {
        "ptr_to_expr",
        ValueType_ptr_to_expr
    },
    {
        "expr_roundtrip",
        ValueType_expr_roundtrip
    },
    {
        "serialize_type",
        ValueType_serialize_type
    },
    {
        "ast_to_str",
        ValueType_ast_to_str
    },
    {
        "const_member_on_primitive_value",
        ValueType_const_member_on_primitive_value
    },
    {
        "const_from_unconstrained",
        ValueType_const_from_unconstrained
    },
    {
        "template_call_on_primitive_value",
        ValueType_template_call_on_primitive_value
    },
    {
        "const_primitive_from_template",
        ValueType_const_primitive_from_template
    }
};

bake_test_case AnonymousType_testcases[] = {
    {
        "const_vector",
        AnonymousType_const_vector
    },
    {
        "const_array",
        AnonymousType_const_array
    },
    {
        "const_map",
        AnonymousType_const_map
    },
    {
        "const_map_named_args",
        AnonymousType_const_map_named_args
    },
    {
        "const_value_empty_args",
        AnonymousType_const_value_empty_args
    },
    {
        "const_vector_of_value",
        AnonymousType_const_vector_of_value
    },
    {
        "same_as_shorthand",
        AnonymousType_same_as_shorthand
    },
    {
        "struct_member_map",
        AnonymousType_struct_member_map
    },
    {
        "struct_member_value",
        AnonymousType_struct_member_value
    },
    {
        "struct_member_value_unrelated",
        AnonymousType_struct_member_value_unrelated
    },
    {
        "struct_member_nested",
        AnonymousType_struct_member_nested
    },
    {
        "struct_member_w_count",
        AnonymousType_struct_member_w_count
    },
    {
        "template_prop_map",
        AnonymousType_template_prop_map
    },
    {
        "type_as_value",
        AnonymousType_type_as_value
    },
    {
        "same_args_same_type",
        AnonymousType_same_args_same_type
    },
    {
        "invalid_vector_args",
        AnonymousType_invalid_vector_args
    },
    {
        "invalid_array_count",
        AnonymousType_invalid_array_count
    },
    {
        "invalid_map_key",
        AnonymousType_invalid_map_key
    },
    {
        "invalid_value_of_value",
        AnonymousType_invalid_value_of_value
    },
    {
        "args_on_non_kind",
        AnonymousType_args_on_non_kind
    },
    {
        "value_component",
        AnonymousType_value_component
    },
    {
        "serialize_type",
        AnonymousType_serialize_type
    },
    {
        "serialize_type_roundtrip",
        AnonymousType_serialize_type_roundtrip
    },
    {
        "to_str_type_args",
        AnonymousType_to_str_type_args
    },
    {
        "invalid_type_arg",
        AnonymousType_invalid_type_arg
    },
    {
        "struct_member_collection_shorthand",
        AnonymousType_struct_member_collection_shorthand
    },
    {
        "struct_member_nested_collection_shorthand",
        AnonymousType_struct_member_nested_collection_shorthand
    },
    {
        "struct_member_shorthand_w_member_initializer",
        AnonymousType_struct_member_shorthand_w_member_initializer
    },
    {
        "struct_member_shorthand_w_local_type",
        AnonymousType_struct_member_shorthand_w_local_type
    },
    {
        "struct_member_shorthand_w_const_count",
        AnonymousType_struct_member_shorthand_w_const_count
    },
    {
        "type_arg_collection_shorthand",
        AnonymousType_type_arg_collection_shorthand
    },
    {
        "named_type_collection_shorthand",
        AnonymousType_named_type_collection_shorthand
    },
    {
        "const_w_type_arg_collection_shorthand",
        AnonymousType_const_w_type_arg_collection_shorthand
    },
    {
        "entity_value_collection_shorthand",
        AnonymousType_entity_value_collection_shorthand
    },
    {
        "invalid_collection_shorthand_count",
        AnonymousType_invalid_collection_shorthand_count
    },
    {
        "collection_shorthand_on_non_type",
        AnonymousType_collection_shorthand_on_non_type
    }
};

bake_test_case Lambda_testcases[] = {
    {
        "map_vector",
        Lambda_map_vector
    },
    {
        "map_vector_single_line",
        Lambda_map_vector_single_line
    },
    {
        "map_vector_w_index",
        Lambda_map_vector_w_index
    },
    {
        "map_vector_literal",
        Lambda_map_vector_literal
    },
    {
        "map_vector_to_string",
        Lambda_map_vector_to_string
    },
    {
        "map_string_vector",
        Lambda_map_string_vector
    },
    {
        "map_array",
        Lambda_map_array
    },
    {
        "map_array_w_index",
        Lambda_map_array_w_index
    },
    {
        "map_empty_vector",
        Lambda_map_empty_vector
    },
    {
        "map_struct",
        Lambda_map_struct
    },
    {
        "map_map",
        Lambda_map_map
    },
    {
        "map_map_w_key",
        Lambda_map_map_w_key
    },
    {
        "map_map_multiple",
        Lambda_map_map_multiple
    },
    {
        "map_empty_map",
        Lambda_map_empty_map
    },
    {
        "map_values",
        Lambda_map_values
    },
    {
        "map_values_w_key",
        Lambda_map_values_w_key
    },
    {
        "map_values_empty",
        Lambda_map_values_empty
    },
    {
        "filter_vector",
        Lambda_filter_vector
    },
    {
        "filter_vector_w_index",
        Lambda_filter_vector_w_index
    },
    {
        "filter_vector_none",
        Lambda_filter_vector_none
    },
    {
        "filter_vector_all",
        Lambda_filter_vector_all
    },
    {
        "filter_string_vector",
        Lambda_filter_string_vector
    },
    {
        "filter_array",
        Lambda_filter_array
    },
    {
        "filter_empty_vector",
        Lambda_filter_empty_vector
    },
    {
        "filter_map",
        Lambda_filter_map
    },
    {
        "filter_map_w_key",
        Lambda_filter_map_w_key
    },
    {
        "reduce_vector",
        Lambda_reduce_vector
    },
    {
        "reduce_vector_w_init",
        Lambda_reduce_vector_w_init
    },
    {
        "reduce_vector_w_index",
        Lambda_reduce_vector_w_index
    },
    {
        "reduce_empty_vector",
        Lambda_reduce_empty_vector
    },
    {
        "reduce_empty_vector_w_init",
        Lambda_reduce_empty_vector_w_init
    },
    {
        "reduce_init_var",
        Lambda_reduce_init_var
    },
    {
        "reduce_init_other_type",
        Lambda_reduce_init_other_type
    },
    {
        "reduce_to_string",
        Lambda_reduce_to_string
    },
    {
        "reduce_string_vector",
        Lambda_reduce_string_vector
    },
    {
        "reduce_array",
        Lambda_reduce_array
    },
    {
        "reduce_struct",
        Lambda_reduce_struct
    },
    {
        "reduce_map",
        Lambda_reduce_map
    },
    {
        "reduce_map_w_key",
        Lambda_reduce_map_w_key
    },
    {
        "reduce_empty_map_w_init",
        Lambda_reduce_empty_map_w_init
    },
    {
        "capture_var",
        Lambda_capture_var
    },
    {
        "shadow_var",
        Lambda_shadow_var
    },
    {
        "nested",
        Lambda_nested
    },
    {
        "nested_capture_outer_param",
        Lambda_nested_capture_outer_param
    },
    {
        "chained",
        Lambda_chained
    },
    {
        "chained_reduce",
        Lambda_chained_reduce
    },
    {
        "in_for",
        Lambda_in_for
    },
    {
        "in_fn",
        Lambda_in_fn
    },
    {
        "in_template",
        Lambda_in_template
    },
    {
        "in_match",
        Lambda_in_match
    },
    {
        "in_if",
        Lambda_in_if
    },
    {
        "sum_vector",
        Lambda_sum_vector
    },
    {
        "sum_w_lambda",
        Lambda_sum_w_lambda
    },
    {
        "sum_w_index",
        Lambda_sum_w_index
    },
    {
        "sum_empty",
        Lambda_sum_empty
    },
    {
        "sum_array",
        Lambda_sum_array
    },
    {
        "sum_float",
        Lambda_sum_float
    },
    {
        "sum_map",
        Lambda_sum_map
    },
    {
        "sum_map_w_key",
        Lambda_sum_map_w_key
    },
    {
        "sum_struct_member",
        Lambda_sum_struct_member
    },
    {
        "min_vector",
        Lambda_min_vector
    },
    {
        "max_vector",
        Lambda_max_vector
    },
    {
        "min_w_lambda",
        Lambda_min_w_lambda
    },
    {
        "max_w_lambda",
        Lambda_max_w_lambda
    },
    {
        "min_single",
        Lambda_min_single
    },
    {
        "max_float",
        Lambda_max_float
    },
    {
        "min_map",
        Lambda_min_map
    },
    {
        "max_map_w_key",
        Lambda_max_map_w_key
    },
    {
        "any_w_lambda",
        Lambda_any_w_lambda
    },
    {
        "any_w_lambda_false",
        Lambda_any_w_lambda_false
    },
    {
        "any_bools",
        Lambda_any_bools
    },
    {
        "any_empty",
        Lambda_any_empty
    },
    {
        "any_map_w_key",
        Lambda_any_map_w_key
    },
    {
        "all_w_lambda",
        Lambda_all_w_lambda
    },
    {
        "all_w_lambda_false",
        Lambda_all_w_lambda_false
    },
    {
        "all_bools",
        Lambda_all_bools
    },
    {
        "all_empty",
        Lambda_all_empty
    },
    {
        "count_w_lambda",
        Lambda_count_w_lambda
    },
    {
        "count_w_index",
        Lambda_count_w_index
    },
    {
        "count_map",
        Lambda_count_map
    },
    {
        "count_without_lambda",
        Lambda_count_without_lambda
    },
    {
        "filter_then_sum",
        Lambda_filter_then_sum
    },
    {
        "map_then_max",
        Lambda_map_then_max
    },
    {
        "sum_in_fn",
        Lambda_sum_in_fn
    },
    {
        "map_values_vector",
        Lambda_map_values_vector
    },
    {
        "min_empty",
        Lambda_min_empty
    },
    {
        "max_empty",
        Lambda_max_empty
    },
    {
        "sum_strings",
        Lambda_sum_strings
    },
    {
        "min_w_string_lambda",
        Lambda_min_w_string_lambda
    },
    {
        "any_without_lambda_non_bool",
        Lambda_any_without_lambda_non_bool
    },
    {
        "sum_non_collection",
        Lambda_sum_non_collection
    },
    {
        "sum_too_many_args",
        Lambda_sum_too_many_args
    },
    {
        "count_too_many_args",
        Lambda_count_too_many_args
    },
    {
        "lambda_as_value",
        Lambda_lambda_as_value
    },
    {
        "lambda_as_function_arg",
        Lambda_lambda_as_function_arg
    },
    {
        "lambda_unknown_method",
        Lambda_lambda_unknown_method
    },
    {
        "map_non_collection",
        Lambda_map_non_collection
    },
    {
        "map_too_many_params",
        Lambda_map_too_many_params
    },
    {
        "reduce_too_few_params",
        Lambda_reduce_too_few_params
    },
    {
        "reduce_too_many_params",
        Lambda_reduce_too_many_params
    },
    {
        "duplicate_param",
        Lambda_duplicate_param
    },
    {
        "map_too_many_args",
        Lambda_map_too_many_args
    },
    {
        "reduce_too_many_args",
        Lambda_reduce_too_many_args
    },
    {
        "reduce_init_before_lambda",
        Lambda_reduce_init_before_lambda
    },
    {
        "filter_non_bool",
        Lambda_filter_non_bool
    },
    {
        "body_without_braces",
        Lambda_body_without_braces
    },
    {
        "unresolved_in_body",
        Lambda_unresolved_in_body
    },
    {
        "param_out_of_scope",
        Lambda_param_out_of_scope
    },
    {
        "reduce_lambda_init",
        Lambda_reduce_lambda_init
    },
    {
        "reduce_init_eval_error",
        Lambda_reduce_init_eval_error
    },
    {
        "invalid_collection",
        Lambda_invalid_collection
    },
    {
        "contains_not_comparable",
        Lambda_contains_not_comparable
    },
    {
        "sort_by_not_comparable",
        Lambda_sort_by_not_comparable
    },
    {
        "to_str",
        Lambda_to_str
    },
    {
        "map_to_typed_vector_var",
        Lambda_map_to_typed_vector_var
    },
    {
        "map_to_typed_mut_vector_var",
        Lambda_map_to_typed_mut_vector_var
    }
};

bake_test_case CollectionOps_testcases[] = {
    {
        "concat_vectors",
        CollectionOps_concat_vectors
    },
    {
        "concat_vector_vars",
        CollectionOps_concat_vector_vars
    },
    {
        "concat_typed_vector_literal",
        CollectionOps_concat_typed_vector_literal
    },
    {
        "concat_mixed_elem_types",
        CollectionOps_concat_mixed_elem_types
    },
    {
        "concat_array_vector",
        CollectionOps_concat_array_vector
    },
    {
        "concat_empty",
        CollectionOps_concat_empty
    },
    {
        "concat_string_vectors",
        CollectionOps_concat_string_vectors
    },
    {
        "concat_struct_vectors",
        CollectionOps_concat_struct_vectors
    },
    {
        "concat_strings",
        CollectionOps_concat_strings
    },
    {
        "concat_string_literals",
        CollectionOps_concat_string_literals
    },
    {
        "concat_empty_strings",
        CollectionOps_concat_empty_strings
    },
    {
        "concat_maps",
        CollectionOps_concat_maps
    },
    {
        "concat_string_w_number",
        CollectionOps_concat_string_w_number
    },
    {
        "concat_vector_w_elem",
        CollectionOps_concat_vector_w_elem
    },
    {
        "concat_incompatible_elems",
        CollectionOps_concat_incompatible_elems
    },
    {
        "subtract_vectors",
        CollectionOps_subtract_vectors
    },
    {
        "slice_vector",
        CollectionOps_slice_vector
    },
    {
        "slice_array",
        CollectionOps_slice_array
    },
    {
        "slice_var_bounds",
        CollectionOps_slice_var_bounds
    },
    {
        "slice_enum_bounds",
        CollectionOps_slice_enum_bounds
    },
    {
        "slice_w_method",
        CollectionOps_slice_w_method
    },
    {
        "slice_out_of_range",
        CollectionOps_slice_out_of_range
    },
    {
        "slice_negative",
        CollectionOps_slice_negative
    },
    {
        "slice_reversed_bounds",
        CollectionOps_slice_reversed_bounds
    },
    {
        "slice_non_collection",
        CollectionOps_slice_non_collection
    },
    {
        "append_compound",
        CollectionOps_append_compound
    },
    {
        "append_self",
        CollectionOps_append_self
    },
    {
        "append_converts_elems",
        CollectionOps_append_converts_elems
    },
    {
        "append_string_compound",
        CollectionOps_append_string_compound
    },
    {
        "append_local_mut",
        CollectionOps_append_local_mut
    },
    {
        "append_member",
        CollectionOps_append_member
    },
    {
        "append_notifies",
        CollectionOps_append_notifies
    },
    {
        "slice_assign",
        CollectionOps_slice_assign
    },
    {
        "slice_assign_strings",
        CollectionOps_slice_assign_strings
    },
    {
        "slice_assign_self",
        CollectionOps_slice_assign_self
    },
    {
        "slice_assign_array",
        CollectionOps_slice_assign_array
    },
    {
        "slice_assign_array_count_mismatch",
        CollectionOps_slice_assign_array_count_mismatch
    },
    {
        "slice_assign_out_of_range",
        CollectionOps_slice_assign_out_of_range
    },
    {
        "slice_assign_not_last",
        CollectionOps_slice_assign_not_last
    },
    {
        "push",
        CollectionOps_push
    },
    {
        "push_struct",
        CollectionOps_push_struct
    },
    {
        "push_string",
        CollectionOps_push_string
    },
    {
        "push_member_element",
        CollectionOps_push_member_element
    },
    {
        "push_local_mut",
        CollectionOps_push_local_mut
    },
    {
        "push_in_function",
        CollectionOps_push_in_function
    },
    {
        "push_notifies",
        CollectionOps_push_notifies
    },
    {
        "push_template_mut",
        CollectionOps_push_template_mut
    },
    {
        "push_component",
        CollectionOps_push_component
    },
    {
        "pop",
        CollectionOps_pop
    },
    {
        "pop_string",
        CollectionOps_pop_string
    },
    {
        "pop_empty",
        CollectionOps_pop_empty
    },
    {
        "pop_outside_async",
        CollectionOps_pop_outside_async
    },
    {
        "insert",
        CollectionOps_insert
    },
    {
        "insert_out_of_range",
        CollectionOps_insert_out_of_range
    },
    {
        "remove",
        CollectionOps_remove
    },
    {
        "remove_out_of_range",
        CollectionOps_remove_out_of_range
    },
    {
        "clear",
        CollectionOps_clear
    },
    {
        "map_remove_clear",
        CollectionOps_map_remove_clear
    },
    {
        "push_const",
        CollectionOps_push_const
    },
    {
        "push_array",
        CollectionOps_push_array
    },
    {
        "push_map",
        CollectionOps_push_map
    },
    {
        "push_as_value",
        CollectionOps_push_as_value
    },
    {
        "push_wrong_arg_count",
        CollectionOps_push_wrong_arg_count
    },
    {
        "push_wrong_type",
        CollectionOps_push_wrong_type
    },
    {
        "contains",
        CollectionOps_contains
    },
    {
        "contains_struct",
        CollectionOps_contains_struct
    },
    {
        "index_of",
        CollectionOps_index_of
    },
    {
        "first_last",
        CollectionOps_first_last
    },
    {
        "first_empty",
        CollectionOps_first_empty
    },
    {
        "reverse",
        CollectionOps_reverse
    },
    {
        "sort",
        CollectionOps_sort
    },
    {
        "sort_w_lambda",
        CollectionOps_sort_w_lambda
    },
    {
        "sort_empty",
        CollectionOps_sort_empty
    },
    {
        "contains_w_lambda",
        CollectionOps_contains_w_lambda
    },
    {
        "index_of_map",
        CollectionOps_index_of_map
    },
    {
        "methods_in_async",
        CollectionOps_methods_in_async
    },
    {
        "sort_odd_count",
        CollectionOps_sort_odd_count
    },
    {
        "concat_implicit_cast_elems",
        CollectionOps_concat_implicit_cast_elems
    },
    {
        "pop_dollar_var",
        CollectionOps_pop_dollar_var
    },
    {
        "push_component_var",
        CollectionOps_push_component_var
    },
    {
        "push_non_collection",
        CollectionOps_push_non_collection
    },
    {
        "push_expression",
        CollectionOps_push_expression
    },
    {
        "push_expression_element",
        CollectionOps_push_expression_element
    },
    {
        "push_invalid_arg",
        CollectionOps_push_invalid_arg
    },
    {
        "remove_wrong_arg_count",
        CollectionOps_remove_wrong_arg_count
    },
    {
        "insert_index_not_number",
        CollectionOps_insert_index_not_number
    },
    {
        "contains_wrong_arg_count",
        CollectionOps_contains_wrong_arg_count
    },
    {
        "unknown_method",
        CollectionOps_unknown_method
    },
    {
        "slice_bound_not_number",
        CollectionOps_slice_bound_not_number
    },
    {
        "slice_invalid_bound",
        CollectionOps_slice_invalid_bound
    },
    {
        "slice_invalid_left",
        CollectionOps_slice_invalid_left
    },
    {
        "slice_left_eval_error",
        CollectionOps_slice_left_eval_error
    },
    {
        "slice_from_eval_error",
        CollectionOps_slice_from_eval_error
    },
    {
        "slice_to_eval_error",
        CollectionOps_slice_to_eval_error
    },
    {
        "contains_arg_eval_error",
        CollectionOps_contains_arg_eval_error
    },
    {
        "method_left_eval_error",
        CollectionOps_method_left_eval_error
    },
    {
        "struct_value_map",
        CollectionOps_struct_value_map
    },
    {
        "contains_invalid_arg",
        CollectionOps_contains_invalid_arg
    },
    {
        "reduce_invalid_init",
        CollectionOps_reduce_invalid_init
    },
    {
        "concat_invalid_right",
        CollectionOps_concat_invalid_right
    },
    {
        "concat_map_different_types",
        CollectionOps_concat_map_different_types
    },
    {
        "concat_map_w_vector",
        CollectionOps_concat_map_w_vector
    },
    {
        "push_arg_eval_error",
        CollectionOps_push_arg_eval_error
    },
    {
        "push_index_eval_error",
        CollectionOps_push_index_eval_error
    },
    {
        "to_str",
        CollectionOps_to_str
    },
    {
        "single_elem_initializer_invalid",
        CollectionOps_single_elem_initializer_invalid
    },
    {
        "copy_collection_elem_error",
        CollectionOps_copy_collection_elem_error
    },
    {
        "push_number_to_enum_vector",
        CollectionOps_push_number_to_enum_vector
    },
    {
        "push_enum_to_number_vector",
        CollectionOps_push_enum_to_number_vector
    },
    {
        "push_float_to_enum_vector",
        CollectionOps_push_float_to_enum_vector
    },
    {
        "insert_float_to_enum_vector",
        CollectionOps_insert_float_to_enum_vector
    },
    {
        "push_enum_to_float_vector",
        CollectionOps_push_enum_to_float_vector
    },
    {
        "contains_and_sort_type_wo_hooks",
        CollectionOps_contains_and_sort_type_wo_hooks
    }
};

bake_test_case Reconcile_testcases[] = {
    {
        "keep_entity_ids",
        Reconcile_keep_entity_ids
    },
    {
        "reopened_struct_add_member",
        Reconcile_reopened_struct_add_member
    },
    {
        "unchanged_component_not_set",
        Reconcile_unchanged_component_not_set
    },
    {
        "remove_component",
        Reconcile_remove_component
    },
    {
        "remove_tag",
        Reconcile_remove_tag
    },
    {
        "add_component",
        Reconcile_add_component
    },
    {
        "delete_undeclared_entity",
        Reconcile_delete_undeclared_entity
    },
    {
        "rename_entity",
        Reconcile_rename_entity
    },
    {
        "keep_child_ids",
        Reconcile_keep_child_ids
    },
    {
        "child_order",
        Reconcile_child_order
    },
    {
        "conditional_entity_recreated",
        Reconcile_conditional_entity_recreated
    },
    {
        "for_entity_recreated",
        Reconcile_for_entity_recreated
    },
    {
        "anonymous_entity_recreated",
        Reconcile_anonymous_entity_recreated
    },
    {
        "prefab_change_updates_instance",
        Reconcile_prefab_change_updates_instance
    },
    {
        "prefab_add_component_updates_instance",
        Reconcile_prefab_add_component_updates_instance
    },
    {
        "prefab_remove_component_updates_instance",
        Reconcile_prefab_remove_component_updates_instance
    },
    {
        "prefab_value_change_keeps_instance",
        Reconcile_prefab_value_change_keeps_instance
    },
    {
        "prefab_child_value_change_keeps_instance",
        Reconcile_prefab_child_value_change_keeps_instance
    },
    {
        "prefab_child_value_change_keeps_override",
        Reconcile_prefab_child_value_change_keeps_override
    },
    {
        "prefab_child_value_change_keeps_instance_in_other_script",
        Reconcile_prefab_child_value_change_keeps_instance_in_other_script
    },
    {
        "prefab_new_child_instantiated",
        Reconcile_prefab_new_child_instantiated
    },
    {
        "prefab_child_value_change_updates_inherited_component",
        Reconcile_prefab_child_value_change_updates_inherited_component
    },
    {
        "prefab_child_value_change_keeps_values_script_did_not_change",
        Reconcile_prefab_child_value_change_keeps_values_script_did_not_change
    },
    {
        "change_base",
        Reconcile_change_base
    },
    {
        "with_block",
        Reconcile_with_block
    },
    {
        "change_var",
        Reconcile_change_var
    },
    {
        "template_instance",
        Reconcile_template_instance
    },
    {
        "failed_update",
        Reconcile_failed_update
    },
    {
        "restore_modified_value",
        Reconcile_restore_modified_value
    },
    {
        "empty_update_deletes_template_entities",
        Reconcile_empty_update_deletes_template_entities
    },
    {
        "update_restores_removed_tag",
        Reconcile_update_restores_removed_tag
    },
    {
        "reload_keeps_runtime_child",
        Reconcile_reload_keeps_runtime_child
    },
    {
        "reset_recreates_entity_w_runtime_child",
        Reconcile_reset_recreates_entity_w_runtime_child
    },
    {
        "reset_recreates_entity_w_runtime_grandchild",
        Reconcile_reset_recreates_entity_w_runtime_grandchild
    },
    {
        "reset_keeps_entity_ids",
        Reconcile_reset_keeps_entity_ids
    },
    {
        "reset_keeps_prefab_instance",
        Reconcile_reset_keeps_prefab_instance
    },
    {
        "reset_keeps_template_instance",
        Reconcile_reset_keeps_template_instance
    },
    {
        "reset_parse_error_keeps_world",
        Reconcile_reset_parse_error_keeps_world
    },
    {
        "prefab_add_child_updates_instance",
        Reconcile_prefab_add_child_updates_instance
    },
    {
        "prefab_remove_child_updates_instance",
        Reconcile_prefab_remove_child_updates_instance
    },
    {
        "nested_prefab_add_child_updates_instance",
        Reconcile_nested_prefab_add_child_updates_instance
    },
    {
        "parse_error_keeps_entities",
        Reconcile_parse_error_keeps_entities
    },
    {
        "eval_error_keeps_entities",
        Reconcile_eval_error_keeps_entities
    },
    {
        "eval_error_keeps_renamed_entity",
        Reconcile_eval_error_keeps_renamed_entity
    },
    {
        "runtime_error_keeps_entities",
        Reconcile_runtime_error_keeps_entities
    },
    {
        "runtime_error_restores_exclusive_pair",
        Reconcile_runtime_error_restores_exclusive_pair
    },
    {
        "runtime_error_then_update",
        Reconcile_runtime_error_then_update
    },
    {
        "eval_error_keeps_prefab_instance",
        Reconcile_eval_error_keeps_prefab_instance
    },
    {
        "eval_error_keeps_template_instance",
        Reconcile_eval_error_keeps_template_instance
    },
    {
        "reload_eval_error_keeps_entities",
        Reconcile_reload_eval_error_keeps_entities
    },
    {
        "reload_unresolved_value_keeps_prefab_child",
        Reconcile_reload_unresolved_value_keeps_prefab_child
    },
    {
        "update_deletes_component_observed_by_ref_observer",
        Reconcile_update_deletes_component_observed_by_ref_observer
    },
    {
        "update_deletes_base_of_template_in_use_on_foreign_entity",
        Reconcile_update_deletes_base_of_template_in_use_on_foreign_entity
    },
    {
        "update_assign_member_of_inherited_component",
        Reconcile_update_assign_member_of_inherited_component
    },
    {
        "update_add_component_to_prefab_and_assign_member_of_instance",
        Reconcile_update_add_component_to_prefab_and_assign_member_of_instance
    },
    {
        "update_own_struct_used_by_vector_const",
        Reconcile_update_own_struct_used_by_vector_const
    },
    {
        "update_own_nested_struct_used_by_const",
        Reconcile_update_own_nested_struct_used_by_const
    },
    {
        "delete_undeclared_prefab",
        Reconcile_delete_undeclared_prefab
    }
};

bake_test_case Ast_testcases[] = {
    {
        "root",
        Ast_root
    },
    {
        "custom_annotation",
        Ast_custom_annotation
    },
    {
        "inspect_component",
        Ast_inspect_component
    }
};

const char* Eval_ir_param[] = {"disabled", "enabled"};
bake_test_param Eval_params[] = {
    {"ir", (char**)Eval_ir_param, 2}
};

const char* Collection_ir_param[] = {"disabled", "enabled"};
bake_test_param Collection_params[] = {
    {"ir", (char**)Collection_ir_param, 2}
};

const char* Await_ir_param[] = {"disabled", "enabled"};
bake_test_param Await_params[] = {
    {"ir", (char**)Await_ir_param, 2}
};

const char* AsyncBlock_ir_param[] = {"disabled", "enabled"};
bake_test_param AsyncBlock_params[] = {
    {"ir", (char**)AsyncBlock_ir_param, 2}
};

const char* Input_ir_param[] = {"disabled", "enabled"};
bake_test_param Input_params[] = {
    {"ir", (char**)Input_ir_param, 2}
};

const char* TryCatch_ir_param[] = {"disabled", "enabled"};
bake_test_param TryCatch_params[] = {
    {"ir", (char**)TryCatch_ir_param, 2}
};

const char* Function_ir_param[] = {"disabled", "enabled"};
bake_test_param Function_params[] = {
    {"ir", (char**)Function_ir_param, 2}
};

const char* Template_ir_param[] = {"disabled", "enabled"};
bake_test_param Template_params[] = {
    {"ir", (char**)Template_ir_param, 2}
};

const char* Mut_ir_param[] = {"disabled", "enabled"};
bake_test_param Mut_params[] = {
    {"ir", (char**)Mut_ir_param, 2}
};

const char* Error_ir_param[] = {"disabled", "enabled"};
bake_test_param Error_params[] = {
    {"ir", (char**)Error_ir_param, 2}
};

const char* Format_folding_param[] = {"enabled", "disabled"};
bake_test_param Format_params[] = {
    {"folding", (char**)Format_folding_param, 2}
};

const char* Expr_folding_param[] = {"enabled", "disabled"};
const char* Expr_ir_param[] = {"disabled", "enabled"};
bake_test_param Expr_params[] = {
    {"folding", (char**)Expr_folding_param, 2},
    {"ir", (char**)Expr_ir_param, 2}
};

const char* ExprAst_ir_param[] = {"disabled", "enabled"};
bake_test_param ExprAst_params[] = {
    {"ir", (char**)ExprAst_ir_param, 2}
};

const char* Deserialize_folding_param[] = {"enabled", "disabled"};
bake_test_param Deserialize_params[] = {
    {"folding", (char**)Deserialize_folding_param, 2}
};

const char* Include_ir_param[] = {"disabled", "enabled"};
bake_test_param Include_params[] = {
    {"ir", (char**)Include_ir_param, 2}
};

const char* Fuzzing_ir_param[] = {"disabled", "enabled"};
bake_test_param Fuzzing_params[] = {
    {"ir", (char**)Fuzzing_ir_param, 2}
};

const char* Refs_ir_param[] = {"disabled", "enabled"};
bake_test_param Refs_params[] = {
    {"ir", (char**)Refs_ir_param, 2}
};

const char* Query_ir_param[] = {"disabled", "enabled"};
bake_test_param Query_params[] = {
    {"ir", (char**)Query_ir_param, 2}
};

const char* Reactivity_ir_param[] = {"disabled", "enabled"};
bake_test_param Reactivity_params[] = {
    {"ir", (char**)Reactivity_ir_param, 2}
};

const char* ConstVar_ir_param[] = {"disabled", "enabled"};
bake_test_param ConstVar_params[] = {
    {"ir", (char**)ConstVar_ir_param, 2}
};

const char* SkipUnknown_ir_param[] = {"disabled", "enabled"};
bake_test_param SkipUnknown_params[] = {
    {"ir", (char**)SkipUnknown_ir_param, 2}
};

const char* StructInheritance_ir_param[] = {"disabled", "enabled"};
bake_test_param StructInheritance_params[] = {
    {"ir", (char**)StructInheritance_ir_param, 2}
};

const char* TemplateParent_ir_param[] = {"disabled", "enabled"};
bake_test_param TemplateParent_params[] = {
    {"ir", (char**)TemplateParent_ir_param, 2}
};

const char* TemplateInheritance_ir_param[] = {"disabled", "enabled"};
bake_test_param TemplateInheritance_params[] = {
    {"ir", (char**)TemplateInheritance_ir_param, 2}
};

const char* TemplateProp_ir_param[] = {"disabled", "enabled"};
bake_test_param TemplateProp_params[] = {
    {"ir", (char**)TemplateProp_ir_param, 2}
};

const char* TemplateVectorProp_ir_param[] = {"disabled", "enabled"};
bake_test_param TemplateVectorProp_params[] = {
    {"ir", (char**)TemplateVectorProp_ir_param, 2}
};

const char* Scenario_ir_param[] = {"disabled", "enabled"};
bake_test_param Scenario_params[] = {
    {"ir", (char**)Scenario_ir_param, 2}
};

const char* Edit_ir_param[] = {"disabled", "enabled"};
bake_test_param Edit_params[] = {
    {"ir", (char**)Edit_ir_param, 2}
};

const char* EditTemplate_ir_param[] = {"disabled", "enabled"};
bake_test_param EditTemplate_params[] = {
    {"ir", (char**)EditTemplate_ir_param, 2}
};

const char* ValueType_ir_param[] = {"disabled", "enabled"};
bake_test_param ValueType_params[] = {
    {"ir", (char**)ValueType_ir_param, 2}
};

const char* AnonymousType_ir_param[] = {"disabled", "enabled"};
bake_test_param AnonymousType_params[] = {
    {"ir", (char**)AnonymousType_ir_param, 2}
};

const char* Lambda_ir_param[] = {"disabled", "enabled"};
bake_test_param Lambda_params[] = {
    {"ir", (char**)Lambda_ir_param, 2}
};

const char* CollectionOps_ir_param[] = {"disabled", "enabled"};
bake_test_param CollectionOps_params[] = {
    {"ir", (char**)CollectionOps_ir_param, 2}
};

const char* Reconcile_ir_param[] = {"disabled", "enabled"};
bake_test_param Reconcile_params[] = {
    {"ir", (char**)Reconcile_ir_param, 2}
};

const char* Ast_ir_param[] = {"disabled", "enabled"};
bake_test_param Ast_params[] = {
    {"ir", (char**)Ast_ir_param, 2}
};

static bake_test_suite suites[] = {
    {
        "Eval",
        Eval_setup,
        NULL,
        961,
        Eval_testcases,
        1,
        Eval_params
    },
    {
        "Collection",
        Collection_setup,
        NULL,
        155,
        Collection_testcases,
        1,
        Collection_params
    },
    {
        "Await",
        Await_setup,
        NULL,
        78,
        Await_testcases,
        1,
        Await_params
    },
    {
        "AsyncBlock",
        AsyncBlock_setup,
        NULL,
        235,
        AsyncBlock_testcases,
        1,
        AsyncBlock_params
    },
    {
        "Input",
        Input_setup,
        NULL,
        98,
        Input_testcases,
        1,
        Input_params
    },
    {
        "TryCatch",
        TryCatch_setup,
        NULL,
        38,
        TryCatch_testcases,
        1,
        TryCatch_params
    },
    {
        "Function",
        Function_setup,
        NULL,
        154,
        Function_testcases,
        1,
        Function_params
    },
    {
        "Template",
        Template_setup,
        NULL,
        270,
        Template_testcases,
        1,
        Template_params
    },
    {
        "Mut",
        Mut_setup,
        NULL,
        77,
        Mut_testcases,
        1,
        Mut_params
    },
    {
        "Error",
        Error_setup,
        NULL,
        274,
        Error_testcases,
        1,
        Error_params
    },
    {
        "Format",
        Format_setup,
        NULL,
        148,
        Format_testcases,
        1,
        Format_params
    },
    {
        "Expr",
        Expr_setup,
        NULL,
        549,
        Expr_testcases,
        2,
        Expr_params
    },
    {
        "ExprAst",
        ExprAst_setup,
        NULL,
        10,
        ExprAst_testcases,
        1,
        ExprAst_params
    },
    {
        "Vars",
        NULL,
        NULL,
        21,
        Vars_testcases
    },
    {
        "Serialize",
        NULL,
        NULL,
        99,
        Serialize_testcases
    },
    {
        "Deserialize",
        Deserialize_setup,
        NULL,
        159,
        Deserialize_testcases,
        1,
        Deserialize_params
    },
    {
        "Include",
        Include_setup,
        NULL,
        83,
        Include_testcases,
        1,
        Include_params
    },
    {
        "Fuzzing",
        Fuzzing_setup,
        NULL,
        165,
        Fuzzing_testcases,
        1,
        Fuzzing_params
    },
    {
        "Refs",
        Refs_setup,
        NULL,
        135,
        Refs_testcases,
        1,
        Refs_params
    },
    {
        "Query",
        Query_setup,
        NULL,
        64,
        Query_testcases,
        1,
        Query_params
    },
    {
        "Reactivity",
        Reactivity_setup,
        NULL,
        333,
        Reactivity_testcases,
        1,
        Reactivity_params
    },
    {
        "ConstVar",
        ConstVar_setup,
        NULL,
        45,
        ConstVar_testcases,
        1,
        ConstVar_params
    },
    {
        "SkipUnknown",
        SkipUnknown_setup,
        NULL,
        65,
        SkipUnknown_testcases,
        1,
        SkipUnknown_params
    },
    {
        "StructInheritance",
        StructInheritance_setup,
        NULL,
        58,
        StructInheritance_testcases,
        1,
        StructInheritance_params
    },
    {
        "TemplateParent",
        TemplateParent_setup,
        NULL,
        29,
        TemplateParent_testcases,
        1,
        TemplateParent_params
    },
    {
        "TemplateInheritance",
        TemplateInheritance_setup,
        NULL,
        97,
        TemplateInheritance_testcases,
        1,
        TemplateInheritance_params
    },
    {
        "TemplateProp",
        TemplateProp_setup,
        NULL,
        161,
        TemplateProp_testcases,
        1,
        TemplateProp_params
    },
    {
        "TemplateVectorProp",
        TemplateVectorProp_setup,
        NULL,
        40,
        TemplateVectorProp_testcases,
        1,
        TemplateVectorProp_params
    },
    {
        "Scenario",
        Scenario_setup,
        NULL,
        14,
        Scenario_testcases,
        1,
        Scenario_params
    },
    {
        "Edit",
        Edit_setup,
        NULL,
        166,
        Edit_testcases,
        1,
        Edit_params
    },
    {
        "EditTemplate",
        EditTemplate_setup,
        NULL,
        41,
        EditTemplate_testcases,
        1,
        EditTemplate_params
    },
    {
        "Reload",
        Reload_setup,
        NULL,
        45,
        Reload_testcases
    },
    {
        "Command",
        Command_setup,
        NULL,
        210,
        Command_testcases
    },
    {
        "CommandResource",
        CommandResource_setup,
        NULL,
        17,
        CommandResource_testcases
    },
    {
        "SerializeType",
        NULL,
        NULL,
        23,
        SerializeType_testcases
    },
    {
        "ValueType",
        ValueType_setup,
        NULL,
        36,
        ValueType_testcases,
        1,
        ValueType_params
    },
    {
        "AnonymousType",
        AnonymousType_setup,
        NULL,
        36,
        AnonymousType_testcases,
        1,
        AnonymousType_params
    },
    {
        "Lambda",
        Lambda_setup,
        NULL,
        116,
        Lambda_testcases,
        1,
        Lambda_params
    },
    {
        "CollectionOps",
        CollectionOps_setup,
        NULL,
        113,
        CollectionOps_testcases,
        1,
        CollectionOps_params
    },
    {
        "Reconcile",
        Reconcile_setup,
        NULL,
        58,
        Reconcile_testcases,
        1,
        Reconcile_params
    },
    {
        "Ast",
        Ast_setup,
        NULL,
        3,
        Ast_testcases,
        1,
        Ast_params
    }
};

int main(int argc, char *argv[]) {
    return bake_test_run("script", argc, argv, suites, 41);
}
