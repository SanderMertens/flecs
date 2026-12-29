
/* A friendly warning from bake.test
 * ----------------------------------------------------------------------------
 * This file is generated. To add/remove testcases modify the 'project.json' of
 * the test project. ANY CHANGE TO THIS FILE IS LOST AFTER (RE)BUILDING!
 * ----------------------------------------------------------------------------
 */

#include <meta.h>

// Testsuite 'PrimitiveTypes'
void PrimitiveTypes_bool(void);
void PrimitiveTypes_byte(void);
void PrimitiveTypes_char(void);
void PrimitiveTypes_i8(void);
void PrimitiveTypes_i16(void);
void PrimitiveTypes_i32(void);
void PrimitiveTypes_i64(void);
void PrimitiveTypes_iptr(void);
void PrimitiveTypes_u8(void);
void PrimitiveTypes_u16(void);
void PrimitiveTypes_u32(void);
void PrimitiveTypes_u64(void);
void PrimitiveTypes_uptr(void);
void PrimitiveTypes_float(void);
void PrimitiveTypes_double(void);
void PrimitiveTypes_string(void);
void PrimitiveTypes_entity(void);
void PrimitiveTypes_id(void);
void PrimitiveTypes_builtin_bool(void);
void PrimitiveTypes_builtin_byte(void);
void PrimitiveTypes_builtin_char(void);
void PrimitiveTypes_builtin_i8(void);
void PrimitiveTypes_builtin_i16(void);
void PrimitiveTypes_builtin_i32(void);
void PrimitiveTypes_builtin_i64(void);
void PrimitiveTypes_builtin_iptr(void);
void PrimitiveTypes_builtin_u8(void);
void PrimitiveTypes_builtin_u16(void);
void PrimitiveTypes_builtin_u32(void);
void PrimitiveTypes_builtin_u64(void);
void PrimitiveTypes_builtin_uptr(void);
void PrimitiveTypes_builtin_float(void);
void PrimitiveTypes_builtin_double(void);
void PrimitiveTypes_builtin_string(void);
void PrimitiveTypes_builtin_entity(void);
void PrimitiveTypes_builtin_id(void);
void PrimitiveTypes_struct_w_bool(void);
void PrimitiveTypes_struct_w_byte(void);
void PrimitiveTypes_struct_w_char(void);
void PrimitiveTypes_struct_w_i8(void);
void PrimitiveTypes_struct_w_i16(void);
void PrimitiveTypes_struct_w_i32(void);
void PrimitiveTypes_struct_w_i64(void);
void PrimitiveTypes_struct_w_iptr(void);
void PrimitiveTypes_struct_w_u8(void);
void PrimitiveTypes_struct_w_u16(void);
void PrimitiveTypes_struct_w_u32(void);
void PrimitiveTypes_struct_w_u64(void);
void PrimitiveTypes_struct_w_uptr(void);
void PrimitiveTypes_struct_w_float(void);
void PrimitiveTypes_struct_w_double(void);
void PrimitiveTypes_struct_w_string(void);
void PrimitiveTypes_struct_w_entity(void);
void PrimitiveTypes_struct_w_id(void);
void PrimitiveTypes_primitive_init(void);
void PrimitiveTypes_primitive_w_short_notation(void);
void PrimitiveTypes_bulk_init_different_kinds(void);
void PrimitiveTypes_redefine_existing_primitive_kind(void);
void PrimitiveTypes_remove_primitive_unregisters_type(void);
void PrimitiveTypes_remove_primitive_used_in_struct(void);
void PrimitiveTypes_redefine_same_in_use(void);

// Testsuite 'EnumTypes'
void EnumTypes_enum_1_constant(void);
void EnumTypes_enum_2_constants(void);
void EnumTypes_enum_3_constants(void);
void EnumTypes_enum_3_constants_manual_values(void);
void EnumTypes_struct_w_enum(void);
void EnumTypes_zero_initialized(void);
void EnumTypes_enum_relation(void);
void EnumTypes_enum_w_short_notation(void);
void EnumTypes_enum_modified_event(void);
void EnumTypes_enum_w_underlying_i8(void);
void EnumTypes_enum_w_underlying_i16(void);
void EnumTypes_enum_w_underlying_i32(void);
void EnumTypes_enum_w_underlying_i64(void);
void EnumTypes_enum_w_underlying_u8(void);
void EnumTypes_enum_w_underlying_u16(void);
void EnumTypes_enum_w_underlying_u32(void);
void EnumTypes_enum_w_underlying_u64(void);
void EnumTypes_set_enum(void);
void EnumTypes_set_enum_w_underlying_type(void);
void EnumTypes_constant_to_entity(void);
void EnumTypes_constant_to_entity_not_found(void);
void EnumTypes_constant_to_entity_not_a_type(void);
void EnumTypes_constant_to_entity_w_underlying_i8(void);
void EnumTypes_constant_to_entity_w_underlying_i16(void);
void EnumTypes_constant_to_entity_w_underlying_i32(void);
void EnumTypes_constant_to_entity_w_underlying_i64(void);
void EnumTypes_constant_to_entity_w_underlying_u8(void);
void EnumTypes_constant_to_entity_w_underlying_u16(void);
void EnumTypes_constant_to_entity_w_underlying_u32(void);
void EnumTypes_constant_to_entity_w_underlying_u64(void);
void EnumTypes_constant_to_entity_w_bitmask(void);
void EnumTypes_unsigned_enum_duplicate_constant_value(void);
void EnumTypes_constant_out_of_range_for_underlying_type(void);
void EnumTypes_serialize_invalid_negative_constant(void);
void EnumTypes_set_enum_w_non_integer_underlying_type(void);
void EnumTypes_set_value_from_uptr_enum(void);
void EnumTypes_remove_constants_from_enum_used_in_struct(void);
void EnumTypes_remove_constants_unregisters_enum(void);
void EnumTypes_remove_constants_from_enum_after_struct_deleted(void);
void EnumTypes_delete_enum_used_in_struct(void);
void EnumTypes_delete_scope_w_enum_used_in_struct(void);
void EnumTypes_redefine_same_in_use(void);
void EnumTypes_unsigned_value_w_signed_type_keeps_scope(void);
void EnumTypes_signed_value_w_unsigned_type_keeps_scope(void);
void EnumTypes_delete_constant(void);

// Testsuite 'BitmaskTypes'
void BitmaskTypes_bitmask_1_constant(void);
void BitmaskTypes_update_constant(void);
void BitmaskTypes_bitmask_2_constants(void);
void BitmaskTypes_bitmask_3_constants(void);
void BitmaskTypes_bitmask_4_constants(void);
void BitmaskTypes_bitmask_4_constants_manual_values(void);
void BitmaskTypes_struct_w_bitmask(void);
void BitmaskTypes_bitmask_w_short_notation(void);
void BitmaskTypes_remove_constants_unregisters_bitmask(void);
void BitmaskTypes_remove_constants_from_bitmask_used_in_struct(void);

// Testsuite 'RuntimeTypes'
void RuntimeTypes_trivial_struct(void);
void RuntimeTypes_ctor(void);
void RuntimeTypes_ctor_illegal(void);
void RuntimeTypes_dtor(void);
void RuntimeTypes_dtor_illegal(void);
void RuntimeTypes_move(void);
void RuntimeTypes_move_illegal(void);
void RuntimeTypes_copy(void);
void RuntimeTypes_copy_illegal(void);
void RuntimeTypes_cmp_illegal(void);
void RuntimeTypes_equals_illegal(void);
void RuntimeTypes_trivial_array(void);
void RuntimeTypes_array_ctor(void);
void RuntimeTypes_array_ctor_illegal(void);
void RuntimeTypes_array_dtor(void);
void RuntimeTypes_array_dtor_illegal(void);
void RuntimeTypes_array_move(void);
void RuntimeTypes_array_move_illegal(void);
void RuntimeTypes_array_copy(void);
void RuntimeTypes_array_copy_illegal(void);
void RuntimeTypes_array_cmp_illegal(void);
void RuntimeTypes_vector_lifecycle(void);
void RuntimeTypes_vector_lifecycle_trivial_type(void);
void RuntimeTypes_vector_cmp_illegal(void);
void RuntimeTypes_opaque(void);
void RuntimeTypes_struct_with_ints(void);
void RuntimeTypes_struct_with_strings(void);
void RuntimeTypes_struct_with_opaque(void);
void RuntimeTypes_nested_struct_with_strings(void);
void RuntimeTypes_struct_with_array_of_strings(void);
void RuntimeTypes_struct_with_array_of_array_of_strings(void);
void RuntimeTypes_struct_with_vector_of_ints(void);
void RuntimeTypes_struct_with_vector_of_strings(void);
void RuntimeTypes_nested_struct_with_vector_of_ints(void);
void RuntimeTypes_nested_struct_with_vector_of_strings(void);
void RuntimeTypes_array_of_ints(void);
void RuntimeTypes_array_of_strings(void);
void RuntimeTypes_array_of_struct_with_ints(void);
void RuntimeTypes_array_of_struct_with_strings(void);
void RuntimeTypes_array_of_struct_with_opaques(void);
void RuntimeTypes_array_of_array_of_strings(void);
void RuntimeTypes_array_of_array_of_struct_with_strings(void);
void RuntimeTypes_array_of_vectors_of_ints(void);
void RuntimeTypes_array_of_vectors_of_strings(void);
void RuntimeTypes_array_of_opaque(void);
void RuntimeTypes_vector_of_ints(void);
void RuntimeTypes_vector_of_strings(void);
void RuntimeTypes_vector_of_struct_with_ints(void);
void RuntimeTypes_vector_of_struct_with_strings(void);
void RuntimeTypes_vector_of_arrays_of_strings(void);
void RuntimeTypes_vector_of_opaque(void);
void RuntimeTypes_map_lifecycle(void);
void RuntimeTypes_map_lifecycle_trivial_type(void);
void RuntimeTypes_map_lifecycle_alloc_values(void);
void RuntimeTypes_map_cmp_illegal(void);
void RuntimeTypes_existing_struct_w_vector_member_no_hooks(void);
void RuntimeTypes_existing_struct_w_vector_member_shallow_copy(void);
void RuntimeTypes_existing_struct_w_vector_member_not_freed(void);
void RuntimeTypes_redefine_vector_element_type(void);
void RuntimeTypes_redefine_vector_element_type_to_cmp_illegal(void);
void RuntimeTypes_redefine_map_element_type(void);
void RuntimeTypes_redefine_struct_member_type_to_cmp_illegal(void);
void RuntimeTypes_set_type_on_component_in_use(void);
void RuntimeTypes_set_type_on_component_in_use_has_ctor(void);

// Testsuite 'StructTypes'
void StructTypes_i32(void);
void StructTypes_i32_i32(void);
void StructTypes_i32_i32_i32(void);
void StructTypes_bool_i32(void);
void StructTypes_bool_bool_i32(void);
void StructTypes_bool_i32_bool_i32(void);
void StructTypes_i32_bool(void);
void StructTypes_i32_bool_bool(void);
void StructTypes_i32_bool_bool_bool(void);
void StructTypes_i32_i64(void);
void StructTypes_i32_i64_i32(void);
void StructTypes_incomplete_member(void);
void StructTypes_partial_type(void);
void StructTypes_partial_type_custom_offset(void);
void StructTypes_member_size_initialized_on_layout_error(void);
void StructTypes_remove_member_component_from_member_entity(void);
void StructTypes_add_member_after_member_entity_deleted(void);
void StructTypes_struct_w_short_notation(void);
void StructTypes_value_range(void);
void StructTypes_error_range(void);
void StructTypes_warning_range(void);
void StructTypes_value_range_no_member_entities(void);
void StructTypes_error_range_no_member_entities(void);
void StructTypes_warning_range_no_member_entities(void);
void StructTypes_error_and_warning_range(void);
void StructTypes_error_range_invalid_type(void);
void StructTypes_warning_range_invalid_type(void);
void StructTypes_invalid_value_range(void);
void StructTypes_invalid_error_range(void);
void StructTypes_invalid_warning_range(void);
void StructTypes_overlapping_error_warning_range(void);
void StructTypes_overlapping_value_error_range(void);
void StructTypes_overlapping_value_warning_range(void);
void StructTypes_struct_w_16_alignment(void);
void StructTypes_struct_w_use_offset(void);
void StructTypes_struct_w_use_offset_w_member_entities(void);
void StructTypes_struct_w_use_offset_zero_w_member_entities(void);
void StructTypes_direct_cycle(void);
void StructTypes_indirect_cycle(void);
void StructTypes_use_before_registering_reflection(void);
void StructTypes_use_before_registering_reflection_w_hooks(void);
void StructTypes_redefine_same_members_in_use(void);
void StructTypes_redefine_member_after_nested_type_changed(void);
void StructTypes_struct_wo_members(void);
void StructTypes_struct_wo_members_add_member(void);
void StructTypes_struct_w_explicit_offsets_out_of_order(void);
void StructTypes_struct_w_negative_member_count(void);
void StructTypes_struct_w_negative_member_offset(void);
void StructTypes_struct_w_out_of_bounds_offset_written_directly(void);
void StructTypes_retype_existing_struct_member(void);
void StructTypes_remove_struct_unregisters_type(void);
void StructTypes_remove_type_unregisters_struct(void);
void StructTypes_remove_struct_used_in_struct(void);
void StructTypes_remove_type_from_struct_used_in_struct(void);
void StructTypes_remove_struct_type_to_script(void);
void StructTypes_struct_member_type_not_a_type(void);
void StructTypes_struct_member_type_not_alive(void);
void StructTypes_set_struct_w_member_of_own_type(void);
void StructTypes_set_struct_w_nested_struct_w_member_of_own_type(void);
void StructTypes_set_struct_w_member_of_own_type_deferred(void);
void StructTypes_set_member_w_type_of_parent(void);
void StructTypes_set_member_w_type_that_contains_parent(void);
void StructTypes_set_member_w_type_of_parent_deferred(void);
void StructTypes_set_member_ranges_w_type_of_parent_deferred(void);
void StructTypes_remove_member_updates_layout(void);
void StructTypes_change_struct_used_in_struct(void);

// Testsuite 'NestedStructTypes'
void NestedStructTypes_1_bool(void);
void NestedStructTypes_1_int32(void);
void NestedStructTypes_1_bool_w_bool_member(void);
void NestedStructTypes_1_bool_w_int32_member(void);
void NestedStructTypes_1_int32_w_bool_member(void);
void NestedStructTypes_1_int32_w_int32_member(void);
void NestedStructTypes_1_bool_2_same(void);
void NestedStructTypes_1_bool_2_bool(void);
void NestedStructTypes_1_bool_2_i32(void);
void NestedStructTypes_1_i32_2_bool(void);
void NestedStructTypes_1_bool_2_bool_bool(void);
void NestedStructTypes_1_bool_bool_2_bool(void);
void NestedStructTypes_1_bool_bool_2_same(void);
void NestedStructTypes_1_bool_bool_2_bool_bool(void);
void NestedStructTypes_1_i32_2_same(void);
void NestedStructTypes_1_i32_2_i32(void);
void NestedStructTypes_1_i32_2_i32_i32(void);
void NestedStructTypes_1_i32_i32_2_i32(void);
void NestedStructTypes_1_i32_i32_2_same(void);
void NestedStructTypes_1_i32_i32_2_i32_i32(void);
void NestedStructTypes_2_lvls_bool(void);
void NestedStructTypes_2_lvls_bool_bool(void);

// Testsuite 'ArrayTypes'
void ArrayTypes_array_bool_1(void);
void ArrayTypes_array_bool_2(void);
void ArrayTypes_array_bool_3(void);
void ArrayTypes_array_bool_1_before_i32_member(void);
void ArrayTypes_array_bool_2_before_i32_member(void);
void ArrayTypes_array_bool_3_before_i32_member(void);
void ArrayTypes_array_i32_3(void);
void ArrayTypes_array_i32_3_before_i32_member(void);
void ArrayTypes_array_struct_bool_3(void);
void ArrayTypes_array_struct_bool_3_before_i32_member(void);
void ArrayTypes_array_struct_array_bool_3(void);
void ArrayTypes_2_arrays_1_bool_1_i32(void);
void ArrayTypes_2_arrays_1_i32_1_bool(void);
void ArrayTypes_2_arrays_1_i32_1_bool(void);
void ArrayTypes_8_arrays_bool_w_padded_member(void);
void ArrayTypes_standaline_array_bool_1(void);
void ArrayTypes_standaline_array_bool_2(void);
void ArrayTypes_standaline_array_bool_3(void);
void ArrayTypes_array_of_standaline_array_bool_1(void);
void ArrayTypes_array_of_standaline_array_bool_2(void);
void ArrayTypes_array_of_standaline_array_bool_3(void);
void ArrayTypes_array_w_short_notation(void);
void ArrayTypes_direct_cycle(void);
void ArrayTypes_indirect_cycle(void);
void ArrayTypes_array_count_overflow(void);
void ArrayTypes_array_negative_count(void);
void ArrayTypes_array_of_type_wo_reflection(void);
void ArrayTypes_remove_array_unregisters_type(void);
void ArrayTypes_remove_struct_used_in_array(void);
void ArrayTypes_remove_array_used_in_struct(void);
void ArrayTypes_redefine_same_in_use(void);

// Testsuite 'VectorTypes'
void VectorTypes_vector_bool(void);
void VectorTypes_vector_i32(void);
void VectorTypes_vector_struct(void);
void VectorTypes_vector_w_short_notation(void);
void VectorTypes_remove_vector_unregisters_type(void);
void VectorTypes_remove_struct_used_in_vector(void);
void VectorTypes_remove_vector_type_to_script(void);
void VectorTypes_redefine_same_in_use(void);
void VectorTypes_vector_wo_element_type(void);
void VectorTypes_type_kind_vector_wo_element_type(void);
void VectorTypes_remove_component_of_element_type(void);
void VectorTypes_append_to_moved_vector(void);
void VectorTypes_change_struct_used_in_vector(void);

// Testsuite 'MapTypes'
void MapTypes_map_i32_i32(void);
void MapTypes_map_i64_string(void);
void MapTypes_map_entity_struct(void);
void MapTypes_map_w_short_notation(void);
void MapTypes_map_no_key_type(void);
void MapTypes_map_no_value_type(void);
void MapTypes_map_invalid_key_type_string(void);
void MapTypes_map_invalid_key_type_f32(void);
void MapTypes_map_invalid_key_type_f64(void);
void MapTypes_map_invalid_key_type_struct(void);
void MapTypes_map_enum_i32(void);
void MapTypes_map_bitmask_i32(void);
void MapTypes_push_without_key(void);
void MapTypes_remove_map_unregisters_type(void);
void MapTypes_remove_constants_from_enum_used_as_map_key(void);
void MapTypes_remove_struct_used_as_map_value(void);
void MapTypes_delete_enum_used_as_map_key(void);
void MapTypes_remove_map_w_enum_key_type_info_to_json(void);

// Testsuite 'Units'
void Units_member_w_unit(void);
void Units_member_w_unit_type(void);
void Units_cursor_get_unit(void);
void Units_cursor_get_unit_type(void);
void Units_unit_w_quantity(void);
void Units_unit_w_self_quantity(void);
void Units_unit_w_self_quantity_after_init(void);
void Units_unit_w_derived(void);
void Units_unit_w_over(void);
void Units_unit_w_prefix(void);
void Units_member_w_invalid_unit(void);
void Units_member_w_not_alive_unit(void);
void Units_unit_w_invalid_quantity(void);
void Units_unit_w_invalid_derived(void);
void Units_unit_w_invalid_symbol_w_over(void);
void Units_unit_w_invalid_symbol_w_prefix(void);
void Units_unit_w_invalid_over(void);
void Units_unit_w_over_no_derived(void);
void Units_define_twice(void);
void Units_define_twice_different_quantity(void);
void Units_define_twice_remove_quantity(void);
void Units_set_unit(void);
void Units_set_unit_w_derived(void);
void Units_set_unit_w_over(void);
void Units_set_unit_w_prefix(void);
void Units_builtin_units(void);
void Units_unit_w_short_notation(void);
void Units_unit_prefix_w_short_notation(void);
void Units_quantity_w_short_notation(void);
void Units_import_units_after_mini(void);

// Testsuite 'Serialized'
void Serialized_primitive_constants(void);
void Serialized_ops_bool(void);
void Serialized_ops_byte(void);
void Serialized_ops_char(void);
void Serialized_ops_i8(void);
void Serialized_ops_i16(void);
void Serialized_ops_i32(void);
void Serialized_ops_i64(void);
void Serialized_ops_iptr(void);
void Serialized_ops_u8(void);
void Serialized_ops_u16(void);
void Serialized_ops_u32(void);
void Serialized_ops_u64(void);
void Serialized_ops_uptr(void);
void Serialized_ops_float(void);
void Serialized_ops_double(void);
void Serialized_ops_string(void);
void Serialized_ops_entity(void);
void Serialized_ops_id(void);
void Serialized_ops_struct_bool(void);
void Serialized_ops_struct_bool_bool(void);
void Serialized_ops_struct_i32(void);
void Serialized_ops_struct_i32_i32(void);
void Serialized_ops_struct_i32_bool(void);
void Serialized_ops_struct_bool_i32(void);
void Serialized_ops_nested_struct_1_bool(void);
void Serialized_ops_nested_struct_1_i32(void);
void Serialized_ops_nested_struct_1_bool_w_bool_member(void);
void Serialized_ops_nested_struct_1_bool_w_i32_member(void);
void Serialized_ops_nested_struct_1_bool_2_bool(void);
void Serialized_ops_nested_struct_1_i32_2_bool(void);
void Serialized_ops_nested_struct_1_i32_i32_2_bool_bool(void);
void Serialized_ops_nested_struct_1_bool_bool_2_i32_i32(void);
void Serialized_ops_nested_struct_1_i32_bool_2_bool_i32(void);
void Serialized_ops_nested_struct_1_bool_i32_2_i32_bool(void);
void Serialized_ops_nested_2_lvls_bool(void);
void Serialized_ops_nested_2_lvls_bool_bool(void);
void Serialized_ops_nested_2_lvls_i32_i32_w_member_before(void);
void Serialized_ops_nested_2_lvls_1_bool_i32_2_i32_bool_w_member_before(void);
void Serialized_ops_nested_2_lvls_1_i32_bool_2_bool_i32_w_member_before(void);
void Serialized_ops_struct_array_bool_1(void);
void Serialized_ops_struct_array_bool_2(void);
void Serialized_ops_struct_array_bool_3(void);
void Serialized_ops_struct_array_bool_1_w_i32_after(void);
void Serialized_ops_struct_array_bool_2_w_i32_after(void);
void Serialized_ops_struct_array_bool_3_w_i32_after(void);
void Serialized_ops_struct_array_struct_bool_3_w_i32_after(void);
void Serialized_ops_standalone_array_bool_1(void);
void Serialized_ops_standalone_array_bool_2(void);
void Serialized_ops_standalone_array_bool_3(void);
void Serialized_ops_standalone_array_bool_1_w_bool_after(void);
void Serialized_ops_standalone_array_bool_2_w_bool_after(void);
void Serialized_ops_standalone_array_bool_3_w_bool_after(void);
void Serialized_ops_vector(void);
void Serialized_ops_struct_w_vector(void);
void Serialized_ops_struct_w_vector_w_bool_before(void);
void Serialized_ops_struct_w_vector_w_bool_after(void);
void Serialized_ops_bitmask(void);
void Serialized_ops_struct_w_bitmask(void);
void Serialized_ops_enum(void);
void Serialized_ops_struct_w_enum(void);
void Serialized_ops_missing_metatype(void);
void Serialized_ops_map(void);
void Serialized_ops_struct_w_map(void);
void Serialized_ops_exponential_nested_struct(void);
void Serialized_elem_count_for_struct_op(void);

// Testsuite 'Cursor'
void Cursor_set_value_enum_u8_underlying(void);
void Cursor_get_enum_u8_underlying(void);
void Cursor_get_enum_i8_underlying(void);
void Cursor_get_enum_i64_underlying(void);
void Cursor_get_enum_u64_underlying(void);
void Cursor_get_char(void);
void Cursor_set_value_derived_to_base(void);
void Cursor_set_value_base_to_derived_fails(void);
void Cursor_set_value_grandparent_to_derived_fails(void);
void Cursor_set_value_derived_to_grandparent(void);
void Cursor_set_value_base_to_derived_w_string_fails(void);
void Cursor_set_value_derived_to_base_w_string(void);
void Cursor_set_value_unrelated_struct_fails(void);
void Cursor_set_value_base_to_derived_member_fails(void);
void Cursor_set_value_derived_to_base_member(void);
void Cursor_set_bool(void);
void Cursor_set_byte(void);
void Cursor_set_char(void);
void Cursor_set_i8(void);
void Cursor_set_i16(void);
void Cursor_set_i32(void);
void Cursor_set_i64(void);
void Cursor_set_iptr(void);
void Cursor_set_u8(void);
void Cursor_set_u16(void);
void Cursor_set_u32(void);
void Cursor_set_u64(void);
void Cursor_set_uptr(void);
void Cursor_set_float(void);
void Cursor_set_double(void);
void Cursor_set_string(void);
void Cursor_set_string_literal(void);
void Cursor_set_string_to_null(void);
void Cursor_set_entity(void);
void Cursor_set_entity_to_number(void);
void Cursor_set_entity_to_0(void);
void Cursor_set_id(void);
void Cursor_set_id_to_number(void);
void Cursor_set_id_to_0(void);
void Cursor_set_enum(void);
void Cursor_set_bitmask(void);
void Cursor_set_signed_as_unsigned(void);
void Cursor_set_unsigned_as_signed(void);
void Cursor_set_signed_as_unsigned_out_of_range(void);
void Cursor_set_unsigned_as_signed_out_of_range(void);
void Cursor_set_string_to_null_as_signed(void);
void Cursor_set_string_to_null_as_unsigned(void);
void Cursor_set_string_to_bool(void);
void Cursor_set_string_to_char(void);
void Cursor_set_string_to_signed(void);
void Cursor_set_string_to_unsigned(void);
void Cursor_set_string_to_float(void);
void Cursor_set_string_to_string(void);
void Cursor_set_string_to_string_literal(void);
void Cursor_set_string_to_entity(void);
void Cursor_set_string_to_id(void);
void Cursor_set_entity_as_signed(void);
void Cursor_set_entity_as_unsigned(void);
void Cursor_set_entity_as_signed_out_of_range(void);
void Cursor_set_id_as_signed(void);
void Cursor_set_id_as_unsigned(void);
void Cursor_set_id_as_signed_out_of_range(void);
void Cursor_set_str_to_bool(void);
void Cursor_set_str_to_char(void);
void Cursor_set_str_literal_to_char(void);
void Cursor_set_str_to_i8(void);
void Cursor_set_str_to_i16(void);
void Cursor_set_str_to_i32(void);
void Cursor_set_str_to_i64(void);
void Cursor_set_str_to_u64(void);
void Cursor_set_str_to_f32(void);
void Cursor_set_str_to_f64(void);
void Cursor_set_str_to_entity(void);
void Cursor_set_str_to_id(void);
void Cursor_set_str_to_invalid_bool(void);
void Cursor_set_str_to_invalid_entity(void);
void Cursor_set_str_to_invalid_id(void);
void Cursor_set_str_to_u8_out_of_range(void);
void Cursor_set_str_to_i8_out_of_range(void);
void Cursor_set_str_to_byte_out_of_range(void);
void Cursor_set_str_to_u16_out_of_range(void);
void Cursor_set_str_to_i16_out_of_range(void);
void Cursor_set_str_to_u32_out_of_range(void);
void Cursor_set_str_to_i32_out_of_range(void);
void Cursor_set_str_to_u64_out_of_range(void);
void Cursor_set_str_to_i64_out_of_range(void);
void Cursor_set_str_to_uptr_out_of_range(void);
void Cursor_set_str_to_iptr_out_of_range(void);
void Cursor_set_str_to_int_bounds(void);
void Cursor_struct_set_i32(void);
void Cursor_struct_set_i32_i32(void);
void Cursor_struct_set_i32_i32_i32(void);
void Cursor_struct_set_bool(void);
void Cursor_struct_set_bool_bool(void);
void Cursor_struct_set_bool_bool_bool(void);
void Cursor_struct_set_bool_bool_i32_bool(void);
void Cursor_struct_nested_i32(void);
void Cursor_struct_2_nested_1_i32_2_i32(void);
void Cursor_struct_2_nested_1_i32_i32_2_i32_i32(void);
void Cursor_struct_2_nested_1_i32_i32_2_i32_i32_w_padding_members(void);
void Cursor_struct_set_array_i32_3(void);
void Cursor_struct_set_2_array_i32_3(void);
void Cursor_struct_set_2_array_i32_3_w_padding_members(void);
void Cursor_struct_set_array_w_struct_i32(void);
void Cursor_struct_set_2_array_w_struct_i32(void);
void Cursor_struct_set_array_w_struct_w_array_i32(void);
void Cursor_struct_set_2_array_w_struct_w_array_i32(void);
void Cursor_struct_member_i32(void);
void Cursor_struct_member_i32_i32(void);
void Cursor_struct_member_i32_i32_reverse(void);
void Cursor_struct_member_nested_i32_i32(void);
void Cursor_struct_member_2_nested_i32_i32(void);
void Cursor_struct_member_2_nested_i32_i32_reverse(void);
void Cursor_struct_dotmember(void);
void Cursor_struct_dotmember_assign_twice(void);
void Cursor_struct_member_after_dotmember(void);
void Cursor_struct_next_after_dotmember(void);
void Cursor_struct_pop_after_dotmember(void);
void Cursor_struct_w_array_type_i32_i32(void);
void Cursor_struct_w_array_type_struct(void);
void Cursor_struct_w_2_array_type_i32_i32(void);
void Cursor_struct_w_2_array_type_struct(void);
void Cursor_array_i32_3(void);
void Cursor_array_struct_3(void);
void Cursor_array_move_primitive(void);
void Cursor_array_move_struct(void);
void Cursor_array_move_out_of_range(void);
void Cursor_vector_i32_0(void);
void Cursor_vector_i32_1(void);
void Cursor_vector_i32_1_next(void);
void Cursor_vector_i32_3(void);
void Cursor_vector_i32_empty_after_3(void);
void Cursor_vector_struct_3(void);
void Cursor_vector_struct_w_string_grow(void);
void Cursor_vector_struct_w_string_grow_after_shrink(void);
void Cursor_vector_struct_w_ctor_grow(void);
void Cursor_vector_struct_w_dtor_grow_shrink(void);
void Cursor_vector_move_primitive(void);
void Cursor_vector_move_struct(void);
void Cursor_struct_w_vector_i32_3(void);
void Cursor_struct_w_vector_struct_3(void);
void Cursor_struct_w_vector_move_primitive(void);
void Cursor_struct_w_vector_move_struct(void);
void Cursor_opaque_set_bool(void);
void Cursor_opaque_set_char(void);
void Cursor_opaque_set_int(void);
void Cursor_opaque_set_uint(void);
void Cursor_opaque_set_float(void);
void Cursor_opaque_get_set_string(void);
void Cursor_opaque_set_entity(void);
void Cursor_opaque_set_id(void);
void Cursor_opaque_set_int_vec(void);
void Cursor_opaque_set_int_vec_empty(void);
void Cursor_opaque_set_int_vec_wo_ensure_element(void);
void Cursor_opaque_set_char_vec_wo_ensure_element(void);
void Cursor_opaque_set_struct_value_vec_wo_ensure_element(void);
void Cursor_opaque_set_int_vec_resize_smaller(void);
void Cursor_opaque_set_int_vec_resize_larger(void);
void Cursor_opaque_set_int_vec_resize_empty(void);
void Cursor_opaque_set_opaque_int_vec(void);
void Cursor_opaque_set_struct(void);
void Cursor_opaque_set_nested_struct(void);
void Cursor_opaque_set_nested_opaque_struct(void);
void Cursor_opaque_set_array(void);
void Cursor_opaque_set_array_2_of_3_elems(void);
void Cursor_opaque_set_array_empty(void);
void Cursor_opaque_set_array_out_of_bounds(void);
void Cursor_opaque_set_int_to_uint(void);
void Cursor_opaque_set_uint_to_int(void);
void Cursor_opaque_set_float_to_int(void);
void Cursor_opaque_set_float_to_uint(void);
void Cursor_opaque_set_int_to_float(void);
void Cursor_opaque_set_uint_to_float(void);
void Cursor_opaque_set_int_to_uint(void);
void Cursor_opaque_set_uint_to_int(void);
void Cursor_opaque_set_string_to_char(void);
void Cursor_opaque_set_int_to_char(void);
void Cursor_opaque_set_uint_to_char(void);
void Cursor_opaque_set_char_to_int(void);
void Cursor_opaque_set_char_to_uint(void);
void Cursor_struct_w_2_opaque_structs(void);
void Cursor_struct_w_2_opaque_vectors(void);
void Cursor_struct_w_2_opaque_arrays(void);
void Cursor_struct_w_3_opaque_structs(void);
void Cursor_struct_w_3_opaque_vectors(void);
void Cursor_struct_w_3_opaque_arrays(void);
void Cursor_opaque_struct_w_opaque_vec(void);
void Cursor_opaque_vec_w_opaque_elem(void);
void Cursor_next_out_of_bounds(void);
void Cursor_set_out_of_bounds(void);
void Cursor_get_member_id(void);
void Cursor_get_array_type(void);
void Cursor_get_vector_type(void);
void Cursor_set_string_literal_single_quote(void);
void Cursor_map_i64_i32_1(void);
void Cursor_map_i64_i32_3(void);
void Cursor_map_i64_string_2(void);
void Cursor_map_entity_i32_2(void);
void Cursor_map_i64_struct_2(void);
void Cursor_map_i64_i32_replace(void);
void Cursor_struct_w_map_i64_i32(void);
void Cursor_map_get_map_type(void);
void Cursor_map_bool_i32(void);
void Cursor_map_char_i32(void);
void Cursor_map_byte_i32(void);
void Cursor_map_u8_i32(void);
void Cursor_map_u16_i32(void);
void Cursor_map_u32_i32(void);
void Cursor_map_u64_i32(void);
void Cursor_map_i8_i32(void);
void Cursor_map_i16_i32(void);
void Cursor_map_i32_i32(void);
void Cursor_map_uptr_i32(void);
void Cursor_map_iptr_i32(void);
void Cursor_map_id_i32(void);
void Cursor_map_enum_i32(void);
void Cursor_map_enum_i32_invalid_constant(void);
void Cursor_map_bitmask_i32(void);
void Cursor_map_bitmask_i32_invalid_constant(void);
void Cursor_map_i64_enum_underlying_i8(void);
void Cursor_map_i64_enum_underlying_i16(void);
void Cursor_map_i64_enum_underlying_i32(void);
void Cursor_map_key_bool_i32(void);
void Cursor_map_key_i8_i32(void);
void Cursor_map_key_i16_i32(void);
void Cursor_map_key_i32_i32(void);
void Cursor_map_key_u8_i32(void);
void Cursor_map_key_u16_i32(void);
void Cursor_map_key_u32_i32(void);
void Cursor_map_key_u64_i32(void);
void Cursor_map_key_entity_i32(void);
void Cursor_map_key_id_i32(void);
void Cursor_map_key_enum_i32(void);
void Cursor_map_key_bitmask_i32(void);
void Cursor_map_key_i64_i8(void);
void Cursor_map_key_i64_i16(void);
void Cursor_map_key_i64_i32(void);
void Cursor_map_key_i64_i64(void);
void Cursor_map_key_i64_string(void);
void Cursor_map_key_i64_entity(void);
void Cursor_map_key_i64_struct(void);
void Cursor_map_key_i64_nested_struct(void);
void Cursor_map_key_i64_array_i32(void);
void Cursor_map_key_i64_vector_i32(void);
void Cursor_map_key_i64_map_i32(void);
void Cursor_value_bool(void);
void Cursor_value_char(void);
void Cursor_value_u8(void);
void Cursor_value_u16(void);
void Cursor_value_u32(void);
void Cursor_value_u64(void);
void Cursor_value_i8(void);
void Cursor_value_i16(void);
void Cursor_value_i32(void);
void Cursor_value_i64(void);
void Cursor_value_f32(void);
void Cursor_value_f64(void);
void Cursor_value_string(void);
void Cursor_value_entity(void);
void Cursor_value_id(void);
void Cursor_value_default_bool(void);
void Cursor_value_default_char(void);
void Cursor_value_default_int(void);
void Cursor_value_default_uint(void);
void Cursor_value_default_float(void);
void Cursor_value_default_string(void);
void Cursor_value_default_entity(void);
void Cursor_value_default_id(void);
void Cursor_value_default_int_no_push(void);
void Cursor_value_enum(void);
void Cursor_value_bitmask(void);
void Cursor_value_struct(void);
void Cursor_value_array_i32(void);
void Cursor_value_vector_i32(void);
void Cursor_value_map_i64_i32(void);
void Cursor_value_assign_same_type(void);
void Cursor_value_assign_same_type_string(void);
void Cursor_value_assign_different_type(void);
void Cursor_value_assign_string_to_int(void);
void Cursor_value_assign_int_to_string(void);
void Cursor_value_assign_struct_to_int(void);
void Cursor_value_assign_int_to_struct(void);
void Cursor_value_assign_string_to_struct_w_string(void);
void Cursor_value_set_value(void);
void Cursor_value_set_value_overwrite(void);
void Cursor_value_set_value_w_value_value(void);
void Cursor_value_unwrap_to_i32(void);
void Cursor_struct_w_value(void);
void Cursor_struct_w_value_set_value(void);
void Cursor_value_get_type(void);
void Cursor_value_invalid_type_name(void);
void Cursor_value_w_value_type_name(void);
void Cursor_value_set_null(void);
void Cursor_value_set_not_alive_entity(void);
void Cursor_value_set_pair(void);
void Cursor_value_api_new(void);
void Cursor_value_api_init(void);
void Cursor_value_api_init_string(void);
void Cursor_value_api_set(void);
void Cursor_value_api_set_same_type(void);
void Cursor_value_api_set_different_type(void);
void Cursor_value_api_set_string_same_type(void);
void Cursor_value_api_copy(void);
void Cursor_value_api_copy_different_type(void);
void Cursor_value_api_copy_ctor(void);
void Cursor_value_api_move(void);
void Cursor_value_api_move_ctor(void);
void Cursor_value_component_lifecycle(void);
void Cursor_set_string_to_f32_value(void);
void Cursor_set_bitmask_long_token(void);
void Cursor_set_enum_bitmask_invalid_value(void);
void Cursor_push_exceeds_max_depth(void);
void Cursor_pop_after_failed_push(void);
void Cursor_vector_elem_out_of_range(void);
void Cursor_set_float_out_of_range_64bit(void);
void Cursor_set_string_enum_constant_w_string_value(void);
void Cursor_set_string_enum_constant_w_invalid_value_type(void);
void Cursor_opaque_set_int_to_char_out_of_signed_range(void);
void Cursor_opaque_set_uint_to_char_out_of_signed_range(void);
void Cursor_vector_elem_dtor_illegal(void);
void Cursor_vector_elem_ctor_illegal(void);
void Cursor_array_next_out_of_bounds_no_ptr(void);
void Cursor_set_negative_zero_to_bool(void);
void Cursor_get_negative_zero_as_bool(void);

// Testsuite 'DeserializeFromJson'
void DeserializeFromJson_restore_removes_trailing_tag_with_observer(void);
void DeserializeFromJson_string_w_unknown_escape_large(void);
void DeserializeFromJson_u64_max_roundtrip(void);
void DeserializeFromJson_f64_nan_roundtrip(void);
void DeserializeFromJson_struct_i32_long_number_literal(void);
void DeserializeFromJson_struct_bool(void);
void DeserializeFromJson_struct_byte(void);
void DeserializeFromJson_struct_char(void);
void DeserializeFromJson_struct_char_literal(void);
void DeserializeFromJson_struct_i8(void);
void DeserializeFromJson_struct_i16(void);
void DeserializeFromJson_struct_i32(void);
void DeserializeFromJson_struct_i64(void);
void DeserializeFromJson_struct_iptr(void);
void DeserializeFromJson_struct_u8(void);
void DeserializeFromJson_struct_u16(void);
void DeserializeFromJson_struct_u32(void);
void DeserializeFromJson_struct_u64(void);
void DeserializeFromJson_struct_uptr(void);
void DeserializeFromJson_struct_float(void);
void DeserializeFromJson_struct_float_scientific_notation(void);
void DeserializeFromJson_struct_double(void);
void DeserializeFromJson_struct_double_scientific_notation(void);
void DeserializeFromJson_struct_negative_int(void);
void DeserializeFromJson_struct_negative_float(void);
void DeserializeFromJson_struct_string(void);
void DeserializeFromJson_struct_string_w_unicode_escape(void);
void DeserializeFromJson_struct_string_w_unicode_escape_utf8(void);
void DeserializeFromJson_struct_string_w_unicode_escape_large(void);
void DeserializeFromJson_struct_entity(void);
void DeserializeFromJson_struct_id(void);
void DeserializeFromJson_struct_enum(void);
void DeserializeFromJson_struct_enum_underlying_i8(void);
void DeserializeFromJson_struct_bitmask(void);
void DeserializeFromJson_struct_i32_i32(void);
void DeserializeFromJson_struct_nested_i32(void);
void DeserializeFromJson_struct_nested_i32_i32(void);
void DeserializeFromJson_struct_2_nested_i32_i32(void);
void DeserializeFromJson_struct_i32_array_3(void);
void DeserializeFromJson_struct_struct_i32_array_3(void);
void DeserializeFromJson_struct_struct_i32_i32_array_3(void);
void DeserializeFromJson_struct_w_array_type_i32_i32(void);
void DeserializeFromJson_struct_w_2_array_type_i32_i32(void);
void DeserializeFromJson_struct_w_array_member_i32(void);
void DeserializeFromJson_struct_w_array_member_struct(void);
void DeserializeFromJson_struct_w_nested_member_i32(void);
void DeserializeFromJson_struct_w_2_nested_members_i32(void);
void DeserializeFromJson_struct_w_nested_members_struct(void);
void DeserializeFromJson_struct_w_2_nested_members_struct(void);
void DeserializeFromJson_ser_deser_entity_named(void);
void DeserializeFromJson_ser_deser_entity_named_child(void);
void DeserializeFromJson_ser_deser_entity_namespaced_component(void);
void DeserializeFromJson_deser_entity_1_component_1_member(void);
void DeserializeFromJson_deser_entity_1_component_1_member_w_spaces(void);
void DeserializeFromJson_deser_entity_1_component_2_members(void);
void DeserializeFromJson_deser_entity_2_components(void);
void DeserializeFromJson_deser_entity_2_components_missing_object_close(void);
void DeserializeFromJson_deser_entity_1_component_composite_member(void);
void DeserializeFromJson_deser_entity_1_component_nested_member(void);
void DeserializeFromJson_deser_entity_1_pair(void);
void DeserializeFromJson_deser_entity_pair_w_long_name(void);
void DeserializeFromJson_deser_entity_2_pairs(void);
void DeserializeFromJson_deser_entity_1_pair_2_targets(void);
void DeserializeFromJson_deser_entity_empty(void);
void DeserializeFromJson_deser_entity_w_path(void);
void DeserializeFromJson_deser_entity_w_path_and_ids(void);
void DeserializeFromJson_deser_entity_w_path_and_ids_and_values(void);
void DeserializeFromJson_deser_entity_w_ids(void);
void DeserializeFromJson_ser_deser_mini(void);
void DeserializeFromJson_ser_deser_init(void);
void DeserializeFromJson_ser_deser_mini_serialize_builtin(void);
void DeserializeFromJson_ser_deser_mini_serialize_modules(void);
void DeserializeFromJson_ser_deser_mini_serialize_builtin_modules(void);
void DeserializeFromJson_ser_deser_init_serialize_builtin(void);
void DeserializeFromJson_ser_deser_init_serialize_modules(void);
void DeserializeFromJson_ser_deser_init_serialize_builtin_modules(void);
void DeserializeFromJson_ser_deser_new_world(void);
void DeserializeFromJson_ser_deser_new_world_1_entity_w_tag(void);
void DeserializeFromJson_ser_deser_new_world_1_entity_w_component(void);
void DeserializeFromJson_ser_deser_new_world_1_entity_w_component_meta(void);
void DeserializeFromJson_ser_deser_new_world_1_named_entity_w_tag(void);
void DeserializeFromJson_ser_deser_new_world_1_named_entity_w_component(void);
void DeserializeFromJson_ser_deser_new_world_1_named_entity_w_component_meta(void);
void DeserializeFromJson_ser_deser_new_world_1_entity_w_tag_serialize_all(void);
void DeserializeFromJson_ser_deser_new_world_1_entity_w_component_serialize_all(void);
void DeserializeFromJson_ser_deser_new_world_1_entity_w_component_meta_serialize_all(void);
void DeserializeFromJson_ser_deser_new_world_1_named_entity_w_tag_serialize_all(void);
void DeserializeFromJson_ser_deser_new_world_1_named_entity_w_component_serialize_all(void);
void DeserializeFromJson_ser_deser_new_world_1_named_entity_w_component_meta_serialize_all(void);
void DeserializeFromJson_ser_deser_new_world_3_entities_w_component_meta(void);
void DeserializeFromJson_ser_deser_new_world_3_entities_w_2_components_meta(void);
void DeserializeFromJson_ser_deser_new_world_4_entities_2_tables_w_component_meta(void);
void DeserializeFromJson_ser_deser_new_world_component_w_anon_entity_member(void);
void DeserializeFromJson_ser_deser_new_world_component_w_named_entity_member(void);
void DeserializeFromJson_ser_deser_new_world_component_w_anon_and_named_entity_member(void);
void DeserializeFromJson_ser_deser_new_world_component_w_anon_entity_with_self(void);
void DeserializeFromJson_ser_deser_new_world_component_w_named_entity_with_self(void);
void DeserializeFromJson_ser_deser_new_world_2_entities_w_anon_parent(void);
void DeserializeFromJson_ser_deser_new_world_2_entities_w_named_parent(void);
void DeserializeFromJson_ser_deser_new_world_2_entities_w_anon_parent_w_cycle(void);
void DeserializeFromJson_ser_deser_new_world_2_entities_w_named_parent_w_cycle(void);
void DeserializeFromJson_ser_deser_new_world_w_prefab(void);
void DeserializeFromJson_ser_deser_new_world_w_disabled(void);
void DeserializeFromJson_ser_deser_world_w_anon_recycled(void);
void DeserializeFromJson_ser_deser_restore_1_entity_to_empty_table(void);
void DeserializeFromJson_ser_deser_restore_1_entity_to_non_empty_table(void);
void DeserializeFromJson_ser_deser_restore_1_anon_entity_to_empty_table(void);
void DeserializeFromJson_ser_deser_restore_1_anon_entity_to_non_empty_table(void);
void DeserializeFromJson_ser_deser_restore_1_deleted_entity_to_empty_table(void);
void DeserializeFromJson_ser_deser_restore_1_deleted_entity_to_non_empty_table(void);
void DeserializeFromJson_ser_deser_restore_1_deleted_anon_entity_to_empty_table(void);
void DeserializeFromJson_ser_deser_restore_1_deleted_anon_entity_to_non_empty_table(void);
void DeserializeFromJson_ser_deser_restore_1_deleted_w_ref(void);
void DeserializeFromJson_ser_deser_restore_1_deleted_anon_w_ref(void);
void DeserializeFromJson_ser_deser_restore_1_deleted_w_cycle_ref(void);
void DeserializeFromJson_ser_deser_restore_1_deleted_anon_w_cycle_ref(void);
void DeserializeFromJson_ser_deser_restore_1_deleted_w_recycled(void);
void DeserializeFromJson_ser_deser_restore_1_deleted_anon_w_recycled(void);
void DeserializeFromJson_ser_deser_on_set_3_entities(void);
void DeserializeFromJson_ser_deser_on_set_3_entities_2_restored(void);
void DeserializeFromJson_ser_deser_on_set_3_entities_1_restored(void);
void DeserializeFromJson_ser_deser_3_entities_after_remove_all(void);
void DeserializeFromJson_ser_deser_3_entities_after_delete_with(void);
void DeserializeFromJson_ser_deser_w_hooks(void);
void DeserializeFromJson_ser_deser_large_data(void);
void DeserializeFromJson_ser_deser_different_component_order(void);
void DeserializeFromJson_ser_deser_no_reflection_data(void);
void DeserializeFromJson_ser_deser_no_reflection_data_strict(void);
void DeserializeFromJson_ser_deser_value_for_tag(void);
void DeserializeFromJson_ser_deser_value_for_tag_strict(void);
void DeserializeFromJson_ser_deser_value_for_non_existing(void);
void DeserializeFromJson_ser_deser_value_for_non_existing_strict(void);
void DeserializeFromJson_ser_deser_cpp_typename(void);
void DeserializeFromJson_ser_deser_cpp_template(void);
void DeserializeFromJson_ser_deser_cpp_template_1_param(void);
void DeserializeFromJson_ser_deser_cpp_template_n_params(void);
void DeserializeFromJson_ser_deser_cpp_template_nested(void);
void DeserializeFromJson_ser_deser_cpp_template_n_params_nested(void);
void DeserializeFromJson_ser_deser_long_name(void);
void DeserializeFromJson_ser_deser_long_name_256_chars(void);
void DeserializeFromJson_ser_deser_w_alerts(void);
void DeserializeFromJson_ser_deser_w_alerts_w_progress(void);
void DeserializeFromJson_ser_deser_struct(void);
void DeserializeFromJson_ser_deser_struct_no_member_entities(void);
void DeserializeFromJson_ser_deser_anon_w_same_id_as_existing_named(void);
void DeserializeFromJson_ser_deser_named_to_different_table(void);
void DeserializeFromJson_ser_deser_named_child_to_different_table(void);
void DeserializeFromJson_ser_deser_with_child_tgt(void);
void DeserializeFromJson_ser_deser_with_child_tgt_no_child(void);
void DeserializeFromJson_ser_deser_prefab_instance_w_named_children(void);
void DeserializeFromJson_ser_deser_prefab_instance_w_named_children_parent_component(void);
void DeserializeFromJson_ser_deser_prefab_w_enum_constant_override(void);
void DeserializeFromJson_ser_deser_prefab_w_enum_constant_override_2(void);
void DeserializeFromJson_deser_invalid_entity_name(void);
void DeserializeFromJson_deser_unknown_component_w_spaces(void);
void DeserializeFromJson_deser_unknown_component_no_spaces(void);
void DeserializeFromJson_deser_unknown_component_w_spaces_strict(void);
void DeserializeFromJson_deser_unknown_component_no_spaces_strict(void);
void DeserializeFromJson_deser_unknown_member(void);
void DeserializeFromJson_deser_valid_after_unknown_member(void);
void DeserializeFromJson_deser_unknown_member_w_strict(void);
void DeserializeFromJson_deser_pretty_printed_identifier_pair(void);
void DeserializeFromJson_ser_deser_alias(void);
void DeserializeFromJson_ser_deser_dont_fragment_pair_w_component(void);
void DeserializeFromJson_ser_deser_dont_fragment_tag(void);
void DeserializeFromJson_ser_deser_dont_fragment_component(void);
void DeserializeFromJson_ser_deser_dont_fragment_pair_multi_target(void);
void DeserializeFromJson_ser_deser_dont_fragment_component_pair(void);
void DeserializeFromJson_ser_deser_dont_fragment_tag_removes_stale(void);
void DeserializeFromJson_map_i64_i32(void);
void DeserializeFromJson_map_i64_string(void);
void DeserializeFromJson_map_entity_i32(void);
void DeserializeFromJson_map_i64_struct(void);
void DeserializeFromJson_map_empty(void);
void DeserializeFromJson_map_into_populated(void);
void DeserializeFromJson_struct_w_map_i64_i32(void);
void DeserializeFromJson_map_bool_i32(void);
void DeserializeFromJson_map_char_i32(void);
void DeserializeFromJson_map_u64_i32(void);
void DeserializeFromJson_map_i32_i32_negative_key(void);
void DeserializeFromJson_map_i64_i32_negative_key(void);
void DeserializeFromJson_map_enum_i32(void);
void DeserializeFromJson_map_bitmask_i32(void);
void DeserializeFromJson_map_id_pair_i32(void);
void DeserializeFromJson_map_i64_enum_underlying_i8(void);
void DeserializeFromJson_map_i64_enum_underlying_i16(void);
void DeserializeFromJson_map_i64_enum_underlying_i32(void);
void DeserializeFromJson_value_bool(void);
void DeserializeFromJson_value_u16(void);
void DeserializeFromJson_value_i64(void);
void DeserializeFromJson_value_f64(void);
void DeserializeFromJson_value_string(void);
void DeserializeFromJson_value_entity(void);
void DeserializeFromJson_value_enum(void);
void DeserializeFromJson_value_bitmask(void);
void DeserializeFromJson_value_struct(void);
void DeserializeFromJson_value_array(void);
void DeserializeFromJson_value_vector(void);
void DeserializeFromJson_value_map(void);
void DeserializeFromJson_value_assign_same_type(void);
void DeserializeFromJson_value_assign_different_type(void);
void DeserializeFromJson_struct_w_value(void);
void DeserializeFromJson_value_unknown_type(void);
void DeserializeFromJson_value_unknown_type_strict(void);
void DeserializeFromJson_entity_unknown_component_truncated_nested_value(void);
void DeserializeFromJson_entity_pair_target_id_zero(void);
void DeserializeFromJson_entity_tag_id_zero(void);
void DeserializeFromJson_entity_parent_id_zero(void);
void DeserializeFromJson_entity_component_id_zero(void);
void DeserializeFromJson_entity_pair_rel_id_zero(void);
void DeserializeFromJson_entity_component_pair_id_zero(void);
void DeserializeFromJson_entity_large_pair_relationship_name(void);
void DeserializeFromJson_struct_unknown_member_nested_large_string(void);
void DeserializeFromJson_entity_tag_id_generation_only(void);
void DeserializeFromJson_entity_tag_id_w_flags(void);
void DeserializeFromJson_world_negative_entity_id(void);
void DeserializeFromJson_entity_parent_is_self(void);
void DeserializeFromJson_entity_childof_pair_is_self(void);
void DeserializeFromJson_entity_parent_is_child(void);
void DeserializeFromJson_entity_wildcard_parent(void);
void DeserializeFromJson_entity_wildcard_tag(void);
void DeserializeFromJson_entity_wildcard_pair_target(void);
void DeserializeFromJson_entity_wildcard_component(void);
void DeserializeFromJson_ser_deser_pretty_value(void);
void DeserializeFromJson_ser_deser_pretty_entity(void);
void DeserializeFromJson_ser_deser_pretty_world(void);
void DeserializeFromJson_large_string_w_unknown_escape_no_leak(void);
void DeserializeFromJson_large_string_unterminated_no_leak(void);
void DeserializeFromJson_large_string_to_int_no_leak(void);
void DeserializeFromJson_large_member_name_strict_no_leak(void);
void DeserializeFromJson_entity_large_name_w_unknown_escape_no_leak(void);
void DeserializeFromJson_entity_pair_key_w_value_target(void);
void DeserializeFromJson_entity_value_pair_component(void);
void DeserializeFromJson_entity_value_pair_tag(void);
void DeserializeFromJson_ser_deser_value_pair_component(void);
void DeserializeFromJson_entity_replace_components_of_component_in_use(void);
void DeserializeFromJson_entity_remove_components_from_builtin_entity(void);
void DeserializeFromJson_entity_skip_identifier_name_component(void);
void DeserializeFromJson_entity_tag_w_id_of_next_recycled_entity(void);
void DeserializeFromJson_entity_skip_component_wo_reflection(void);
void DeserializeFromJson_entity_tag_w_invalid_id_bits(void);
void DeserializeFromJson_entity_w_24_bit_version(void);
void DeserializeFromJson_struct_malformed_json(void);
void DeserializeFromJson_error_position_in_desc_expr(void);
void DeserializeFromJson_entity_pair_isa_self(void);
void DeserializeFromJson_entity_pair_isa_indirect_cycle(void);
void DeserializeFromJson_entity_component_isa_self(void);
void DeserializeFromJson_entity_rename_builtin(void);
void DeserializeFromJson_entity_remove_ordered_children_w_parent_children(void);
void DeserializeFromJson_world_map_type(void);
void DeserializeFromJson_world_from_json_struct_member_type_not_a_type(void);
void DeserializeFromJson_world_from_json_enum_in_use(void);
void DeserializeFromJson_entity_tag_path_many_empty_elems(void);
void DeserializeFromJson_world_from_json_component_change_layout_in_use(void);
void DeserializeFromJson_world_from_json_type_kind_wo_kind_component(void);
void DeserializeFromJson_entity_component_invalid_size_alignment(void);
void DeserializeFromJson_entity_pair_target_unparsable(void);
void DeserializeFromJson_entity_vector_type_kind_w_rejected_kind_component(void);
void DeserializeFromJson_world_from_json_ondelete_invalid_target_in_use(void);
void DeserializeFromJson_entity_struct_type_kind_w_rejected_kind_component(void);
void DeserializeFromJson_entity_vector_type_kind_w_unparsable_kind_component(void);
void DeserializeFromJson_entity_vector_type_kind_w_partially_parsed_kind_component(void);
void DeserializeFromJson_world_from_json_enum_on_tag_in_use(void);
void DeserializeFromJson_entity_struct_type_kind_w_member_wo_type(void);
void DeserializeFromJson_entity_enum_underlying_type_not_alive(void);
void DeserializeFromJson_world_from_json_restore_keeps_component_of_vector_element_type(void);
void DeserializeFromJson_world_from_json_struct_on_component_in_use(void);
void DeserializeFromJson_entity_struct_type_kind_w_nested_struct_w_member_of_own_type(void);
void DeserializeFromJson_entity_struct_member_type_not_alive(void);
void DeserializeFromJson_entity_opaque_as_type_not_alive(void);
void DeserializeFromJson_entity_component_w_on_replace_hook(void);
void DeserializeFromJson_entity_vector_type_kind_w_invalid_element_type(void);
void DeserializeFromJson_entity_parent_component_self(void);
void DeserializeFromJson_entity_parent_component_child(void);
void DeserializeFromJson_struct_w_shorter_vector(void);

// Testsuite 'SerializeToJson'
void SerializeToJson_struct_string_w_control_char(void);
void SerializeToJson_struct_char_w_control_char(void);
void SerializeToJson_struct_entity_w_control_char(void);
void SerializeToJson_struct_uptr_large(void);
void SerializeToJson_struct_i64_large(void);
void SerializeToJson_i64_min_roundtrip(void);
void SerializeToJson_enum_negative_constant(void);
void SerializeToJson_struct_bool(void);
void SerializeToJson_struct_byte(void);
void SerializeToJson_struct_char(void);
void SerializeToJson_struct_i8(void);
void SerializeToJson_struct_i16(void);
void SerializeToJson_struct_i32(void);
void SerializeToJson_struct_i64(void);
void SerializeToJson_struct_iptr(void);
void SerializeToJson_struct_u8(void);
void SerializeToJson_struct_u16(void);
void SerializeToJson_struct_u32(void);
void SerializeToJson_struct_u64(void);
void SerializeToJson_struct_uptr(void);
void SerializeToJson_struct_float(void);
void SerializeToJson_struct_double(void);
void SerializeToJson_struct_string(void);
void SerializeToJson_struct_entity(void);
void SerializeToJson_struct_entity_0(void);
void SerializeToJson_struct_entity_10k(void);
void SerializeToJson_struct_entity_after_float(void);
void SerializeToJson_struct_id(void);
void SerializeToJson_struct_float_nan(void);
void SerializeToJson_struct_float_inf(void);
void SerializeToJson_struct_double_nan(void);
void SerializeToJson_struct_double_inf(void);
void SerializeToJson_struct_double_large(void);
void SerializeToJson_struct_double_large_e(void);
void SerializeToJson_struct_float_shortest(void);
void SerializeToJson_struct_double_shortest(void);
void SerializeToJson_struct_float_roundtrip(void);
void SerializeToJson_struct_double_roundtrip(void);
void SerializeToJson_struct_enum(void);
void SerializeToJson_struct_bitmask(void);
void SerializeToJson_struct_i32_i32(void);
void SerializeToJson_struct_nested_i32(void);
void SerializeToJson_struct_nested_i32_i32(void);
void SerializeToJson_struct_2_nested_i32_i32(void);
void SerializeToJson_struct_i32_array_3(void);
void SerializeToJson_struct_struct_i32_array_3(void);
void SerializeToJson_struct_struct_i32_i32_array_3(void);
void SerializeToJson_struct_w_array_type_i32_i32(void);
void SerializeToJson_struct_w_2_array_type_i32_i32(void);
void SerializeToJson_struct_partial(void);
void SerializeToJson_array_i32_3(void);
void SerializeToJson_array_struct_i32_i32(void);
void SerializeToJson_array_array_i32_3(void);
void SerializeToJson_vector_i32_3(void);
void SerializeToJson_vector_struct_i32_i32(void);
void SerializeToJson_vector_array_i32_3(void);
void SerializeToJson_enum_underlying_i8(void);
void SerializeToJson_enum_underlying_i16(void);
void SerializeToJson_enum_underlying_i32(void);
void SerializeToJson_enum_underlying_i64(void);
void SerializeToJson_enum_underlying_iptr(void);
void SerializeToJson_enum_underlying_u8(void);
void SerializeToJson_enum_underlying_u16(void);
void SerializeToJson_enum_underlying_u32(void);
void SerializeToJson_enum_underlying_u64(void);
void SerializeToJson_enum_underlying_uptr(void);
void SerializeToJson_serialize_from_stage(void);
void SerializeToJson_map_i64_i32_1(void);
void SerializeToJson_map_i64_i32_3(void);
void SerializeToJson_map_i64_string(void);
void SerializeToJson_map_entity_i32(void);
void SerializeToJson_map_i64_struct(void);
void SerializeToJson_map_empty(void);
void SerializeToJson_map_uninitialized(void);
void SerializeToJson_struct_w_map_i64_i32(void);
void SerializeToJson_map_bool_i32(void);
void SerializeToJson_map_char_i32(void);
void SerializeToJson_map_u64_i32(void);
void SerializeToJson_map_i32_i32_negative_key(void);
void SerializeToJson_map_enum_i32(void);
void SerializeToJson_map_enum_i32_invalid_key(void);
void SerializeToJson_map_bitmask_i32(void);
void SerializeToJson_map_id_pair_i32(void);
void SerializeToJson_map_i64_enum_underlying_i8(void);
void SerializeToJson_map_i64_enum_underlying_i16(void);
void SerializeToJson_map_i64_enum_underlying_i32(void);
void SerializeToJson_value_bool(void);
void SerializeToJson_value_u16(void);
void SerializeToJson_value_i64(void);
void SerializeToJson_value_f64(void);
void SerializeToJson_value_string(void);
void SerializeToJson_value_entity(void);
void SerializeToJson_value_enum(void);
void SerializeToJson_value_struct(void);
void SerializeToJson_value_array(void);
void SerializeToJson_value_vector(void);
void SerializeToJson_value_map(void);
void SerializeToJson_struct_w_value(void);
void SerializeToJson_value_roundtrip(void);
void SerializeToJson_value_deleted_type(void);
void SerializeToJson_ecs_struct_1_member(void);
void SerializeToJson_ecs_struct_2_members(void);
void SerializeToJson_ecs_struct_3_members(void);
void SerializeToJson_pretty_struct(void);
void SerializeToJson_pretty_nested(void);
void SerializeToJson_pretty_empty_scopes(void);
void SerializeToJson_pretty_string_w_special_chars(void);
void SerializeToJson_pretty_already_pretty(void);
void SerializeToJson_pretty_scalar(void);
void SerializeToJson_pretty_null(void);
void SerializeToJson_value_build_info_null_lists(void);
void SerializeToJson_value_build_info_empty_lists(void);

// Testsuite 'SerializeEntityToJson'
void SerializeEntityToJson_serialize_more_than_256_components(void);
void SerializeEntityToJson_serialize_empty(void);
void SerializeEntityToJson_serialize_w_name(void);
void SerializeEntityToJson_serialize_w_name_1_tag(void);
void SerializeEntityToJson_serialize_w_name_2_tags(void);
void SerializeEntityToJson_serialize_w_name_1_pair(void);
void SerializeEntityToJson_serialize_w_base(void);
void SerializeEntityToJson_serialize_w_base_w_type_info(void);
void SerializeEntityToJson_serialize_w_base_dont_inherit_tag(void);
void SerializeEntityToJson_serialize_w_base_dont_inherit_component(void);
void SerializeEntityToJson_serialize_w_base_dont_inherit_pair(void);
void SerializeEntityToJson_serialize_w_2_base(void);
void SerializeEntityToJson_serialize_component_w_base(void);
void SerializeEntityToJson_serialize_component_w_base_no_reflection_data(void);
void SerializeEntityToJson_serialize_component_w_base_w_owned(void);
void SerializeEntityToJson_serialize_component_w_base_w_owned_no_reflection_data(void);
void SerializeEntityToJson_serialize_component_w_base_w_owned_override(void);
void SerializeEntityToJson_serialize_component_w_base_w_owned_no_reflection_data_override(void);
void SerializeEntityToJson_serialize_component_tag_pair_w_all_inherit_kinds(void);
void SerializeEntityToJson_serialize_component_tag_pair_w_manual_override(void);
void SerializeEntityToJson_serialize_w_nested_base(void);
void SerializeEntityToJson_serialize_w_1_component(void);
void SerializeEntityToJson_serialize_w_2_components(void);
void SerializeEntityToJson_serialize_w_primitive_component(void);
void SerializeEntityToJson_serialize_w_enum_component(void);
void SerializeEntityToJson_serialize_w_struct_and_enum_component(void);
void SerializeEntityToJson_serialize_w_invalid_enum_component(void);
void SerializeEntityToJson_serialize_w_type_info(void);
void SerializeEntityToJson_serialize_w_type_info_unit(void);
void SerializeEntityToJson_serialize_w_type_info_unit_quantity(void);
void SerializeEntityToJson_serialize_w_type_info_unit_over(void);
void SerializeEntityToJson_serialize_w_type_info_no_types(void);
void SerializeEntityToJson_serialize_w_type_info_no_components(void);
void SerializeEntityToJson_serialize_w_label(void);
void SerializeEntityToJson_serialize_w_label_no_name(void);
void SerializeEntityToJson_serialize_w_brief(void);
void SerializeEntityToJson_serialize_w_brief_no_brief(void);
void SerializeEntityToJson_serialize_w_link(void);
void SerializeEntityToJson_serialize_color(void);
void SerializeEntityToJson_serialize_w_doc_w_quotes(void);
void SerializeEntityToJson_serialize_from_core(void);
void SerializeEntityToJson_serialize_w_1_alert(void);
void SerializeEntityToJson_serialize_w_2_alerts(void);
void SerializeEntityToJson_serialize_w_child_alerts(void);
void SerializeEntityToJson_serialize_w_non_fragmenting_child_alerts(void);
void SerializeEntityToJson_serialize_w_severity_filter_alert(void);
void SerializeEntityToJson_serialize_w_alerts_not_imported(void);
void SerializeEntityToJson_serialize_w_alerts_no_message(void);
void SerializeEntityToJson_serialize_refs_childof(void);
void SerializeEntityToJson_serialize_refs_custom(void);
void SerializeEntityToJson_serialize_refs_wildcard(void);
void SerializeEntityToJson_serialize_matches_query(void);
void SerializeEntityToJson_serialize_no_matches(void);
void SerializeEntityToJson_serialize_id_recycled(void);
void SerializeEntityToJson_serialize_union_target(void);
void SerializeEntityToJson_serialize_union_target_recycled(void);
void SerializeEntityToJson_serialize_anonymous_w_builtin(void);
void SerializeEntityToJson_serialize_named_w_builtin(void);
void SerializeEntityToJson_serialize_named_child_w_builtin(void);
void SerializeEntityToJson_serialize_named_child_w_builtin_w_type_info(void);
void SerializeEntityToJson_serialize_from_stage(void);
void SerializeEntityToJson_serialize_sparse(void);
void SerializeEntityToJson_serialize_sparse_pair(void);
void SerializeEntityToJson_serialize_sparse_mixed(void);
void SerializeEntityToJson_serialize_sparse_inherited(void);
void SerializeEntityToJson_serialize_sparse_inherited_pair(void);
void SerializeEntityToJson_serialize_sparse_inherited_mixed(void);
void SerializeEntityToJson_serialize_sparse_w_type_info(void);
void SerializeEntityToJson_serialize_sparse_tag(void);
void SerializeEntityToJson_serialize_sparse_tag_simple(void);
void SerializeEntityToJson_serialize_sparse_pair_tag(void);
void SerializeEntityToJson_serialize_dont_fragment_tag_w_type_info(void);
void SerializeEntityToJson_serialize_dont_fragment_pair_tag_w_type_info(void);
void SerializeEntityToJson_serialize_dont_fragment_tag(void);
void SerializeEntityToJson_serialize_dont_fragment_pair(void);
void SerializeEntityToJson_serialize_dont_fragment_pair_multi_target(void);
void SerializeEntityToJson_serialize_dont_fragment_pair_multi_rel(void);
void SerializeEntityToJson_serialize_dont_fragment_component(void);
void SerializeEntityToJson_serialize_dont_fragment_component_pair(void);
void SerializeEntityToJson_serialize_dont_fragment_component_pair_multi_target(void);
void SerializeEntityToJson_serialize_dont_fragment_component_w_type_info(void);
void SerializeEntityToJson_serialize_auto_override_w_inherited(void);
void SerializeEntityToJson_serialize_auto_override(void);
void SerializeEntityToJson_serialize_auto_override_pair(void);
void SerializeEntityToJson_serialize_auto_override_fullpath(void);
void SerializeEntityToJson_serialize_auto_override_pair_fullpath(void);
void SerializeEntityToJson_serialize_toggle(void);
void SerializeEntityToJson_serialize_toggle_pair(void);
void SerializeEntityToJson_serialize_null_doc_name(void);
void SerializeEntityToJson_serialize_base_w_invalid_component(void);
void SerializeEntityToJson_serialize_w_blacklist(void);
void SerializeEntityToJson_serialize_w_allow_blacklist(void);
void SerializeEntityToJson_serialize_w_partial_blacklist(void);
void SerializeEntityToJson_serialize_value_pair(void);
void SerializeEntityToJson_serialize_value_pair_component(void);
void SerializeEntityToJson_serialize_parent_component(void);
void SerializeEntityToJson_serialize_w_quote_in_name(void);
void SerializeEntityToJson_serialize_w_backslash_in_name(void);
void SerializeEntityToJson_serialize_w_quote_in_parent_name(void);
void SerializeEntityToJson_serialize_w_quote_in_alert_message(void);
void SerializeEntityToJson_serialize_w_pretty(void);
void SerializeEntityToJson_serialize_w_pretty_type_info(void);
void SerializeEntityToJson_serialize_w_ctrl_chars_in_name(void);
void SerializeEntityToJson_serialize_w_ctrl_chars_in_parent_name(void);
void SerializeEntityToJson_serialize_w_ctrl_chars_in_tag_name(void);
void SerializeEntityToJson_serialize_w_ctrl_chars_in_doc(void);
void SerializeEntityToJson_serialize_w_quote_in_tag_and_base_name_short_paths(void);

// Testsuite 'SerializeIterToJson'
void SerializeIterToJson_table_different_dont_fragment_components(void);
void SerializeIterToJson_serialize_1_comps_empty(void);
void SerializeIterToJson_serialize_1_comps_2_ents_same_table(void);
void SerializeIterToJson_serialize_1_tag_2_ents_same_table(void);
void SerializeIterToJson_serialize_2_comps_2_ents_same_table(void);
void SerializeIterToJson_serialize_1_tag_1_comp_2_ents_same_table(void);
void SerializeIterToJson_serialize_1_tag_1_comp_4_ents_two_tables(void);
void SerializeIterToJson_serialize_2_comps_1_owned_2_ents(void);
void SerializeIterToJson_serialize_w_pair_wildcard(void);
void SerializeIterToJson_serialize_w_var(void);
void SerializeIterToJson_serialize_w_2_vars(void);
void SerializeIterToJson_serialize_type_info_1_tags(void);
void SerializeIterToJson_serialize_type_info_2_tags(void);
void SerializeIterToJson_serialize_type_info_1_component(void);
void SerializeIterToJson_serialize_type_info_2_components(void);
void SerializeIterToJson_serialize_type_info_1_struct(void);
void SerializeIterToJson_serialize_type_info_1_component_1_struct(void);
void SerializeIterToJson_serialize_type_info_1_component_1_pair_tag(void);
void SerializeIterToJson_serialize_type_info_2_structs(void);
void SerializeIterToJson_serialize_type_info_w_unit(void);
void SerializeIterToJson_serialize_type_info_w_unit_quantity(void);
void SerializeIterToJson_serialize_type_info_w_unit_over(void);
void SerializeIterToJson_serialize_type_info_w_unit_array(void);
void SerializeIterToJson_serialize_w_entity_label(void);
void SerializeIterToJson_serialize_w_entity_label_w_str(void);
void SerializeIterToJson_serialize_entity_label_w_newline(void);
void SerializeIterToJson_serialize_w_var_labels(void);
void SerializeIterToJson_serialize_w_var_component(void);
void SerializeIterToJson_serialize_w_optional_tag(void);
void SerializeIterToJson_serialize_w_optional_component(void);
void SerializeIterToJson_serialize_w_optional_reflected_component(void);
void SerializeIterToJson_serialize_w_inout_filter_tag(void);
void SerializeIterToJson_serialize_w_inout_filter_component(void);
void SerializeIterToJson_serialize_w_inout_filter_reflected_component(void);
void SerializeIterToJson_serialize_w_inout_out_tag(void);
void SerializeIterToJson_serialize_w_inout_out_component(void);
void SerializeIterToJson_serialize_w_inout_out_reflected_component(void);
void SerializeIterToJson_serialize_component_from_var(void);
void SerializeIterToJson_serialize_color(void);
void SerializeIterToJson_serialize_ids(void);
void SerializeIterToJson_serialize_ids_2_entities(void);
void SerializeIterToJson_serialize_anonymous(void);
void SerializeIterToJson_serialize_anonymous_ids(void);
void SerializeIterToJson_serialize_variable_anonymous_no_full_path(void);
void SerializeIterToJson_serialize_variable_anonymous(void);
void SerializeIterToJson_serialize_anonymous_tag(void);
void SerializeIterToJson_serialize_anonymous_component(void);
void SerializeIterToJson_serialize_anonymous_pair(void);
void SerializeIterToJson_serialize_invalid_value(void);
void SerializeIterToJson_serialize_recycled_pair_id(void);
void SerializeIterToJson_serialize_w_alert(void);
void SerializeIterToJson_serialize_no_this_alert_imported(void);
void SerializeIterToJson_serialize_paged_iterator(void);
void SerializeIterToJson_serialize_paged_iterator_w_optional_component(void);
void SerializeIterToJson_serialize_paged_iterator_w_optional_tag(void);
void SerializeIterToJson_serialize_paged_iterator_w_vars(void);
void SerializeIterToJson_serialize_w_offset(void);
void SerializeIterToJson_serialize_labels_w_offset(void);
void SerializeIterToJson_serialize_colors_w_offset(void);
void SerializeIterToJson_serialize_anonymous_entities_w_offset(void);
void SerializeIterToJson_serialize_table(void);
void SerializeIterToJson_serialize_table_w_type_info(void);
void SerializeIterToJson_serialize_table_w_id_labels(void);
void SerializeIterToJson_serialize_table_w_var_labels(void);
void SerializeIterToJson_serialize_world(void);
void SerializeIterToJson_serialize_vars_for_query(void);
void SerializeIterToJson_serialize_var_labels_for_query(void);
void SerializeIterToJson_serialize_null_doc_name(void);
void SerializeIterToJson_serialize_overwrite_null_doc_name(void);
void SerializeIterToJson_serialize_rule_w_optional(void);
void SerializeIterToJson_serialize_rule_w_optional_component(void);
void SerializeIterToJson_serialize_entity_w_flecs_core_parent(void);
void SerializeIterToJson_no_fields(void);
void SerializeIterToJson_no_fields_w_vars(void);
void SerializeIterToJson_serialize_from_stage(void);
void SerializeIterToJson_serialize_sparse(void);
void SerializeIterToJson_serialize_15_fields(void);
void SerializeIterToJson_serialize_16_fields(void);
void SerializeIterToJson_serialize_31_fields(void);
void SerializeIterToJson_serialize_32_fields(void);
void SerializeIterToJson_serialize_field_w_escaped_sep(void);
void SerializeIterToJson_serialize_children_w_parent_component(void);
void SerializeIterToJson_serialize_children_w_parent_component_parents_before_children(void);
void SerializeIterToJson_serialize_world_w_parent_component(void);
void SerializeIterToJson_serialize_children_w_tag_w_parent_component(void);
void SerializeIterToJson_serialize_children_w_tag_w_parent_component_table(void);
void SerializeIterToJson_serialize_childof_var_w_parent(void);
void SerializeIterToJson_serialize_childof_wildcard_w_parent(void);
void SerializeIterToJson_serialize_table_dont_fragment_no_leak(void);
void SerializeIterToJson_serialize_sparse_each(void);
void SerializeIterToJson_serialize_w_pretty(void);
void SerializeIterToJson_serialize_parent_error_no_leak(void);
void SerializeIterToJson_serialize_sparse_derived_component(void);
void SerializeIterToJson_serialize_sparse_derived_component_up(void);
void SerializeIterToJson_serialize_in_observer_after_observer_w_inout_none(void);
void SerializeIterToJson_serialize_in_observer_w_field_info_query_info(void);

// Testsuite 'SerializeIterToRowJson'
void SerializeIterToRowJson_serialize_this_w_1_tag(void);
void SerializeIterToRowJson_serialize_this_w_1_tag_w_parent(void);
void SerializeIterToRowJson_serialize_this_w_1_tag_no_name(void);
void SerializeIterToRowJson_serialize_this_w_2_tag(void);
void SerializeIterToRowJson_serialize_this_w_1_component(void);
void SerializeIterToRowJson_serialize_this_w_2_component(void);
void SerializeIterToRowJson_serialize_this_w_2_component_1_shared(void);
void SerializeIterToRowJson_serialize_this_w_1_pair(void);
void SerializeIterToRowJson_serialize_this_w_2_pair(void);
void SerializeIterToRowJson_serialize_this_w_1_pair_component(void);
void SerializeIterToRowJson_serialize_this_w_1_var(void);
void SerializeIterToRowJson_serialize_this_w_2_var(void);
void SerializeIterToRowJson_serialize_this_w_2_var_doc_name(void);
void SerializeIterToRowJson_serialize_this_w_1_tag_component_pair_var(void);
void SerializeIterToRowJson_serialize_this_w_2_tag_component_pair_var(void);
void SerializeIterToRowJson_serialize_var_w_1_tag(void);
void SerializeIterToRowJson_serialize_var_w_1_component(void);
void SerializeIterToRowJson_serialize_var_w_1_pair(void);
void SerializeIterToRowJson_serialize_var_w_1_var(void);
void SerializeIterToRowJson_serialize_var_w_2_component_1_shared(void);
void SerializeIterToRowJson_serialize_var_w_1_tag_component_pair_var(void);
void SerializeIterToRowJson_serialize_var_w_2_tag_component_pair_var(void);
void SerializeIterToRowJson_serialize_fixed_w_1_tag(void);
void SerializeIterToRowJson_serialize_fixed_w_1_component(void);
void SerializeIterToRowJson_serialize_fixed_w_1_pair(void);
void SerializeIterToRowJson_serialize_fixed_w_1_var(void);
void SerializeIterToRowJson_serialize_fixed_w_2_component_1_shared(void);
void SerializeIterToRowJson_serialize_fixed_w_1_tag_component_pair_var(void);
void SerializeIterToRowJson_serialize_fixed_w_2_tag_component_pair_var(void);
void SerializeIterToRowJson_serialize_not(void);
void SerializeIterToRowJson_serialize_not_pair_wildcard(void);
void SerializeIterToRowJson_serialize_not_pair_var(void);
void SerializeIterToRowJson_serialize_not_pair_var_constrained(void);
void SerializeIterToRowJson_serialize_optional(void);
void SerializeIterToRowJson_serialize_optional_pair_wildcard(void);
void SerializeIterToRowJson_serialize_optional_pair_var(void);
void SerializeIterToRowJson_serialize_optional_pair_var_constrained(void);
void SerializeIterToRowJson_serialize_or(void);
void SerializeIterToRowJson_serialize_scope(void);
void SerializeIterToRowJson_serialize_eq(void);
void SerializeIterToRowJson_serialize_neq(void);
void SerializeIterToRowJson_serialize_eq_m(void);
void SerializeIterToRowJson_serialize_table(void);
void SerializeIterToRowJson_serialize_table_w_eq(void);
void SerializeIterToRowJson_serialize_table_w_neq(void);
void SerializeIterToRowJson_serialize_table_w_2_pair_targets(void);
void SerializeIterToRowJson_serialize_table_w_2_pair_targets_2_rel(void);
void SerializeIterToRowJson_serialize_table_w_3_pair_targets(void);
void SerializeIterToRowJson_serialize_table_w_3_pair_targets_2_rel(void);
void SerializeIterToRowJson_serialize_everything(void);
void SerializeIterToRowJson_serialize_everything_table(void);
void SerializeIterToRowJson_serialize_w_type_info(void);
void SerializeIterToRowJson_serialize_w_field_info(void);
void SerializeIterToRowJson_serialize_w_field_info_pair_w_0_target(void);
void SerializeIterToRowJson_serialize_w_field_info_pair_w_not_tag(void);
void SerializeIterToRowJson_serialize_w_field_info_pair_w_not_pair(void);
void SerializeIterToRowJson_serialize_w_field_info_pair_w_not_component(void);
void SerializeIterToRowJson_serialize_w_field_info_w_or(void);
void SerializeIterToRowJson_serialize_w_field_info_w_none(void);
void SerializeIterToRowJson_serialize_recycled_id(void);
void SerializeIterToRowJson_serialize_entity_w_flecs_core_parent(void);

// Testsuite 'SerializeTypeInfoToJson'
void SerializeTypeInfoToJson_bool(void);
void SerializeTypeInfoToJson_byte(void);
void SerializeTypeInfoToJson_char(void);
void SerializeTypeInfoToJson_i8(void);
void SerializeTypeInfoToJson_i16(void);
void SerializeTypeInfoToJson_i32(void);
void SerializeTypeInfoToJson_i64(void);
void SerializeTypeInfoToJson_iptr(void);
void SerializeTypeInfoToJson_u8(void);
void SerializeTypeInfoToJson_u16(void);
void SerializeTypeInfoToJson_u32(void);
void SerializeTypeInfoToJson_u64(void);
void SerializeTypeInfoToJson_uptr(void);
void SerializeTypeInfoToJson_float(void);
void SerializeTypeInfoToJson_double(void);
void SerializeTypeInfoToJson_string(void);
void SerializeTypeInfoToJson_entity(void);
void SerializeTypeInfoToJson_id(void);
void SerializeTypeInfoToJson_enum(void);
void SerializeTypeInfoToJson_bitmask(void);
void SerializeTypeInfoToJson_struct(void);
void SerializeTypeInfoToJson_nested_struct(void);
void SerializeTypeInfoToJson_array_type(void);
void SerializeTypeInfoToJson_vector_type(void);
void SerializeTypeInfoToJson_struct_array_i32_2(void);
void SerializeTypeInfoToJson_struct_array_struct_2(void);
void SerializeTypeInfoToJson_struct_array_type(void);
void SerializeTypeInfoToJson_struct_vector_type(void);
void SerializeTypeInfoToJson_custom_primitive_type(void);
void SerializeTypeInfoToJson_custom_array_type(void);
void SerializeTypeInfoToJson_custom_vector_type(void);
void SerializeTypeInfoToJson_custom_struct_type(void);
void SerializeTypeInfoToJson_struct_w_value_range(void);
void SerializeTypeInfoToJson_struct_w_error_range(void);
void SerializeTypeInfoToJson_struct_w_warning_range(void);
void SerializeTypeInfoToJson_struct_w_error_and_warning_range(void);
void SerializeTypeInfoToJson_struct_nested(void);
void SerializeTypeInfoToJson_struct_nested_2_lvls(void);
void SerializeTypeInfoToJson_struct_nested_2_members(void);
void SerializeTypeInfoToJson_struct_nested_3_members(void);
void SerializeTypeInfoToJson_map_type(void);
void SerializeTypeInfoToJson_struct_map_type(void);
void SerializeTypeInfoToJson_map_enum_key_type(void);
void SerializeTypeInfoToJson_map_bitmask_key_type(void);
void SerializeTypeInfoToJson_struct_value(void);

// Testsuite 'SerializeQueryInfoToJson'
void SerializeQueryInfoToJson_1_tag(void);
void SerializeQueryInfoToJson_1_component(void);
void SerializeQueryInfoToJson_1_pair(void);
void SerializeQueryInfoToJson_1_pair_w_wildcard(void);
void SerializeQueryInfoToJson_1_pair_w_any(void);
void SerializeQueryInfoToJson_1_tag_fixed_src(void);
void SerializeQueryInfoToJson_1_tag_var_src(void);
void SerializeQueryInfoToJson_1_component_in(void);
void SerializeQueryInfoToJson_1_component_inout(void);
void SerializeQueryInfoToJson_1_component_out(void);
void SerializeQueryInfoToJson_1_component_none(void);
void SerializeQueryInfoToJson_1_tag_not(void);
void SerializeQueryInfoToJson_2_tags_or(void);
void SerializeQueryInfoToJson_1_tag_optional(void);
void SerializeQueryInfoToJson_1_tag_self(void);
void SerializeQueryInfoToJson_1_tag_self_dont_inherit(void);
void SerializeQueryInfoToJson_1_tag_up(void);
void SerializeQueryInfoToJson_1_tag_cascade(void);
void SerializeQueryInfoToJson_0_term(void);
void SerializeQueryInfoToJson_anonymous_tag(void);
void SerializeQueryInfoToJson_anonymous_pair(void);
void SerializeQueryInfoToJson_anonymous_component(void);
void SerializeQueryInfoToJson_anonymous_tag_recycled(void);
void SerializeQueryInfoToJson_anonymous_pair_recycled(void);
void SerializeQueryInfoToJson_anonymous_component_recycled(void);
void SerializeQueryInfoToJson_serialize_plan_trivial_query(void);
void SerializeQueryInfoToJson_serialize_plan_nontrivial_query(void);
void SerializeQueryInfoToJson_1_value_pair(void);

// Testsuite 'MetaUtils'
void MetaUtils_struct_w_2_i32(void);
void MetaUtils_struct_w_2_bool(void);
void MetaUtils_struct_w_2_char(void);
void MetaUtils_struct_w_2_string(void);
void MetaUtils_struct_w_2_f32(void);
void MetaUtils_struct_w_2_f64(void);
void MetaUtils_struct_w_3_enum(void);
void MetaUtils_struct_w_3_enum_multiline(void);
void MetaUtils_struct_w_3_enum_w_assignment(void);
void MetaUtils_struct_w_4_bitmask(void);
void MetaUtils_struct_w_3_entities(void);
void MetaUtils_struct_w_2_array_3_i32(void);
void MetaUtils_struct_w_nested(void);
void MetaUtils_struct_w_2_nested(void);
void MetaUtils_enum_nospace(void);
void MetaUtils_struct_nospace(void);
void MetaUtils_identifier_w_underscore(void);
void MetaUtils_struct_w_ptr(void);
void MetaUtils_private_members(void);
void MetaUtils_only_private_members(void);
void MetaUtils_enum_constant_w_name_prefix(void);
void MetaUtils_enum_constant_w_type_prefix(void);
void MetaUtils_enum_constant_w_name_type_prefix(void);
void MetaUtils_struct_has_member_entities(void);
void MetaUtils_fwd_decl(void);
void MetaUtils_struct_w_vec(void);
void MetaUtils_struct_w_map(void);
void MetaUtils_struct_w_value(void);
void MetaUtils_struct_w_non_numeric_array_size(void);
void MetaUtils_struct_w_overflow_array_size(void);
void MetaUtils_struct_w_array_size_error_no_leak(void);
void MetaUtils_struct_w_zero_array_size(void);
void MetaUtils_struct_w_numeric_array_size(void);
void MetaUtils_struct_w_32_members(void);
void MetaUtils_struct_w_64_members(void);

// Testsuite 'OpaqueTypes'
void OpaqueTypes_ser_i32_type_to_json(void);
void OpaqueTypes_ser_string_type_to_json(void);
void OpaqueTypes_ser_vec_i32_type_to_json(void);
void OpaqueTypes_ser_vec_string_type_to_json(void);
void OpaqueTypes_ser_struct_1_member(void);
void OpaqueTypes_ser_struct_2_members(void);
void OpaqueTypes_ser_struct_3_members(void);
void OpaqueTypes_deser_bool_from_json(void);
void OpaqueTypes_deser_char_from_json(void);
void OpaqueTypes_deser_int_from_json(void);
void OpaqueTypes_deser_large_int_from_json(void);
void OpaqueTypes_deser_uint_from_json(void);
void OpaqueTypes_deser_large_uint_from_json(void);
void OpaqueTypes_deser_int_as_string_to_float_from_json(void);
void OpaqueTypes_deser_float_from_json(void);
void OpaqueTypes_deser_string_from_json(void);
void OpaqueTypes_deser_entity_from_json(void);
void OpaqueTypes_deser_struct_from_json(void);
void OpaqueTypes_deser_struct_w_opaque_struct_from_json(void);
void OpaqueTypes_deser_struct_w_opaque_array_from_json(void);
void OpaqueTypes_deser_struct_w_opaque_vector_from_json(void);
void OpaqueTypes_deser_array_from_json(void);
void OpaqueTypes_deser_vector_from_json(void);
void OpaqueTypes_deser_0_vector_from_json(void);
void OpaqueTypes_deser_0_into_vector_from_json(void);
void OpaqueTypes_deser_string_vector_from_json(void);
void OpaqueTypes_deser_struct_vector_from_json(void);
void OpaqueTypes_ser_deser_world_w_ser_opaque(void);
void OpaqueTypes_ser_deser_entity(void);
void OpaqueTypes_ser_deser_0_entity(void);
void OpaqueTypes_const_string(void);
void OpaqueTypes_anonymous_opaque_as_type_parent(void);
void OpaqueTypes_named_opaque_as_type_parent(void);
void OpaqueTypes_parented_opaque_as_type_parent(void);
void OpaqueTypes_opaque_wo_serialize_or_reflection(void);
void OpaqueTypes_remove_opaque_unregisters_type(void);
void OpaqueTypes_remove_struct_used_as_opaque_type(void);
void OpaqueTypes_delete_struct_used_as_opaque_type(void);
void OpaqueTypes_push_struct_elem_without_ensure_element(void);
void OpaqueTypes_reset_opaque_as_type_to_invalid(void);
void OpaqueTypes_opaque_as_type_not_alive(void);

// Testsuite 'StructInheritance'
void StructInheritance_base_1_derived_1(void);
void StructInheritance_base_2_derived_1(void);
void StructInheritance_base_1_derived_2(void);
void StructInheritance_derived_no_members(void);
void StructInheritance_isa_after_empty_struct_init(void);
void StructInheritance_isa_after_empty_struct_init_add_member(void);
void StructInheritance_add_member_to_derived(void);
void StructInheritance_base_w_padding(void);
void StructInheritance_derived_alignment_larger_than_base(void);
void StructInheritance_chain(void);
void StructInheritance_chain_no_own_members(void);
void StructInheritance_two_derived_from_same_base(void);
void StructInheritance_duplicate_member_add_member(void);
void StructInheritance_duplicate_member_struct_init(void);
void StructInheritance_isa_after_members_error(void);
void StructInheritance_non_struct_base(void);
void StructInheritance_non_struct_base_no_members(void);
void StructInheritance_isa_non_struct_does_not_add_struct(void);
void StructInheritance_multiple_isa_one_struct(void);
void StructInheritance_get_member_inherited(void);
void StructInheritance_get_nth_member(void);
void StructInheritance_inherited_member_entities(void);
void StructInheritance_derived_member_entities(void);
void StructInheritance_derived_member_entities_duplicate(void);
void StructInheritance_ptr_to_expr(void);
void StructInheritance_ptr_from_expr(void);
void StructInheritance_ptr_from_expr_member_names(void);
void StructInheritance_cursor(void);
void StructInheritance_cursor_next(void);
void StructInheritance_entity_to_json(void);
void StructInheritance_entity_from_json(void);
void StructInheritance_type_info(void);
void StructInheritance_use_as_component(void);
void StructInheritance_base_string_member(void);
void StructInheritance_base_array_member(void);
void StructInheritance_base_unit_member(void);
void StructInheritance_base_member_ranges(void);
void StructInheritance_base_existing_c_type(void);
void StructInheritance_derived_existing_c_type(void);
void StructInheritance_derived_existing_c_type_w_padding(void);
void StructInheritance_nested_derived_as_member(void);
void StructInheritance_derived_from_stage(void);
void StructInheritance_deferred_isa(void);
void StructInheritance_serializer_ops(void);
void StructInheritance_derived_equals(void);
void StructInheritance_cursor_set_value_derived(void);
void StructInheritance_cursor_set_value_derived_member(void);
void StructInheritance_cursor_set_value_base_to_derived_fails(void);
void StructInheritance_cursor_set_value_unrelated_fails(void);
void StructInheritance_empty_base(void);
void StructInheritance_empty_base_empty_derived(void);
void StructInheritance_empty_base_add_member(void);
void StructInheritance_change_base_member(void);

// Testsuite 'Misc'
void Misc_primitive_from_stage(void);
void Misc_enum_from_stage(void);
void Misc_bitmask_from_stage(void);
void Misc_struct_from_stage(void);
void Misc_array_from_stage(void);
void Misc_vector_from_stage(void);
void Misc_opaque_from_stage(void);
void Misc_unit_from_stage(void);
void Misc_unit_prefix_from_stage(void);
void Misc_quantity_from_stage(void);
void Misc_primitive_from_defer(void);
void Misc_enum_from_defer(void);
void Misc_bitmask_from_defer(void);
void Misc_array_from_defer(void);
void Misc_vector_from_defer(void);
void Misc_struct_from_defer(void);
void Misc_opaque_from_defer(void);
void Misc_unit_from_defer(void);
void Misc_unit_prefix_from_defer(void);
void Misc_quantity_from_defer(void);
void Misc_primitive_from_readonly(void);
void Misc_enum_from_readonly(void);
void Misc_bitmask_from_readonly(void);
void Misc_array_from_readonly(void);
void Misc_vector_from_readonly(void);
void Misc_struct_from_readonly(void);
void Misc_opaque_from_readonly(void);
void Misc_unit_from_readonly(void);
void Misc_unit_prefix_from_readonly(void);
void Misc_quantity_from_readonly(void);
void Misc_primitive_from_suspend_defer(void);
void Misc_enum_from_suspend_defer(void);
void Misc_bitmask_from_suspend_defer(void);
void Misc_array_from_suspend_defer(void);
void Misc_vector_from_suspend_defer(void);
void Misc_struct_from_suspend_defer(void);
void Misc_opaque_from_suspend_defer(void);
void Misc_unit_from_suspend_defer(void);
void Misc_unit_prefix_from_suspend_defer(void);
void Misc_quantity_from_suspend_defer(void);

// Testsuite 'PrimitiveCompare'
void PrimitiveCompare_bool(void);
void PrimitiveCompare_char(void);
void PrimitiveCompare_byte(void);
void PrimitiveCompare_u8(void);
void PrimitiveCompare_u16(void);
void PrimitiveCompare_u32(void);
void PrimitiveCompare_u64(void);
void PrimitiveCompare_uptr(void);
void PrimitiveCompare_i8(void);
void PrimitiveCompare_i16(void);
void PrimitiveCompare_i32(void);
void PrimitiveCompare_i64(void);
void PrimitiveCompare_iptr(void);
void PrimitiveCompare_f32(void);
void PrimitiveCompare_f64(void);
void PrimitiveCompare_entity(void);
void PrimitiveCompare_id(void);
void PrimitiveCompare_string(void);
void PrimitiveCompare_const_string(void);
void PrimitiveCompare_string_null_neq_empty(void);
void PrimitiveCompare_const_string_null_neq_empty(void);

// Testsuite 'RttCompare'
void RttCompare_struct_with_array(void);
void RttCompare_struct_with_ints(void);
void RttCompare_struct_with_strings(void);
void RttCompare_struct_with_opaque(void);
void RttCompare_nested_struct_with_strings(void);
void RttCompare_struct_with_array_of_strings(void);
void RttCompare_struct_with_array_of_array_of_strings(void);
void RttCompare_struct_with_vector_of_ints(void);
void RttCompare_struct_with_vector_of_strings(void);
void RttCompare_nested_struct_with_vector_of_ints(void);
void RttCompare_nested_struct_with_vector_of_strings(void);
void RttCompare_array_of_ints(void);
void RttCompare_array_of_strings(void);
void RttCompare_array_of_struct_with_ints(void);
void RttCompare_array_of_struct_with_strings(void);
void RttCompare_array_of_struct_with_opaques(void);
void RttCompare_array_of_array_of_strings(void);
void RttCompare_array_of_array_of_struct_with_strings(void);
void RttCompare_array_of_vectors_of_ints(void);
void RttCompare_array_of_vectors_of_strings(void);
void RttCompare_array_of_opaque(void);
void RttCompare_vector_of_ints(void);
void RttCompare_vector_of_strings(void);
void RttCompare_vector_of_struct_with_ints(void);
void RttCompare_vector_of_struct_with_strings(void);
void RttCompare_vector_of_arrays_of_strings(void);
void RttCompare_vector_of_opaque(void);
void RttCompare_struct_with_vector_of_ints_different_length(void);
void RttCompare_map_of_ints(void);
void RttCompare_map_key_order_precedes_values(void);
void RttCompare_map_of_strings(void);
void RttCompare_map_of_struct_with_strings(void);
void RttCompare_struct_with_null_and_empty_string(void);

// Testsuite 'SetRttHooks'
void SetRttHooks_set_cmp_on_in_use_w_copy_illegal(void);
void SetRttHooks_set_hooks_again_keeps_cmp(void);
void SetRttHooks_set_cmp_then_equals_in_use(void);
void SetRttHooks_compare_struct_with_ints(void);
void SetRttHooks_equals_struct_with_ints(void);
void SetRttHooks_compare_generates_equals(void);
void SetRttHooks_equals_struct_with_strings(void);
void SetRttHooks_compare_nested_struct(void);
void SetRttHooks_equals_nested_struct(void);
void SetRttHooks_compare_array(void);
void SetRttHooks_compare_vector(void);
void SetRttHooks_compare_map(void);
void SetRttHooks_compare_opaque_without_hook_fails(void);
void SetRttHooks_compare_primitive_noop(void);
void SetRttHooks_compare_idempotent(void);
void SetRttHooks_value_compare(void);
void SetRttHooks_value_equals(void);
void SetRttHooks_value_different_types(void);
void SetRttHooks_compare_struct_in_use(void);
void SetRttHooks_equals_struct_in_use(void);
void SetRttHooks_compare_array_of_struct_in_use(void);
void SetRttHooks_equals_struct_w_inline_array_in_use(void);
void SetRttHooks_compare_runtime_enum(void);
void SetRttHooks_equals_runtime_enum(void);
void SetRttHooks_equals_runtime_enum_w_underlying_type(void);
void SetRttHooks_compare_runtime_bitmask(void);
void SetRttHooks_equals_runtime_bitmask(void);
void SetRttHooks_compare_struct_w_nested_struct_after_primitive(void);
void SetRttHooks_equals_struct_w_nested_struct_after_primitive(void);

// Testsuite 'ValueType'
void ValueType_init_unconstrained(void);
void ValueType_init_w_constraint(void);
void ValueType_init_w_tag_constraint(void);
void ValueType_init_w_value_constraint(void);
void ValueType_init_w_constrained_value_constraint(void);
void ValueType_builtin_accepts_any(void);
void ValueType_primitive_accepts_exact(void);
void ValueType_primitive_set_int(void);
void ValueType_primitive_set_float(void);
void ValueType_primitive_set_out_of_range(void);
void ValueType_primitive_set_string(void);
void ValueType_primitive_set_string_to_int(void);
void ValueType_primitive_set_entity(void);
void ValueType_primitive_set_type_entity(void);
void ValueType_primitive_member(void);
void ValueType_primitive_member_mismatch(void);
void ValueType_enum_accepts_exact(void);
void ValueType_enum_set_string(void);
void ValueType_enum_set_int(void);
void ValueType_bitmask_accepts_exact(void);
void ValueType_bitmask_set_string(void);
void ValueType_struct_accepts_exact(void);
void ValueType_struct_accepts_derived(void);
void ValueType_struct_accepts_derived_chain(void);
void ValueType_struct_rejects_base(void);
void ValueType_struct_rejects_unrelated(void);
void ValueType_struct_member_derived(void);
void ValueType_struct_member_unrelated(void);
void ValueType_struct_set_entity_type_only(void);
void ValueType_struct_set_entity_unrelated(void);
void ValueType_struct_set_entity_replaces_value(void);
void ValueType_struct_set_string_type_only(void);
void ValueType_struct_set_string_unresolved(void);
void ValueType_struct_set_int(void);
void ValueType_array_accepts_exact(void);
void ValueType_array_member(void);
void ValueType_array_set_value(void);
void ValueType_vector_accepts_exact(void);
void ValueType_vector_member(void);
void ValueType_map_accepts_exact(void);
void ValueType_map_member(void);
void ValueType_opaque_accepts_exact(void);
void ValueType_opaque_set_int(void);
void ValueType_set_value_derived(void);
void ValueType_set_value_unrelated(void);
void ValueType_set_value_convert_primitive(void);
void ValueType_set_value_from_value(void);
void ValueType_set_value_type_only(void);
void ValueType_set_value_type_only_to_entity(void);
void ValueType_set_null(void);
void ValueType_struct_w_value_member(void);
void ValueType_struct_w_value_member_unrelated(void);
void ValueType_vector_of_value(void);
void ValueType_unconstrained_set_entity_type_only(void);
void ValueType_unconstrained_set_entity_not_a_type(void);
void ValueType_unconstrained_set_string_type_only(void);
void ValueType_unconstrained_set_entity_zero(void);
void ValueType_type_only_api(void);
void ValueType_type_only_copy_overwrites_value(void);
void ValueType_type_only_compare(void);
void ValueType_component_lifecycle(void);
void ValueType_ser_json(void);
void ValueType_ser_json_type_only(void);
void ValueType_ser_json_empty(void);
void ValueType_ser_json_struct_member(void);
void ValueType_deser_json(void);
void ValueType_deser_json_type_only(void);
void ValueType_deser_json_empty(void);
void ValueType_deser_json_unrelated(void);
void ValueType_deser_json_primitive(void);
void ValueType_json_roundtrip(void);
void ValueType_type_info_json(void);
void ValueType_ptr_to_expr(void);
void ValueType_init_w_dead_constraint(void);
void ValueType_struct_set_value_string(void);
void ValueType_set_value_empty(void);
void ValueType_set_value_empty_to_entity(void);
void ValueType_struct_set_string_zero(void);
void ValueType_struct_set_string_lookup_action(void);
void ValueType_accepts_copy_illegal(void);
void ValueType_accepts_ctor_illegal(void);
void ValueType_accepts_dtor_illegal(void);
void ValueType_init_w_copy_illegal_constraint(void);
void ValueType_unconstrained_set_string_copy_illegal(void);
void ValueType_struct_w_value_member_copy_illegal(void);
void ValueType_struct_w_value_member_try_unresolved(void);
void ValueType_deser_json_member_copy_illegal(void);
void ValueType_deser_json_member_unresolved(void);
void ValueType_set_int_deleted_struct_constraint(void);
void ValueType_set_string_deleted_struct_constraint(void);
void ValueType_set_int_deleted_component_constraint(void);
void ValueType_set_value_deleted_struct_constraint(void);
void ValueType_member_deleted_struct_constraint(void);
void ValueType_accepts_deleted_struct_constraint(void);
void ValueType_reregister_deleted_component_after_value_new(void);

bake_test_case PrimitiveTypes_testcases[] = {
    {
        "bool",
        PrimitiveTypes_bool
    },
    {
        "byte",
        PrimitiveTypes_byte
    },
    {
        "char",
        PrimitiveTypes_char
    },
    {
        "i8",
        PrimitiveTypes_i8
    },
    {
        "i16",
        PrimitiveTypes_i16
    },
    {
        "i32",
        PrimitiveTypes_i32
    },
    {
        "i64",
        PrimitiveTypes_i64
    },
    {
        "iptr",
        PrimitiveTypes_iptr
    },
    {
        "u8",
        PrimitiveTypes_u8
    },
    {
        "u16",
        PrimitiveTypes_u16
    },
    {
        "u32",
        PrimitiveTypes_u32
    },
    {
        "u64",
        PrimitiveTypes_u64
    },
    {
        "uptr",
        PrimitiveTypes_uptr
    },
    {
        "float",
        PrimitiveTypes_float
    },
    {
        "double",
        PrimitiveTypes_double
    },
    {
        "string",
        PrimitiveTypes_string
    },
    {
        "entity",
        PrimitiveTypes_entity
    },
    {
        "id",
        PrimitiveTypes_id
    },
    {
        "builtin_bool",
        PrimitiveTypes_builtin_bool
    },
    {
        "builtin_byte",
        PrimitiveTypes_builtin_byte
    },
    {
        "builtin_char",
        PrimitiveTypes_builtin_char
    },
    {
        "builtin_i8",
        PrimitiveTypes_builtin_i8
    },
    {
        "builtin_i16",
        PrimitiveTypes_builtin_i16
    },
    {
        "builtin_i32",
        PrimitiveTypes_builtin_i32
    },
    {
        "builtin_i64",
        PrimitiveTypes_builtin_i64
    },
    {
        "builtin_iptr",
        PrimitiveTypes_builtin_iptr
    },
    {
        "builtin_u8",
        PrimitiveTypes_builtin_u8
    },
    {
        "builtin_u16",
        PrimitiveTypes_builtin_u16
    },
    {
        "builtin_u32",
        PrimitiveTypes_builtin_u32
    },
    {
        "builtin_u64",
        PrimitiveTypes_builtin_u64
    },
    {
        "builtin_uptr",
        PrimitiveTypes_builtin_uptr
    },
    {
        "builtin_float",
        PrimitiveTypes_builtin_float
    },
    {
        "builtin_double",
        PrimitiveTypes_builtin_double
    },
    {
        "builtin_string",
        PrimitiveTypes_builtin_string
    },
    {
        "builtin_entity",
        PrimitiveTypes_builtin_entity
    },
    {
        "builtin_id",
        PrimitiveTypes_builtin_id
    },
    {
        "struct_w_bool",
        PrimitiveTypes_struct_w_bool
    },
    {
        "struct_w_byte",
        PrimitiveTypes_struct_w_byte
    },
    {
        "struct_w_char",
        PrimitiveTypes_struct_w_char
    },
    {
        "struct_w_i8",
        PrimitiveTypes_struct_w_i8
    },
    {
        "struct_w_i16",
        PrimitiveTypes_struct_w_i16
    },
    {
        "struct_w_i32",
        PrimitiveTypes_struct_w_i32
    },
    {
        "struct_w_i64",
        PrimitiveTypes_struct_w_i64
    },
    {
        "struct_w_iptr",
        PrimitiveTypes_struct_w_iptr
    },
    {
        "struct_w_u8",
        PrimitiveTypes_struct_w_u8
    },
    {
        "struct_w_u16",
        PrimitiveTypes_struct_w_u16
    },
    {
        "struct_w_u32",
        PrimitiveTypes_struct_w_u32
    },
    {
        "struct_w_u64",
        PrimitiveTypes_struct_w_u64
    },
    {
        "struct_w_uptr",
        PrimitiveTypes_struct_w_uptr
    },
    {
        "struct_w_float",
        PrimitiveTypes_struct_w_float
    },
    {
        "struct_w_double",
        PrimitiveTypes_struct_w_double
    },
    {
        "struct_w_string",
        PrimitiveTypes_struct_w_string
    },
    {
        "struct_w_entity",
        PrimitiveTypes_struct_w_entity
    },
    {
        "struct_w_id",
        PrimitiveTypes_struct_w_id
    },
    {
        "primitive_init",
        PrimitiveTypes_primitive_init
    },
    {
        "primitive_w_short_notation",
        PrimitiveTypes_primitive_w_short_notation
    },
    {
        "bulk_init_different_kinds",
        PrimitiveTypes_bulk_init_different_kinds
    },
    {
        "redefine_existing_primitive_kind",
        PrimitiveTypes_redefine_existing_primitive_kind
    },
    {
        "remove_primitive_unregisters_type",
        PrimitiveTypes_remove_primitive_unregisters_type
    },
    {
        "remove_primitive_used_in_struct",
        PrimitiveTypes_remove_primitive_used_in_struct
    },
    {
        "redefine_same_in_use",
        PrimitiveTypes_redefine_same_in_use
    }
};

bake_test_case EnumTypes_testcases[] = {
    {
        "enum_1_constant",
        EnumTypes_enum_1_constant
    },
    {
        "enum_2_constants",
        EnumTypes_enum_2_constants
    },
    {
        "enum_3_constants",
        EnumTypes_enum_3_constants
    },
    {
        "enum_3_constants_manual_values",
        EnumTypes_enum_3_constants_manual_values
    },
    {
        "struct_w_enum",
        EnumTypes_struct_w_enum
    },
    {
        "zero_initialized",
        EnumTypes_zero_initialized
    },
    {
        "enum_relation",
        EnumTypes_enum_relation
    },
    {
        "enum_w_short_notation",
        EnumTypes_enum_w_short_notation
    },
    {
        "enum_modified_event",
        EnumTypes_enum_modified_event
    },
    {
        "enum_w_underlying_i8",
        EnumTypes_enum_w_underlying_i8
    },
    {
        "enum_w_underlying_i16",
        EnumTypes_enum_w_underlying_i16
    },
    {
        "enum_w_underlying_i32",
        EnumTypes_enum_w_underlying_i32
    },
    {
        "enum_w_underlying_i64",
        EnumTypes_enum_w_underlying_i64
    },
    {
        "enum_w_underlying_u8",
        EnumTypes_enum_w_underlying_u8
    },
    {
        "enum_w_underlying_u16",
        EnumTypes_enum_w_underlying_u16
    },
    {
        "enum_w_underlying_u32",
        EnumTypes_enum_w_underlying_u32
    },
    {
        "enum_w_underlying_u64",
        EnumTypes_enum_w_underlying_u64
    },
    {
        "set_enum",
        EnumTypes_set_enum
    },
    {
        "set_enum_w_underlying_type",
        EnumTypes_set_enum_w_underlying_type
    },
    {
        "constant_to_entity",
        EnumTypes_constant_to_entity
    },
    {
        "constant_to_entity_not_found",
        EnumTypes_constant_to_entity_not_found
    },
    {
        "constant_to_entity_not_a_type",
        EnumTypes_constant_to_entity_not_a_type
    },
    {
        "constant_to_entity_w_underlying_i8",
        EnumTypes_constant_to_entity_w_underlying_i8
    },
    {
        "constant_to_entity_w_underlying_i16",
        EnumTypes_constant_to_entity_w_underlying_i16
    },
    {
        "constant_to_entity_w_underlying_i32",
        EnumTypes_constant_to_entity_w_underlying_i32
    },
    {
        "constant_to_entity_w_underlying_i64",
        EnumTypes_constant_to_entity_w_underlying_i64
    },
    {
        "constant_to_entity_w_underlying_u8",
        EnumTypes_constant_to_entity_w_underlying_u8
    },
    {
        "constant_to_entity_w_underlying_u16",
        EnumTypes_constant_to_entity_w_underlying_u16
    },
    {
        "constant_to_entity_w_underlying_u32",
        EnumTypes_constant_to_entity_w_underlying_u32
    },
    {
        "constant_to_entity_w_underlying_u64",
        EnumTypes_constant_to_entity_w_underlying_u64
    },
    {
        "constant_to_entity_w_bitmask",
        EnumTypes_constant_to_entity_w_bitmask
    },
    {
        "unsigned_enum_duplicate_constant_value",
        EnumTypes_unsigned_enum_duplicate_constant_value
    },
    {
        "constant_out_of_range_for_underlying_type",
        EnumTypes_constant_out_of_range_for_underlying_type
    },
    {
        "serialize_invalid_negative_constant",
        EnumTypes_serialize_invalid_negative_constant
    },
    {
        "set_enum_w_non_integer_underlying_type",
        EnumTypes_set_enum_w_non_integer_underlying_type
    },
    {
        "set_value_from_uptr_enum",
        EnumTypes_set_value_from_uptr_enum
    },
    {
        "remove_constants_from_enum_used_in_struct",
        EnumTypes_remove_constants_from_enum_used_in_struct
    },
    {
        "remove_constants_unregisters_enum",
        EnumTypes_remove_constants_unregisters_enum
    },
    {
        "remove_constants_from_enum_after_struct_deleted",
        EnumTypes_remove_constants_from_enum_after_struct_deleted
    },
    {
        "delete_enum_used_in_struct",
        EnumTypes_delete_enum_used_in_struct
    },
    {
        "delete_scope_w_enum_used_in_struct",
        EnumTypes_delete_scope_w_enum_used_in_struct
    },
    {
        "redefine_same_in_use",
        EnumTypes_redefine_same_in_use
    },
    {
        "unsigned_value_w_signed_type_keeps_scope",
        EnumTypes_unsigned_value_w_signed_type_keeps_scope
    },
    {
        "signed_value_w_unsigned_type_keeps_scope",
        EnumTypes_signed_value_w_unsigned_type_keeps_scope
    },
    {
        "delete_constant",
        EnumTypes_delete_constant
    }
};

bake_test_case BitmaskTypes_testcases[] = {
    {
        "bitmask_1_constant",
        BitmaskTypes_bitmask_1_constant
    },
    {
        "update_constant",
        BitmaskTypes_update_constant
    },
    {
        "bitmask_2_constants",
        BitmaskTypes_bitmask_2_constants
    },
    {
        "bitmask_3_constants",
        BitmaskTypes_bitmask_3_constants
    },
    {
        "bitmask_4_constants",
        BitmaskTypes_bitmask_4_constants
    },
    {
        "bitmask_4_constants_manual_values",
        BitmaskTypes_bitmask_4_constants_manual_values
    },
    {
        "struct_w_bitmask",
        BitmaskTypes_struct_w_bitmask
    },
    {
        "bitmask_w_short_notation",
        BitmaskTypes_bitmask_w_short_notation
    },
    {
        "remove_constants_unregisters_bitmask",
        BitmaskTypes_remove_constants_unregisters_bitmask
    },
    {
        "remove_constants_from_bitmask_used_in_struct",
        BitmaskTypes_remove_constants_from_bitmask_used_in_struct
    }
};

bake_test_case RuntimeTypes_testcases[] = {
    {
        "trivial_struct",
        RuntimeTypes_trivial_struct
    },
    {
        "ctor",
        RuntimeTypes_ctor
    },
    {
        "ctor_illegal",
        RuntimeTypes_ctor_illegal
    },
    {
        "dtor",
        RuntimeTypes_dtor
    },
    {
        "dtor_illegal",
        RuntimeTypes_dtor_illegal
    },
    {
        "move",
        RuntimeTypes_move
    },
    {
        "move_illegal",
        RuntimeTypes_move_illegal
    },
    {
        "copy",
        RuntimeTypes_copy
    },
    {
        "copy_illegal",
        RuntimeTypes_copy_illegal
    },
    {
        "cmp_illegal",
        RuntimeTypes_cmp_illegal
    },
    {
        "equals_illegal",
        RuntimeTypes_equals_illegal
    },
    {
        "trivial_array",
        RuntimeTypes_trivial_array
    },
    {
        "array_ctor",
        RuntimeTypes_array_ctor
    },
    {
        "array_ctor_illegal",
        RuntimeTypes_array_ctor_illegal
    },
    {
        "array_dtor",
        RuntimeTypes_array_dtor
    },
    {
        "array_dtor_illegal",
        RuntimeTypes_array_dtor_illegal
    },
    {
        "array_move",
        RuntimeTypes_array_move
    },
    {
        "array_move_illegal",
        RuntimeTypes_array_move_illegal
    },
    {
        "array_copy",
        RuntimeTypes_array_copy
    },
    {
        "array_copy_illegal",
        RuntimeTypes_array_copy_illegal
    },
    {
        "array_cmp_illegal",
        RuntimeTypes_array_cmp_illegal
    },
    {
        "vector_lifecycle",
        RuntimeTypes_vector_lifecycle
    },
    {
        "vector_lifecycle_trivial_type",
        RuntimeTypes_vector_lifecycle_trivial_type
    },
    {
        "vector_cmp_illegal",
        RuntimeTypes_vector_cmp_illegal
    },
    {
        "opaque",
        RuntimeTypes_opaque
    },
    {
        "struct_with_ints",
        RuntimeTypes_struct_with_ints
    },
    {
        "struct_with_strings",
        RuntimeTypes_struct_with_strings
    },
    {
        "struct_with_opaque",
        RuntimeTypes_struct_with_opaque
    },
    {
        "nested_struct_with_strings",
        RuntimeTypes_nested_struct_with_strings
    },
    {
        "struct_with_array_of_strings",
        RuntimeTypes_struct_with_array_of_strings
    },
    {
        "struct_with_array_of_array_of_strings",
        RuntimeTypes_struct_with_array_of_array_of_strings
    },
    {
        "struct_with_vector_of_ints",
        RuntimeTypes_struct_with_vector_of_ints
    },
    {
        "struct_with_vector_of_strings",
        RuntimeTypes_struct_with_vector_of_strings
    },
    {
        "nested_struct_with_vector_of_ints",
        RuntimeTypes_nested_struct_with_vector_of_ints
    },
    {
        "nested_struct_with_vector_of_strings",
        RuntimeTypes_nested_struct_with_vector_of_strings
    },
    {
        "array_of_ints",
        RuntimeTypes_array_of_ints
    },
    {
        "array_of_strings",
        RuntimeTypes_array_of_strings
    },
    {
        "array_of_struct_with_ints",
        RuntimeTypes_array_of_struct_with_ints
    },
    {
        "array_of_struct_with_strings",
        RuntimeTypes_array_of_struct_with_strings
    },
    {
        "array_of_struct_with_opaques",
        RuntimeTypes_array_of_struct_with_opaques
    },
    {
        "array_of_array_of_strings",
        RuntimeTypes_array_of_array_of_strings
    },
    {
        "array_of_array_of_struct_with_strings",
        RuntimeTypes_array_of_array_of_struct_with_strings
    },
    {
        "array_of_vectors_of_ints",
        RuntimeTypes_array_of_vectors_of_ints
    },
    {
        "array_of_vectors_of_strings",
        RuntimeTypes_array_of_vectors_of_strings
    },
    {
        "array_of_opaque",
        RuntimeTypes_array_of_opaque
    },
    {
        "vector_of_ints",
        RuntimeTypes_vector_of_ints
    },
    {
        "vector_of_strings",
        RuntimeTypes_vector_of_strings
    },
    {
        "vector_of_struct_with_ints",
        RuntimeTypes_vector_of_struct_with_ints
    },
    {
        "vector_of_struct_with_strings",
        RuntimeTypes_vector_of_struct_with_strings
    },
    {
        "vector_of_arrays_of_strings",
        RuntimeTypes_vector_of_arrays_of_strings
    },
    {
        "vector_of_opaque",
        RuntimeTypes_vector_of_opaque
    },
    {
        "map_lifecycle",
        RuntimeTypes_map_lifecycle
    },
    {
        "map_lifecycle_trivial_type",
        RuntimeTypes_map_lifecycle_trivial_type
    },
    {
        "map_lifecycle_alloc_values",
        RuntimeTypes_map_lifecycle_alloc_values
    },
    {
        "map_cmp_illegal",
        RuntimeTypes_map_cmp_illegal
    },
    {
        "existing_struct_w_vector_member_no_hooks",
        RuntimeTypes_existing_struct_w_vector_member_no_hooks
    },
    {
        "existing_struct_w_vector_member_shallow_copy",
        RuntimeTypes_existing_struct_w_vector_member_shallow_copy
    },
    {
        "existing_struct_w_vector_member_not_freed",
        RuntimeTypes_existing_struct_w_vector_member_not_freed
    },
    {
        "redefine_vector_element_type",
        RuntimeTypes_redefine_vector_element_type
    },
    {
        "redefine_vector_element_type_to_cmp_illegal",
        RuntimeTypes_redefine_vector_element_type_to_cmp_illegal
    },
    {
        "redefine_map_element_type",
        RuntimeTypes_redefine_map_element_type
    },
    {
        "redefine_struct_member_type_to_cmp_illegal",
        RuntimeTypes_redefine_struct_member_type_to_cmp_illegal
    },
    {
        "set_type_on_component_in_use",
        RuntimeTypes_set_type_on_component_in_use
    },
    {
        "set_type_on_component_in_use_has_ctor",
        RuntimeTypes_set_type_on_component_in_use_has_ctor
    }
};

bake_test_case StructTypes_testcases[] = {
    {
        "i32",
        StructTypes_i32
    },
    {
        "i32_i32",
        StructTypes_i32_i32
    },
    {
        "i32_i32_i32",
        StructTypes_i32_i32_i32
    },
    {
        "bool_i32",
        StructTypes_bool_i32
    },
    {
        "bool_bool_i32",
        StructTypes_bool_bool_i32
    },
    {
        "bool_i32_bool_i32",
        StructTypes_bool_i32_bool_i32
    },
    {
        "i32_bool",
        StructTypes_i32_bool
    },
    {
        "i32_bool_bool",
        StructTypes_i32_bool_bool
    },
    {
        "i32_bool_bool_bool",
        StructTypes_i32_bool_bool_bool
    },
    {
        "i32_i64",
        StructTypes_i32_i64
    },
    {
        "i32_i64_i32",
        StructTypes_i32_i64_i32
    },
    {
        "incomplete_member",
        StructTypes_incomplete_member
    },
    {
        "partial_type",
        StructTypes_partial_type
    },
    {
        "partial_type_custom_offset",
        StructTypes_partial_type_custom_offset
    },
    {
        "member_size_initialized_on_layout_error",
        StructTypes_member_size_initialized_on_layout_error
    },
    {
        "remove_member_component_from_member_entity",
        StructTypes_remove_member_component_from_member_entity
    },
    {
        "add_member_after_member_entity_deleted",
        StructTypes_add_member_after_member_entity_deleted
    },
    {
        "struct_w_short_notation",
        StructTypes_struct_w_short_notation
    },
    {
        "value_range",
        StructTypes_value_range
    },
    {
        "error_range",
        StructTypes_error_range
    },
    {
        "warning_range",
        StructTypes_warning_range
    },
    {
        "value_range_no_member_entities",
        StructTypes_value_range_no_member_entities
    },
    {
        "error_range_no_member_entities",
        StructTypes_error_range_no_member_entities
    },
    {
        "warning_range_no_member_entities",
        StructTypes_warning_range_no_member_entities
    },
    {
        "error_and_warning_range",
        StructTypes_error_and_warning_range
    },
    {
        "error_range_invalid_type",
        StructTypes_error_range_invalid_type
    },
    {
        "warning_range_invalid_type",
        StructTypes_warning_range_invalid_type
    },
    {
        "invalid_value_range",
        StructTypes_invalid_value_range
    },
    {
        "invalid_error_range",
        StructTypes_invalid_error_range
    },
    {
        "invalid_warning_range",
        StructTypes_invalid_warning_range
    },
    {
        "overlapping_error_warning_range",
        StructTypes_overlapping_error_warning_range
    },
    {
        "overlapping_value_error_range",
        StructTypes_overlapping_value_error_range
    },
    {
        "overlapping_value_warning_range",
        StructTypes_overlapping_value_warning_range
    },
    {
        "struct_w_16_alignment",
        StructTypes_struct_w_16_alignment
    },
    {
        "struct_w_use_offset",
        StructTypes_struct_w_use_offset
    },
    {
        "struct_w_use_offset_w_member_entities",
        StructTypes_struct_w_use_offset_w_member_entities
    },
    {
        "struct_w_use_offset_zero_w_member_entities",
        StructTypes_struct_w_use_offset_zero_w_member_entities
    },
    {
        "direct_cycle",
        StructTypes_direct_cycle
    },
    {
        "indirect_cycle",
        StructTypes_indirect_cycle
    },
    {
        "use_before_registering_reflection",
        StructTypes_use_before_registering_reflection
    },
    {
        "use_before_registering_reflection_w_hooks",
        StructTypes_use_before_registering_reflection_w_hooks
    },
    {
        "redefine_same_members_in_use",
        StructTypes_redefine_same_members_in_use
    },
    {
        "redefine_member_after_nested_type_changed",
        StructTypes_redefine_member_after_nested_type_changed
    },
    {
        "struct_wo_members",
        StructTypes_struct_wo_members
    },
    {
        "struct_wo_members_add_member",
        StructTypes_struct_wo_members_add_member
    },
    {
        "struct_w_explicit_offsets_out_of_order",
        StructTypes_struct_w_explicit_offsets_out_of_order
    },
    {
        "struct_w_negative_member_count",
        StructTypes_struct_w_negative_member_count
    },
    {
        "struct_w_negative_member_offset",
        StructTypes_struct_w_negative_member_offset
    },
    {
        "struct_w_out_of_bounds_offset_written_directly",
        StructTypes_struct_w_out_of_bounds_offset_written_directly
    },
    {
        "retype_existing_struct_member",
        StructTypes_retype_existing_struct_member
    },
    {
        "remove_struct_unregisters_type",
        StructTypes_remove_struct_unregisters_type
    },
    {
        "remove_type_unregisters_struct",
        StructTypes_remove_type_unregisters_struct
    },
    {
        "remove_struct_used_in_struct",
        StructTypes_remove_struct_used_in_struct
    },
    {
        "remove_type_from_struct_used_in_struct",
        StructTypes_remove_type_from_struct_used_in_struct
    },
    {
        "remove_struct_type_to_script",
        StructTypes_remove_struct_type_to_script
    },
    {
        "struct_member_type_not_a_type",
        StructTypes_struct_member_type_not_a_type
    },
    {
        "struct_member_type_not_alive",
        StructTypes_struct_member_type_not_alive
    },
    {
        "set_struct_w_member_of_own_type",
        StructTypes_set_struct_w_member_of_own_type
    },
    {
        "set_struct_w_nested_struct_w_member_of_own_type",
        StructTypes_set_struct_w_nested_struct_w_member_of_own_type
    },
    {
        "set_struct_w_member_of_own_type_deferred",
        StructTypes_set_struct_w_member_of_own_type_deferred
    },
    {
        "set_member_w_type_of_parent",
        StructTypes_set_member_w_type_of_parent
    },
    {
        "set_member_w_type_that_contains_parent",
        StructTypes_set_member_w_type_that_contains_parent
    },
    {
        "set_member_w_type_of_parent_deferred",
        StructTypes_set_member_w_type_of_parent_deferred
    },
    {
        "set_member_ranges_w_type_of_parent_deferred",
        StructTypes_set_member_ranges_w_type_of_parent_deferred
    },
    {
        "remove_member_updates_layout",
        StructTypes_remove_member_updates_layout
    },
    {
        "change_struct_used_in_struct",
        StructTypes_change_struct_used_in_struct
    }
};

bake_test_case NestedStructTypes_testcases[] = {
    {
        "1_bool",
        NestedStructTypes_1_bool
    },
    {
        "1_int32",
        NestedStructTypes_1_int32
    },
    {
        "1_bool_w_bool_member",
        NestedStructTypes_1_bool_w_bool_member
    },
    {
        "1_bool_w_int32_member",
        NestedStructTypes_1_bool_w_int32_member
    },
    {
        "1_int32_w_bool_member",
        NestedStructTypes_1_int32_w_bool_member
    },
    {
        "1_int32_w_int32_member",
        NestedStructTypes_1_int32_w_int32_member
    },
    {
        "1_bool_2_same",
        NestedStructTypes_1_bool_2_same
    },
    {
        "1_bool_2_bool",
        NestedStructTypes_1_bool_2_bool
    },
    {
        "1_bool_2_i32",
        NestedStructTypes_1_bool_2_i32
    },
    {
        "1_i32_2_bool",
        NestedStructTypes_1_i32_2_bool
    },
    {
        "1_bool_2_bool_bool",
        NestedStructTypes_1_bool_2_bool_bool
    },
    {
        "1_bool_bool_2_bool",
        NestedStructTypes_1_bool_bool_2_bool
    },
    {
        "1_bool_bool_2_same",
        NestedStructTypes_1_bool_bool_2_same
    },
    {
        "1_bool_bool_2_bool_bool",
        NestedStructTypes_1_bool_bool_2_bool_bool
    },
    {
        "1_i32_2_same",
        NestedStructTypes_1_i32_2_same
    },
    {
        "1_i32_2_i32",
        NestedStructTypes_1_i32_2_i32
    },
    {
        "1_i32_2_i32_i32",
        NestedStructTypes_1_i32_2_i32_i32
    },
    {
        "1_i32_i32_2_i32",
        NestedStructTypes_1_i32_i32_2_i32
    },
    {
        "1_i32_i32_2_same",
        NestedStructTypes_1_i32_i32_2_same
    },
    {
        "1_i32_i32_2_i32_i32",
        NestedStructTypes_1_i32_i32_2_i32_i32
    },
    {
        "2_lvls_bool",
        NestedStructTypes_2_lvls_bool
    },
    {
        "2_lvls_bool_bool",
        NestedStructTypes_2_lvls_bool_bool
    }
};

bake_test_case ArrayTypes_testcases[] = {
    {
        "array_bool_1",
        ArrayTypes_array_bool_1
    },
    {
        "array_bool_2",
        ArrayTypes_array_bool_2
    },
    {
        "array_bool_3",
        ArrayTypes_array_bool_3
    },
    {
        "array_bool_1_before_i32_member",
        ArrayTypes_array_bool_1_before_i32_member
    },
    {
        "array_bool_2_before_i32_member",
        ArrayTypes_array_bool_2_before_i32_member
    },
    {
        "array_bool_3_before_i32_member",
        ArrayTypes_array_bool_3_before_i32_member
    },
    {
        "array_i32_3",
        ArrayTypes_array_i32_3
    },
    {
        "array_i32_3_before_i32_member",
        ArrayTypes_array_i32_3_before_i32_member
    },
    {
        "array_struct_bool_3",
        ArrayTypes_array_struct_bool_3
    },
    {
        "array_struct_bool_3_before_i32_member",
        ArrayTypes_array_struct_bool_3_before_i32_member
    },
    {
        "array_struct_array_bool_3",
        ArrayTypes_array_struct_array_bool_3
    },
    {
        "2_arrays_1_bool_1_i32",
        ArrayTypes_2_arrays_1_bool_1_i32
    },
    {
        "2_arrays_1_i32_1_bool",
        ArrayTypes_2_arrays_1_i32_1_bool
    },
    {
        "2_arrays_1_i32_1_bool",
        ArrayTypes_2_arrays_1_i32_1_bool
    },
    {
        "8_arrays_bool_w_padded_member",
        ArrayTypes_8_arrays_bool_w_padded_member
    },
    {
        "standaline_array_bool_1",
        ArrayTypes_standaline_array_bool_1
    },
    {
        "standaline_array_bool_2",
        ArrayTypes_standaline_array_bool_2
    },
    {
        "standaline_array_bool_3",
        ArrayTypes_standaline_array_bool_3
    },
    {
        "array_of_standaline_array_bool_1",
        ArrayTypes_array_of_standaline_array_bool_1
    },
    {
        "array_of_standaline_array_bool_2",
        ArrayTypes_array_of_standaline_array_bool_2
    },
    {
        "array_of_standaline_array_bool_3",
        ArrayTypes_array_of_standaline_array_bool_3
    },
    {
        "array_w_short_notation",
        ArrayTypes_array_w_short_notation
    },
    {
        "direct_cycle",
        ArrayTypes_direct_cycle
    },
    {
        "indirect_cycle",
        ArrayTypes_indirect_cycle
    },
    {
        "array_count_overflow",
        ArrayTypes_array_count_overflow
    },
    {
        "array_negative_count",
        ArrayTypes_array_negative_count
    },
    {
        "array_of_type_wo_reflection",
        ArrayTypes_array_of_type_wo_reflection
    },
    {
        "remove_array_unregisters_type",
        ArrayTypes_remove_array_unregisters_type
    },
    {
        "remove_struct_used_in_array",
        ArrayTypes_remove_struct_used_in_array
    },
    {
        "remove_array_used_in_struct",
        ArrayTypes_remove_array_used_in_struct
    },
    {
        "redefine_same_in_use",
        ArrayTypes_redefine_same_in_use
    }
};

bake_test_case VectorTypes_testcases[] = {
    {
        "vector_bool",
        VectorTypes_vector_bool
    },
    {
        "vector_i32",
        VectorTypes_vector_i32
    },
    {
        "vector_struct",
        VectorTypes_vector_struct
    },
    {
        "vector_w_short_notation",
        VectorTypes_vector_w_short_notation
    },
    {
        "remove_vector_unregisters_type",
        VectorTypes_remove_vector_unregisters_type
    },
    {
        "remove_struct_used_in_vector",
        VectorTypes_remove_struct_used_in_vector
    },
    {
        "remove_vector_type_to_script",
        VectorTypes_remove_vector_type_to_script
    },
    {
        "redefine_same_in_use",
        VectorTypes_redefine_same_in_use
    },
    {
        "vector_wo_element_type",
        VectorTypes_vector_wo_element_type
    },
    {
        "type_kind_vector_wo_element_type",
        VectorTypes_type_kind_vector_wo_element_type
    },
    {
        "remove_component_of_element_type",
        VectorTypes_remove_component_of_element_type
    },
    {
        "append_to_moved_vector",
        VectorTypes_append_to_moved_vector
    },
    {
        "change_struct_used_in_vector",
        VectorTypes_change_struct_used_in_vector
    }
};

bake_test_case MapTypes_testcases[] = {
    {
        "map_i32_i32",
        MapTypes_map_i32_i32
    },
    {
        "map_i64_string",
        MapTypes_map_i64_string
    },
    {
        "map_entity_struct",
        MapTypes_map_entity_struct
    },
    {
        "map_w_short_notation",
        MapTypes_map_w_short_notation
    },
    {
        "map_no_key_type",
        MapTypes_map_no_key_type
    },
    {
        "map_no_value_type",
        MapTypes_map_no_value_type
    },
    {
        "map_invalid_key_type_string",
        MapTypes_map_invalid_key_type_string
    },
    {
        "map_invalid_key_type_f32",
        MapTypes_map_invalid_key_type_f32
    },
    {
        "map_invalid_key_type_f64",
        MapTypes_map_invalid_key_type_f64
    },
    {
        "map_invalid_key_type_struct",
        MapTypes_map_invalid_key_type_struct
    },
    {
        "map_enum_i32",
        MapTypes_map_enum_i32
    },
    {
        "map_bitmask_i32",
        MapTypes_map_bitmask_i32
    },
    {
        "push_without_key",
        MapTypes_push_without_key
    },
    {
        "remove_map_unregisters_type",
        MapTypes_remove_map_unregisters_type
    },
    {
        "remove_constants_from_enum_used_as_map_key",
        MapTypes_remove_constants_from_enum_used_as_map_key
    },
    {
        "remove_struct_used_as_map_value",
        MapTypes_remove_struct_used_as_map_value
    },
    {
        "delete_enum_used_as_map_key",
        MapTypes_delete_enum_used_as_map_key
    },
    {
        "remove_map_w_enum_key_type_info_to_json",
        MapTypes_remove_map_w_enum_key_type_info_to_json
    }
};

bake_test_case Units_testcases[] = {
    {
        "member_w_unit",
        Units_member_w_unit
    },
    {
        "member_w_unit_type",
        Units_member_w_unit_type
    },
    {
        "cursor_get_unit",
        Units_cursor_get_unit
    },
    {
        "cursor_get_unit_type",
        Units_cursor_get_unit_type
    },
    {
        "unit_w_quantity",
        Units_unit_w_quantity
    },
    {
        "unit_w_self_quantity",
        Units_unit_w_self_quantity
    },
    {
        "unit_w_self_quantity_after_init",
        Units_unit_w_self_quantity_after_init
    },
    {
        "unit_w_derived",
        Units_unit_w_derived
    },
    {
        "unit_w_over",
        Units_unit_w_over
    },
    {
        "unit_w_prefix",
        Units_unit_w_prefix
    },
    {
        "member_w_invalid_unit",
        Units_member_w_invalid_unit
    },
    {
        "member_w_not_alive_unit",
        Units_member_w_not_alive_unit
    },
    {
        "unit_w_invalid_quantity",
        Units_unit_w_invalid_quantity
    },
    {
        "unit_w_invalid_derived",
        Units_unit_w_invalid_derived
    },
    {
        "unit_w_invalid_symbol_w_over",
        Units_unit_w_invalid_symbol_w_over
    },
    {
        "unit_w_invalid_symbol_w_prefix",
        Units_unit_w_invalid_symbol_w_prefix
    },
    {
        "unit_w_invalid_over",
        Units_unit_w_invalid_over
    },
    {
        "unit_w_over_no_derived",
        Units_unit_w_over_no_derived
    },
    {
        "define_twice",
        Units_define_twice
    },
    {
        "define_twice_different_quantity",
        Units_define_twice_different_quantity
    },
    {
        "define_twice_remove_quantity",
        Units_define_twice_remove_quantity
    },
    {
        "set_unit",
        Units_set_unit
    },
    {
        "set_unit_w_derived",
        Units_set_unit_w_derived
    },
    {
        "set_unit_w_over",
        Units_set_unit_w_over
    },
    {
        "set_unit_w_prefix",
        Units_set_unit_w_prefix
    },
    {
        "builtin_units",
        Units_builtin_units
    },
    {
        "unit_w_short_notation",
        Units_unit_w_short_notation
    },
    {
        "unit_prefix_w_short_notation",
        Units_unit_prefix_w_short_notation
    },
    {
        "quantity_w_short_notation",
        Units_quantity_w_short_notation
    },
    {
        "import_units_after_mini",
        Units_import_units_after_mini
    }
};

bake_test_case Serialized_testcases[] = {
    {
        "primitive_constants",
        Serialized_primitive_constants
    },
    {
        "ops_bool",
        Serialized_ops_bool
    },
    {
        "ops_byte",
        Serialized_ops_byte
    },
    {
        "ops_char",
        Serialized_ops_char
    },
    {
        "ops_i8",
        Serialized_ops_i8
    },
    {
        "ops_i16",
        Serialized_ops_i16
    },
    {
        "ops_i32",
        Serialized_ops_i32
    },
    {
        "ops_i64",
        Serialized_ops_i64
    },
    {
        "ops_iptr",
        Serialized_ops_iptr
    },
    {
        "ops_u8",
        Serialized_ops_u8
    },
    {
        "ops_u16",
        Serialized_ops_u16
    },
    {
        "ops_u32",
        Serialized_ops_u32
    },
    {
        "ops_u64",
        Serialized_ops_u64
    },
    {
        "ops_uptr",
        Serialized_ops_uptr
    },
    {
        "ops_float",
        Serialized_ops_float
    },
    {
        "ops_double",
        Serialized_ops_double
    },
    {
        "ops_string",
        Serialized_ops_string
    },
    {
        "ops_entity",
        Serialized_ops_entity
    },
    {
        "ops_id",
        Serialized_ops_id
    },
    {
        "ops_struct_bool",
        Serialized_ops_struct_bool
    },
    {
        "ops_struct_bool_bool",
        Serialized_ops_struct_bool_bool
    },
    {
        "ops_struct_i32",
        Serialized_ops_struct_i32
    },
    {
        "ops_struct_i32_i32",
        Serialized_ops_struct_i32_i32
    },
    {
        "ops_struct_i32_bool",
        Serialized_ops_struct_i32_bool
    },
    {
        "ops_struct_bool_i32",
        Serialized_ops_struct_bool_i32
    },
    {
        "ops_nested_struct_1_bool",
        Serialized_ops_nested_struct_1_bool
    },
    {
        "ops_nested_struct_1_i32",
        Serialized_ops_nested_struct_1_i32
    },
    {
        "ops_nested_struct_1_bool_w_bool_member",
        Serialized_ops_nested_struct_1_bool_w_bool_member
    },
    {
        "ops_nested_struct_1_bool_w_i32_member",
        Serialized_ops_nested_struct_1_bool_w_i32_member
    },
    {
        "ops_nested_struct_1_bool_2_bool",
        Serialized_ops_nested_struct_1_bool_2_bool
    },
    {
        "ops_nested_struct_1_i32_2_bool",
        Serialized_ops_nested_struct_1_i32_2_bool
    },
    {
        "ops_nested_struct_1_i32_i32_2_bool_bool",
        Serialized_ops_nested_struct_1_i32_i32_2_bool_bool
    },
    {
        "ops_nested_struct_1_bool_bool_2_i32_i32",
        Serialized_ops_nested_struct_1_bool_bool_2_i32_i32
    },
    {
        "ops_nested_struct_1_i32_bool_2_bool_i32",
        Serialized_ops_nested_struct_1_i32_bool_2_bool_i32
    },
    {
        "ops_nested_struct_1_bool_i32_2_i32_bool",
        Serialized_ops_nested_struct_1_bool_i32_2_i32_bool
    },
    {
        "ops_nested_2_lvls_bool",
        Serialized_ops_nested_2_lvls_bool
    },
    {
        "ops_nested_2_lvls_bool_bool",
        Serialized_ops_nested_2_lvls_bool_bool
    },
    {
        "ops_nested_2_lvls_i32_i32_w_member_before",
        Serialized_ops_nested_2_lvls_i32_i32_w_member_before
    },
    {
        "ops_nested_2_lvls_1_bool_i32_2_i32_bool_w_member_before",
        Serialized_ops_nested_2_lvls_1_bool_i32_2_i32_bool_w_member_before
    },
    {
        "ops_nested_2_lvls_1_i32_bool_2_bool_i32_w_member_before",
        Serialized_ops_nested_2_lvls_1_i32_bool_2_bool_i32_w_member_before
    },
    {
        "ops_struct_array_bool_1",
        Serialized_ops_struct_array_bool_1
    },
    {
        "ops_struct_array_bool_2",
        Serialized_ops_struct_array_bool_2
    },
    {
        "ops_struct_array_bool_3",
        Serialized_ops_struct_array_bool_3
    },
    {
        "ops_struct_array_bool_1_w_i32_after",
        Serialized_ops_struct_array_bool_1_w_i32_after
    },
    {
        "ops_struct_array_bool_2_w_i32_after",
        Serialized_ops_struct_array_bool_2_w_i32_after
    },
    {
        "ops_struct_array_bool_3_w_i32_after",
        Serialized_ops_struct_array_bool_3_w_i32_after
    },
    {
        "ops_struct_array_struct_bool_3_w_i32_after",
        Serialized_ops_struct_array_struct_bool_3_w_i32_after
    },
    {
        "ops_standalone_array_bool_1",
        Serialized_ops_standalone_array_bool_1
    },
    {
        "ops_standalone_array_bool_2",
        Serialized_ops_standalone_array_bool_2
    },
    {
        "ops_standalone_array_bool_3",
        Serialized_ops_standalone_array_bool_3
    },
    {
        "ops_standalone_array_bool_1_w_bool_after",
        Serialized_ops_standalone_array_bool_1_w_bool_after
    },
    {
        "ops_standalone_array_bool_2_w_bool_after",
        Serialized_ops_standalone_array_bool_2_w_bool_after
    },
    {
        "ops_standalone_array_bool_3_w_bool_after",
        Serialized_ops_standalone_array_bool_3_w_bool_after
    },
    {
        "ops_vector",
        Serialized_ops_vector
    },
    {
        "ops_struct_w_vector",
        Serialized_ops_struct_w_vector
    },
    {
        "ops_struct_w_vector_w_bool_before",
        Serialized_ops_struct_w_vector_w_bool_before
    },
    {
        "ops_struct_w_vector_w_bool_after",
        Serialized_ops_struct_w_vector_w_bool_after
    },
    {
        "ops_bitmask",
        Serialized_ops_bitmask
    },
    {
        "ops_struct_w_bitmask",
        Serialized_ops_struct_w_bitmask
    },
    {
        "ops_enum",
        Serialized_ops_enum
    },
    {
        "ops_struct_w_enum",
        Serialized_ops_struct_w_enum
    },
    {
        "ops_missing_metatype",
        Serialized_ops_missing_metatype
    },
    {
        "ops_map",
        Serialized_ops_map
    },
    {
        "ops_struct_w_map",
        Serialized_ops_struct_w_map
    },
    {
        "ops_exponential_nested_struct",
        Serialized_ops_exponential_nested_struct
    },
    {
        "elem_count_for_struct_op",
        Serialized_elem_count_for_struct_op
    }
};

bake_test_case Cursor_testcases[] = {
    {
        "set_value_enum_u8_underlying",
        Cursor_set_value_enum_u8_underlying
    },
    {
        "get_enum_u8_underlying",
        Cursor_get_enum_u8_underlying
    },
    {
        "get_enum_i8_underlying",
        Cursor_get_enum_i8_underlying
    },
    {
        "get_enum_i64_underlying",
        Cursor_get_enum_i64_underlying
    },
    {
        "get_enum_u64_underlying",
        Cursor_get_enum_u64_underlying
    },
    {
        "get_char",
        Cursor_get_char
    },
    {
        "set_value_derived_to_base",
        Cursor_set_value_derived_to_base
    },
    {
        "set_value_base_to_derived_fails",
        Cursor_set_value_base_to_derived_fails
    },
    {
        "set_value_grandparent_to_derived_fails",
        Cursor_set_value_grandparent_to_derived_fails
    },
    {
        "set_value_derived_to_grandparent",
        Cursor_set_value_derived_to_grandparent
    },
    {
        "set_value_base_to_derived_w_string_fails",
        Cursor_set_value_base_to_derived_w_string_fails
    },
    {
        "set_value_derived_to_base_w_string",
        Cursor_set_value_derived_to_base_w_string
    },
    {
        "set_value_unrelated_struct_fails",
        Cursor_set_value_unrelated_struct_fails
    },
    {
        "set_value_base_to_derived_member_fails",
        Cursor_set_value_base_to_derived_member_fails
    },
    {
        "set_value_derived_to_base_member",
        Cursor_set_value_derived_to_base_member
    },
    {
        "set_bool",
        Cursor_set_bool
    },
    {
        "set_byte",
        Cursor_set_byte
    },
    {
        "set_char",
        Cursor_set_char
    },
    {
        "set_i8",
        Cursor_set_i8
    },
    {
        "set_i16",
        Cursor_set_i16
    },
    {
        "set_i32",
        Cursor_set_i32
    },
    {
        "set_i64",
        Cursor_set_i64
    },
    {
        "set_iptr",
        Cursor_set_iptr
    },
    {
        "set_u8",
        Cursor_set_u8
    },
    {
        "set_u16",
        Cursor_set_u16
    },
    {
        "set_u32",
        Cursor_set_u32
    },
    {
        "set_u64",
        Cursor_set_u64
    },
    {
        "set_uptr",
        Cursor_set_uptr
    },
    {
        "set_float",
        Cursor_set_float
    },
    {
        "set_double",
        Cursor_set_double
    },
    {
        "set_string",
        Cursor_set_string
    },
    {
        "set_string_literal",
        Cursor_set_string_literal
    },
    {
        "set_string_to_null",
        Cursor_set_string_to_null
    },
    {
        "set_entity",
        Cursor_set_entity
    },
    {
        "set_entity_to_number",
        Cursor_set_entity_to_number
    },
    {
        "set_entity_to_0",
        Cursor_set_entity_to_0
    },
    {
        "set_id",
        Cursor_set_id
    },
    {
        "set_id_to_number",
        Cursor_set_id_to_number
    },
    {
        "set_id_to_0",
        Cursor_set_id_to_0
    },
    {
        "set_enum",
        Cursor_set_enum
    },
    {
        "set_bitmask",
        Cursor_set_bitmask
    },
    {
        "set_signed_as_unsigned",
        Cursor_set_signed_as_unsigned
    },
    {
        "set_unsigned_as_signed",
        Cursor_set_unsigned_as_signed
    },
    {
        "set_signed_as_unsigned_out_of_range",
        Cursor_set_signed_as_unsigned_out_of_range
    },
    {
        "set_unsigned_as_signed_out_of_range",
        Cursor_set_unsigned_as_signed_out_of_range
    },
    {
        "set_string_to_null_as_signed",
        Cursor_set_string_to_null_as_signed
    },
    {
        "set_string_to_null_as_unsigned",
        Cursor_set_string_to_null_as_unsigned
    },
    {
        "set_string_to_bool",
        Cursor_set_string_to_bool
    },
    {
        "set_string_to_char",
        Cursor_set_string_to_char
    },
    {
        "set_string_to_signed",
        Cursor_set_string_to_signed
    },
    {
        "set_string_to_unsigned",
        Cursor_set_string_to_unsigned
    },
    {
        "set_string_to_float",
        Cursor_set_string_to_float
    },
    {
        "set_string_to_string",
        Cursor_set_string_to_string
    },
    {
        "set_string_to_string_literal",
        Cursor_set_string_to_string_literal
    },
    {
        "set_string_to_entity",
        Cursor_set_string_to_entity
    },
    {
        "set_string_to_id",
        Cursor_set_string_to_id
    },
    {
        "set_entity_as_signed",
        Cursor_set_entity_as_signed
    },
    {
        "set_entity_as_unsigned",
        Cursor_set_entity_as_unsigned
    },
    {
        "set_entity_as_signed_out_of_range",
        Cursor_set_entity_as_signed_out_of_range
    },
    {
        "set_id_as_signed",
        Cursor_set_id_as_signed
    },
    {
        "set_id_as_unsigned",
        Cursor_set_id_as_unsigned
    },
    {
        "set_id_as_signed_out_of_range",
        Cursor_set_id_as_signed_out_of_range
    },
    {
        "set_str_to_bool",
        Cursor_set_str_to_bool
    },
    {
        "set_str_to_char",
        Cursor_set_str_to_char
    },
    {
        "set_str_literal_to_char",
        Cursor_set_str_literal_to_char
    },
    {
        "set_str_to_i8",
        Cursor_set_str_to_i8
    },
    {
        "set_str_to_i16",
        Cursor_set_str_to_i16
    },
    {
        "set_str_to_i32",
        Cursor_set_str_to_i32
    },
    {
        "set_str_to_i64",
        Cursor_set_str_to_i64
    },
    {
        "set_str_to_u64",
        Cursor_set_str_to_u64
    },
    {
        "set_str_to_f32",
        Cursor_set_str_to_f32
    },
    {
        "set_str_to_f64",
        Cursor_set_str_to_f64
    },
    {
        "set_str_to_entity",
        Cursor_set_str_to_entity
    },
    {
        "set_str_to_id",
        Cursor_set_str_to_id
    },
    {
        "set_str_to_invalid_bool",
        Cursor_set_str_to_invalid_bool
    },
    {
        "set_str_to_invalid_entity",
        Cursor_set_str_to_invalid_entity
    },
    {
        "set_str_to_invalid_id",
        Cursor_set_str_to_invalid_id
    },
    {
        "set_str_to_u8_out_of_range",
        Cursor_set_str_to_u8_out_of_range
    },
    {
        "set_str_to_i8_out_of_range",
        Cursor_set_str_to_i8_out_of_range
    },
    {
        "set_str_to_byte_out_of_range",
        Cursor_set_str_to_byte_out_of_range
    },
    {
        "set_str_to_u16_out_of_range",
        Cursor_set_str_to_u16_out_of_range
    },
    {
        "set_str_to_i16_out_of_range",
        Cursor_set_str_to_i16_out_of_range
    },
    {
        "set_str_to_u32_out_of_range",
        Cursor_set_str_to_u32_out_of_range
    },
    {
        "set_str_to_i32_out_of_range",
        Cursor_set_str_to_i32_out_of_range
    },
    {
        "set_str_to_u64_out_of_range",
        Cursor_set_str_to_u64_out_of_range
    },
    {
        "set_str_to_i64_out_of_range",
        Cursor_set_str_to_i64_out_of_range
    },
    {
        "set_str_to_uptr_out_of_range",
        Cursor_set_str_to_uptr_out_of_range
    },
    {
        "set_str_to_iptr_out_of_range",
        Cursor_set_str_to_iptr_out_of_range
    },
    {
        "set_str_to_int_bounds",
        Cursor_set_str_to_int_bounds
    },
    {
        "struct_set_i32",
        Cursor_struct_set_i32
    },
    {
        "struct_set_i32_i32",
        Cursor_struct_set_i32_i32
    },
    {
        "struct_set_i32_i32_i32",
        Cursor_struct_set_i32_i32_i32
    },
    {
        "struct_set_bool",
        Cursor_struct_set_bool
    },
    {
        "struct_set_bool_bool",
        Cursor_struct_set_bool_bool
    },
    {
        "struct_set_bool_bool_bool",
        Cursor_struct_set_bool_bool_bool
    },
    {
        "struct_set_bool_bool_i32_bool",
        Cursor_struct_set_bool_bool_i32_bool
    },
    {
        "struct_nested_i32",
        Cursor_struct_nested_i32
    },
    {
        "struct_2_nested_1_i32_2_i32",
        Cursor_struct_2_nested_1_i32_2_i32
    },
    {
        "struct_2_nested_1_i32_i32_2_i32_i32",
        Cursor_struct_2_nested_1_i32_i32_2_i32_i32
    },
    {
        "struct_2_nested_1_i32_i32_2_i32_i32_w_padding_members",
        Cursor_struct_2_nested_1_i32_i32_2_i32_i32_w_padding_members
    },
    {
        "struct_set_array_i32_3",
        Cursor_struct_set_array_i32_3
    },
    {
        "struct_set_2_array_i32_3",
        Cursor_struct_set_2_array_i32_3
    },
    {
        "struct_set_2_array_i32_3_w_padding_members",
        Cursor_struct_set_2_array_i32_3_w_padding_members
    },
    {
        "struct_set_array_w_struct_i32",
        Cursor_struct_set_array_w_struct_i32
    },
    {
        "struct_set_2_array_w_struct_i32",
        Cursor_struct_set_2_array_w_struct_i32
    },
    {
        "struct_set_array_w_struct_w_array_i32",
        Cursor_struct_set_array_w_struct_w_array_i32
    },
    {
        "struct_set_2_array_w_struct_w_array_i32",
        Cursor_struct_set_2_array_w_struct_w_array_i32
    },
    {
        "struct_member_i32",
        Cursor_struct_member_i32
    },
    {
        "struct_member_i32_i32",
        Cursor_struct_member_i32_i32
    },
    {
        "struct_member_i32_i32_reverse",
        Cursor_struct_member_i32_i32_reverse
    },
    {
        "struct_member_nested_i32_i32",
        Cursor_struct_member_nested_i32_i32
    },
    {
        "struct_member_2_nested_i32_i32",
        Cursor_struct_member_2_nested_i32_i32
    },
    {
        "struct_member_2_nested_i32_i32_reverse",
        Cursor_struct_member_2_nested_i32_i32_reverse
    },
    {
        "struct_dotmember",
        Cursor_struct_dotmember
    },
    {
        "struct_dotmember_assign_twice",
        Cursor_struct_dotmember_assign_twice
    },
    {
        "struct_member_after_dotmember",
        Cursor_struct_member_after_dotmember
    },
    {
        "struct_next_after_dotmember",
        Cursor_struct_next_after_dotmember
    },
    {
        "struct_pop_after_dotmember",
        Cursor_struct_pop_after_dotmember
    },
    {
        "struct_w_array_type_i32_i32",
        Cursor_struct_w_array_type_i32_i32
    },
    {
        "struct_w_array_type_struct",
        Cursor_struct_w_array_type_struct
    },
    {
        "struct_w_2_array_type_i32_i32",
        Cursor_struct_w_2_array_type_i32_i32
    },
    {
        "struct_w_2_array_type_struct",
        Cursor_struct_w_2_array_type_struct
    },
    {
        "array_i32_3",
        Cursor_array_i32_3
    },
    {
        "array_struct_3",
        Cursor_array_struct_3
    },
    {
        "array_move_primitive",
        Cursor_array_move_primitive
    },
    {
        "array_move_struct",
        Cursor_array_move_struct
    },
    {
        "array_move_out_of_range",
        Cursor_array_move_out_of_range
    },
    {
        "vector_i32_0",
        Cursor_vector_i32_0
    },
    {
        "vector_i32_1",
        Cursor_vector_i32_1
    },
    {
        "vector_i32_1_next",
        Cursor_vector_i32_1_next
    },
    {
        "vector_i32_3",
        Cursor_vector_i32_3
    },
    {
        "vector_i32_empty_after_3",
        Cursor_vector_i32_empty_after_3
    },
    {
        "vector_struct_3",
        Cursor_vector_struct_3
    },
    {
        "vector_struct_w_string_grow",
        Cursor_vector_struct_w_string_grow
    },
    {
        "vector_struct_w_string_grow_after_shrink",
        Cursor_vector_struct_w_string_grow_after_shrink
    },
    {
        "vector_struct_w_ctor_grow",
        Cursor_vector_struct_w_ctor_grow
    },
    {
        "vector_struct_w_dtor_grow_shrink",
        Cursor_vector_struct_w_dtor_grow_shrink
    },
    {
        "vector_move_primitive",
        Cursor_vector_move_primitive
    },
    {
        "vector_move_struct",
        Cursor_vector_move_struct
    },
    {
        "struct_w_vector_i32_3",
        Cursor_struct_w_vector_i32_3
    },
    {
        "struct_w_vector_struct_3",
        Cursor_struct_w_vector_struct_3
    },
    {
        "struct_w_vector_move_primitive",
        Cursor_struct_w_vector_move_primitive
    },
    {
        "struct_w_vector_move_struct",
        Cursor_struct_w_vector_move_struct
    },
    {
        "opaque_set_bool",
        Cursor_opaque_set_bool
    },
    {
        "opaque_set_char",
        Cursor_opaque_set_char
    },
    {
        "opaque_set_int",
        Cursor_opaque_set_int
    },
    {
        "opaque_set_uint",
        Cursor_opaque_set_uint
    },
    {
        "opaque_set_float",
        Cursor_opaque_set_float
    },
    {
        "opaque_get_set_string",
        Cursor_opaque_get_set_string
    },
    {
        "opaque_set_entity",
        Cursor_opaque_set_entity
    },
    {
        "opaque_set_id",
        Cursor_opaque_set_id
    },
    {
        "opaque_set_int_vec",
        Cursor_opaque_set_int_vec
    },
    {
        "opaque_set_int_vec_empty",
        Cursor_opaque_set_int_vec_empty
    },
    {
        "opaque_set_int_vec_wo_ensure_element",
        Cursor_opaque_set_int_vec_wo_ensure_element
    },
    {
        "opaque_set_char_vec_wo_ensure_element",
        Cursor_opaque_set_char_vec_wo_ensure_element
    },
    {
        "opaque_set_struct_value_vec_wo_ensure_element",
        Cursor_opaque_set_struct_value_vec_wo_ensure_element
    },
    {
        "opaque_set_int_vec_resize_smaller",
        Cursor_opaque_set_int_vec_resize_smaller
    },
    {
        "opaque_set_int_vec_resize_larger",
        Cursor_opaque_set_int_vec_resize_larger
    },
    {
        "opaque_set_int_vec_resize_empty",
        Cursor_opaque_set_int_vec_resize_empty
    },
    {
        "opaque_set_opaque_int_vec",
        Cursor_opaque_set_opaque_int_vec
    },
    {
        "opaque_set_struct",
        Cursor_opaque_set_struct
    },
    {
        "opaque_set_nested_struct",
        Cursor_opaque_set_nested_struct
    },
    {
        "opaque_set_nested_opaque_struct",
        Cursor_opaque_set_nested_opaque_struct
    },
    {
        "opaque_set_array",
        Cursor_opaque_set_array
    },
    {
        "opaque_set_array_2_of_3_elems",
        Cursor_opaque_set_array_2_of_3_elems
    },
    {
        "opaque_set_array_empty",
        Cursor_opaque_set_array_empty
    },
    {
        "opaque_set_array_out_of_bounds",
        Cursor_opaque_set_array_out_of_bounds
    },
    {
        "opaque_set_int_to_uint",
        Cursor_opaque_set_int_to_uint
    },
    {
        "opaque_set_uint_to_int",
        Cursor_opaque_set_uint_to_int
    },
    {
        "opaque_set_float_to_int",
        Cursor_opaque_set_float_to_int
    },
    {
        "opaque_set_float_to_uint",
        Cursor_opaque_set_float_to_uint
    },
    {
        "opaque_set_int_to_float",
        Cursor_opaque_set_int_to_float
    },
    {
        "opaque_set_uint_to_float",
        Cursor_opaque_set_uint_to_float
    },
    {
        "opaque_set_int_to_uint",
        Cursor_opaque_set_int_to_uint
    },
    {
        "opaque_set_uint_to_int",
        Cursor_opaque_set_uint_to_int
    },
    {
        "opaque_set_string_to_char",
        Cursor_opaque_set_string_to_char
    },
    {
        "opaque_set_int_to_char",
        Cursor_opaque_set_int_to_char
    },
    {
        "opaque_set_uint_to_char",
        Cursor_opaque_set_uint_to_char
    },
    {
        "opaque_set_char_to_int",
        Cursor_opaque_set_char_to_int
    },
    {
        "opaque_set_char_to_uint",
        Cursor_opaque_set_char_to_uint
    },
    {
        "struct_w_2_opaque_structs",
        Cursor_struct_w_2_opaque_structs
    },
    {
        "struct_w_2_opaque_vectors",
        Cursor_struct_w_2_opaque_vectors
    },
    {
        "struct_w_2_opaque_arrays",
        Cursor_struct_w_2_opaque_arrays
    },
    {
        "struct_w_3_opaque_structs",
        Cursor_struct_w_3_opaque_structs
    },
    {
        "struct_w_3_opaque_vectors",
        Cursor_struct_w_3_opaque_vectors
    },
    {
        "struct_w_3_opaque_arrays",
        Cursor_struct_w_3_opaque_arrays
    },
    {
        "opaque_struct_w_opaque_vec",
        Cursor_opaque_struct_w_opaque_vec
    },
    {
        "opaque_vec_w_opaque_elem",
        Cursor_opaque_vec_w_opaque_elem
    },
    {
        "next_out_of_bounds",
        Cursor_next_out_of_bounds
    },
    {
        "set_out_of_bounds",
        Cursor_set_out_of_bounds
    },
    {
        "get_member_id",
        Cursor_get_member_id
    },
    {
        "get_array_type",
        Cursor_get_array_type
    },
    {
        "get_vector_type",
        Cursor_get_vector_type
    },
    {
        "set_string_literal_single_quote",
        Cursor_set_string_literal_single_quote
    },
    {
        "map_i64_i32_1",
        Cursor_map_i64_i32_1
    },
    {
        "map_i64_i32_3",
        Cursor_map_i64_i32_3
    },
    {
        "map_i64_string_2",
        Cursor_map_i64_string_2
    },
    {
        "map_entity_i32_2",
        Cursor_map_entity_i32_2
    },
    {
        "map_i64_struct_2",
        Cursor_map_i64_struct_2
    },
    {
        "map_i64_i32_replace",
        Cursor_map_i64_i32_replace
    },
    {
        "struct_w_map_i64_i32",
        Cursor_struct_w_map_i64_i32
    },
    {
        "map_get_map_type",
        Cursor_map_get_map_type
    },
    {
        "map_bool_i32",
        Cursor_map_bool_i32
    },
    {
        "map_char_i32",
        Cursor_map_char_i32
    },
    {
        "map_byte_i32",
        Cursor_map_byte_i32
    },
    {
        "map_u8_i32",
        Cursor_map_u8_i32
    },
    {
        "map_u16_i32",
        Cursor_map_u16_i32
    },
    {
        "map_u32_i32",
        Cursor_map_u32_i32
    },
    {
        "map_u64_i32",
        Cursor_map_u64_i32
    },
    {
        "map_i8_i32",
        Cursor_map_i8_i32
    },
    {
        "map_i16_i32",
        Cursor_map_i16_i32
    },
    {
        "map_i32_i32",
        Cursor_map_i32_i32
    },
    {
        "map_uptr_i32",
        Cursor_map_uptr_i32
    },
    {
        "map_iptr_i32",
        Cursor_map_iptr_i32
    },
    {
        "map_id_i32",
        Cursor_map_id_i32
    },
    {
        "map_enum_i32",
        Cursor_map_enum_i32
    },
    {
        "map_enum_i32_invalid_constant",
        Cursor_map_enum_i32_invalid_constant
    },
    {
        "map_bitmask_i32",
        Cursor_map_bitmask_i32
    },
    {
        "map_bitmask_i32_invalid_constant",
        Cursor_map_bitmask_i32_invalid_constant
    },
    {
        "map_i64_enum_underlying_i8",
        Cursor_map_i64_enum_underlying_i8
    },
    {
        "map_i64_enum_underlying_i16",
        Cursor_map_i64_enum_underlying_i16
    },
    {
        "map_i64_enum_underlying_i32",
        Cursor_map_i64_enum_underlying_i32
    },
    {
        "map_key_bool_i32",
        Cursor_map_key_bool_i32
    },
    {
        "map_key_i8_i32",
        Cursor_map_key_i8_i32
    },
    {
        "map_key_i16_i32",
        Cursor_map_key_i16_i32
    },
    {
        "map_key_i32_i32",
        Cursor_map_key_i32_i32
    },
    {
        "map_key_u8_i32",
        Cursor_map_key_u8_i32
    },
    {
        "map_key_u16_i32",
        Cursor_map_key_u16_i32
    },
    {
        "map_key_u32_i32",
        Cursor_map_key_u32_i32
    },
    {
        "map_key_u64_i32",
        Cursor_map_key_u64_i32
    },
    {
        "map_key_entity_i32",
        Cursor_map_key_entity_i32
    },
    {
        "map_key_id_i32",
        Cursor_map_key_id_i32
    },
    {
        "map_key_enum_i32",
        Cursor_map_key_enum_i32
    },
    {
        "map_key_bitmask_i32",
        Cursor_map_key_bitmask_i32
    },
    {
        "map_key_i64_i8",
        Cursor_map_key_i64_i8
    },
    {
        "map_key_i64_i16",
        Cursor_map_key_i64_i16
    },
    {
        "map_key_i64_i32",
        Cursor_map_key_i64_i32
    },
    {
        "map_key_i64_i64",
        Cursor_map_key_i64_i64
    },
    {
        "map_key_i64_string",
        Cursor_map_key_i64_string
    },
    {
        "map_key_i64_entity",
        Cursor_map_key_i64_entity
    },
    {
        "map_key_i64_struct",
        Cursor_map_key_i64_struct
    },
    {
        "map_key_i64_nested_struct",
        Cursor_map_key_i64_nested_struct
    },
    {
        "map_key_i64_array_i32",
        Cursor_map_key_i64_array_i32
    },
    {
        "map_key_i64_vector_i32",
        Cursor_map_key_i64_vector_i32
    },
    {
        "map_key_i64_map_i32",
        Cursor_map_key_i64_map_i32
    },
    {
        "value_bool",
        Cursor_value_bool
    },
    {
        "value_char",
        Cursor_value_char
    },
    {
        "value_u8",
        Cursor_value_u8
    },
    {
        "value_u16",
        Cursor_value_u16
    },
    {
        "value_u32",
        Cursor_value_u32
    },
    {
        "value_u64",
        Cursor_value_u64
    },
    {
        "value_i8",
        Cursor_value_i8
    },
    {
        "value_i16",
        Cursor_value_i16
    },
    {
        "value_i32",
        Cursor_value_i32
    },
    {
        "value_i64",
        Cursor_value_i64
    },
    {
        "value_f32",
        Cursor_value_f32
    },
    {
        "value_f64",
        Cursor_value_f64
    },
    {
        "value_string",
        Cursor_value_string
    },
    {
        "value_entity",
        Cursor_value_entity
    },
    {
        "value_id",
        Cursor_value_id
    },
    {
        "value_default_bool",
        Cursor_value_default_bool
    },
    {
        "value_default_char",
        Cursor_value_default_char
    },
    {
        "value_default_int",
        Cursor_value_default_int
    },
    {
        "value_default_uint",
        Cursor_value_default_uint
    },
    {
        "value_default_float",
        Cursor_value_default_float
    },
    {
        "value_default_string",
        Cursor_value_default_string
    },
    {
        "value_default_entity",
        Cursor_value_default_entity
    },
    {
        "value_default_id",
        Cursor_value_default_id
    },
    {
        "value_default_int_no_push",
        Cursor_value_default_int_no_push
    },
    {
        "value_enum",
        Cursor_value_enum
    },
    {
        "value_bitmask",
        Cursor_value_bitmask
    },
    {
        "value_struct",
        Cursor_value_struct
    },
    {
        "value_array_i32",
        Cursor_value_array_i32
    },
    {
        "value_vector_i32",
        Cursor_value_vector_i32
    },
    {
        "value_map_i64_i32",
        Cursor_value_map_i64_i32
    },
    {
        "value_assign_same_type",
        Cursor_value_assign_same_type
    },
    {
        "value_assign_same_type_string",
        Cursor_value_assign_same_type_string
    },
    {
        "value_assign_different_type",
        Cursor_value_assign_different_type
    },
    {
        "value_assign_string_to_int",
        Cursor_value_assign_string_to_int
    },
    {
        "value_assign_int_to_string",
        Cursor_value_assign_int_to_string
    },
    {
        "value_assign_struct_to_int",
        Cursor_value_assign_struct_to_int
    },
    {
        "value_assign_int_to_struct",
        Cursor_value_assign_int_to_struct
    },
    {
        "value_assign_string_to_struct_w_string",
        Cursor_value_assign_string_to_struct_w_string
    },
    {
        "value_set_value",
        Cursor_value_set_value
    },
    {
        "value_set_value_overwrite",
        Cursor_value_set_value_overwrite
    },
    {
        "value_set_value_w_value_value",
        Cursor_value_set_value_w_value_value
    },
    {
        "value_unwrap_to_i32",
        Cursor_value_unwrap_to_i32
    },
    {
        "struct_w_value",
        Cursor_struct_w_value
    },
    {
        "struct_w_value_set_value",
        Cursor_struct_w_value_set_value
    },
    {
        "value_get_type",
        Cursor_value_get_type
    },
    {
        "value_invalid_type_name",
        Cursor_value_invalid_type_name
    },
    {
        "value_w_value_type_name",
        Cursor_value_w_value_type_name
    },
    {
        "value_set_null",
        Cursor_value_set_null
    },
    {
        "value_set_not_alive_entity",
        Cursor_value_set_not_alive_entity
    },
    {
        "value_set_pair",
        Cursor_value_set_pair
    },
    {
        "value_api_new",
        Cursor_value_api_new
    },
    {
        "value_api_init",
        Cursor_value_api_init
    },
    {
        "value_api_init_string",
        Cursor_value_api_init_string
    },
    {
        "value_api_set",
        Cursor_value_api_set
    },
    {
        "value_api_set_same_type",
        Cursor_value_api_set_same_type
    },
    {
        "value_api_set_different_type",
        Cursor_value_api_set_different_type
    },
    {
        "value_api_set_string_same_type",
        Cursor_value_api_set_string_same_type
    },
    {
        "value_api_copy",
        Cursor_value_api_copy
    },
    {
        "value_api_copy_different_type",
        Cursor_value_api_copy_different_type
    },
    {
        "value_api_copy_ctor",
        Cursor_value_api_copy_ctor
    },
    {
        "value_api_move",
        Cursor_value_api_move
    },
    {
        "value_api_move_ctor",
        Cursor_value_api_move_ctor
    },
    {
        "value_component_lifecycle",
        Cursor_value_component_lifecycle
    },
    {
        "set_string_to_f32_value",
        Cursor_set_string_to_f32_value
    },
    {
        "set_bitmask_long_token",
        Cursor_set_bitmask_long_token
    },
    {
        "set_enum_bitmask_invalid_value",
        Cursor_set_enum_bitmask_invalid_value
    },
    {
        "push_exceeds_max_depth",
        Cursor_push_exceeds_max_depth
    },
    {
        "pop_after_failed_push",
        Cursor_pop_after_failed_push
    },
    {
        "vector_elem_out_of_range",
        Cursor_vector_elem_out_of_range
    },
    {
        "set_float_out_of_range_64bit",
        Cursor_set_float_out_of_range_64bit
    },
    {
        "set_string_enum_constant_w_string_value",
        Cursor_set_string_enum_constant_w_string_value
    },
    {
        "set_string_enum_constant_w_invalid_value_type",
        Cursor_set_string_enum_constant_w_invalid_value_type
    },
    {
        "opaque_set_int_to_char_out_of_signed_range",
        Cursor_opaque_set_int_to_char_out_of_signed_range
    },
    {
        "opaque_set_uint_to_char_out_of_signed_range",
        Cursor_opaque_set_uint_to_char_out_of_signed_range
    },
    {
        "vector_elem_dtor_illegal",
        Cursor_vector_elem_dtor_illegal
    },
    {
        "vector_elem_ctor_illegal",
        Cursor_vector_elem_ctor_illegal
    },
    {
        "array_next_out_of_bounds_no_ptr",
        Cursor_array_next_out_of_bounds_no_ptr
    },
    {
        "set_negative_zero_to_bool",
        Cursor_set_negative_zero_to_bool
    },
    {
        "get_negative_zero_as_bool",
        Cursor_get_negative_zero_as_bool
    }
};

bake_test_case DeserializeFromJson_testcases[] = {
    {
        "restore_removes_trailing_tag_with_observer",
        DeserializeFromJson_restore_removes_trailing_tag_with_observer
    },
    {
        "string_w_unknown_escape_large",
        DeserializeFromJson_string_w_unknown_escape_large
    },
    {
        "u64_max_roundtrip",
        DeserializeFromJson_u64_max_roundtrip
    },
    {
        "f64_nan_roundtrip",
        DeserializeFromJson_f64_nan_roundtrip
    },
    {
        "struct_i32_long_number_literal",
        DeserializeFromJson_struct_i32_long_number_literal
    },
    {
        "struct_bool",
        DeserializeFromJson_struct_bool
    },
    {
        "struct_byte",
        DeserializeFromJson_struct_byte
    },
    {
        "struct_char",
        DeserializeFromJson_struct_char
    },
    {
        "struct_char_literal",
        DeserializeFromJson_struct_char_literal
    },
    {
        "struct_i8",
        DeserializeFromJson_struct_i8
    },
    {
        "struct_i16",
        DeserializeFromJson_struct_i16
    },
    {
        "struct_i32",
        DeserializeFromJson_struct_i32
    },
    {
        "struct_i64",
        DeserializeFromJson_struct_i64
    },
    {
        "struct_iptr",
        DeserializeFromJson_struct_iptr
    },
    {
        "struct_u8",
        DeserializeFromJson_struct_u8
    },
    {
        "struct_u16",
        DeserializeFromJson_struct_u16
    },
    {
        "struct_u32",
        DeserializeFromJson_struct_u32
    },
    {
        "struct_u64",
        DeserializeFromJson_struct_u64
    },
    {
        "struct_uptr",
        DeserializeFromJson_struct_uptr
    },
    {
        "struct_float",
        DeserializeFromJson_struct_float
    },
    {
        "struct_float_scientific_notation",
        DeserializeFromJson_struct_float_scientific_notation
    },
    {
        "struct_double",
        DeserializeFromJson_struct_double
    },
    {
        "struct_double_scientific_notation",
        DeserializeFromJson_struct_double_scientific_notation
    },
    {
        "struct_negative_int",
        DeserializeFromJson_struct_negative_int
    },
    {
        "struct_negative_float",
        DeserializeFromJson_struct_negative_float
    },
    {
        "struct_string",
        DeserializeFromJson_struct_string
    },
    {
        "struct_string_w_unicode_escape",
        DeserializeFromJson_struct_string_w_unicode_escape
    },
    {
        "struct_string_w_unicode_escape_utf8",
        DeserializeFromJson_struct_string_w_unicode_escape_utf8
    },
    {
        "struct_string_w_unicode_escape_large",
        DeserializeFromJson_struct_string_w_unicode_escape_large
    },
    {
        "struct_entity",
        DeserializeFromJson_struct_entity
    },
    {
        "struct_id",
        DeserializeFromJson_struct_id
    },
    {
        "struct_enum",
        DeserializeFromJson_struct_enum
    },
    {
        "struct_enum_underlying_i8",
        DeserializeFromJson_struct_enum_underlying_i8
    },
    {
        "struct_bitmask",
        DeserializeFromJson_struct_bitmask
    },
    {
        "struct_i32_i32",
        DeserializeFromJson_struct_i32_i32
    },
    {
        "struct_nested_i32",
        DeserializeFromJson_struct_nested_i32
    },
    {
        "struct_nested_i32_i32",
        DeserializeFromJson_struct_nested_i32_i32
    },
    {
        "struct_2_nested_i32_i32",
        DeserializeFromJson_struct_2_nested_i32_i32
    },
    {
        "struct_i32_array_3",
        DeserializeFromJson_struct_i32_array_3
    },
    {
        "struct_struct_i32_array_3",
        DeserializeFromJson_struct_struct_i32_array_3
    },
    {
        "struct_struct_i32_i32_array_3",
        DeserializeFromJson_struct_struct_i32_i32_array_3
    },
    {
        "struct_w_array_type_i32_i32",
        DeserializeFromJson_struct_w_array_type_i32_i32
    },
    {
        "struct_w_2_array_type_i32_i32",
        DeserializeFromJson_struct_w_2_array_type_i32_i32
    },
    {
        "struct_w_array_member_i32",
        DeserializeFromJson_struct_w_array_member_i32
    },
    {
        "struct_w_array_member_struct",
        DeserializeFromJson_struct_w_array_member_struct
    },
    {
        "struct_w_nested_member_i32",
        DeserializeFromJson_struct_w_nested_member_i32
    },
    {
        "struct_w_2_nested_members_i32",
        DeserializeFromJson_struct_w_2_nested_members_i32
    },
    {
        "struct_w_nested_members_struct",
        DeserializeFromJson_struct_w_nested_members_struct
    },
    {
        "struct_w_2_nested_members_struct",
        DeserializeFromJson_struct_w_2_nested_members_struct
    },
    {
        "ser_deser_entity_named",
        DeserializeFromJson_ser_deser_entity_named
    },
    {
        "ser_deser_entity_named_child",
        DeserializeFromJson_ser_deser_entity_named_child
    },
    {
        "ser_deser_entity_namespaced_component",
        DeserializeFromJson_ser_deser_entity_namespaced_component
    },
    {
        "deser_entity_1_component_1_member",
        DeserializeFromJson_deser_entity_1_component_1_member
    },
    {
        "deser_entity_1_component_1_member_w_spaces",
        DeserializeFromJson_deser_entity_1_component_1_member_w_spaces
    },
    {
        "deser_entity_1_component_2_members",
        DeserializeFromJson_deser_entity_1_component_2_members
    },
    {
        "deser_entity_2_components",
        DeserializeFromJson_deser_entity_2_components
    },
    {
        "deser_entity_2_components_missing_object_close",
        DeserializeFromJson_deser_entity_2_components_missing_object_close
    },
    {
        "deser_entity_1_component_composite_member",
        DeserializeFromJson_deser_entity_1_component_composite_member
    },
    {
        "deser_entity_1_component_nested_member",
        DeserializeFromJson_deser_entity_1_component_nested_member
    },
    {
        "deser_entity_1_pair",
        DeserializeFromJson_deser_entity_1_pair
    },
    {
        "deser_entity_pair_w_long_name",
        DeserializeFromJson_deser_entity_pair_w_long_name
    },
    {
        "deser_entity_2_pairs",
        DeserializeFromJson_deser_entity_2_pairs
    },
    {
        "deser_entity_1_pair_2_targets",
        DeserializeFromJson_deser_entity_1_pair_2_targets
    },
    {
        "deser_entity_empty",
        DeserializeFromJson_deser_entity_empty
    },
    {
        "deser_entity_w_path",
        DeserializeFromJson_deser_entity_w_path
    },
    {
        "deser_entity_w_path_and_ids",
        DeserializeFromJson_deser_entity_w_path_and_ids
    },
    {
        "deser_entity_w_path_and_ids_and_values",
        DeserializeFromJson_deser_entity_w_path_and_ids_and_values
    },
    {
        "deser_entity_w_ids",
        DeserializeFromJson_deser_entity_w_ids
    },
    {
        "ser_deser_mini",
        DeserializeFromJson_ser_deser_mini
    },
    {
        "ser_deser_init",
        DeserializeFromJson_ser_deser_init
    },
    {
        "ser_deser_mini_serialize_builtin",
        DeserializeFromJson_ser_deser_mini_serialize_builtin
    },
    {
        "ser_deser_mini_serialize_modules",
        DeserializeFromJson_ser_deser_mini_serialize_modules
    },
    {
        "ser_deser_mini_serialize_builtin_modules",
        DeserializeFromJson_ser_deser_mini_serialize_builtin_modules
    },
    {
        "ser_deser_init_serialize_builtin",
        DeserializeFromJson_ser_deser_init_serialize_builtin
    },
    {
        "ser_deser_init_serialize_modules",
        DeserializeFromJson_ser_deser_init_serialize_modules
    },
    {
        "ser_deser_init_serialize_builtin_modules",
        DeserializeFromJson_ser_deser_init_serialize_builtin_modules
    },
    {
        "ser_deser_new_world",
        DeserializeFromJson_ser_deser_new_world
    },
    {
        "ser_deser_new_world_1_entity_w_tag",
        DeserializeFromJson_ser_deser_new_world_1_entity_w_tag
    },
    {
        "ser_deser_new_world_1_entity_w_component",
        DeserializeFromJson_ser_deser_new_world_1_entity_w_component
    },
    {
        "ser_deser_new_world_1_entity_w_component_meta",
        DeserializeFromJson_ser_deser_new_world_1_entity_w_component_meta
    },
    {
        "ser_deser_new_world_1_named_entity_w_tag",
        DeserializeFromJson_ser_deser_new_world_1_named_entity_w_tag
    },
    {
        "ser_deser_new_world_1_named_entity_w_component",
        DeserializeFromJson_ser_deser_new_world_1_named_entity_w_component
    },
    {
        "ser_deser_new_world_1_named_entity_w_component_meta",
        DeserializeFromJson_ser_deser_new_world_1_named_entity_w_component_meta
    },
    {
        "ser_deser_new_world_1_entity_w_tag_serialize_all",
        DeserializeFromJson_ser_deser_new_world_1_entity_w_tag_serialize_all
    },
    {
        "ser_deser_new_world_1_entity_w_component_serialize_all",
        DeserializeFromJson_ser_deser_new_world_1_entity_w_component_serialize_all
    },
    {
        "ser_deser_new_world_1_entity_w_component_meta_serialize_all",
        DeserializeFromJson_ser_deser_new_world_1_entity_w_component_meta_serialize_all
    },
    {
        "ser_deser_new_world_1_named_entity_w_tag_serialize_all",
        DeserializeFromJson_ser_deser_new_world_1_named_entity_w_tag_serialize_all
    },
    {
        "ser_deser_new_world_1_named_entity_w_component_serialize_all",
        DeserializeFromJson_ser_deser_new_world_1_named_entity_w_component_serialize_all
    },
    {
        "ser_deser_new_world_1_named_entity_w_component_meta_serialize_all",
        DeserializeFromJson_ser_deser_new_world_1_named_entity_w_component_meta_serialize_all
    },
    {
        "ser_deser_new_world_3_entities_w_component_meta",
        DeserializeFromJson_ser_deser_new_world_3_entities_w_component_meta
    },
    {
        "ser_deser_new_world_3_entities_w_2_components_meta",
        DeserializeFromJson_ser_deser_new_world_3_entities_w_2_components_meta
    },
    {
        "ser_deser_new_world_4_entities_2_tables_w_component_meta",
        DeserializeFromJson_ser_deser_new_world_4_entities_2_tables_w_component_meta
    },
    {
        "ser_deser_new_world_component_w_anon_entity_member",
        DeserializeFromJson_ser_deser_new_world_component_w_anon_entity_member
    },
    {
        "ser_deser_new_world_component_w_named_entity_member",
        DeserializeFromJson_ser_deser_new_world_component_w_named_entity_member
    },
    {
        "ser_deser_new_world_component_w_anon_and_named_entity_member",
        DeserializeFromJson_ser_deser_new_world_component_w_anon_and_named_entity_member
    },
    {
        "ser_deser_new_world_component_w_anon_entity_with_self",
        DeserializeFromJson_ser_deser_new_world_component_w_anon_entity_with_self
    },
    {
        "ser_deser_new_world_component_w_named_entity_with_self",
        DeserializeFromJson_ser_deser_new_world_component_w_named_entity_with_self
    },
    {
        "ser_deser_new_world_2_entities_w_anon_parent",
        DeserializeFromJson_ser_deser_new_world_2_entities_w_anon_parent
    },
    {
        "ser_deser_new_world_2_entities_w_named_parent",
        DeserializeFromJson_ser_deser_new_world_2_entities_w_named_parent
    },
    {
        "ser_deser_new_world_2_entities_w_anon_parent_w_cycle",
        DeserializeFromJson_ser_deser_new_world_2_entities_w_anon_parent_w_cycle
    },
    {
        "ser_deser_new_world_2_entities_w_named_parent_w_cycle",
        DeserializeFromJson_ser_deser_new_world_2_entities_w_named_parent_w_cycle
    },
    {
        "ser_deser_new_world_w_prefab",
        DeserializeFromJson_ser_deser_new_world_w_prefab
    },
    {
        "ser_deser_new_world_w_disabled",
        DeserializeFromJson_ser_deser_new_world_w_disabled
    },
    {
        "ser_deser_world_w_anon_recycled",
        DeserializeFromJson_ser_deser_world_w_anon_recycled
    },
    {
        "ser_deser_restore_1_entity_to_empty_table",
        DeserializeFromJson_ser_deser_restore_1_entity_to_empty_table
    },
    {
        "ser_deser_restore_1_entity_to_non_empty_table",
        DeserializeFromJson_ser_deser_restore_1_entity_to_non_empty_table
    },
    {
        "ser_deser_restore_1_anon_entity_to_empty_table",
        DeserializeFromJson_ser_deser_restore_1_anon_entity_to_empty_table
    },
    {
        "ser_deser_restore_1_anon_entity_to_non_empty_table",
        DeserializeFromJson_ser_deser_restore_1_anon_entity_to_non_empty_table
    },
    {
        "ser_deser_restore_1_deleted_entity_to_empty_table",
        DeserializeFromJson_ser_deser_restore_1_deleted_entity_to_empty_table
    },
    {
        "ser_deser_restore_1_deleted_entity_to_non_empty_table",
        DeserializeFromJson_ser_deser_restore_1_deleted_entity_to_non_empty_table
    },
    {
        "ser_deser_restore_1_deleted_anon_entity_to_empty_table",
        DeserializeFromJson_ser_deser_restore_1_deleted_anon_entity_to_empty_table
    },
    {
        "ser_deser_restore_1_deleted_anon_entity_to_non_empty_table",
        DeserializeFromJson_ser_deser_restore_1_deleted_anon_entity_to_non_empty_table
    },
    {
        "ser_deser_restore_1_deleted_w_ref",
        DeserializeFromJson_ser_deser_restore_1_deleted_w_ref
    },
    {
        "ser_deser_restore_1_deleted_anon_w_ref",
        DeserializeFromJson_ser_deser_restore_1_deleted_anon_w_ref
    },
    {
        "ser_deser_restore_1_deleted_w_cycle_ref",
        DeserializeFromJson_ser_deser_restore_1_deleted_w_cycle_ref
    },
    {
        "ser_deser_restore_1_deleted_anon_w_cycle_ref",
        DeserializeFromJson_ser_deser_restore_1_deleted_anon_w_cycle_ref
    },
    {
        "ser_deser_restore_1_deleted_w_recycled",
        DeserializeFromJson_ser_deser_restore_1_deleted_w_recycled
    },
    {
        "ser_deser_restore_1_deleted_anon_w_recycled",
        DeserializeFromJson_ser_deser_restore_1_deleted_anon_w_recycled
    },
    {
        "ser_deser_on_set_3_entities",
        DeserializeFromJson_ser_deser_on_set_3_entities
    },
    {
        "ser_deser_on_set_3_entities_2_restored",
        DeserializeFromJson_ser_deser_on_set_3_entities_2_restored
    },
    {
        "ser_deser_on_set_3_entities_1_restored",
        DeserializeFromJson_ser_deser_on_set_3_entities_1_restored
    },
    {
        "ser_deser_3_entities_after_remove_all",
        DeserializeFromJson_ser_deser_3_entities_after_remove_all
    },
    {
        "ser_deser_3_entities_after_delete_with",
        DeserializeFromJson_ser_deser_3_entities_after_delete_with
    },
    {
        "ser_deser_w_hooks",
        DeserializeFromJson_ser_deser_w_hooks
    },
    {
        "ser_deser_large_data",
        DeserializeFromJson_ser_deser_large_data
    },
    {
        "ser_deser_different_component_order",
        DeserializeFromJson_ser_deser_different_component_order
    },
    {
        "ser_deser_no_reflection_data",
        DeserializeFromJson_ser_deser_no_reflection_data
    },
    {
        "ser_deser_no_reflection_data_strict",
        DeserializeFromJson_ser_deser_no_reflection_data_strict
    },
    {
        "ser_deser_value_for_tag",
        DeserializeFromJson_ser_deser_value_for_tag
    },
    {
        "ser_deser_value_for_tag_strict",
        DeserializeFromJson_ser_deser_value_for_tag_strict
    },
    {
        "ser_deser_value_for_non_existing",
        DeserializeFromJson_ser_deser_value_for_non_existing
    },
    {
        "ser_deser_value_for_non_existing_strict",
        DeserializeFromJson_ser_deser_value_for_non_existing_strict
    },
    {
        "ser_deser_cpp_typename",
        DeserializeFromJson_ser_deser_cpp_typename
    },
    {
        "ser_deser_cpp_template",
        DeserializeFromJson_ser_deser_cpp_template
    },
    {
        "ser_deser_cpp_template_1_param",
        DeserializeFromJson_ser_deser_cpp_template_1_param
    },
    {
        "ser_deser_cpp_template_n_params",
        DeserializeFromJson_ser_deser_cpp_template_n_params
    },
    {
        "ser_deser_cpp_template_nested",
        DeserializeFromJson_ser_deser_cpp_template_nested
    },
    {
        "ser_deser_cpp_template_n_params_nested",
        DeserializeFromJson_ser_deser_cpp_template_n_params_nested
    },
    {
        "ser_deser_long_name",
        DeserializeFromJson_ser_deser_long_name
    },
    {
        "ser_deser_long_name_256_chars",
        DeserializeFromJson_ser_deser_long_name_256_chars
    },
    {
        "ser_deser_w_alerts",
        DeserializeFromJson_ser_deser_w_alerts
    },
    {
        "ser_deser_w_alerts_w_progress",
        DeserializeFromJson_ser_deser_w_alerts_w_progress
    },
    {
        "ser_deser_struct",
        DeserializeFromJson_ser_deser_struct
    },
    {
        "ser_deser_struct_no_member_entities",
        DeserializeFromJson_ser_deser_struct_no_member_entities
    },
    {
        "ser_deser_anon_w_same_id_as_existing_named",
        DeserializeFromJson_ser_deser_anon_w_same_id_as_existing_named
    },
    {
        "ser_deser_named_to_different_table",
        DeserializeFromJson_ser_deser_named_to_different_table
    },
    {
        "ser_deser_named_child_to_different_table",
        DeserializeFromJson_ser_deser_named_child_to_different_table
    },
    {
        "ser_deser_with_child_tgt",
        DeserializeFromJson_ser_deser_with_child_tgt
    },
    {
        "ser_deser_with_child_tgt_no_child",
        DeserializeFromJson_ser_deser_with_child_tgt_no_child
    },
    {
        "ser_deser_prefab_instance_w_named_children",
        DeserializeFromJson_ser_deser_prefab_instance_w_named_children
    },
    {
        "ser_deser_prefab_instance_w_named_children_parent_component",
        DeserializeFromJson_ser_deser_prefab_instance_w_named_children_parent_component
    },
    {
        "ser_deser_prefab_w_enum_constant_override",
        DeserializeFromJson_ser_deser_prefab_w_enum_constant_override
    },
    {
        "ser_deser_prefab_w_enum_constant_override_2",
        DeserializeFromJson_ser_deser_prefab_w_enum_constant_override_2
    },
    {
        "deser_invalid_entity_name",
        DeserializeFromJson_deser_invalid_entity_name
    },
    {
        "deser_unknown_component_w_spaces",
        DeserializeFromJson_deser_unknown_component_w_spaces
    },
    {
        "deser_unknown_component_no_spaces",
        DeserializeFromJson_deser_unknown_component_no_spaces
    },
    {
        "deser_unknown_component_w_spaces_strict",
        DeserializeFromJson_deser_unknown_component_w_spaces_strict
    },
    {
        "deser_unknown_component_no_spaces_strict",
        DeserializeFromJson_deser_unknown_component_no_spaces_strict
    },
    {
        "deser_unknown_member",
        DeserializeFromJson_deser_unknown_member
    },
    {
        "deser_valid_after_unknown_member",
        DeserializeFromJson_deser_valid_after_unknown_member
    },
    {
        "deser_unknown_member_w_strict",
        DeserializeFromJson_deser_unknown_member_w_strict
    },
    {
        "deser_pretty_printed_identifier_pair",
        DeserializeFromJson_deser_pretty_printed_identifier_pair
    },
    {
        "ser_deser_alias",
        DeserializeFromJson_ser_deser_alias
    },
    {
        "ser_deser_dont_fragment_pair_w_component",
        DeserializeFromJson_ser_deser_dont_fragment_pair_w_component
    },
    {
        "ser_deser_dont_fragment_tag",
        DeserializeFromJson_ser_deser_dont_fragment_tag
    },
    {
        "ser_deser_dont_fragment_component",
        DeserializeFromJson_ser_deser_dont_fragment_component
    },
    {
        "ser_deser_dont_fragment_pair_multi_target",
        DeserializeFromJson_ser_deser_dont_fragment_pair_multi_target
    },
    {
        "ser_deser_dont_fragment_component_pair",
        DeserializeFromJson_ser_deser_dont_fragment_component_pair
    },
    {
        "ser_deser_dont_fragment_tag_removes_stale",
        DeserializeFromJson_ser_deser_dont_fragment_tag_removes_stale
    },
    {
        "map_i64_i32",
        DeserializeFromJson_map_i64_i32
    },
    {
        "map_i64_string",
        DeserializeFromJson_map_i64_string
    },
    {
        "map_entity_i32",
        DeserializeFromJson_map_entity_i32
    },
    {
        "map_i64_struct",
        DeserializeFromJson_map_i64_struct
    },
    {
        "map_empty",
        DeserializeFromJson_map_empty
    },
    {
        "map_into_populated",
        DeserializeFromJson_map_into_populated
    },
    {
        "struct_w_map_i64_i32",
        DeserializeFromJson_struct_w_map_i64_i32
    },
    {
        "map_bool_i32",
        DeserializeFromJson_map_bool_i32
    },
    {
        "map_char_i32",
        DeserializeFromJson_map_char_i32
    },
    {
        "map_u64_i32",
        DeserializeFromJson_map_u64_i32
    },
    {
        "map_i32_i32_negative_key",
        DeserializeFromJson_map_i32_i32_negative_key
    },
    {
        "map_i64_i32_negative_key",
        DeserializeFromJson_map_i64_i32_negative_key
    },
    {
        "map_enum_i32",
        DeserializeFromJson_map_enum_i32
    },
    {
        "map_bitmask_i32",
        DeserializeFromJson_map_bitmask_i32
    },
    {
        "map_id_pair_i32",
        DeserializeFromJson_map_id_pair_i32
    },
    {
        "map_i64_enum_underlying_i8",
        DeserializeFromJson_map_i64_enum_underlying_i8
    },
    {
        "map_i64_enum_underlying_i16",
        DeserializeFromJson_map_i64_enum_underlying_i16
    },
    {
        "map_i64_enum_underlying_i32",
        DeserializeFromJson_map_i64_enum_underlying_i32
    },
    {
        "value_bool",
        DeserializeFromJson_value_bool
    },
    {
        "value_u16",
        DeserializeFromJson_value_u16
    },
    {
        "value_i64",
        DeserializeFromJson_value_i64
    },
    {
        "value_f64",
        DeserializeFromJson_value_f64
    },
    {
        "value_string",
        DeserializeFromJson_value_string
    },
    {
        "value_entity",
        DeserializeFromJson_value_entity
    },
    {
        "value_enum",
        DeserializeFromJson_value_enum
    },
    {
        "value_bitmask",
        DeserializeFromJson_value_bitmask
    },
    {
        "value_struct",
        DeserializeFromJson_value_struct
    },
    {
        "value_array",
        DeserializeFromJson_value_array
    },
    {
        "value_vector",
        DeserializeFromJson_value_vector
    },
    {
        "value_map",
        DeserializeFromJson_value_map
    },
    {
        "value_assign_same_type",
        DeserializeFromJson_value_assign_same_type
    },
    {
        "value_assign_different_type",
        DeserializeFromJson_value_assign_different_type
    },
    {
        "struct_w_value",
        DeserializeFromJson_struct_w_value
    },
    {
        "value_unknown_type",
        DeserializeFromJson_value_unknown_type
    },
    {
        "value_unknown_type_strict",
        DeserializeFromJson_value_unknown_type_strict
    },
    {
        "entity_unknown_component_truncated_nested_value",
        DeserializeFromJson_entity_unknown_component_truncated_nested_value
    },
    {
        "entity_pair_target_id_zero",
        DeserializeFromJson_entity_pair_target_id_zero
    },
    {
        "entity_tag_id_zero",
        DeserializeFromJson_entity_tag_id_zero
    },
    {
        "entity_parent_id_zero",
        DeserializeFromJson_entity_parent_id_zero
    },
    {
        "entity_component_id_zero",
        DeserializeFromJson_entity_component_id_zero
    },
    {
        "entity_pair_rel_id_zero",
        DeserializeFromJson_entity_pair_rel_id_zero
    },
    {
        "entity_component_pair_id_zero",
        DeserializeFromJson_entity_component_pair_id_zero
    },
    {
        "entity_large_pair_relationship_name",
        DeserializeFromJson_entity_large_pair_relationship_name
    },
    {
        "struct_unknown_member_nested_large_string",
        DeserializeFromJson_struct_unknown_member_nested_large_string
    },
    {
        "entity_tag_id_generation_only",
        DeserializeFromJson_entity_tag_id_generation_only
    },
    {
        "entity_tag_id_w_flags",
        DeserializeFromJson_entity_tag_id_w_flags
    },
    {
        "world_negative_entity_id",
        DeserializeFromJson_world_negative_entity_id
    },
    {
        "entity_parent_is_self",
        DeserializeFromJson_entity_parent_is_self
    },
    {
        "entity_childof_pair_is_self",
        DeserializeFromJson_entity_childof_pair_is_self
    },
    {
        "entity_parent_is_child",
        DeserializeFromJson_entity_parent_is_child
    },
    {
        "entity_wildcard_parent",
        DeserializeFromJson_entity_wildcard_parent
    },
    {
        "entity_wildcard_tag",
        DeserializeFromJson_entity_wildcard_tag
    },
    {
        "entity_wildcard_pair_target",
        DeserializeFromJson_entity_wildcard_pair_target
    },
    {
        "entity_wildcard_component",
        DeserializeFromJson_entity_wildcard_component
    },
    {
        "ser_deser_pretty_value",
        DeserializeFromJson_ser_deser_pretty_value
    },
    {
        "ser_deser_pretty_entity",
        DeserializeFromJson_ser_deser_pretty_entity
    },
    {
        "ser_deser_pretty_world",
        DeserializeFromJson_ser_deser_pretty_world
    },
    {
        "large_string_w_unknown_escape_no_leak",
        DeserializeFromJson_large_string_w_unknown_escape_no_leak
    },
    {
        "large_string_unterminated_no_leak",
        DeserializeFromJson_large_string_unterminated_no_leak
    },
    {
        "large_string_to_int_no_leak",
        DeserializeFromJson_large_string_to_int_no_leak
    },
    {
        "large_member_name_strict_no_leak",
        DeserializeFromJson_large_member_name_strict_no_leak
    },
    {
        "entity_large_name_w_unknown_escape_no_leak",
        DeserializeFromJson_entity_large_name_w_unknown_escape_no_leak
    },
    {
        "entity_pair_key_w_value_target",
        DeserializeFromJson_entity_pair_key_w_value_target
    },
    {
        "entity_value_pair_component",
        DeserializeFromJson_entity_value_pair_component
    },
    {
        "entity_value_pair_tag",
        DeserializeFromJson_entity_value_pair_tag
    },
    {
        "ser_deser_value_pair_component",
        DeserializeFromJson_ser_deser_value_pair_component
    },
    {
        "entity_replace_components_of_component_in_use",
        DeserializeFromJson_entity_replace_components_of_component_in_use
    },
    {
        "entity_remove_components_from_builtin_entity",
        DeserializeFromJson_entity_remove_components_from_builtin_entity
    },
    {
        "entity_skip_identifier_name_component",
        DeserializeFromJson_entity_skip_identifier_name_component
    },
    {
        "entity_tag_w_id_of_next_recycled_entity",
        DeserializeFromJson_entity_tag_w_id_of_next_recycled_entity
    },
    {
        "entity_skip_component_wo_reflection",
        DeserializeFromJson_entity_skip_component_wo_reflection
    },
    {
        "entity_tag_w_invalid_id_bits",
        DeserializeFromJson_entity_tag_w_invalid_id_bits
    },
    {
        "entity_w_24_bit_version",
        DeserializeFromJson_entity_w_24_bit_version
    },
    {
        "struct_malformed_json",
        DeserializeFromJson_struct_malformed_json
    },
    {
        "error_position_in_desc_expr",
        DeserializeFromJson_error_position_in_desc_expr
    },
    {
        "entity_pair_isa_self",
        DeserializeFromJson_entity_pair_isa_self
    },
    {
        "entity_pair_isa_indirect_cycle",
        DeserializeFromJson_entity_pair_isa_indirect_cycle
    },
    {
        "entity_component_isa_self",
        DeserializeFromJson_entity_component_isa_self
    },
    {
        "entity_rename_builtin",
        DeserializeFromJson_entity_rename_builtin
    },
    {
        "entity_remove_ordered_children_w_parent_children",
        DeserializeFromJson_entity_remove_ordered_children_w_parent_children
    },
    {
        "world_map_type",
        DeserializeFromJson_world_map_type
    },
    {
        "world_from_json_struct_member_type_not_a_type",
        DeserializeFromJson_world_from_json_struct_member_type_not_a_type
    },
    {
        "world_from_json_enum_in_use",
        DeserializeFromJson_world_from_json_enum_in_use
    },
    {
        "entity_tag_path_many_empty_elems",
        DeserializeFromJson_entity_tag_path_many_empty_elems
    },
    {
        "world_from_json_component_change_layout_in_use",
        DeserializeFromJson_world_from_json_component_change_layout_in_use
    },
    {
        "world_from_json_type_kind_wo_kind_component",
        DeserializeFromJson_world_from_json_type_kind_wo_kind_component
    },
    {
        "entity_component_invalid_size_alignment",
        DeserializeFromJson_entity_component_invalid_size_alignment
    },
    {
        "entity_pair_target_unparsable",
        DeserializeFromJson_entity_pair_target_unparsable
    },
    {
        "entity_vector_type_kind_w_rejected_kind_component",
        DeserializeFromJson_entity_vector_type_kind_w_rejected_kind_component
    },
    {
        "world_from_json_ondelete_invalid_target_in_use",
        DeserializeFromJson_world_from_json_ondelete_invalid_target_in_use
    },
    {
        "entity_struct_type_kind_w_rejected_kind_component",
        DeserializeFromJson_entity_struct_type_kind_w_rejected_kind_component
    },
    {
        "entity_vector_type_kind_w_unparsable_kind_component",
        DeserializeFromJson_entity_vector_type_kind_w_unparsable_kind_component
    },
    {
        "entity_vector_type_kind_w_partially_parsed_kind_component",
        DeserializeFromJson_entity_vector_type_kind_w_partially_parsed_kind_component
    },
    {
        "world_from_json_enum_on_tag_in_use",
        DeserializeFromJson_world_from_json_enum_on_tag_in_use
    },
    {
        "entity_struct_type_kind_w_member_wo_type",
        DeserializeFromJson_entity_struct_type_kind_w_member_wo_type
    },
    {
        "entity_enum_underlying_type_not_alive",
        DeserializeFromJson_entity_enum_underlying_type_not_alive
    },
    {
        "world_from_json_restore_keeps_component_of_vector_element_type",
        DeserializeFromJson_world_from_json_restore_keeps_component_of_vector_element_type
    },
    {
        "world_from_json_struct_on_component_in_use",
        DeserializeFromJson_world_from_json_struct_on_component_in_use
    },
    {
        "entity_struct_type_kind_w_nested_struct_w_member_of_own_type",
        DeserializeFromJson_entity_struct_type_kind_w_nested_struct_w_member_of_own_type
    },
    {
        "entity_struct_member_type_not_alive",
        DeserializeFromJson_entity_struct_member_type_not_alive
    },
    {
        "entity_opaque_as_type_not_alive",
        DeserializeFromJson_entity_opaque_as_type_not_alive
    },
    {
        "entity_component_w_on_replace_hook",
        DeserializeFromJson_entity_component_w_on_replace_hook
    },
    {
        "entity_vector_type_kind_w_invalid_element_type",
        DeserializeFromJson_entity_vector_type_kind_w_invalid_element_type
    },
    {
        "entity_parent_component_self",
        DeserializeFromJson_entity_parent_component_self
    },
    {
        "entity_parent_component_child",
        DeserializeFromJson_entity_parent_component_child
    },
    {
        "struct_w_shorter_vector",
        DeserializeFromJson_struct_w_shorter_vector
    }
};

bake_test_case SerializeToJson_testcases[] = {
    {
        "struct_string_w_control_char",
        SerializeToJson_struct_string_w_control_char
    },
    {
        "struct_char_w_control_char",
        SerializeToJson_struct_char_w_control_char
    },
    {
        "struct_entity_w_control_char",
        SerializeToJson_struct_entity_w_control_char
    },
    {
        "struct_uptr_large",
        SerializeToJson_struct_uptr_large
    },
    {
        "struct_i64_large",
        SerializeToJson_struct_i64_large
    },
    {
        "i64_min_roundtrip",
        SerializeToJson_i64_min_roundtrip
    },
    {
        "enum_negative_constant",
        SerializeToJson_enum_negative_constant
    },
    {
        "struct_bool",
        SerializeToJson_struct_bool
    },
    {
        "struct_byte",
        SerializeToJson_struct_byte
    },
    {
        "struct_char",
        SerializeToJson_struct_char
    },
    {
        "struct_i8",
        SerializeToJson_struct_i8
    },
    {
        "struct_i16",
        SerializeToJson_struct_i16
    },
    {
        "struct_i32",
        SerializeToJson_struct_i32
    },
    {
        "struct_i64",
        SerializeToJson_struct_i64
    },
    {
        "struct_iptr",
        SerializeToJson_struct_iptr
    },
    {
        "struct_u8",
        SerializeToJson_struct_u8
    },
    {
        "struct_u16",
        SerializeToJson_struct_u16
    },
    {
        "struct_u32",
        SerializeToJson_struct_u32
    },
    {
        "struct_u64",
        SerializeToJson_struct_u64
    },
    {
        "struct_uptr",
        SerializeToJson_struct_uptr
    },
    {
        "struct_float",
        SerializeToJson_struct_float
    },
    {
        "struct_double",
        SerializeToJson_struct_double
    },
    {
        "struct_string",
        SerializeToJson_struct_string
    },
    {
        "struct_entity",
        SerializeToJson_struct_entity
    },
    {
        "struct_entity_0",
        SerializeToJson_struct_entity_0
    },
    {
        "struct_entity_10k",
        SerializeToJson_struct_entity_10k
    },
    {
        "struct_entity_after_float",
        SerializeToJson_struct_entity_after_float
    },
    {
        "struct_id",
        SerializeToJson_struct_id
    },
    {
        "struct_float_nan",
        SerializeToJson_struct_float_nan
    },
    {
        "struct_float_inf",
        SerializeToJson_struct_float_inf
    },
    {
        "struct_double_nan",
        SerializeToJson_struct_double_nan
    },
    {
        "struct_double_inf",
        SerializeToJson_struct_double_inf
    },
    {
        "struct_double_large",
        SerializeToJson_struct_double_large
    },
    {
        "struct_double_large_e",
        SerializeToJson_struct_double_large_e
    },
    {
        "struct_float_shortest",
        SerializeToJson_struct_float_shortest
    },
    {
        "struct_double_shortest",
        SerializeToJson_struct_double_shortest
    },
    {
        "struct_float_roundtrip",
        SerializeToJson_struct_float_roundtrip
    },
    {
        "struct_double_roundtrip",
        SerializeToJson_struct_double_roundtrip
    },
    {
        "struct_enum",
        SerializeToJson_struct_enum
    },
    {
        "struct_bitmask",
        SerializeToJson_struct_bitmask
    },
    {
        "struct_i32_i32",
        SerializeToJson_struct_i32_i32
    },
    {
        "struct_nested_i32",
        SerializeToJson_struct_nested_i32
    },
    {
        "struct_nested_i32_i32",
        SerializeToJson_struct_nested_i32_i32
    },
    {
        "struct_2_nested_i32_i32",
        SerializeToJson_struct_2_nested_i32_i32
    },
    {
        "struct_i32_array_3",
        SerializeToJson_struct_i32_array_3
    },
    {
        "struct_struct_i32_array_3",
        SerializeToJson_struct_struct_i32_array_3
    },
    {
        "struct_struct_i32_i32_array_3",
        SerializeToJson_struct_struct_i32_i32_array_3
    },
    {
        "struct_w_array_type_i32_i32",
        SerializeToJson_struct_w_array_type_i32_i32
    },
    {
        "struct_w_2_array_type_i32_i32",
        SerializeToJson_struct_w_2_array_type_i32_i32
    },
    {
        "struct_partial",
        SerializeToJson_struct_partial
    },
    {
        "array_i32_3",
        SerializeToJson_array_i32_3
    },
    {
        "array_struct_i32_i32",
        SerializeToJson_array_struct_i32_i32
    },
    {
        "array_array_i32_3",
        SerializeToJson_array_array_i32_3
    },
    {
        "vector_i32_3",
        SerializeToJson_vector_i32_3
    },
    {
        "vector_struct_i32_i32",
        SerializeToJson_vector_struct_i32_i32
    },
    {
        "vector_array_i32_3",
        SerializeToJson_vector_array_i32_3
    },
    {
        "enum_underlying_i8",
        SerializeToJson_enum_underlying_i8
    },
    {
        "enum_underlying_i16",
        SerializeToJson_enum_underlying_i16
    },
    {
        "enum_underlying_i32",
        SerializeToJson_enum_underlying_i32
    },
    {
        "enum_underlying_i64",
        SerializeToJson_enum_underlying_i64
    },
    {
        "enum_underlying_iptr",
        SerializeToJson_enum_underlying_iptr
    },
    {
        "enum_underlying_u8",
        SerializeToJson_enum_underlying_u8
    },
    {
        "enum_underlying_u16",
        SerializeToJson_enum_underlying_u16
    },
    {
        "enum_underlying_u32",
        SerializeToJson_enum_underlying_u32
    },
    {
        "enum_underlying_u64",
        SerializeToJson_enum_underlying_u64
    },
    {
        "enum_underlying_uptr",
        SerializeToJson_enum_underlying_uptr
    },
    {
        "serialize_from_stage",
        SerializeToJson_serialize_from_stage
    },
    {
        "map_i64_i32_1",
        SerializeToJson_map_i64_i32_1
    },
    {
        "map_i64_i32_3",
        SerializeToJson_map_i64_i32_3
    },
    {
        "map_i64_string",
        SerializeToJson_map_i64_string
    },
    {
        "map_entity_i32",
        SerializeToJson_map_entity_i32
    },
    {
        "map_i64_struct",
        SerializeToJson_map_i64_struct
    },
    {
        "map_empty",
        SerializeToJson_map_empty
    },
    {
        "map_uninitialized",
        SerializeToJson_map_uninitialized
    },
    {
        "struct_w_map_i64_i32",
        SerializeToJson_struct_w_map_i64_i32
    },
    {
        "map_bool_i32",
        SerializeToJson_map_bool_i32
    },
    {
        "map_char_i32",
        SerializeToJson_map_char_i32
    },
    {
        "map_u64_i32",
        SerializeToJson_map_u64_i32
    },
    {
        "map_i32_i32_negative_key",
        SerializeToJson_map_i32_i32_negative_key
    },
    {
        "map_enum_i32",
        SerializeToJson_map_enum_i32
    },
    {
        "map_enum_i32_invalid_key",
        SerializeToJson_map_enum_i32_invalid_key
    },
    {
        "map_bitmask_i32",
        SerializeToJson_map_bitmask_i32
    },
    {
        "map_id_pair_i32",
        SerializeToJson_map_id_pair_i32
    },
    {
        "map_i64_enum_underlying_i8",
        SerializeToJson_map_i64_enum_underlying_i8
    },
    {
        "map_i64_enum_underlying_i16",
        SerializeToJson_map_i64_enum_underlying_i16
    },
    {
        "map_i64_enum_underlying_i32",
        SerializeToJson_map_i64_enum_underlying_i32
    },
    {
        "value_bool",
        SerializeToJson_value_bool
    },
    {
        "value_u16",
        SerializeToJson_value_u16
    },
    {
        "value_i64",
        SerializeToJson_value_i64
    },
    {
        "value_f64",
        SerializeToJson_value_f64
    },
    {
        "value_string",
        SerializeToJson_value_string
    },
    {
        "value_entity",
        SerializeToJson_value_entity
    },
    {
        "value_enum",
        SerializeToJson_value_enum
    },
    {
        "value_struct",
        SerializeToJson_value_struct
    },
    {
        "value_array",
        SerializeToJson_value_array
    },
    {
        "value_vector",
        SerializeToJson_value_vector
    },
    {
        "value_map",
        SerializeToJson_value_map
    },
    {
        "struct_w_value",
        SerializeToJson_struct_w_value
    },
    {
        "value_roundtrip",
        SerializeToJson_value_roundtrip
    },
    {
        "value_deleted_type",
        SerializeToJson_value_deleted_type
    },
    {
        "ecs_struct_1_member",
        SerializeToJson_ecs_struct_1_member
    },
    {
        "ecs_struct_2_members",
        SerializeToJson_ecs_struct_2_members
    },
    {
        "ecs_struct_3_members",
        SerializeToJson_ecs_struct_3_members
    },
    {
        "pretty_struct",
        SerializeToJson_pretty_struct
    },
    {
        "pretty_nested",
        SerializeToJson_pretty_nested
    },
    {
        "pretty_empty_scopes",
        SerializeToJson_pretty_empty_scopes
    },
    {
        "pretty_string_w_special_chars",
        SerializeToJson_pretty_string_w_special_chars
    },
    {
        "pretty_already_pretty",
        SerializeToJson_pretty_already_pretty
    },
    {
        "pretty_scalar",
        SerializeToJson_pretty_scalar
    },
    {
        "pretty_null",
        SerializeToJson_pretty_null
    },
    {
        "value_build_info_null_lists",
        SerializeToJson_value_build_info_null_lists
    },
    {
        "value_build_info_empty_lists",
        SerializeToJson_value_build_info_empty_lists
    }
};

bake_test_case SerializeEntityToJson_testcases[] = {
    {
        "serialize_more_than_256_components",
        SerializeEntityToJson_serialize_more_than_256_components
    },
    {
        "serialize_empty",
        SerializeEntityToJson_serialize_empty
    },
    {
        "serialize_w_name",
        SerializeEntityToJson_serialize_w_name
    },
    {
        "serialize_w_name_1_tag",
        SerializeEntityToJson_serialize_w_name_1_tag
    },
    {
        "serialize_w_name_2_tags",
        SerializeEntityToJson_serialize_w_name_2_tags
    },
    {
        "serialize_w_name_1_pair",
        SerializeEntityToJson_serialize_w_name_1_pair
    },
    {
        "serialize_w_base",
        SerializeEntityToJson_serialize_w_base
    },
    {
        "serialize_w_base_w_type_info",
        SerializeEntityToJson_serialize_w_base_w_type_info
    },
    {
        "serialize_w_base_dont_inherit_tag",
        SerializeEntityToJson_serialize_w_base_dont_inherit_tag
    },
    {
        "serialize_w_base_dont_inherit_component",
        SerializeEntityToJson_serialize_w_base_dont_inherit_component
    },
    {
        "serialize_w_base_dont_inherit_pair",
        SerializeEntityToJson_serialize_w_base_dont_inherit_pair
    },
    {
        "serialize_w_2_base",
        SerializeEntityToJson_serialize_w_2_base
    },
    {
        "serialize_component_w_base",
        SerializeEntityToJson_serialize_component_w_base
    },
    {
        "serialize_component_w_base_no_reflection_data",
        SerializeEntityToJson_serialize_component_w_base_no_reflection_data
    },
    {
        "serialize_component_w_base_w_owned",
        SerializeEntityToJson_serialize_component_w_base_w_owned
    },
    {
        "serialize_component_w_base_w_owned_no_reflection_data",
        SerializeEntityToJson_serialize_component_w_base_w_owned_no_reflection_data
    },
    {
        "serialize_component_w_base_w_owned_override",
        SerializeEntityToJson_serialize_component_w_base_w_owned_override
    },
    {
        "serialize_component_w_base_w_owned_no_reflection_data_override",
        SerializeEntityToJson_serialize_component_w_base_w_owned_no_reflection_data_override
    },
    {
        "serialize_component_tag_pair_w_all_inherit_kinds",
        SerializeEntityToJson_serialize_component_tag_pair_w_all_inherit_kinds
    },
    {
        "serialize_component_tag_pair_w_manual_override",
        SerializeEntityToJson_serialize_component_tag_pair_w_manual_override
    },
    {
        "serialize_w_nested_base",
        SerializeEntityToJson_serialize_w_nested_base
    },
    {
        "serialize_w_1_component",
        SerializeEntityToJson_serialize_w_1_component
    },
    {
        "serialize_w_2_components",
        SerializeEntityToJson_serialize_w_2_components
    },
    {
        "serialize_w_primitive_component",
        SerializeEntityToJson_serialize_w_primitive_component
    },
    {
        "serialize_w_enum_component",
        SerializeEntityToJson_serialize_w_enum_component
    },
    {
        "serialize_w_struct_and_enum_component",
        SerializeEntityToJson_serialize_w_struct_and_enum_component
    },
    {
        "serialize_w_invalid_enum_component",
        SerializeEntityToJson_serialize_w_invalid_enum_component
    },
    {
        "serialize_w_type_info",
        SerializeEntityToJson_serialize_w_type_info
    },
    {
        "serialize_w_type_info_unit",
        SerializeEntityToJson_serialize_w_type_info_unit
    },
    {
        "serialize_w_type_info_unit_quantity",
        SerializeEntityToJson_serialize_w_type_info_unit_quantity
    },
    {
        "serialize_w_type_info_unit_over",
        SerializeEntityToJson_serialize_w_type_info_unit_over
    },
    {
        "serialize_w_type_info_no_types",
        SerializeEntityToJson_serialize_w_type_info_no_types
    },
    {
        "serialize_w_type_info_no_components",
        SerializeEntityToJson_serialize_w_type_info_no_components
    },
    {
        "serialize_w_label",
        SerializeEntityToJson_serialize_w_label
    },
    {
        "serialize_w_label_no_name",
        SerializeEntityToJson_serialize_w_label_no_name
    },
    {
        "serialize_w_brief",
        SerializeEntityToJson_serialize_w_brief
    },
    {
        "serialize_w_brief_no_brief",
        SerializeEntityToJson_serialize_w_brief_no_brief
    },
    {
        "serialize_w_link",
        SerializeEntityToJson_serialize_w_link
    },
    {
        "serialize_color",
        SerializeEntityToJson_serialize_color
    },
    {
        "serialize_w_doc_w_quotes",
        SerializeEntityToJson_serialize_w_doc_w_quotes
    },
    {
        "serialize_from_core",
        SerializeEntityToJson_serialize_from_core
    },
    {
        "serialize_w_1_alert",
        SerializeEntityToJson_serialize_w_1_alert
    },
    {
        "serialize_w_2_alerts",
        SerializeEntityToJson_serialize_w_2_alerts
    },
    {
        "serialize_w_child_alerts",
        SerializeEntityToJson_serialize_w_child_alerts
    },
    {
        "serialize_w_non_fragmenting_child_alerts",
        SerializeEntityToJson_serialize_w_non_fragmenting_child_alerts
    },
    {
        "serialize_w_severity_filter_alert",
        SerializeEntityToJson_serialize_w_severity_filter_alert
    },
    {
        "serialize_w_alerts_not_imported",
        SerializeEntityToJson_serialize_w_alerts_not_imported
    },
    {
        "serialize_w_alerts_no_message",
        SerializeEntityToJson_serialize_w_alerts_no_message
    },
    {
        "serialize_refs_childof",
        SerializeEntityToJson_serialize_refs_childof
    },
    {
        "serialize_refs_custom",
        SerializeEntityToJson_serialize_refs_custom
    },
    {
        "serialize_refs_wildcard",
        SerializeEntityToJson_serialize_refs_wildcard
    },
    {
        "serialize_matches_query",
        SerializeEntityToJson_serialize_matches_query
    },
    {
        "serialize_no_matches",
        SerializeEntityToJson_serialize_no_matches
    },
    {
        "serialize_id_recycled",
        SerializeEntityToJson_serialize_id_recycled
    },
    {
        "serialize_union_target",
        SerializeEntityToJson_serialize_union_target
    },
    {
        "serialize_union_target_recycled",
        SerializeEntityToJson_serialize_union_target_recycled
    },
    {
        "serialize_anonymous_w_builtin",
        SerializeEntityToJson_serialize_anonymous_w_builtin
    },
    {
        "serialize_named_w_builtin",
        SerializeEntityToJson_serialize_named_w_builtin
    },
    {
        "serialize_named_child_w_builtin",
        SerializeEntityToJson_serialize_named_child_w_builtin
    },
    {
        "serialize_named_child_w_builtin_w_type_info",
        SerializeEntityToJson_serialize_named_child_w_builtin_w_type_info
    },
    {
        "serialize_from_stage",
        SerializeEntityToJson_serialize_from_stage
    },
    {
        "serialize_sparse",
        SerializeEntityToJson_serialize_sparse
    },
    {
        "serialize_sparse_pair",
        SerializeEntityToJson_serialize_sparse_pair
    },
    {
        "serialize_sparse_mixed",
        SerializeEntityToJson_serialize_sparse_mixed
    },
    {
        "serialize_sparse_inherited",
        SerializeEntityToJson_serialize_sparse_inherited
    },
    {
        "serialize_sparse_inherited_pair",
        SerializeEntityToJson_serialize_sparse_inherited_pair
    },
    {
        "serialize_sparse_inherited_mixed",
        SerializeEntityToJson_serialize_sparse_inherited_mixed
    },
    {
        "serialize_sparse_w_type_info",
        SerializeEntityToJson_serialize_sparse_w_type_info
    },
    {
        "serialize_sparse_tag",
        SerializeEntityToJson_serialize_sparse_tag
    },
    {
        "serialize_sparse_tag_simple",
        SerializeEntityToJson_serialize_sparse_tag_simple
    },
    {
        "serialize_sparse_pair_tag",
        SerializeEntityToJson_serialize_sparse_pair_tag
    },
    {
        "serialize_dont_fragment_tag_w_type_info",
        SerializeEntityToJson_serialize_dont_fragment_tag_w_type_info
    },
    {
        "serialize_dont_fragment_pair_tag_w_type_info",
        SerializeEntityToJson_serialize_dont_fragment_pair_tag_w_type_info
    },
    {
        "serialize_dont_fragment_tag",
        SerializeEntityToJson_serialize_dont_fragment_tag
    },
    {
        "serialize_dont_fragment_pair",
        SerializeEntityToJson_serialize_dont_fragment_pair
    },
    {
        "serialize_dont_fragment_pair_multi_target",
        SerializeEntityToJson_serialize_dont_fragment_pair_multi_target
    },
    {
        "serialize_dont_fragment_pair_multi_rel",
        SerializeEntityToJson_serialize_dont_fragment_pair_multi_rel
    },
    {
        "serialize_dont_fragment_component",
        SerializeEntityToJson_serialize_dont_fragment_component
    },
    {
        "serialize_dont_fragment_component_pair",
        SerializeEntityToJson_serialize_dont_fragment_component_pair
    },
    {
        "serialize_dont_fragment_component_pair_multi_target",
        SerializeEntityToJson_serialize_dont_fragment_component_pair_multi_target
    },
    {
        "serialize_dont_fragment_component_w_type_info",
        SerializeEntityToJson_serialize_dont_fragment_component_w_type_info
    },
    {
        "serialize_auto_override_w_inherited",
        SerializeEntityToJson_serialize_auto_override_w_inherited
    },
    {
        "serialize_auto_override",
        SerializeEntityToJson_serialize_auto_override
    },
    {
        "serialize_auto_override_pair",
        SerializeEntityToJson_serialize_auto_override_pair
    },
    {
        "serialize_auto_override_fullpath",
        SerializeEntityToJson_serialize_auto_override_fullpath
    },
    {
        "serialize_auto_override_pair_fullpath",
        SerializeEntityToJson_serialize_auto_override_pair_fullpath
    },
    {
        "serialize_toggle",
        SerializeEntityToJson_serialize_toggle
    },
    {
        "serialize_toggle_pair",
        SerializeEntityToJson_serialize_toggle_pair
    },
    {
        "serialize_null_doc_name",
        SerializeEntityToJson_serialize_null_doc_name
    },
    {
        "serialize_base_w_invalid_component",
        SerializeEntityToJson_serialize_base_w_invalid_component
    },
    {
        "serialize_w_blacklist",
        SerializeEntityToJson_serialize_w_blacklist
    },
    {
        "serialize_w_allow_blacklist",
        SerializeEntityToJson_serialize_w_allow_blacklist
    },
    {
        "serialize_w_partial_blacklist",
        SerializeEntityToJson_serialize_w_partial_blacklist
    },
    {
        "serialize_value_pair",
        SerializeEntityToJson_serialize_value_pair
    },
    {
        "serialize_value_pair_component",
        SerializeEntityToJson_serialize_value_pair_component
    },
    {
        "serialize_parent_component",
        SerializeEntityToJson_serialize_parent_component
    },
    {
        "serialize_w_quote_in_name",
        SerializeEntityToJson_serialize_w_quote_in_name
    },
    {
        "serialize_w_backslash_in_name",
        SerializeEntityToJson_serialize_w_backslash_in_name
    },
    {
        "serialize_w_quote_in_parent_name",
        SerializeEntityToJson_serialize_w_quote_in_parent_name
    },
    {
        "serialize_w_quote_in_alert_message",
        SerializeEntityToJson_serialize_w_quote_in_alert_message
    },
    {
        "serialize_w_pretty",
        SerializeEntityToJson_serialize_w_pretty
    },
    {
        "serialize_w_pretty_type_info",
        SerializeEntityToJson_serialize_w_pretty_type_info
    },
    {
        "serialize_w_ctrl_chars_in_name",
        SerializeEntityToJson_serialize_w_ctrl_chars_in_name
    },
    {
        "serialize_w_ctrl_chars_in_parent_name",
        SerializeEntityToJson_serialize_w_ctrl_chars_in_parent_name
    },
    {
        "serialize_w_ctrl_chars_in_tag_name",
        SerializeEntityToJson_serialize_w_ctrl_chars_in_tag_name
    },
    {
        "serialize_w_ctrl_chars_in_doc",
        SerializeEntityToJson_serialize_w_ctrl_chars_in_doc
    },
    {
        "serialize_w_quote_in_tag_and_base_name_short_paths",
        SerializeEntityToJson_serialize_w_quote_in_tag_and_base_name_short_paths
    }
};

bake_test_case SerializeIterToJson_testcases[] = {
    {
        "table_different_dont_fragment_components",
        SerializeIterToJson_table_different_dont_fragment_components
    },
    {
        "serialize_1_comps_empty",
        SerializeIterToJson_serialize_1_comps_empty
    },
    {
        "serialize_1_comps_2_ents_same_table",
        SerializeIterToJson_serialize_1_comps_2_ents_same_table
    },
    {
        "serialize_1_tag_2_ents_same_table",
        SerializeIterToJson_serialize_1_tag_2_ents_same_table
    },
    {
        "serialize_2_comps_2_ents_same_table",
        SerializeIterToJson_serialize_2_comps_2_ents_same_table
    },
    {
        "serialize_1_tag_1_comp_2_ents_same_table",
        SerializeIterToJson_serialize_1_tag_1_comp_2_ents_same_table
    },
    {
        "serialize_1_tag_1_comp_4_ents_two_tables",
        SerializeIterToJson_serialize_1_tag_1_comp_4_ents_two_tables
    },
    {
        "serialize_2_comps_1_owned_2_ents",
        SerializeIterToJson_serialize_2_comps_1_owned_2_ents
    },
    {
        "serialize_w_pair_wildcard",
        SerializeIterToJson_serialize_w_pair_wildcard
    },
    {
        "serialize_w_var",
        SerializeIterToJson_serialize_w_var
    },
    {
        "serialize_w_2_vars",
        SerializeIterToJson_serialize_w_2_vars
    },
    {
        "serialize_type_info_1_tags",
        SerializeIterToJson_serialize_type_info_1_tags
    },
    {
        "serialize_type_info_2_tags",
        SerializeIterToJson_serialize_type_info_2_tags
    },
    {
        "serialize_type_info_1_component",
        SerializeIterToJson_serialize_type_info_1_component
    },
    {
        "serialize_type_info_2_components",
        SerializeIterToJson_serialize_type_info_2_components
    },
    {
        "serialize_type_info_1_struct",
        SerializeIterToJson_serialize_type_info_1_struct
    },
    {
        "serialize_type_info_1_component_1_struct",
        SerializeIterToJson_serialize_type_info_1_component_1_struct
    },
    {
        "serialize_type_info_1_component_1_pair_tag",
        SerializeIterToJson_serialize_type_info_1_component_1_pair_tag
    },
    {
        "serialize_type_info_2_structs",
        SerializeIterToJson_serialize_type_info_2_structs
    },
    {
        "serialize_type_info_w_unit",
        SerializeIterToJson_serialize_type_info_w_unit
    },
    {
        "serialize_type_info_w_unit_quantity",
        SerializeIterToJson_serialize_type_info_w_unit_quantity
    },
    {
        "serialize_type_info_w_unit_over",
        SerializeIterToJson_serialize_type_info_w_unit_over
    },
    {
        "serialize_type_info_w_unit_array",
        SerializeIterToJson_serialize_type_info_w_unit_array
    },
    {
        "serialize_w_entity_label",
        SerializeIterToJson_serialize_w_entity_label
    },
    {
        "serialize_w_entity_label_w_str",
        SerializeIterToJson_serialize_w_entity_label_w_str
    },
    {
        "serialize_entity_label_w_newline",
        SerializeIterToJson_serialize_entity_label_w_newline
    },
    {
        "serialize_w_var_labels",
        SerializeIterToJson_serialize_w_var_labels
    },
    {
        "serialize_w_var_component",
        SerializeIterToJson_serialize_w_var_component
    },
    {
        "serialize_w_optional_tag",
        SerializeIterToJson_serialize_w_optional_tag
    },
    {
        "serialize_w_optional_component",
        SerializeIterToJson_serialize_w_optional_component
    },
    {
        "serialize_w_optional_reflected_component",
        SerializeIterToJson_serialize_w_optional_reflected_component
    },
    {
        "serialize_w_inout_filter_tag",
        SerializeIterToJson_serialize_w_inout_filter_tag
    },
    {
        "serialize_w_inout_filter_component",
        SerializeIterToJson_serialize_w_inout_filter_component
    },
    {
        "serialize_w_inout_filter_reflected_component",
        SerializeIterToJson_serialize_w_inout_filter_reflected_component
    },
    {
        "serialize_w_inout_out_tag",
        SerializeIterToJson_serialize_w_inout_out_tag
    },
    {
        "serialize_w_inout_out_component",
        SerializeIterToJson_serialize_w_inout_out_component
    },
    {
        "serialize_w_inout_out_reflected_component",
        SerializeIterToJson_serialize_w_inout_out_reflected_component
    },
    {
        "serialize_component_from_var",
        SerializeIterToJson_serialize_component_from_var
    },
    {
        "serialize_color",
        SerializeIterToJson_serialize_color
    },
    {
        "serialize_ids",
        SerializeIterToJson_serialize_ids
    },
    {
        "serialize_ids_2_entities",
        SerializeIterToJson_serialize_ids_2_entities
    },
    {
        "serialize_anonymous",
        SerializeIterToJson_serialize_anonymous
    },
    {
        "serialize_anonymous_ids",
        SerializeIterToJson_serialize_anonymous_ids
    },
    {
        "serialize_variable_anonymous_no_full_path",
        SerializeIterToJson_serialize_variable_anonymous_no_full_path
    },
    {
        "serialize_variable_anonymous",
        SerializeIterToJson_serialize_variable_anonymous
    },
    {
        "serialize_anonymous_tag",
        SerializeIterToJson_serialize_anonymous_tag
    },
    {
        "serialize_anonymous_component",
        SerializeIterToJson_serialize_anonymous_component
    },
    {
        "serialize_anonymous_pair",
        SerializeIterToJson_serialize_anonymous_pair
    },
    {
        "serialize_invalid_value",
        SerializeIterToJson_serialize_invalid_value
    },
    {
        "serialize_recycled_pair_id",
        SerializeIterToJson_serialize_recycled_pair_id
    },
    {
        "serialize_w_alert",
        SerializeIterToJson_serialize_w_alert
    },
    {
        "serialize_no_this_alert_imported",
        SerializeIterToJson_serialize_no_this_alert_imported
    },
    {
        "serialize_paged_iterator",
        SerializeIterToJson_serialize_paged_iterator
    },
    {
        "serialize_paged_iterator_w_optional_component",
        SerializeIterToJson_serialize_paged_iterator_w_optional_component
    },
    {
        "serialize_paged_iterator_w_optional_tag",
        SerializeIterToJson_serialize_paged_iterator_w_optional_tag
    },
    {
        "serialize_paged_iterator_w_vars",
        SerializeIterToJson_serialize_paged_iterator_w_vars
    },
    {
        "serialize_w_offset",
        SerializeIterToJson_serialize_w_offset
    },
    {
        "serialize_labels_w_offset",
        SerializeIterToJson_serialize_labels_w_offset
    },
    {
        "serialize_colors_w_offset",
        SerializeIterToJson_serialize_colors_w_offset
    },
    {
        "serialize_anonymous_entities_w_offset",
        SerializeIterToJson_serialize_anonymous_entities_w_offset
    },
    {
        "serialize_table",
        SerializeIterToJson_serialize_table
    },
    {
        "serialize_table_w_type_info",
        SerializeIterToJson_serialize_table_w_type_info
    },
    {
        "serialize_table_w_id_labels",
        SerializeIterToJson_serialize_table_w_id_labels
    },
    {
        "serialize_table_w_var_labels",
        SerializeIterToJson_serialize_table_w_var_labels
    },
    {
        "serialize_world",
        SerializeIterToJson_serialize_world
    },
    {
        "serialize_vars_for_query",
        SerializeIterToJson_serialize_vars_for_query
    },
    {
        "serialize_var_labels_for_query",
        SerializeIterToJson_serialize_var_labels_for_query
    },
    {
        "serialize_null_doc_name",
        SerializeIterToJson_serialize_null_doc_name
    },
    {
        "serialize_overwrite_null_doc_name",
        SerializeIterToJson_serialize_overwrite_null_doc_name
    },
    {
        "serialize_rule_w_optional",
        SerializeIterToJson_serialize_rule_w_optional
    },
    {
        "serialize_rule_w_optional_component",
        SerializeIterToJson_serialize_rule_w_optional_component
    },
    {
        "serialize_entity_w_flecs_core_parent",
        SerializeIterToJson_serialize_entity_w_flecs_core_parent
    },
    {
        "no_fields",
        SerializeIterToJson_no_fields
    },
    {
        "no_fields_w_vars",
        SerializeIterToJson_no_fields_w_vars
    },
    {
        "serialize_from_stage",
        SerializeIterToJson_serialize_from_stage
    },
    {
        "serialize_sparse",
        SerializeIterToJson_serialize_sparse
    },
    {
        "serialize_15_fields",
        SerializeIterToJson_serialize_15_fields
    },
    {
        "serialize_16_fields",
        SerializeIterToJson_serialize_16_fields
    },
    {
        "serialize_31_fields",
        SerializeIterToJson_serialize_31_fields
    },
    {
        "serialize_32_fields",
        SerializeIterToJson_serialize_32_fields
    },
    {
        "serialize_field_w_escaped_sep",
        SerializeIterToJson_serialize_field_w_escaped_sep
    },
    {
        "serialize_children_w_parent_component",
        SerializeIterToJson_serialize_children_w_parent_component
    },
    {
        "serialize_children_w_parent_component_parents_before_children",
        SerializeIterToJson_serialize_children_w_parent_component_parents_before_children
    },
    {
        "serialize_world_w_parent_component",
        SerializeIterToJson_serialize_world_w_parent_component
    },
    {
        "serialize_children_w_tag_w_parent_component",
        SerializeIterToJson_serialize_children_w_tag_w_parent_component
    },
    {
        "serialize_children_w_tag_w_parent_component_table",
        SerializeIterToJson_serialize_children_w_tag_w_parent_component_table
    },
    {
        "serialize_childof_var_w_parent",
        SerializeIterToJson_serialize_childof_var_w_parent
    },
    {
        "serialize_childof_wildcard_w_parent",
        SerializeIterToJson_serialize_childof_wildcard_w_parent
    },
    {
        "serialize_table_dont_fragment_no_leak",
        SerializeIterToJson_serialize_table_dont_fragment_no_leak
    },
    {
        "serialize_sparse_each",
        SerializeIterToJson_serialize_sparse_each
    },
    {
        "serialize_w_pretty",
        SerializeIterToJson_serialize_w_pretty
    },
    {
        "serialize_parent_error_no_leak",
        SerializeIterToJson_serialize_parent_error_no_leak
    },
    {
        "serialize_sparse_derived_component",
        SerializeIterToJson_serialize_sparse_derived_component
    },
    {
        "serialize_sparse_derived_component_up",
        SerializeIterToJson_serialize_sparse_derived_component_up
    },
    {
        "serialize_in_observer_after_observer_w_inout_none",
        SerializeIterToJson_serialize_in_observer_after_observer_w_inout_none
    },
    {
        "serialize_in_observer_w_field_info_query_info",
        SerializeIterToJson_serialize_in_observer_w_field_info_query_info
    }
};

bake_test_case SerializeIterToRowJson_testcases[] = {
    {
        "serialize_this_w_1_tag",
        SerializeIterToRowJson_serialize_this_w_1_tag
    },
    {
        "serialize_this_w_1_tag_w_parent",
        SerializeIterToRowJson_serialize_this_w_1_tag_w_parent
    },
    {
        "serialize_this_w_1_tag_no_name",
        SerializeIterToRowJson_serialize_this_w_1_tag_no_name
    },
    {
        "serialize_this_w_2_tag",
        SerializeIterToRowJson_serialize_this_w_2_tag
    },
    {
        "serialize_this_w_1_component",
        SerializeIterToRowJson_serialize_this_w_1_component
    },
    {
        "serialize_this_w_2_component",
        SerializeIterToRowJson_serialize_this_w_2_component
    },
    {
        "serialize_this_w_2_component_1_shared",
        SerializeIterToRowJson_serialize_this_w_2_component_1_shared
    },
    {
        "serialize_this_w_1_pair",
        SerializeIterToRowJson_serialize_this_w_1_pair
    },
    {
        "serialize_this_w_2_pair",
        SerializeIterToRowJson_serialize_this_w_2_pair
    },
    {
        "serialize_this_w_1_pair_component",
        SerializeIterToRowJson_serialize_this_w_1_pair_component
    },
    {
        "serialize_this_w_1_var",
        SerializeIterToRowJson_serialize_this_w_1_var
    },
    {
        "serialize_this_w_2_var",
        SerializeIterToRowJson_serialize_this_w_2_var
    },
    {
        "serialize_this_w_2_var_doc_name",
        SerializeIterToRowJson_serialize_this_w_2_var_doc_name
    },
    {
        "serialize_this_w_1_tag_component_pair_var",
        SerializeIterToRowJson_serialize_this_w_1_tag_component_pair_var
    },
    {
        "serialize_this_w_2_tag_component_pair_var",
        SerializeIterToRowJson_serialize_this_w_2_tag_component_pair_var
    },
    {
        "serialize_var_w_1_tag",
        SerializeIterToRowJson_serialize_var_w_1_tag
    },
    {
        "serialize_var_w_1_component",
        SerializeIterToRowJson_serialize_var_w_1_component
    },
    {
        "serialize_var_w_1_pair",
        SerializeIterToRowJson_serialize_var_w_1_pair
    },
    {
        "serialize_var_w_1_var",
        SerializeIterToRowJson_serialize_var_w_1_var
    },
    {
        "serialize_var_w_2_component_1_shared",
        SerializeIterToRowJson_serialize_var_w_2_component_1_shared
    },
    {
        "serialize_var_w_1_tag_component_pair_var",
        SerializeIterToRowJson_serialize_var_w_1_tag_component_pair_var
    },
    {
        "serialize_var_w_2_tag_component_pair_var",
        SerializeIterToRowJson_serialize_var_w_2_tag_component_pair_var
    },
    {
        "serialize_fixed_w_1_tag",
        SerializeIterToRowJson_serialize_fixed_w_1_tag
    },
    {
        "serialize_fixed_w_1_component",
        SerializeIterToRowJson_serialize_fixed_w_1_component
    },
    {
        "serialize_fixed_w_1_pair",
        SerializeIterToRowJson_serialize_fixed_w_1_pair
    },
    {
        "serialize_fixed_w_1_var",
        SerializeIterToRowJson_serialize_fixed_w_1_var
    },
    {
        "serialize_fixed_w_2_component_1_shared",
        SerializeIterToRowJson_serialize_fixed_w_2_component_1_shared
    },
    {
        "serialize_fixed_w_1_tag_component_pair_var",
        SerializeIterToRowJson_serialize_fixed_w_1_tag_component_pair_var
    },
    {
        "serialize_fixed_w_2_tag_component_pair_var",
        SerializeIterToRowJson_serialize_fixed_w_2_tag_component_pair_var
    },
    {
        "serialize_not",
        SerializeIterToRowJson_serialize_not
    },
    {
        "serialize_not_pair_wildcard",
        SerializeIterToRowJson_serialize_not_pair_wildcard
    },
    {
        "serialize_not_pair_var",
        SerializeIterToRowJson_serialize_not_pair_var
    },
    {
        "serialize_not_pair_var_constrained",
        SerializeIterToRowJson_serialize_not_pair_var_constrained
    },
    {
        "serialize_optional",
        SerializeIterToRowJson_serialize_optional
    },
    {
        "serialize_optional_pair_wildcard",
        SerializeIterToRowJson_serialize_optional_pair_wildcard
    },
    {
        "serialize_optional_pair_var",
        SerializeIterToRowJson_serialize_optional_pair_var
    },
    {
        "serialize_optional_pair_var_constrained",
        SerializeIterToRowJson_serialize_optional_pair_var_constrained
    },
    {
        "serialize_or",
        SerializeIterToRowJson_serialize_or
    },
    {
        "serialize_scope",
        SerializeIterToRowJson_serialize_scope
    },
    {
        "serialize_eq",
        SerializeIterToRowJson_serialize_eq
    },
    {
        "serialize_neq",
        SerializeIterToRowJson_serialize_neq
    },
    {
        "serialize_eq_m",
        SerializeIterToRowJson_serialize_eq_m
    },
    {
        "serialize_table",
        SerializeIterToRowJson_serialize_table
    },
    {
        "serialize_table_w_eq",
        SerializeIterToRowJson_serialize_table_w_eq
    },
    {
        "serialize_table_w_neq",
        SerializeIterToRowJson_serialize_table_w_neq
    },
    {
        "serialize_table_w_2_pair_targets",
        SerializeIterToRowJson_serialize_table_w_2_pair_targets
    },
    {
        "serialize_table_w_2_pair_targets_2_rel",
        SerializeIterToRowJson_serialize_table_w_2_pair_targets_2_rel
    },
    {
        "serialize_table_w_3_pair_targets",
        SerializeIterToRowJson_serialize_table_w_3_pair_targets
    },
    {
        "serialize_table_w_3_pair_targets_2_rel",
        SerializeIterToRowJson_serialize_table_w_3_pair_targets_2_rel
    },
    {
        "serialize_everything",
        SerializeIterToRowJson_serialize_everything
    },
    {
        "serialize_everything_table",
        SerializeIterToRowJson_serialize_everything_table
    },
    {
        "serialize_w_type_info",
        SerializeIterToRowJson_serialize_w_type_info
    },
    {
        "serialize_w_field_info",
        SerializeIterToRowJson_serialize_w_field_info
    },
    {
        "serialize_w_field_info_pair_w_0_target",
        SerializeIterToRowJson_serialize_w_field_info_pair_w_0_target
    },
    {
        "serialize_w_field_info_pair_w_not_tag",
        SerializeIterToRowJson_serialize_w_field_info_pair_w_not_tag
    },
    {
        "serialize_w_field_info_pair_w_not_pair",
        SerializeIterToRowJson_serialize_w_field_info_pair_w_not_pair
    },
    {
        "serialize_w_field_info_pair_w_not_component",
        SerializeIterToRowJson_serialize_w_field_info_pair_w_not_component
    },
    {
        "serialize_w_field_info_w_or",
        SerializeIterToRowJson_serialize_w_field_info_w_or
    },
    {
        "serialize_w_field_info_w_none",
        SerializeIterToRowJson_serialize_w_field_info_w_none
    },
    {
        "serialize_recycled_id",
        SerializeIterToRowJson_serialize_recycled_id
    },
    {
        "serialize_entity_w_flecs_core_parent",
        SerializeIterToRowJson_serialize_entity_w_flecs_core_parent
    }
};

bake_test_case SerializeTypeInfoToJson_testcases[] = {
    {
        "bool",
        SerializeTypeInfoToJson_bool
    },
    {
        "byte",
        SerializeTypeInfoToJson_byte
    },
    {
        "char",
        SerializeTypeInfoToJson_char
    },
    {
        "i8",
        SerializeTypeInfoToJson_i8
    },
    {
        "i16",
        SerializeTypeInfoToJson_i16
    },
    {
        "i32",
        SerializeTypeInfoToJson_i32
    },
    {
        "i64",
        SerializeTypeInfoToJson_i64
    },
    {
        "iptr",
        SerializeTypeInfoToJson_iptr
    },
    {
        "u8",
        SerializeTypeInfoToJson_u8
    },
    {
        "u16",
        SerializeTypeInfoToJson_u16
    },
    {
        "u32",
        SerializeTypeInfoToJson_u32
    },
    {
        "u64",
        SerializeTypeInfoToJson_u64
    },
    {
        "uptr",
        SerializeTypeInfoToJson_uptr
    },
    {
        "float",
        SerializeTypeInfoToJson_float
    },
    {
        "double",
        SerializeTypeInfoToJson_double
    },
    {
        "string",
        SerializeTypeInfoToJson_string
    },
    {
        "entity",
        SerializeTypeInfoToJson_entity
    },
    {
        "id",
        SerializeTypeInfoToJson_id
    },
    {
        "enum",
        SerializeTypeInfoToJson_enum
    },
    {
        "bitmask",
        SerializeTypeInfoToJson_bitmask
    },
    {
        "struct",
        SerializeTypeInfoToJson_struct
    },
    {
        "nested_struct",
        SerializeTypeInfoToJson_nested_struct
    },
    {
        "array_type",
        SerializeTypeInfoToJson_array_type
    },
    {
        "vector_type",
        SerializeTypeInfoToJson_vector_type
    },
    {
        "struct_array_i32_2",
        SerializeTypeInfoToJson_struct_array_i32_2
    },
    {
        "struct_array_struct_2",
        SerializeTypeInfoToJson_struct_array_struct_2
    },
    {
        "struct_array_type",
        SerializeTypeInfoToJson_struct_array_type
    },
    {
        "struct_vector_type",
        SerializeTypeInfoToJson_struct_vector_type
    },
    {
        "custom_primitive_type",
        SerializeTypeInfoToJson_custom_primitive_type
    },
    {
        "custom_array_type",
        SerializeTypeInfoToJson_custom_array_type
    },
    {
        "custom_vector_type",
        SerializeTypeInfoToJson_custom_vector_type
    },
    {
        "custom_struct_type",
        SerializeTypeInfoToJson_custom_struct_type
    },
    {
        "struct_w_value_range",
        SerializeTypeInfoToJson_struct_w_value_range
    },
    {
        "struct_w_error_range",
        SerializeTypeInfoToJson_struct_w_error_range
    },
    {
        "struct_w_warning_range",
        SerializeTypeInfoToJson_struct_w_warning_range
    },
    {
        "struct_w_error_and_warning_range",
        SerializeTypeInfoToJson_struct_w_error_and_warning_range
    },
    {
        "struct_nested",
        SerializeTypeInfoToJson_struct_nested
    },
    {
        "struct_nested_2_lvls",
        SerializeTypeInfoToJson_struct_nested_2_lvls
    },
    {
        "struct_nested_2_members",
        SerializeTypeInfoToJson_struct_nested_2_members
    },
    {
        "struct_nested_3_members",
        SerializeTypeInfoToJson_struct_nested_3_members
    },
    {
        "map_type",
        SerializeTypeInfoToJson_map_type
    },
    {
        "struct_map_type",
        SerializeTypeInfoToJson_struct_map_type
    },
    {
        "map_enum_key_type",
        SerializeTypeInfoToJson_map_enum_key_type
    },
    {
        "map_bitmask_key_type",
        SerializeTypeInfoToJson_map_bitmask_key_type
    },
    {
        "struct_value",
        SerializeTypeInfoToJson_struct_value
    }
};

bake_test_case SerializeQueryInfoToJson_testcases[] = {
    {
        "1_tag",
        SerializeQueryInfoToJson_1_tag
    },
    {
        "1_component",
        SerializeQueryInfoToJson_1_component
    },
    {
        "1_pair",
        SerializeQueryInfoToJson_1_pair
    },
    {
        "1_pair_w_wildcard",
        SerializeQueryInfoToJson_1_pair_w_wildcard
    },
    {
        "1_pair_w_any",
        SerializeQueryInfoToJson_1_pair_w_any
    },
    {
        "1_tag_fixed_src",
        SerializeQueryInfoToJson_1_tag_fixed_src
    },
    {
        "1_tag_var_src",
        SerializeQueryInfoToJson_1_tag_var_src
    },
    {
        "1_component_in",
        SerializeQueryInfoToJson_1_component_in
    },
    {
        "1_component_inout",
        SerializeQueryInfoToJson_1_component_inout
    },
    {
        "1_component_out",
        SerializeQueryInfoToJson_1_component_out
    },
    {
        "1_component_none",
        SerializeQueryInfoToJson_1_component_none
    },
    {
        "1_tag_not",
        SerializeQueryInfoToJson_1_tag_not
    },
    {
        "2_tags_or",
        SerializeQueryInfoToJson_2_tags_or
    },
    {
        "1_tag_optional",
        SerializeQueryInfoToJson_1_tag_optional
    },
    {
        "1_tag_self",
        SerializeQueryInfoToJson_1_tag_self
    },
    {
        "1_tag_self_dont_inherit",
        SerializeQueryInfoToJson_1_tag_self_dont_inherit
    },
    {
        "1_tag_up",
        SerializeQueryInfoToJson_1_tag_up
    },
    {
        "1_tag_cascade",
        SerializeQueryInfoToJson_1_tag_cascade
    },
    {
        "0_term",
        SerializeQueryInfoToJson_0_term
    },
    {
        "anonymous_tag",
        SerializeQueryInfoToJson_anonymous_tag
    },
    {
        "anonymous_pair",
        SerializeQueryInfoToJson_anonymous_pair
    },
    {
        "anonymous_component",
        SerializeQueryInfoToJson_anonymous_component
    },
    {
        "anonymous_tag_recycled",
        SerializeQueryInfoToJson_anonymous_tag_recycled
    },
    {
        "anonymous_pair_recycled",
        SerializeQueryInfoToJson_anonymous_pair_recycled
    },
    {
        "anonymous_component_recycled",
        SerializeQueryInfoToJson_anonymous_component_recycled
    },
    {
        "serialize_plan_trivial_query",
        SerializeQueryInfoToJson_serialize_plan_trivial_query
    },
    {
        "serialize_plan_nontrivial_query",
        SerializeQueryInfoToJson_serialize_plan_nontrivial_query
    },
    {
        "1_value_pair",
        SerializeQueryInfoToJson_1_value_pair
    }
};

bake_test_case MetaUtils_testcases[] = {
    {
        "struct_w_2_i32",
        MetaUtils_struct_w_2_i32
    },
    {
        "struct_w_2_bool",
        MetaUtils_struct_w_2_bool
    },
    {
        "struct_w_2_char",
        MetaUtils_struct_w_2_char
    },
    {
        "struct_w_2_string",
        MetaUtils_struct_w_2_string
    },
    {
        "struct_w_2_f32",
        MetaUtils_struct_w_2_f32
    },
    {
        "struct_w_2_f64",
        MetaUtils_struct_w_2_f64
    },
    {
        "struct_w_3_enum",
        MetaUtils_struct_w_3_enum
    },
    {
        "struct_w_3_enum_multiline",
        MetaUtils_struct_w_3_enum_multiline
    },
    {
        "struct_w_3_enum_w_assignment",
        MetaUtils_struct_w_3_enum_w_assignment
    },
    {
        "struct_w_4_bitmask",
        MetaUtils_struct_w_4_bitmask
    },
    {
        "struct_w_3_entities",
        MetaUtils_struct_w_3_entities
    },
    {
        "struct_w_2_array_3_i32",
        MetaUtils_struct_w_2_array_3_i32
    },
    {
        "struct_w_nested",
        MetaUtils_struct_w_nested
    },
    {
        "struct_w_2_nested",
        MetaUtils_struct_w_2_nested
    },
    {
        "enum_nospace",
        MetaUtils_enum_nospace
    },
    {
        "struct_nospace",
        MetaUtils_struct_nospace
    },
    {
        "identifier_w_underscore",
        MetaUtils_identifier_w_underscore
    },
    {
        "struct_w_ptr",
        MetaUtils_struct_w_ptr
    },
    {
        "private_members",
        MetaUtils_private_members
    },
    {
        "only_private_members",
        MetaUtils_only_private_members
    },
    {
        "enum_constant_w_name_prefix",
        MetaUtils_enum_constant_w_name_prefix
    },
    {
        "enum_constant_w_type_prefix",
        MetaUtils_enum_constant_w_type_prefix
    },
    {
        "enum_constant_w_name_type_prefix",
        MetaUtils_enum_constant_w_name_type_prefix
    },
    {
        "struct_has_member_entities",
        MetaUtils_struct_has_member_entities
    },
    {
        "fwd_decl",
        MetaUtils_fwd_decl
    },
    {
        "struct_w_vec",
        MetaUtils_struct_w_vec
    },
    {
        "struct_w_map",
        MetaUtils_struct_w_map
    },
    {
        "struct_w_value",
        MetaUtils_struct_w_value
    },
    {
        "struct_w_non_numeric_array_size",
        MetaUtils_struct_w_non_numeric_array_size
    },
    {
        "struct_w_overflow_array_size",
        MetaUtils_struct_w_overflow_array_size
    },
    {
        "struct_w_array_size_error_no_leak",
        MetaUtils_struct_w_array_size_error_no_leak
    },
    {
        "struct_w_zero_array_size",
        MetaUtils_struct_w_zero_array_size
    },
    {
        "struct_w_numeric_array_size",
        MetaUtils_struct_w_numeric_array_size
    },
    {
        "struct_w_32_members",
        MetaUtils_struct_w_32_members
    },
    {
        "struct_w_64_members",
        MetaUtils_struct_w_64_members
    }
};

bake_test_case OpaqueTypes_testcases[] = {
    {
        "ser_i32_type_to_json",
        OpaqueTypes_ser_i32_type_to_json
    },
    {
        "ser_string_type_to_json",
        OpaqueTypes_ser_string_type_to_json
    },
    {
        "ser_vec_i32_type_to_json",
        OpaqueTypes_ser_vec_i32_type_to_json
    },
    {
        "ser_vec_string_type_to_json",
        OpaqueTypes_ser_vec_string_type_to_json
    },
    {
        "ser_struct_1_member",
        OpaqueTypes_ser_struct_1_member
    },
    {
        "ser_struct_2_members",
        OpaqueTypes_ser_struct_2_members
    },
    {
        "ser_struct_3_members",
        OpaqueTypes_ser_struct_3_members
    },
    {
        "deser_bool_from_json",
        OpaqueTypes_deser_bool_from_json
    },
    {
        "deser_char_from_json",
        OpaqueTypes_deser_char_from_json
    },
    {
        "deser_int_from_json",
        OpaqueTypes_deser_int_from_json
    },
    {
        "deser_large_int_from_json",
        OpaqueTypes_deser_large_int_from_json
    },
    {
        "deser_uint_from_json",
        OpaqueTypes_deser_uint_from_json
    },
    {
        "deser_large_uint_from_json",
        OpaqueTypes_deser_large_uint_from_json
    },
    {
        "deser_int_as_string_to_float_from_json",
        OpaqueTypes_deser_int_as_string_to_float_from_json
    },
    {
        "deser_float_from_json",
        OpaqueTypes_deser_float_from_json
    },
    {
        "deser_string_from_json",
        OpaqueTypes_deser_string_from_json
    },
    {
        "deser_entity_from_json",
        OpaqueTypes_deser_entity_from_json
    },
    {
        "deser_struct_from_json",
        OpaqueTypes_deser_struct_from_json
    },
    {
        "deser_struct_w_opaque_struct_from_json",
        OpaqueTypes_deser_struct_w_opaque_struct_from_json
    },
    {
        "deser_struct_w_opaque_array_from_json",
        OpaqueTypes_deser_struct_w_opaque_array_from_json
    },
    {
        "deser_struct_w_opaque_vector_from_json",
        OpaqueTypes_deser_struct_w_opaque_vector_from_json
    },
    {
        "deser_array_from_json",
        OpaqueTypes_deser_array_from_json
    },
    {
        "deser_vector_from_json",
        OpaqueTypes_deser_vector_from_json
    },
    {
        "deser_0_vector_from_json",
        OpaqueTypes_deser_0_vector_from_json
    },
    {
        "deser_0_into_vector_from_json",
        OpaqueTypes_deser_0_into_vector_from_json
    },
    {
        "deser_string_vector_from_json",
        OpaqueTypes_deser_string_vector_from_json
    },
    {
        "deser_struct_vector_from_json",
        OpaqueTypes_deser_struct_vector_from_json
    },
    {
        "ser_deser_world_w_ser_opaque",
        OpaqueTypes_ser_deser_world_w_ser_opaque
    },
    {
        "ser_deser_entity",
        OpaqueTypes_ser_deser_entity
    },
    {
        "ser_deser_0_entity",
        OpaqueTypes_ser_deser_0_entity
    },
    {
        "const_string",
        OpaqueTypes_const_string
    },
    {
        "anonymous_opaque_as_type_parent",
        OpaqueTypes_anonymous_opaque_as_type_parent
    },
    {
        "named_opaque_as_type_parent",
        OpaqueTypes_named_opaque_as_type_parent
    },
    {
        "parented_opaque_as_type_parent",
        OpaqueTypes_parented_opaque_as_type_parent
    },
    {
        "opaque_wo_serialize_or_reflection",
        OpaqueTypes_opaque_wo_serialize_or_reflection
    },
    {
        "remove_opaque_unregisters_type",
        OpaqueTypes_remove_opaque_unregisters_type
    },
    {
        "remove_struct_used_as_opaque_type",
        OpaqueTypes_remove_struct_used_as_opaque_type
    },
    {
        "delete_struct_used_as_opaque_type",
        OpaqueTypes_delete_struct_used_as_opaque_type
    },
    {
        "push_struct_elem_without_ensure_element",
        OpaqueTypes_push_struct_elem_without_ensure_element
    },
    {
        "reset_opaque_as_type_to_invalid",
        OpaqueTypes_reset_opaque_as_type_to_invalid
    },
    {
        "opaque_as_type_not_alive",
        OpaqueTypes_opaque_as_type_not_alive
    }
};

bake_test_case StructInheritance_testcases[] = {
    {
        "base_1_derived_1",
        StructInheritance_base_1_derived_1
    },
    {
        "base_2_derived_1",
        StructInheritance_base_2_derived_1
    },
    {
        "base_1_derived_2",
        StructInheritance_base_1_derived_2
    },
    {
        "derived_no_members",
        StructInheritance_derived_no_members
    },
    {
        "isa_after_empty_struct_init",
        StructInheritance_isa_after_empty_struct_init
    },
    {
        "isa_after_empty_struct_init_add_member",
        StructInheritance_isa_after_empty_struct_init_add_member
    },
    {
        "add_member_to_derived",
        StructInheritance_add_member_to_derived
    },
    {
        "base_w_padding",
        StructInheritance_base_w_padding
    },
    {
        "derived_alignment_larger_than_base",
        StructInheritance_derived_alignment_larger_than_base
    },
    {
        "chain",
        StructInheritance_chain
    },
    {
        "chain_no_own_members",
        StructInheritance_chain_no_own_members
    },
    {
        "two_derived_from_same_base",
        StructInheritance_two_derived_from_same_base
    },
    {
        "duplicate_member_add_member",
        StructInheritance_duplicate_member_add_member
    },
    {
        "duplicate_member_struct_init",
        StructInheritance_duplicate_member_struct_init
    },
    {
        "isa_after_members_error",
        StructInheritance_isa_after_members_error
    },
    {
        "non_struct_base",
        StructInheritance_non_struct_base
    },
    {
        "non_struct_base_no_members",
        StructInheritance_non_struct_base_no_members
    },
    {
        "isa_non_struct_does_not_add_struct",
        StructInheritance_isa_non_struct_does_not_add_struct
    },
    {
        "multiple_isa_one_struct",
        StructInheritance_multiple_isa_one_struct
    },
    {
        "get_member_inherited",
        StructInheritance_get_member_inherited
    },
    {
        "get_nth_member",
        StructInheritance_get_nth_member
    },
    {
        "inherited_member_entities",
        StructInheritance_inherited_member_entities
    },
    {
        "derived_member_entities",
        StructInheritance_derived_member_entities
    },
    {
        "derived_member_entities_duplicate",
        StructInheritance_derived_member_entities_duplicate
    },
    {
        "ptr_to_expr",
        StructInheritance_ptr_to_expr
    },
    {
        "ptr_from_expr",
        StructInheritance_ptr_from_expr
    },
    {
        "ptr_from_expr_member_names",
        StructInheritance_ptr_from_expr_member_names
    },
    {
        "cursor",
        StructInheritance_cursor
    },
    {
        "cursor_next",
        StructInheritance_cursor_next
    },
    {
        "entity_to_json",
        StructInheritance_entity_to_json
    },
    {
        "entity_from_json",
        StructInheritance_entity_from_json
    },
    {
        "type_info",
        StructInheritance_type_info
    },
    {
        "use_as_component",
        StructInheritance_use_as_component
    },
    {
        "base_string_member",
        StructInheritance_base_string_member
    },
    {
        "base_array_member",
        StructInheritance_base_array_member
    },
    {
        "base_unit_member",
        StructInheritance_base_unit_member
    },
    {
        "base_member_ranges",
        StructInheritance_base_member_ranges
    },
    {
        "base_existing_c_type",
        StructInheritance_base_existing_c_type
    },
    {
        "derived_existing_c_type",
        StructInheritance_derived_existing_c_type
    },
    {
        "derived_existing_c_type_w_padding",
        StructInheritance_derived_existing_c_type_w_padding
    },
    {
        "nested_derived_as_member",
        StructInheritance_nested_derived_as_member
    },
    {
        "derived_from_stage",
        StructInheritance_derived_from_stage
    },
    {
        "deferred_isa",
        StructInheritance_deferred_isa
    },
    {
        "serializer_ops",
        StructInheritance_serializer_ops
    },
    {
        "derived_equals",
        StructInheritance_derived_equals
    },
    {
        "cursor_set_value_derived",
        StructInheritance_cursor_set_value_derived
    },
    {
        "cursor_set_value_derived_member",
        StructInheritance_cursor_set_value_derived_member
    },
    {
        "cursor_set_value_base_to_derived_fails",
        StructInheritance_cursor_set_value_base_to_derived_fails
    },
    {
        "cursor_set_value_unrelated_fails",
        StructInheritance_cursor_set_value_unrelated_fails
    },
    {
        "empty_base",
        StructInheritance_empty_base
    },
    {
        "empty_base_empty_derived",
        StructInheritance_empty_base_empty_derived
    },
    {
        "empty_base_add_member",
        StructInheritance_empty_base_add_member
    },
    {
        "change_base_member",
        StructInheritance_change_base_member
    }
};

bake_test_case Misc_testcases[] = {
    {
        "primitive_from_stage",
        Misc_primitive_from_stage
    },
    {
        "enum_from_stage",
        Misc_enum_from_stage
    },
    {
        "bitmask_from_stage",
        Misc_bitmask_from_stage
    },
    {
        "struct_from_stage",
        Misc_struct_from_stage
    },
    {
        "array_from_stage",
        Misc_array_from_stage
    },
    {
        "vector_from_stage",
        Misc_vector_from_stage
    },
    {
        "opaque_from_stage",
        Misc_opaque_from_stage
    },
    {
        "unit_from_stage",
        Misc_unit_from_stage
    },
    {
        "unit_prefix_from_stage",
        Misc_unit_prefix_from_stage
    },
    {
        "quantity_from_stage",
        Misc_quantity_from_stage
    },
    {
        "primitive_from_defer",
        Misc_primitive_from_defer
    },
    {
        "enum_from_defer",
        Misc_enum_from_defer
    },
    {
        "bitmask_from_defer",
        Misc_bitmask_from_defer
    },
    {
        "array_from_defer",
        Misc_array_from_defer
    },
    {
        "vector_from_defer",
        Misc_vector_from_defer
    },
    {
        "struct_from_defer",
        Misc_struct_from_defer
    },
    {
        "opaque_from_defer",
        Misc_opaque_from_defer
    },
    {
        "unit_from_defer",
        Misc_unit_from_defer
    },
    {
        "unit_prefix_from_defer",
        Misc_unit_prefix_from_defer
    },
    {
        "quantity_from_defer",
        Misc_quantity_from_defer
    },
    {
        "primitive_from_readonly",
        Misc_primitive_from_readonly
    },
    {
        "enum_from_readonly",
        Misc_enum_from_readonly
    },
    {
        "bitmask_from_readonly",
        Misc_bitmask_from_readonly
    },
    {
        "array_from_readonly",
        Misc_array_from_readonly
    },
    {
        "vector_from_readonly",
        Misc_vector_from_readonly
    },
    {
        "struct_from_readonly",
        Misc_struct_from_readonly
    },
    {
        "opaque_from_readonly",
        Misc_opaque_from_readonly
    },
    {
        "unit_from_readonly",
        Misc_unit_from_readonly
    },
    {
        "unit_prefix_from_readonly",
        Misc_unit_prefix_from_readonly
    },
    {
        "quantity_from_readonly",
        Misc_quantity_from_readonly
    },
    {
        "primitive_from_suspend_defer",
        Misc_primitive_from_suspend_defer
    },
    {
        "enum_from_suspend_defer",
        Misc_enum_from_suspend_defer
    },
    {
        "bitmask_from_suspend_defer",
        Misc_bitmask_from_suspend_defer
    },
    {
        "array_from_suspend_defer",
        Misc_array_from_suspend_defer
    },
    {
        "vector_from_suspend_defer",
        Misc_vector_from_suspend_defer
    },
    {
        "struct_from_suspend_defer",
        Misc_struct_from_suspend_defer
    },
    {
        "opaque_from_suspend_defer",
        Misc_opaque_from_suspend_defer
    },
    {
        "unit_from_suspend_defer",
        Misc_unit_from_suspend_defer
    },
    {
        "unit_prefix_from_suspend_defer",
        Misc_unit_prefix_from_suspend_defer
    },
    {
        "quantity_from_suspend_defer",
        Misc_quantity_from_suspend_defer
    }
};

bake_test_case PrimitiveCompare_testcases[] = {
    {
        "bool",
        PrimitiveCompare_bool
    },
    {
        "char",
        PrimitiveCompare_char
    },
    {
        "byte",
        PrimitiveCompare_byte
    },
    {
        "u8",
        PrimitiveCompare_u8
    },
    {
        "u16",
        PrimitiveCompare_u16
    },
    {
        "u32",
        PrimitiveCompare_u32
    },
    {
        "u64",
        PrimitiveCompare_u64
    },
    {
        "uptr",
        PrimitiveCompare_uptr
    },
    {
        "i8",
        PrimitiveCompare_i8
    },
    {
        "i16",
        PrimitiveCompare_i16
    },
    {
        "i32",
        PrimitiveCompare_i32
    },
    {
        "i64",
        PrimitiveCompare_i64
    },
    {
        "iptr",
        PrimitiveCompare_iptr
    },
    {
        "f32",
        PrimitiveCompare_f32
    },
    {
        "f64",
        PrimitiveCompare_f64
    },
    {
        "entity",
        PrimitiveCompare_entity
    },
    {
        "id",
        PrimitiveCompare_id
    },
    {
        "string",
        PrimitiveCompare_string
    },
    {
        "const_string",
        PrimitiveCompare_const_string
    },
    {
        "string_null_neq_empty",
        PrimitiveCompare_string_null_neq_empty
    },
    {
        "const_string_null_neq_empty",
        PrimitiveCompare_const_string_null_neq_empty
    }
};

bake_test_case RttCompare_testcases[] = {
    {
        "struct_with_array",
        RttCompare_struct_with_array
    },
    {
        "struct_with_ints",
        RttCompare_struct_with_ints
    },
    {
        "struct_with_strings",
        RttCompare_struct_with_strings
    },
    {
        "struct_with_opaque",
        RttCompare_struct_with_opaque
    },
    {
        "nested_struct_with_strings",
        RttCompare_nested_struct_with_strings
    },
    {
        "struct_with_array_of_strings",
        RttCompare_struct_with_array_of_strings
    },
    {
        "struct_with_array_of_array_of_strings",
        RttCompare_struct_with_array_of_array_of_strings
    },
    {
        "struct_with_vector_of_ints",
        RttCompare_struct_with_vector_of_ints
    },
    {
        "struct_with_vector_of_strings",
        RttCompare_struct_with_vector_of_strings
    },
    {
        "nested_struct_with_vector_of_ints",
        RttCompare_nested_struct_with_vector_of_ints
    },
    {
        "nested_struct_with_vector_of_strings",
        RttCompare_nested_struct_with_vector_of_strings
    },
    {
        "array_of_ints",
        RttCompare_array_of_ints
    },
    {
        "array_of_strings",
        RttCompare_array_of_strings
    },
    {
        "array_of_struct_with_ints",
        RttCompare_array_of_struct_with_ints
    },
    {
        "array_of_struct_with_strings",
        RttCompare_array_of_struct_with_strings
    },
    {
        "array_of_struct_with_opaques",
        RttCompare_array_of_struct_with_opaques
    },
    {
        "array_of_array_of_strings",
        RttCompare_array_of_array_of_strings
    },
    {
        "array_of_array_of_struct_with_strings",
        RttCompare_array_of_array_of_struct_with_strings
    },
    {
        "array_of_vectors_of_ints",
        RttCompare_array_of_vectors_of_ints
    },
    {
        "array_of_vectors_of_strings",
        RttCompare_array_of_vectors_of_strings
    },
    {
        "array_of_opaque",
        RttCompare_array_of_opaque
    },
    {
        "vector_of_ints",
        RttCompare_vector_of_ints
    },
    {
        "vector_of_strings",
        RttCompare_vector_of_strings
    },
    {
        "vector_of_struct_with_ints",
        RttCompare_vector_of_struct_with_ints
    },
    {
        "vector_of_struct_with_strings",
        RttCompare_vector_of_struct_with_strings
    },
    {
        "vector_of_arrays_of_strings",
        RttCompare_vector_of_arrays_of_strings
    },
    {
        "vector_of_opaque",
        RttCompare_vector_of_opaque
    },
    {
        "struct_with_vector_of_ints_different_length",
        RttCompare_struct_with_vector_of_ints_different_length
    },
    {
        "map_of_ints",
        RttCompare_map_of_ints
    },
    {
        "map_key_order_precedes_values",
        RttCompare_map_key_order_precedes_values
    },
    {
        "map_of_strings",
        RttCompare_map_of_strings
    },
    {
        "map_of_struct_with_strings",
        RttCompare_map_of_struct_with_strings
    },
    {
        "struct_with_null_and_empty_string",
        RttCompare_struct_with_null_and_empty_string
    }
};

bake_test_case SetRttHooks_testcases[] = {
    {
        "set_cmp_on_in_use_w_copy_illegal",
        SetRttHooks_set_cmp_on_in_use_w_copy_illegal
    },
    {
        "set_hooks_again_keeps_cmp",
        SetRttHooks_set_hooks_again_keeps_cmp
    },
    {
        "set_cmp_then_equals_in_use",
        SetRttHooks_set_cmp_then_equals_in_use
    },
    {
        "compare_struct_with_ints",
        SetRttHooks_compare_struct_with_ints
    },
    {
        "equals_struct_with_ints",
        SetRttHooks_equals_struct_with_ints
    },
    {
        "compare_generates_equals",
        SetRttHooks_compare_generates_equals
    },
    {
        "equals_struct_with_strings",
        SetRttHooks_equals_struct_with_strings
    },
    {
        "compare_nested_struct",
        SetRttHooks_compare_nested_struct
    },
    {
        "equals_nested_struct",
        SetRttHooks_equals_nested_struct
    },
    {
        "compare_array",
        SetRttHooks_compare_array
    },
    {
        "compare_vector",
        SetRttHooks_compare_vector
    },
    {
        "compare_map",
        SetRttHooks_compare_map
    },
    {
        "compare_opaque_without_hook_fails",
        SetRttHooks_compare_opaque_without_hook_fails
    },
    {
        "compare_primitive_noop",
        SetRttHooks_compare_primitive_noop
    },
    {
        "compare_idempotent",
        SetRttHooks_compare_idempotent
    },
    {
        "value_compare",
        SetRttHooks_value_compare
    },
    {
        "value_equals",
        SetRttHooks_value_equals
    },
    {
        "value_different_types",
        SetRttHooks_value_different_types
    },
    {
        "compare_struct_in_use",
        SetRttHooks_compare_struct_in_use
    },
    {
        "equals_struct_in_use",
        SetRttHooks_equals_struct_in_use
    },
    {
        "compare_array_of_struct_in_use",
        SetRttHooks_compare_array_of_struct_in_use
    },
    {
        "equals_struct_w_inline_array_in_use",
        SetRttHooks_equals_struct_w_inline_array_in_use
    },
    {
        "compare_runtime_enum",
        SetRttHooks_compare_runtime_enum
    },
    {
        "equals_runtime_enum",
        SetRttHooks_equals_runtime_enum
    },
    {
        "equals_runtime_enum_w_underlying_type",
        SetRttHooks_equals_runtime_enum_w_underlying_type
    },
    {
        "compare_runtime_bitmask",
        SetRttHooks_compare_runtime_bitmask
    },
    {
        "equals_runtime_bitmask",
        SetRttHooks_equals_runtime_bitmask
    },
    {
        "compare_struct_w_nested_struct_after_primitive",
        SetRttHooks_compare_struct_w_nested_struct_after_primitive
    },
    {
        "equals_struct_w_nested_struct_after_primitive",
        SetRttHooks_equals_struct_w_nested_struct_after_primitive
    }
};

bake_test_case ValueType_testcases[] = {
    {
        "init_unconstrained",
        ValueType_init_unconstrained
    },
    {
        "init_w_constraint",
        ValueType_init_w_constraint
    },
    {
        "init_w_tag_constraint",
        ValueType_init_w_tag_constraint
    },
    {
        "init_w_value_constraint",
        ValueType_init_w_value_constraint
    },
    {
        "init_w_constrained_value_constraint",
        ValueType_init_w_constrained_value_constraint
    },
    {
        "builtin_accepts_any",
        ValueType_builtin_accepts_any
    },
    {
        "primitive_accepts_exact",
        ValueType_primitive_accepts_exact
    },
    {
        "primitive_set_int",
        ValueType_primitive_set_int
    },
    {
        "primitive_set_float",
        ValueType_primitive_set_float
    },
    {
        "primitive_set_out_of_range",
        ValueType_primitive_set_out_of_range
    },
    {
        "primitive_set_string",
        ValueType_primitive_set_string
    },
    {
        "primitive_set_string_to_int",
        ValueType_primitive_set_string_to_int
    },
    {
        "primitive_set_entity",
        ValueType_primitive_set_entity
    },
    {
        "primitive_set_type_entity",
        ValueType_primitive_set_type_entity
    },
    {
        "primitive_member",
        ValueType_primitive_member
    },
    {
        "primitive_member_mismatch",
        ValueType_primitive_member_mismatch
    },
    {
        "enum_accepts_exact",
        ValueType_enum_accepts_exact
    },
    {
        "enum_set_string",
        ValueType_enum_set_string
    },
    {
        "enum_set_int",
        ValueType_enum_set_int
    },
    {
        "bitmask_accepts_exact",
        ValueType_bitmask_accepts_exact
    },
    {
        "bitmask_set_string",
        ValueType_bitmask_set_string
    },
    {
        "struct_accepts_exact",
        ValueType_struct_accepts_exact
    },
    {
        "struct_accepts_derived",
        ValueType_struct_accepts_derived
    },
    {
        "struct_accepts_derived_chain",
        ValueType_struct_accepts_derived_chain
    },
    {
        "struct_rejects_base",
        ValueType_struct_rejects_base
    },
    {
        "struct_rejects_unrelated",
        ValueType_struct_rejects_unrelated
    },
    {
        "struct_member_derived",
        ValueType_struct_member_derived
    },
    {
        "struct_member_unrelated",
        ValueType_struct_member_unrelated
    },
    {
        "struct_set_entity_type_only",
        ValueType_struct_set_entity_type_only
    },
    {
        "struct_set_entity_unrelated",
        ValueType_struct_set_entity_unrelated
    },
    {
        "struct_set_entity_replaces_value",
        ValueType_struct_set_entity_replaces_value
    },
    {
        "struct_set_string_type_only",
        ValueType_struct_set_string_type_only
    },
    {
        "struct_set_string_unresolved",
        ValueType_struct_set_string_unresolved
    },
    {
        "struct_set_int",
        ValueType_struct_set_int
    },
    {
        "array_accepts_exact",
        ValueType_array_accepts_exact
    },
    {
        "array_member",
        ValueType_array_member
    },
    {
        "array_set_value",
        ValueType_array_set_value
    },
    {
        "vector_accepts_exact",
        ValueType_vector_accepts_exact
    },
    {
        "vector_member",
        ValueType_vector_member
    },
    {
        "map_accepts_exact",
        ValueType_map_accepts_exact
    },
    {
        "map_member",
        ValueType_map_member
    },
    {
        "opaque_accepts_exact",
        ValueType_opaque_accepts_exact
    },
    {
        "opaque_set_int",
        ValueType_opaque_set_int
    },
    {
        "set_value_derived",
        ValueType_set_value_derived
    },
    {
        "set_value_unrelated",
        ValueType_set_value_unrelated
    },
    {
        "set_value_convert_primitive",
        ValueType_set_value_convert_primitive
    },
    {
        "set_value_from_value",
        ValueType_set_value_from_value
    },
    {
        "set_value_type_only",
        ValueType_set_value_type_only
    },
    {
        "set_value_type_only_to_entity",
        ValueType_set_value_type_only_to_entity
    },
    {
        "set_null",
        ValueType_set_null
    },
    {
        "struct_w_value_member",
        ValueType_struct_w_value_member
    },
    {
        "struct_w_value_member_unrelated",
        ValueType_struct_w_value_member_unrelated
    },
    {
        "vector_of_value",
        ValueType_vector_of_value
    },
    {
        "unconstrained_set_entity_type_only",
        ValueType_unconstrained_set_entity_type_only
    },
    {
        "unconstrained_set_entity_not_a_type",
        ValueType_unconstrained_set_entity_not_a_type
    },
    {
        "unconstrained_set_string_type_only",
        ValueType_unconstrained_set_string_type_only
    },
    {
        "unconstrained_set_entity_zero",
        ValueType_unconstrained_set_entity_zero
    },
    {
        "type_only_api",
        ValueType_type_only_api
    },
    {
        "type_only_copy_overwrites_value",
        ValueType_type_only_copy_overwrites_value
    },
    {
        "type_only_compare",
        ValueType_type_only_compare
    },
    {
        "component_lifecycle",
        ValueType_component_lifecycle
    },
    {
        "ser_json",
        ValueType_ser_json
    },
    {
        "ser_json_type_only",
        ValueType_ser_json_type_only
    },
    {
        "ser_json_empty",
        ValueType_ser_json_empty
    },
    {
        "ser_json_struct_member",
        ValueType_ser_json_struct_member
    },
    {
        "deser_json",
        ValueType_deser_json
    },
    {
        "deser_json_type_only",
        ValueType_deser_json_type_only
    },
    {
        "deser_json_empty",
        ValueType_deser_json_empty
    },
    {
        "deser_json_unrelated",
        ValueType_deser_json_unrelated
    },
    {
        "deser_json_primitive",
        ValueType_deser_json_primitive
    },
    {
        "json_roundtrip",
        ValueType_json_roundtrip
    },
    {
        "type_info_json",
        ValueType_type_info_json
    },
    {
        "ptr_to_expr",
        ValueType_ptr_to_expr
    },
    {
        "init_w_dead_constraint",
        ValueType_init_w_dead_constraint
    },
    {
        "struct_set_value_string",
        ValueType_struct_set_value_string
    },
    {
        "set_value_empty",
        ValueType_set_value_empty
    },
    {
        "set_value_empty_to_entity",
        ValueType_set_value_empty_to_entity
    },
    {
        "struct_set_string_zero",
        ValueType_struct_set_string_zero
    },
    {
        "struct_set_string_lookup_action",
        ValueType_struct_set_string_lookup_action
    },
    {
        "accepts_copy_illegal",
        ValueType_accepts_copy_illegal
    },
    {
        "accepts_ctor_illegal",
        ValueType_accepts_ctor_illegal
    },
    {
        "accepts_dtor_illegal",
        ValueType_accepts_dtor_illegal
    },
    {
        "init_w_copy_illegal_constraint",
        ValueType_init_w_copy_illegal_constraint
    },
    {
        "unconstrained_set_string_copy_illegal",
        ValueType_unconstrained_set_string_copy_illegal
    },
    {
        "struct_w_value_member_copy_illegal",
        ValueType_struct_w_value_member_copy_illegal
    },
    {
        "struct_w_value_member_try_unresolved",
        ValueType_struct_w_value_member_try_unresolved
    },
    {
        "deser_json_member_copy_illegal",
        ValueType_deser_json_member_copy_illegal
    },
    {
        "deser_json_member_unresolved",
        ValueType_deser_json_member_unresolved
    },
    {
        "set_int_deleted_struct_constraint",
        ValueType_set_int_deleted_struct_constraint
    },
    {
        "set_string_deleted_struct_constraint",
        ValueType_set_string_deleted_struct_constraint
    },
    {
        "set_int_deleted_component_constraint",
        ValueType_set_int_deleted_component_constraint
    },
    {
        "set_value_deleted_struct_constraint",
        ValueType_set_value_deleted_struct_constraint
    },
    {
        "member_deleted_struct_constraint",
        ValueType_member_deleted_struct_constraint
    },
    {
        "accepts_deleted_struct_constraint",
        ValueType_accepts_deleted_struct_constraint
    },
    {
        "reregister_deleted_component_after_value_new",
        ValueType_reregister_deleted_component_after_value_new
    }
};

static bake_test_suite suites[] = {
    {
        "PrimitiveTypes",
        NULL,
        NULL,
        61,
        PrimitiveTypes_testcases
    },
    {
        "EnumTypes",
        NULL,
        NULL,
        45,
        EnumTypes_testcases
    },
    {
        "BitmaskTypes",
        NULL,
        NULL,
        10,
        BitmaskTypes_testcases
    },
    {
        "RuntimeTypes",
        NULL,
        NULL,
        64,
        RuntimeTypes_testcases
    },
    {
        "StructTypes",
        NULL,
        NULL,
        66,
        StructTypes_testcases
    },
    {
        "NestedStructTypes",
        NULL,
        NULL,
        22,
        NestedStructTypes_testcases
    },
    {
        "ArrayTypes",
        NULL,
        NULL,
        31,
        ArrayTypes_testcases
    },
    {
        "VectorTypes",
        NULL,
        NULL,
        13,
        VectorTypes_testcases
    },
    {
        "MapTypes",
        NULL,
        NULL,
        18,
        MapTypes_testcases
    },
    {
        "Units",
        NULL,
        NULL,
        30,
        Units_testcases
    },
    {
        "Serialized",
        NULL,
        NULL,
        66,
        Serialized_testcases
    },
    {
        "Cursor",
        NULL,
        NULL,
        324,
        Cursor_testcases
    },
    {
        "DeserializeFromJson",
        NULL,
        NULL,
        275,
        DeserializeFromJson_testcases
    },
    {
        "SerializeToJson",
        NULL,
        NULL,
        112,
        SerializeToJson_testcases
    },
    {
        "SerializeEntityToJson",
        NULL,
        NULL,
        107,
        SerializeEntityToJson_testcases
    },
    {
        "SerializeIterToJson",
        NULL,
        NULL,
        96,
        SerializeIterToJson_testcases
    },
    {
        "SerializeIterToRowJson",
        NULL,
        NULL,
        61,
        SerializeIterToRowJson_testcases
    },
    {
        "SerializeTypeInfoToJson",
        NULL,
        NULL,
        45,
        SerializeTypeInfoToJson_testcases
    },
    {
        "SerializeQueryInfoToJson",
        NULL,
        NULL,
        28,
        SerializeQueryInfoToJson_testcases
    },
    {
        "MetaUtils",
        NULL,
        NULL,
        35,
        MetaUtils_testcases
    },
    {
        "OpaqueTypes",
        NULL,
        NULL,
        41,
        OpaqueTypes_testcases
    },
    {
        "StructInheritance",
        NULL,
        NULL,
        53,
        StructInheritance_testcases
    },
    {
        "Misc",
        NULL,
        NULL,
        40,
        Misc_testcases
    },
    {
        "PrimitiveCompare",
        NULL,
        NULL,
        21,
        PrimitiveCompare_testcases
    },
    {
        "RttCompare",
        NULL,
        NULL,
        33,
        RttCompare_testcases
    },
    {
        "SetRttHooks",
        NULL,
        NULL,
        29,
        SetRttHooks_testcases
    },
    {
        "ValueType",
        NULL,
        NULL,
        95,
        ValueType_testcases
    }
};

int main(int argc, char *argv[]) {
    return bake_test_run("meta", argc, argv, suites, 27);
}
