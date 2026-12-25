
/* A friendly warning from bake.test
 * ----------------------------------------------------------------------------
 * This file is generated. To add/remove testcases modify the 'project.json' of
 * the test project. ANY CHANGE TO THIS FILE IS LOST AFTER (RE)BUILDING!
 * ----------------------------------------------------------------------------
 */

#include <addons.h>

// Testsuite 'Doc'
void Doc_get_set_name(void);
void Doc_get_entity_name(void);
void Doc_get_set_brief(void);
void Doc_get_set_detail(void);
void Doc_get_set_link(void);
void Doc_get_set_uuid(void);
void Doc_set_name_nullptr(void);
void Doc_set_brief_nullptr(void);
void Doc_set_detail_nullptr(void);
void Doc_set_link_nullptr(void);
void Doc_set_color_nullptr(void);
void Doc_set_uuid_nullptr(void);
void Doc_get_set_source_location(void);
void Doc_set_source_location_copies_file(void);
void Doc_set_source_location_nullptr(void);
void Doc_set_source_location_here(void);
void Doc_set_source_location_system(void);
void Doc_set_source_location_observer(void);
void Doc_source_location_not_inherited(void);
void Doc_source_location_reflection(void);

// Testsuite 'Pipeline'
void Pipeline_system_order_same_phase(void);
void Pipeline_system_order_same_phase_after_disable(void);
void Pipeline_system_order_same_phase_after_activate(void);
void Pipeline_system_order_different_phase(void);
void Pipeline_system_order_different_phase_after_disable(void);
void Pipeline_system_order_different_phase_after_activate(void);
void Pipeline_system_order_after_new_system_lower_id(void);
void Pipeline_system_order_after_new_system_inbetween_id(void);
void Pipeline_system_order_after_new_system_higher_id(void);
void Pipeline_system_reverse_order_by_phase_custom_pipeline(void);
void Pipeline_merge_after_staged_out(void);
void Pipeline_merge_after_not_out(void);
void Pipeline_no_merge_after_main_out(void);
void Pipeline_merge_after_staged_in_out(void);
void Pipeline_merge_after_singleton_out(void);
void Pipeline_merge_after_singleton_out_set(void);
void Pipeline_no_merge_after_singleton_out_no_read(void);
void Pipeline_merge_after_staged_inout_main_implicit_inout(void);
void Pipeline_merge_after_staged_inout_main_inout(void);
void Pipeline_switch_pipeline(void);
void Pipeline_run_pipeline(void);
void Pipeline_get_pipeline_from_stage(void);
void Pipeline_3_systems_3_types(void);
void Pipeline_random_read_after_random_write_out_in(void);
void Pipeline_random_read_after_random_write_inout_in(void);
void Pipeline_random_read_after_random_write_out_inout(void);
void Pipeline_random_read_after_random_write_inout_inout(void);
void Pipeline_random_read_after_random_write_w_not_write(void);
void Pipeline_random_read_after_random_write_w_not_read(void);
void Pipeline_random_read_after_random_write_w_wildcard(void);
void Pipeline_random_in_after_random_inout_after_random_out(void);
void Pipeline_stage_write_before_read(void);
void Pipeline_mixed_multithreaded(void);
void Pipeline_mixed_multithreaded_tasks(void);
void Pipeline_mixed_staging(void);
void Pipeline_no_staging_system_create_query(void);
void Pipeline_single_threaded_pipeline_change(void);
void Pipeline_multi_threaded_pipeline_change(void);
void Pipeline_multi_threaded_pipeline_change_tasks(void);
void Pipeline_activate_after_add(void);
void Pipeline_match_all_after_pipeline_rebuild(void);
void Pipeline_empty_pipeline(void);
void Pipeline_custom_pipeline_w_system_macro(void);
void Pipeline_pipeline_w_short_notation(void);
void Pipeline_stack_allocator_after_progress(void);
void Pipeline_stack_allocator_after_progress_w_pipeline_change(void);
void Pipeline_iter_from_world_in_singlethread_system_multitead_app(void);
void Pipeline_iter_from_world_in_singlethread_system_multitead_app_tasks(void);
void Pipeline_no_staging_after_inactive_system(void);
void Pipeline_inactive_system_after_no_staging_system_no_defer_w_filter(void);
void Pipeline_inactive_system_after_2_no_staging_system_no_defer_w_filter(void);
void Pipeline_inactive_system_after_no_staging_system_no_defer_w_filter_w_no_staging_at_end(void);
void Pipeline_inactive_multithread_system_after_no_staging_system_no_defer(void);
void Pipeline_inactive_multithread_tasks_system_after_no_staging_system_no_defer(void);
void Pipeline_inactive_multithread_system_after_no_staging_system_no_defer_w_no_staging_at_end(void);
void Pipeline_inactive_multithread_tasks_system_after_no_staging_system_no_defer_w_no_staging_at_end(void);
void Pipeline_multi_threaded_pipeline_change_w_only_singlethreaded(void);
void Pipeline_multi_threaded_tasks_pipeline_change_w_only_singlethreaded(void);
void Pipeline_sync_after_not_out_for_out(void);
void Pipeline_pair_wildcard_read_after_staged_write(void);
void Pipeline_pair_read_after_staged_wildcard_write(void);
void Pipeline_no_sync_after_pair_wildcard_read_after_unmatching_staged_write(void);
void Pipeline_no_merge_after_from_nothing_w_default_inout(void);
void Pipeline_on_merge_activate_system_before_merge(void);
void Pipeline_disable_phase(void);
void Pipeline_disable_parent(void);
void Pipeline_multi_threaded_no_staging_w_add_after_read(void);
void Pipeline_multi_threaded_tasks_no_staging_w_add_after_read(void);
void Pipeline_1_startup_system(void);
void Pipeline_2_startup_systems(void);
void Pipeline_2_startup_phases(void);
void Pipeline_2_startup_systems_w_merge(void);
void Pipeline_inactive_last_system_merge_count(void);
void Pipeline_inactive_middle_system_merge_count(void);
void Pipeline_last_no_readonly_system_merge_count(void);
void Pipeline_2_pipelines_1_system(void);
void Pipeline_builtin_pipeline_w_self_system_term(void);
void Pipeline_custom_pipeline_w_self_system_term(void);
void Pipeline_switch_from_threads_to_tasks(void);
void Pipeline_switch_from_tasks_to_threads(void);
void Pipeline_run_pipeline_multithreaded(void);
void Pipeline_run_pipeline_multithreaded_tasks(void);
void Pipeline_pipeline_init_no_terms(void);
void Pipeline_pipeline_init_no_system_term(void);
void Pipeline_disable_component_from_immediate_system(void);
void Pipeline_run_w_empty_query(void);
void Pipeline_run_w_0_src_query(void);
void Pipeline_inout_none_after_write(void);
void Pipeline_empty_pipeline_after_disable_phase(void);
void Pipeline_set_time_scale_w_stage(void);
void Pipeline_set_time_scale_w_readonly(void);
void Pipeline_init_failure_preserves_user_entity(void);
void Pipeline_update_pipeline_replaces_existing(void);
void Pipeline_write_wildcard_w_fixed_src_term(void);
void Pipeline_write_wildcard_w_var_src_term(void);
void Pipeline_write_id_w_fixed_src_read_term(void);
void Pipeline_write_wildcard_w_fixed_src_term_merge_next_system(void);
void Pipeline_system_tag_wo_poly(void);
void Pipeline_system_init_fail_w_entity(void);
void Pipeline_custom_pipeline_optional_system_term(void);
void Pipeline_run_pipeline_wo_state(void);
void Pipeline_run_pipeline_after_update_invalid_query(void);
void Pipeline_run_pipeline_from_system_w_task_threads(void);
void Pipeline_run_pipeline_after_all_systems_removed(void);
void Pipeline_run_pipeline_after_all_systems_deleted(void);
void Pipeline_progress_w_stage_count(void);
void Pipeline_progress_w_stage_count_after_threads(void);

// Testsuite 'SystemMisc'
void SystemMisc_invalid_not_without_id(void);
void SystemMisc_invalid_optional_without_id(void);
void SystemMisc_invalid_entity_without_id(void);
void SystemMisc_invalid_empty_element(void);
void SystemMisc_invalid_empty_or(void);
void SystemMisc_invalid_or_w_not(void);
void SystemMisc_invalid_not_w_or(void);
void SystemMisc_invalid_0_w_and(void);
void SystemMisc_invalid_0_w_from_entity(void);
void SystemMisc_invalid_component_id(void);
void SystemMisc_invalid_entity_id(void);
void SystemMisc_invalid_null_string(void);
void SystemMisc_invalid_empty_string(void);
void SystemMisc_invalid_empty_string_w_space(void);
void SystemMisc_redefine_row_system(void);
void SystemMisc_update_row_system(void);
void SystemMisc_system_w_or_prefab(void);
void SystemMisc_system_w_or_disabled(void);
void SystemMisc_system_w_or_disabled_and_prefab(void);
void SystemMisc_table_columns_access(void);
void SystemMisc_dont_enable_after_rematch(void);
void SystemMisc_ensure_single_merge(void);
void SystemMisc_match_system(void);
void SystemMisc_system_initial_state(void);
void SystemMisc_add_own_component(void);
void SystemMisc_change_system_action(void);
void SystemMisc_system_readeactivate(void);
void SystemMisc_system_readeactivate_w_2_systems(void);
void SystemMisc_add_to_system_in_progress(void);
void SystemMisc_redefine_null_signature(void);
void SystemMisc_redefine_0_signature(void);
void SystemMisc_redeclare_system_explicit_id(void);
void SystemMisc_redeclare_system_explicit_id_null_expr(void);
void SystemMisc_redeclare_system_explicit_id_no_name(void);
void SystemMisc_update_null_signature(void);
void SystemMisc_update_0_signature(void);
void SystemMisc_update_system_explicit_id(void);
void SystemMisc_update_system_explicit_id_null_expr(void);
void SystemMisc_update_system_explicit_id_no_name(void);
void SystemMisc_declare_different_id_same_name(void);
void SystemMisc_declare_different_id_same_name_w_scope(void);
void SystemMisc_rw_in_implicit_any(void);
void SystemMisc_rw_in_implicit_shared(void);
void SystemMisc_rw_in_implicit_from_empty(void);
void SystemMisc_rw_in_implicit_from_entity(void);
void SystemMisc_rw_out_explicit_any(void);
void SystemMisc_rw_out_explicit_shared(void);
void SystemMisc_rw_out_explicit_from_empty(void);
void SystemMisc_rw_out_explicit_from_entity(void);
void SystemMisc_activate_system_for_table_w_n_pairs(void);
void SystemMisc_get_query(void);
void SystemMisc_set_get_context(void);
void SystemMisc_set_get_binding_context(void);
void SystemMisc_deactivate_after_disable(void);
void SystemMisc_delete_system(void);
void SystemMisc_delete_pipeline_system(void);
void SystemMisc_delete_system_w_ctx(void);
void SystemMisc_update_ctx(void);
void SystemMisc_partial_update_preserves_ctx(void);
void SystemMisc_run_custom_run_action(void);
void SystemMisc_pipeline_custom_run_action(void);
void SystemMisc_change_custom_run_action(void);
void SystemMisc_custom_run_action_call_next(void);
void SystemMisc_system_w_short_notation(void);
void SystemMisc_update_interval_w_system_init(void);
void SystemMisc_update_rate_w_system_init(void);
void SystemMisc_system_w_interval_rate_stop_timer(void);
void SystemMisc_system_w_rate_filter_self(void);
void SystemMisc_system_same_interval_same_tick(void);
void SystemMisc_system_no_id_in_scope(void);
void SystemMisc_register_callback_after_run(void);
void SystemMisc_register_run_after_callback(void);
void SystemMisc_register_callback_after_run_ctx(void);
void SystemMisc_register_run_after_callback_ctx(void);
void SystemMisc_set_group(void);
void SystemMisc_run_w_query_next(void);
void SystemMisc_missing_callback(void);
void SystemMisc_locked_storage_cached(void);
void SystemMisc_locked_storage_mixed(void);
void SystemMisc_locked_storage_cached_immediate(void);
void SystemMisc_locked_storage_mixed_immediate(void);
void SystemMisc_locked_storage_cached_immediate_w_stage(void);
void SystemMisc_locked_storage_mixed_immediate_w_stage(void);
void SystemMisc_locked_storage_cached_other(void);
void SystemMisc_locked_storage_mixed_other(void);
void SystemMisc_locked_storage_cached_immediate_other(void);
void SystemMisc_locked_storage_mixed_immediate_other(void);
void SystemMisc_locked_storage_cached_immediate_w_stage_other(void);
void SystemMisc_locked_storage_mixed_immediate_w_stage_other(void);
void SystemMisc_init_error_keeps_existing_entity(void);
void SystemMisc_instantiate_prefab_w_child_system(void);

// Testsuite 'SystemPeriodic'
void SystemPeriodic_1_type_1_component(void);
void SystemPeriodic_1_type_3_component(void);
void SystemPeriodic_3_type_1_component(void);
void SystemPeriodic_2_type_3_component(void);
void SystemPeriodic_1_type_1_component_1_tag(void);
void SystemPeriodic_2_type_1_component_1_tag(void);
void SystemPeriodic_2_type_1_and_1_not(void);
void SystemPeriodic_2_type_2_and_1_not(void);
void SystemPeriodic_2_type_2_and_2_not(void);
void SystemPeriodic_4_type_1_and_1_or(void);
void SystemPeriodic_4_type_1_and_1_or_of_3(void);
void SystemPeriodic_1_type_1_and_1_or(void);
void SystemPeriodic_2_type_1_and_1_optional(void);
void SystemPeriodic_2_type_2_and_1_optional(void);
void SystemPeriodic_6_type_1_and_2_optional(void);
void SystemPeriodic_ensure_optional_is_unset_column(void);
void SystemPeriodic_ensure_optional_is_null_shared(void);
void SystemPeriodic_match_2_systems_w_populated_table(void);
void SystemPeriodic_on_period(void);
void SystemPeriodic_on_period_long_delta(void);
void SystemPeriodic_disabled(void);
void SystemPeriodic_2_disabled(void);
void SystemPeriodic_two_refs(void);
void SystemPeriodic_filter_disabled(void);
void SystemPeriodic_match_disabled(void);
void SystemPeriodic_match_disabled_and_enabled(void);
void SystemPeriodic_match_prefab(void);
void SystemPeriodic_match_prefab_and_normal(void);
void SystemPeriodic_is_shared_on_column_not_set(void);
void SystemPeriodic_owned_column(void);
void SystemPeriodic_owned_not_column(void);
void SystemPeriodic_owned_or_column(void);
void SystemPeriodic_shared_column(void);
void SystemPeriodic_shared_not_column(void);
void SystemPeriodic_shared_or_column(void);
void SystemPeriodic_container_dont_match_inheritance(void);
void SystemPeriodic_cascade_dont_match_inheritance(void);
void SystemPeriodic_not_from_entity(void);
void SystemPeriodic_sys_context(void);
void SystemPeriodic_get_sys_context_from_param(void);
void SystemPeriodic_owned_only(void);
void SystemPeriodic_shared_only(void);
void SystemPeriodic_is_in_readonly(void);
void SystemPeriodic_get_period(void);
void SystemPeriodic_and_type(void);
void SystemPeriodic_or_type(void);

// Testsuite 'Timer'
void Timer_timeout(void);
void Timer_interval(void);
void Timer_shared_timeout(void);
void Timer_shared_interval(void);
void Timer_start_stop_one_shot(void);
void Timer_start_stop_interval(void);
void Timer_rate_filter(void);
void Timer_rate_filter_w_rate_filter_src(void);
void Timer_rate_filter_w_timer_src(void);
void Timer_rate_filter_with_empty_src(void);
void Timer_one_shot_timer_entity(void);
void Timer_interval_timer_entity(void);
void Timer_rate_entity(void);
void Timer_nested_rate_entity(void);
void Timer_nested_rate_entity_empty_src(void);
void Timer_naked_tick_entity(void);
void Timer_stop_timer_w_rate(void);
void Timer_stop_timer_w_rate_same_src(void);
void Timer_randomize_timers(void);
void Timer_rate_filter_wo_rate(void);

// Testsuite 'SystemCascade'
void SystemCascade_cascade_depth_1(void);
void SystemCascade_cascade_depth_2(void);
void SystemCascade_cascade_depth_2_new_syntax(void);
void SystemCascade_add_after_match(void);
void SystemCascade_adopt_after_match(void);
void SystemCascade_custom_relation_cascade_depth_1(void);
void SystemCascade_custom_relation_cascade_depth_2(void);
void SystemCascade_custom_relation_add_after_match(void);
void SystemCascade_custom_relation_adopt_after_match(void);

// Testsuite 'SystemManual'
void SystemManual_setup(void);
void SystemManual_1_type_1_component(void);
void SystemManual_dont_run_w_unmatching_entity_query(void);

// Testsuite 'Tasks'
void Tasks_no_components(void);
void Tasks_one_tag(void);
void Tasks_from_system(void);
void Tasks_tasks_in_phases(void);

// Testsuite 'System_w_FromParent'
void System_w_FromParent_setup(void);
void System_w_FromParent_1_column_from_container(void);
void System_w_FromParent_2_column_1_from_container(void);
void System_w_FromParent_3_column_2_from_container(void);
void System_w_FromParent_2_column_1_from_container_w_not(void);
void System_w_FromParent_2_column_1_from_container_w_not_prefab(void);
void System_w_FromParent_3_column_1_from_container_1_from_container_w_not(void);
void System_w_FromParent_2_column_1_from_container_w_or(void);
void System_w_FromParent_select_same_from_container(void);
void System_w_FromParent_add_component_after_match(void);
void System_w_FromParent_add_component_after_match_and_rematch(void);
void System_w_FromParent_add_component_after_match_unmatch(void);
void System_w_FromParent_add_component_after_match_unmatch_match(void);
void System_w_FromParent_add_component_after_match_2_systems(void);
void System_w_FromParent_add_component_in_progress_after_match(void);
void System_w_FromParent_add_component_after_match_and_rematch_w_entity_type_expr(void);
void System_w_FromParent_add_component_after_match_and_rematch_w_entity_type_expr_in_progress(void);
void System_w_FromParent_adopt_after_match(void);
void System_w_FromParent_new_child_after_match(void);
void System_w_FromParent_realloc_after_match(void);

// Testsuite 'System_w_Empty'
void System_w_Empty_2_column_1_from_id(void);
void System_w_Empty_3_column_2_from_id(void);
void System_w_Empty_column_type(void);

// Testsuite 'System_w_FromSystem'
void System_w_FromSystem_2_column_1_from_system(void);
void System_w_FromSystem_3_column_2_from_system(void);
void System_w_FromSystem_auto_add_tag(void);

// Testsuite 'System_w_FromEntity'
void System_w_FromEntity_2_column_1_from_entity(void);
void System_w_FromEntity_task_from_entity(void);
void System_w_FromEntity_task_not_from_entity(void);

// Testsuite 'Stats'
void Stats_get_world_stats(void);
void Stats_get_pipeline_stats_before_progress_mini_world(void);
void Stats_get_pipeline_stats_before_progress(void);
void Stats_get_pipeline_stats_after_progress_no_systems(void);
void Stats_get_pipeline_stats_after_progress_1_system(void);
void Stats_get_pipeline_stats_after_progress_1_inactive_system(void);
void Stats_get_pipeline_stats_after_progress_2_systems(void);
void Stats_get_pipeline_stats_after_progress_2_systems_one_merge(void);
void Stats_get_entity_count(void);
void Stats_get_pipeline_stats_w_task_system(void);
void Stats_get_not_alive_entity_count(void);
void Stats_progress_stats_systems(void);
void Stats_system_time_spent_w_threads(void);
void Stats_system_time_spent_single_threaded_w_threads(void);
void Stats_system_time_spent_reset_each_frame(void);
void Stats_system_time_spent_change_threads(void);
void Stats_progress_stats_w_threads(void);
void Stats_get_pipeline_stats_wo_state(void);
void Stats_monitor_w_huge_time_scale(void);
void Stats_instantiate_prefab_w_stats_components(void);
void Stats_prune_stats_of_deleted_system(void);
void Stats_prune_stats_of_deleted_pipeline(void);

// Testsuite 'Memory'
void Memory_query_memory_no_cache(void);
void Memory_query_memory_trivial_cache(void);
void Memory_query_memory_non_trivial_cache(void);
void Memory_query_memory_with_groups(void);
void Memory_query_memory_with_variables(void);
void Memory_query_memory_with_monitors(void);
void Memory_commands_memory(void);
void Memory_table_memory_histogram(void);
void Memory_sparse_component_memory(void);
void Memory_sparse_tag_memory(void);
void Memory_root_table_memory(void);
void Memory_toggle_bitset_memory(void);
void Memory_wildcard_observer_memory(void);
void Memory_entity_range_memory(void);
void Memory_world_memory_collection_time(void);

// Testsuite 'Run'
void Run_setup(void);
void Run_run(void);
void Run_run_w_param(void);
void Run_run_no_match(void);
void Run_run_w_interrupt(void);
void Run_run_staging(void);
void Run_run_with_stage(void);

// Testsuite 'MultiThread'
void MultiThread_setup(void);
void MultiThread_create_query_from_stage(void);
void MultiThread_2_thread_1_entity(void);
void MultiThread_2_thread_2_entity(void);
void MultiThread_2_thread_5_entity(void);
void MultiThread_2_thread_10_entity(void);
void MultiThread_3_thread_1_entity(void);
void MultiThread_3_thread_2_entity(void);
void MultiThread_3_thread_5_entity(void);
void MultiThread_3_thread_10_entity(void);
void MultiThread_4_thread_1_entity(void);
void MultiThread_4_thread_2_entity(void);
void MultiThread_4_thread_5_entity(void);
void MultiThread_4_thread_10_entity(void);
void MultiThread_5_thread_1_entity(void);
void MultiThread_5_thread_2_entity(void);
void MultiThread_5_thread_5_entity(void);
void MultiThread_5_thread_10_entity(void);
void MultiThread_6_thread_1_entity(void);
void MultiThread_6_thread_2_entity(void);
void MultiThread_6_thread_5_entity(void);
void MultiThread_6_thread_10_entity(void);
void MultiThread_2_thread_1_entity_instanced(void);
void MultiThread_2_thread_5_entity_instanced(void);
void MultiThread_2_thread_10_entity_instanced(void);
void MultiThread_2_thread_test_combs_100_entity_w_next_worker(void);
void MultiThread_2_thread_test_combs_100_entity(void);
void MultiThread_3_thread_test_combs_100_entity(void);
void MultiThread_4_thread_test_combs_100_entity(void);
void MultiThread_5_thread_test_combs_100_entity(void);
void MultiThread_6_thread_test_combs_100_entity(void);
void MultiThread_2_thread_test_combs_100_entity_2_types(void);
void MultiThread_3_thread_test_combs_100_entity_2_types(void);
void MultiThread_4_thread_test_combs_100_entity_2_types(void);
void MultiThread_5_thread_test_combs_100_entity_2_types(void);
void MultiThread_6_thread_test_combs_100_entity_2_types(void);
void MultiThread_change_thread_count(void);
void MultiThread_multithread_quit(void);
void MultiThread_schedule_w_tasks(void);
void MultiThread_reactive_system(void);
void MultiThread_fini_after_set_threads(void);
void MultiThread_2_threads_single_threaded_system(void);
void MultiThread_no_staging_w_multithread(void);
void MultiThread_multithread_w_monitor_addon(void);
void MultiThread_get_ctx(void);
void MultiThread_get_binding_ctx(void);
void MultiThread_get_ctx_w_run(void);
void MultiThread_get_binding_ctx_w_run(void);
void MultiThread_bulk_new_in_no_readonly_w_multithread(void);
void MultiThread_bulk_new_in_no_readonly_w_multithread_2(void);
void MultiThread_run_first_worker_on_main(void);
void MultiThread_run_single_thread_on_main(void);
void MultiThread_run_pipeline_worker_delta_time(void);
void MultiThread_spurious_cond_wakeup(void);
void MultiThread_spurious_worker_cond_wakeup(void);
void MultiThread_spurious_main_cond_wakeup(void);

// Testsuite 'MultiThreadStaging'
void MultiThreadStaging_setup(void);
void MultiThreadStaging_2_threads_add_to_current(void);
void MultiThreadStaging_3_threads_add_to_current(void);
void MultiThreadStaging_4_threads_add_to_current(void);
void MultiThreadStaging_5_threads_add_to_current(void);
void MultiThreadStaging_6_threads_add_to_current(void);
void MultiThreadStaging_2_threads_on_add(void);
void MultiThreadStaging_custom_thread_auto_merge(void);
void MultiThreadStaging_set_pair_w_new_target_defer(void);
void MultiThreadStaging_set_pair_w_new_target_tgt_component_defer(void);

// Testsuite 'Modules'
void Modules_setup(void);
void Modules_simple_module(void);
void Modules_import_module_from_system(void);
void Modules_import_again(void);
void Modules_scoped_component(void);
void Modules_scoped_tag(void);
void Modules_scoped_system(void);
void Modules_scoped_entity(void);
void Modules_name_prefix_component(void);
void Modules_name_prefix_tag(void);
void Modules_name_prefix_system(void);
void Modules_name_prefix_entity(void);
void Modules_name_prefix_prefab(void);
void Modules_name_prefix_pipeline(void);
void Modules_name_prefix_trigger(void);
void Modules_name_prefix_underscore(void);
void Modules_lookup_by_symbol(void);
void Modules_nested_module(void);
void Modules_module_tag_on_namespace(void);
void Modules_module_tag_on_namespace_on_add(void);
void Modules_module_tag_on_namespace_on_add_2_levels(void);
void Modules_import_monitor_2_worlds(void);
void Modules_import_monitor_after_mini(void);
void Modules_import_2_worlds(void);
void Modules_component_parent_does_not_become_module(void);
void Modules_module_has_singleton(void);
void Modules_import_w_uppercase_name(void);
void Modules_import_parent_from_child_module(void);

// Testsuite 'App'
void App_app_w_frame_action(void);
void App_app_w_default_frame_action(void);
void App_app_w_set_threads(void);
void App_app_w_set_task_threads(void);
void App_app_w_set_target_fps(void);
void App_app_w_set_frames(void);

// Testsuite 'Http'
void Http_teardown(void);
void Http_teardown_started(void);
void Http_teardown_stopped(void);
void Http_stop_start(void);
void Http_decode_plus(void);
void Http_query_params_max(void);
void Http_headers_and_body(void);
void Http_headers_max_with_body(void);
void Http_empty_target_encoded_path(void);
void Http_stop_double_close(void);
void Http_request_headers_then_body(void);
void Http_request_body_in_chunks(void);
void Http_request_not_handled(void);
void Http_cached_reply_content_type(void);
void Http_cached_reply_status(void);
void Http_request_after_delay(void);
void Http_request_after_dequeues(void);
void Http_idle_connection_does_not_block(void);
void Http_recv_timeout(void);
void Http_deferred_reply_not_on_connection(void);
void Http_deferred_reply(void);
void Http_deferred_reply_after_write_shutdown(void);
void Http_deferred_reply_does_not_block(void);
void Http_deferred_reply_cancel_on_close(void);
void Http_invalid_send_queue_wait(void);
void Http_send_queue_wait_over_1s(void);
void Http_cached_reply_status_after_purge(void);
void Http_in_process_request_locks_cache(void);
void Http_slow_client_does_not_block_others(void);
void Http_unread_reply_does_not_block_others(void);
void Http_invalid_request_closes_connection(void);
void Http_unsupported_method_closes_connection(void);
void Http_unsupported_method_counts_as_invalid(void);
void Http_half_closed_request_closes_connection(void);
void Http_unread_reply_closed_after_deadline(void);
void Http_unread_reply_does_not_exhaust_send_queue(void);
void Http_fini_in_request(void);

// Testsuite 'Rest'
void Rest_setup(void);
void Rest_teardown(void);
void Rest_get(void);
void Rest_get_cached(void);
void Rest_get_cached_invalid(void);
void Rest_try_query(void);
void Rest_query(void);
void Rest_named_query(void);
void Rest_query_error_restores_log(void);
void Rest_call(void);
void Rest_call_string(void);
void Rest_call_zero_arguments(void);
void Rest_call_invalid_argument_after_string(void);
void Rest_call_argument_expression(void);
void Rest_call_return_type_ctor_illegal(void);
void Rest_call_missing_argument(void);
void Rest_call_not_found(void);
void Rest_entity_not_found_w_dot_sep(void);
void Rest_tables(void);
void Rest_components(void);
void Rest_type_info_non_existing_entity(void);
void Rest_type_info_not_component(void);
void Rest_type_info_component_without_reflection(void);
void Rest_type_info_component_with_reflection(void);
void Rest_request_commands(void);
void Rest_request_commands_2_syncs(void);
void Rest_request_commands_no_frames(void);
void Rest_request_commands_no_commands(void);
void Rest_request_commands_garbage_collect(void);
void Rest_script_error(void);
void Rest_script_error_new_script_deferred(void);
void Rest_script_update(void);
void Rest_script_update_w_body(void);
void Rest_put_entity_invalid_id(void);
void Rest_script_update_new_script(void);
void Rest_import_rest_after_mini(void);
void Rest_get_pipeline_stats_after_delete_system(void);
void Rest_request_world_summary_before_monitor_sys_run(void);
void Rest_escape_backslash(void);
void Rest_entity_name_w_spaces(void);
void Rest_query_w_spaces(void);
void Rest_request_small_buffer_plus_one(void);
void Rest_request_ending_in_pct(void);
void Rest_request_ending_in_2_pct(void);
void Rest_request_ending_in_pct_single_digit(void);
void Rest_request_ending_in_pct_invalid_code(void);
void Rest_world_has_build_info(void);
void Rest_world_default(void);
void Rest_world_builtin(void);
void Rest_world_modules(void);
void Rest_world_builtin_and_modules(void);
void Rest_world_explicit_false(void);
void Rest_app_enable_rest(void);
void Rest_readonly(void);
void Rest_command_new_session(void);
void Rest_command_run(void);
void Rest_command_run_error(void);
void Rest_command_run_offset_limit(void);
void Rest_command_run_string_lines(void);
void Rest_command_history(void);
void Rest_command_history_results(void);
void Rest_command_delete_session(void);
void Rest_command_invalid_session(void);
void Rest_shell_resource(void);
void Rest_shell_resource_binary(void);
void Rest_shell_resource_unknown(void);
void Rest_shell_resource_other_session(void);
void Rest_shell_resource_deleted_session(void);
void Rest_shell_resource_command(void);
void Rest_command_run_multiple(void);
void Rest_command_run_multiple_error(void);
void Rest_command_run_multiple_offset_limit(void);
void Rest_root_shell_instructions(void);
void Rest_get_stats_wo_stats_import(void);
void Rest_get_pretty(void);
void Rest_query_pretty(void);
void Rest_world_pretty(void);
void Rest_put_component_copy_illegal(void);
void Rest_put_component_copy_ctor_illegal(void);
void Rest_put_component_script(void);
void Rest_put_component_ctor_illegal(void);
void Rest_set_twice_releases_server(void);
void Rest_command_async_sync_request(void);
void Rest_command_async_resolve(void);
void Rest_command_async_timeout(void);
void Rest_command_async_cancel_on_disconnect(void);
void Rest_command_async_concurrent_sessions(void);
void Rest_command_async_server_fini(void);
void Rest_put_component_size_in_use(void);
void Rest_request_commands_nested_sync(void);
void Rest_script_save_file(void);
void Rest_script_save_file_open_fails(void);
void Rest_get_world_stats_missing_period(void);
void Rest_query_invalid_offset_limit(void);
void Rest_error_escapes_json(void);
void Rest_readonly_get_does_not_modify(void);
void Rest_put_component_name_wo_value(void);
void Rest_put_component_parent_wo_value(void);
void Rest_command_history_offset_overflow(void);
void Rest_component_endpoint_errors(void);
void Rest_shell_script_sync_deleted_component(void);
void Rest_query_or_component_then_tag(void);
void Rest_shell_input_state_removed(void);
void Rest_query_and_from_component(void);
void Rest_command_schema_type_wo_kind_component(void);
void Rest_put_component_enum_constant_w_string_value(void);
void Rest_query_row_field_dont_fragment_inherit_wildcard(void);
void Rest_toggle_pair_without_component_record(void);
void Rest_get_pipeline_stats_deleted_system(void);
void Rest_query_value_pair_transitive_relationship(void);
void Rest_query_member_term_without_struct_parent(void);
void Rest_query_member_term_without_target(void);
void Rest_put_component_value_dtor_illegal(void);
void Rest_query_member_optional_any_target(void);
void Rest_put_component_exclusive_pair_on_builtin_entity(void);
void Rest_delete_component_childof_from_core_module(void);
void Rest_delete_dont_fragment_component_from_builtin_entity(void);
void Rest_delete_dont_fragment_wildcard_pair_from_builtin_entity(void);
void Rest_put_component_childof_self(void);
void Rest_put_component_isa_self(void);
void Rest_query_cached_wildcard_dont_fragment(void);
void Rest_query_cache_wildcard_childof_after_wildcard(void);
void Rest_query_transitive_lookup_var_src(void);
void Rest_put_component_opaque_collection_without_ensure_element(void);
void Rest_toggle_id_with_flags(void);
void Rest_query_value_pair_source(void);
void Rest_put_component_value_copy_illegal_type(void);
void Rest_query_name_poly_observer_without_observer(void);
void Rest_put_component_wildcard_id(void);
void Rest_query_match_entity_w_empty_name(void);
void Rest_call_param_type_ctor_illegal(void);
void Rest_get_component_id_zero(void);
void Rest_query_named_dont_fragment_invalid_vars(void);
void Rest_disable_module_rest_without_server(void);
void Rest_delete_component_from_builtin_entity(void);
void Rest_request_commands_frame_negative(void);
void Rest_shell_get_copy_illegal_component(void);
void Rest_put_component_value_poly_copy(void);
void Rest_shell_session_parent_deleted(void);
void Rest_put_component_opaque_array_elem_out_of_bounds(void);
void Rest_query_not_dont_fragment_wildcard_src(void);
void Rest_shell_mv_wildcard_parent(void);
void Rest_put_component_opaque_collection_runtime_struct_elem_without_ensure_element(void);
void Rest_put_component_opaque_collection_struct_elem_without_ensure_element(void);
void Rest_shell_set_value_ctor_illegal(void);
void Rest_shell_result_type_deleted_in_batch(void);
void Rest_query_toggle_after_this_entity_var(void);
void Rest_query_this_entity_src_up_cached(void);
void Rest_put_component_value_member_dtor_illegal(void);
void Rest_put_component_isa_parent_prefab(void);
void Rest_type_info_opaque_as_type_reset(void);
void Rest_instantiate_prefab_w_failed_script_observer(void);
void Rest_call_map_param_vector_expr(void);
void Rest_call_map_param_non_numeric_key_cast(void);
void Rest_query_value_pair_oneof_relationship(void);
void Rest_query_info_value_pair_target(void);
void Rest_shell_query_none_sparse_field(void);
void Rest_delete_component_invalid_pair(void);
void Rest_query_toggle_non_this_src(void);
void Rest_query_row_field_derived_sparse_component(void);
void Rest_query_not_scope_this_entity_then_this_term(void);
void Rest_shell_add_childof_cycle(void);
void Rest_call_function_without_return_type(void);
void Rest_query_member_term_non_entity_value_as_var(void);
void Rest_put_entity_wildcard_parent(void);
void Rest_shell_script_write_wildcard_entity(void);
void Rest_put_component_invalid_parent_value(void);
void Rest_put_component_parent_value_descendant(void);
void Rest_put_component_parent_value_0(void);
void Rest_put_component_parent_value_not_alive(void);
void Rest_put_component_vector_elem_dtor_illegal(void);
void Rest_shell_emit_wildcard_event(void);
void Rest_shell_script_remove_zero_component(void);
void Rest_shell_schema_value_ctor_illegal(void);
void Rest_toggle_builtin_entity(void);
void Rest_query_cache_many_up_traversals(void);
void Rest_delete_entity_cached_up_term_traversal_target(void);
void Rest_shell_mv_builtin_entity(void);
void Rest_request_commands_capture_after_server_fini(void);
void Rest_query_cache_up_trav_and_isa_same_table(void);
void Rest_put_component_parent_without_value(void);
void Rest_query_member_term_sparse_component(void);
void Rest_delete_ordered_children_w_parent_component_children(void);
void Rest_delete_wildcard_w_ordered_children_w_parent_component_children(void);
void Rest_query_row_field_sparse_mismatch_derived_component(void);
void Rest_query_pair_target_var_value_pair(void);
void Rest_put_component_value_deleted_constraint(void);
void Rest_delete_entity_w_on_delete_panic(void);
void Rest_toggle_enable_builtin_entity_not_disabled(void);
void Rest_get_component_invalid_pair(void);
void Rest_put_component_invalid_id_0(void);
void Rest_toggle_invalid_id_0(void);
void Rest_put_entity_while_world_readonly(void);
void Rest_delete_entity_builtin(void);
void Rest_script_interpolated_query_unresolved_identifier(void);
void Rest_components_wo_stats_module_in_other_world(void);
void Rest_tables_wo_stats_module_in_other_world(void);
void Rest_queries_wo_stats_module_in_other_world(void);
void Rest_put_script_wo_script_module(void);
void Rest_call_wo_script_module(void);
void Rest_shell_session_wo_script_module(void);
void Rest_shell_session_mini_world(void);
void Rest_put_entity_path_exceeds_max_depth(void);
void Rest_put_script_clear_child_of_instantiated_prefab(void);
void Rest_get_world_component_build_info_null_lists(void);
void Rest_put_component_parent_on_builtin_entity(void);
void Rest_components_pair_is_tag(void);
void Rest_put_component_singleton_on_other_entity(void);

// Testsuite 'Metrics'
void Metrics_member_gauge_1_entity(void);
void Metrics_member_gauge_2_entities(void);
void Metrics_member_gauge_2_entities_1_existing(void);
void Metrics_member_gauge_2_entities_update(void);
void Metrics_member_gauge_w_remove(void);
void Metrics_member_gauge_w_clear(void);
void Metrics_member_gauge_w_delete(void);
void Metrics_id_gauge_1_entity(void);
void Metrics_id_gauge_2_entities(void);
void Metrics_id_gauge_2_entities_1_existing(void);
void Metrics_id_gauge_w_remove(void);
void Metrics_id_gauge_w_clear(void);
void Metrics_id_gauge_w_delete(void);
void Metrics_oneof_gauge_3_entities(void);
void Metrics_oneof_gauge_3_entities_1_existing(void);
void Metrics_oneof_gauge_w_remove(void);
void Metrics_oneof_gauge_w_clear(void);
void Metrics_oneof_gauge_w_delete(void);
void Metrics_oneof_to_snake_case(void);
void Metrics_member_counter(void);
void Metrics_member_auto_counter(void);
void Metrics_id_counter(void);
void Metrics_oneof_counter(void);
void Metrics_metric_description(void);
void Metrics_id_count(void);
void Metrics_id_target_count(void);
void Metrics_metric_instance_has_doc_name(void);
void Metrics_metric_nested_member(void);
void Metrics_metric_nested_member_counter(void);
void Metrics_metric_nested_member_counter_increment(void);
void Metrics_id_w_member_same_type(void);
void Metrics_id_w_member_mismatching_type(void);
void Metrics_pair_member_rel_type(void);
void Metrics_pair_member_tgt_type(void);
void Metrics_pair_dotmember_rel_type(void);
void Metrics_pair_dotmember_tgt_type(void);
void Metrics_pair_member_counter_increment(void);
void Metrics_add_internal_components(void);
void Metrics_member_gauge_large_offset(void);
void Metrics_delete_metric_w_sibling_metrics(void);

// Testsuite 'Alerts'
void Alerts_one_active_alert(void);
void Alerts_two_active_alerts(void);
void Alerts_alert_message(void);
void Alerts_alert_message_w_this_var(void);
void Alerts_alert_message_w_var(void);
void Alerts_alert_message_w_changed_var(void);
void Alerts_set_doc_name(void);
void Alerts_set_brief(void);
void Alerts_alert_instance_has_doc_name(void);
void Alerts_reraise_alert(void);
void Alerts_info_severity(void);
void Alerts_warning_severity(void);
void Alerts_error_severity(void);
void Alerts_expire_after_retain(void);
void Alerts_revive_w_retain(void);
void Alerts_severity_filter(void);
void Alerts_two_severity_filters(void);
void Alerts_severity_filter_w_var(void);
void Alerts_severity_filter_w_var_change_var(void);
void Alerts_member_range_warning(void);
void Alerts_member_range_error(void);
void Alerts_member_range_warning_error(void);
void Alerts_member_range_error_w_warning_severity(void);
void Alerts_member_range_error_w_severity_filter(void);
void Alerts_member_range_warning_w_severity_filter(void);
void Alerts_member_range_pair_id(void);
void Alerts_member_range_invalid_member(void);
void Alerts_member_range_invalid_member_child(void);
void Alerts_member_range_invalid_type(void);
void Alerts_member_range_invalid_member_type(void);
void Alerts_member_range_no_range(void);
void Alerts_member_range_alert_two_instances(void);
void Alerts_member_range_from_var(void);
void Alerts_member_range_from_var_after_remove(void);
void Alerts_retained_alert_w_dead_source(void);
void Alerts_alert_counts(void);
void Alerts_init_error_keeps_existing_entity(void);
void Alerts_init_no_this_error_keeps_existing_entity(void);
void Alerts_instance_w_non_alert_parent(void);
void Alerts_alert_component_wo_severity(void);
void Alerts_alert_after_make_alive_deleted_source(void);

// Testsuite 'EntityRanges'
void EntityRanges_make_alive_recycled_id_w_generation(void);
void EntityRanges_make_alive_delete_recycled_id(void);
void EntityRanges_new_from_range_recycled_id_made_alive(void);

// Testsuite 'Prefab'
void Prefab_set_parent_prefab_w_parent_child(void);
void Prefab_instantiate_max_depth_tree(void);

// Testsuite 'Log'
void Log_parser_error_column_0_at_newline(void);
void Log_capture_ignores_error_from_other_thread(void);
void Log_capture_on_other_thread(void);
void Log_collect_errors_ignores_error_from_other_thread(void);
void Log_capture_keeps_log_level_of_other_thread(void);

// Testsuite 'Json'
void Json_entity_from_json_component_change_alignment_in_use(void);
void Json_entity_from_json_pair_target_trav_flag(void);
void Json_entity_from_json_member_wo_value(void);
void Json_entity_from_json_partially_parsed_component(void);
void Json_entity_from_json_partially_parsed_component_on_set(void);
void Json_entity_from_json_component_change_size_in_use_partially_parsed(void);

bake_test_case Doc_testcases[] = {
    {
        "get_set_name",
        Doc_get_set_name
    },
    {
        "get_entity_name",
        Doc_get_entity_name
    },
    {
        "get_set_brief",
        Doc_get_set_brief
    },
    {
        "get_set_detail",
        Doc_get_set_detail
    },
    {
        "get_set_link",
        Doc_get_set_link
    },
    {
        "get_set_uuid",
        Doc_get_set_uuid
    },
    {
        "set_name_nullptr",
        Doc_set_name_nullptr
    },
    {
        "set_brief_nullptr",
        Doc_set_brief_nullptr
    },
    {
        "set_detail_nullptr",
        Doc_set_detail_nullptr
    },
    {
        "set_link_nullptr",
        Doc_set_link_nullptr
    },
    {
        "set_color_nullptr",
        Doc_set_color_nullptr
    },
    {
        "set_uuid_nullptr",
        Doc_set_uuid_nullptr
    },
    {
        "get_set_source_location",
        Doc_get_set_source_location
    },
    {
        "set_source_location_copies_file",
        Doc_set_source_location_copies_file
    },
    {
        "set_source_location_nullptr",
        Doc_set_source_location_nullptr
    },
    {
        "set_source_location_here",
        Doc_set_source_location_here
    },
    {
        "set_source_location_system",
        Doc_set_source_location_system
    },
    {
        "set_source_location_observer",
        Doc_set_source_location_observer
    },
    {
        "source_location_not_inherited",
        Doc_source_location_not_inherited
    },
    {
        "source_location_reflection",
        Doc_source_location_reflection
    }
};

bake_test_case Pipeline_testcases[] = {
    {
        "system_order_same_phase",
        Pipeline_system_order_same_phase
    },
    {
        "system_order_same_phase_after_disable",
        Pipeline_system_order_same_phase_after_disable
    },
    {
        "system_order_same_phase_after_activate",
        Pipeline_system_order_same_phase_after_activate
    },
    {
        "system_order_different_phase",
        Pipeline_system_order_different_phase
    },
    {
        "system_order_different_phase_after_disable",
        Pipeline_system_order_different_phase_after_disable
    },
    {
        "system_order_different_phase_after_activate",
        Pipeline_system_order_different_phase_after_activate
    },
    {
        "system_order_after_new_system_lower_id",
        Pipeline_system_order_after_new_system_lower_id
    },
    {
        "system_order_after_new_system_inbetween_id",
        Pipeline_system_order_after_new_system_inbetween_id
    },
    {
        "system_order_after_new_system_higher_id",
        Pipeline_system_order_after_new_system_higher_id
    },
    {
        "system_reverse_order_by_phase_custom_pipeline",
        Pipeline_system_reverse_order_by_phase_custom_pipeline
    },
    {
        "merge_after_staged_out",
        Pipeline_merge_after_staged_out
    },
    {
        "merge_after_not_out",
        Pipeline_merge_after_not_out
    },
    {
        "no_merge_after_main_out",
        Pipeline_no_merge_after_main_out
    },
    {
        "merge_after_staged_in_out",
        Pipeline_merge_after_staged_in_out
    },
    {
        "merge_after_singleton_out",
        Pipeline_merge_after_singleton_out
    },
    {
        "merge_after_singleton_out_set",
        Pipeline_merge_after_singleton_out_set
    },
    {
        "no_merge_after_singleton_out_no_read",
        Pipeline_no_merge_after_singleton_out_no_read
    },
    {
        "merge_after_staged_inout_main_implicit_inout",
        Pipeline_merge_after_staged_inout_main_implicit_inout
    },
    {
        "merge_after_staged_inout_main_inout",
        Pipeline_merge_after_staged_inout_main_inout
    },
    {
        "switch_pipeline",
        Pipeline_switch_pipeline
    },
    {
        "run_pipeline",
        Pipeline_run_pipeline
    },
    {
        "get_pipeline_from_stage",
        Pipeline_get_pipeline_from_stage
    },
    {
        "3_systems_3_types",
        Pipeline_3_systems_3_types
    },
    {
        "random_read_after_random_write_out_in",
        Pipeline_random_read_after_random_write_out_in
    },
    {
        "random_read_after_random_write_inout_in",
        Pipeline_random_read_after_random_write_inout_in
    },
    {
        "random_read_after_random_write_out_inout",
        Pipeline_random_read_after_random_write_out_inout
    },
    {
        "random_read_after_random_write_inout_inout",
        Pipeline_random_read_after_random_write_inout_inout
    },
    {
        "random_read_after_random_write_w_not_write",
        Pipeline_random_read_after_random_write_w_not_write
    },
    {
        "random_read_after_random_write_w_not_read",
        Pipeline_random_read_after_random_write_w_not_read
    },
    {
        "random_read_after_random_write_w_wildcard",
        Pipeline_random_read_after_random_write_w_wildcard
    },
    {
        "random_in_after_random_inout_after_random_out",
        Pipeline_random_in_after_random_inout_after_random_out
    },
    {
        "stage_write_before_read",
        Pipeline_stage_write_before_read
    },
    {
        "mixed_multithreaded",
        Pipeline_mixed_multithreaded
    },
    {
        "mixed_multithreaded_tasks",
        Pipeline_mixed_multithreaded_tasks
    },
    {
        "mixed_staging",
        Pipeline_mixed_staging
    },
    {
        "no_staging_system_create_query",
        Pipeline_no_staging_system_create_query
    },
    {
        "single_threaded_pipeline_change",
        Pipeline_single_threaded_pipeline_change
    },
    {
        "multi_threaded_pipeline_change",
        Pipeline_multi_threaded_pipeline_change
    },
    {
        "multi_threaded_pipeline_change_tasks",
        Pipeline_multi_threaded_pipeline_change_tasks
    },
    {
        "activate_after_add",
        Pipeline_activate_after_add
    },
    {
        "match_all_after_pipeline_rebuild",
        Pipeline_match_all_after_pipeline_rebuild
    },
    {
        "empty_pipeline",
        Pipeline_empty_pipeline
    },
    {
        "custom_pipeline_w_system_macro",
        Pipeline_custom_pipeline_w_system_macro
    },
    {
        "pipeline_w_short_notation",
        Pipeline_pipeline_w_short_notation
    },
    {
        "stack_allocator_after_progress",
        Pipeline_stack_allocator_after_progress
    },
    {
        "stack_allocator_after_progress_w_pipeline_change",
        Pipeline_stack_allocator_after_progress_w_pipeline_change
    },
    {
        "iter_from_world_in_singlethread_system_multitead_app",
        Pipeline_iter_from_world_in_singlethread_system_multitead_app
    },
    {
        "iter_from_world_in_singlethread_system_multitead_app_tasks",
        Pipeline_iter_from_world_in_singlethread_system_multitead_app_tasks
    },
    {
        "no_staging_after_inactive_system",
        Pipeline_no_staging_after_inactive_system
    },
    {
        "inactive_system_after_no_staging_system_no_defer_w_filter",
        Pipeline_inactive_system_after_no_staging_system_no_defer_w_filter
    },
    {
        "inactive_system_after_2_no_staging_system_no_defer_w_filter",
        Pipeline_inactive_system_after_2_no_staging_system_no_defer_w_filter
    },
    {
        "inactive_system_after_no_staging_system_no_defer_w_filter_w_no_staging_at_end",
        Pipeline_inactive_system_after_no_staging_system_no_defer_w_filter_w_no_staging_at_end
    },
    {
        "inactive_multithread_system_after_no_staging_system_no_defer",
        Pipeline_inactive_multithread_system_after_no_staging_system_no_defer
    },
    {
        "inactive_multithread_tasks_system_after_no_staging_system_no_defer",
        Pipeline_inactive_multithread_tasks_system_after_no_staging_system_no_defer
    },
    {
        "inactive_multithread_system_after_no_staging_system_no_defer_w_no_staging_at_end",
        Pipeline_inactive_multithread_system_after_no_staging_system_no_defer_w_no_staging_at_end
    },
    {
        "inactive_multithread_tasks_system_after_no_staging_system_no_defer_w_no_staging_at_end",
        Pipeline_inactive_multithread_tasks_system_after_no_staging_system_no_defer_w_no_staging_at_end
    },
    {
        "multi_threaded_pipeline_change_w_only_singlethreaded",
        Pipeline_multi_threaded_pipeline_change_w_only_singlethreaded
    },
    {
        "multi_threaded_tasks_pipeline_change_w_only_singlethreaded",
        Pipeline_multi_threaded_tasks_pipeline_change_w_only_singlethreaded
    },
    {
        "sync_after_not_out_for_out",
        Pipeline_sync_after_not_out_for_out
    },
    {
        "pair_wildcard_read_after_staged_write",
        Pipeline_pair_wildcard_read_after_staged_write
    },
    {
        "pair_read_after_staged_wildcard_write",
        Pipeline_pair_read_after_staged_wildcard_write
    },
    {
        "no_sync_after_pair_wildcard_read_after_unmatching_staged_write",
        Pipeline_no_sync_after_pair_wildcard_read_after_unmatching_staged_write
    },
    {
        "no_merge_after_from_nothing_w_default_inout",
        Pipeline_no_merge_after_from_nothing_w_default_inout
    },
    {
        "on_merge_activate_system_before_merge",
        Pipeline_on_merge_activate_system_before_merge
    },
    {
        "disable_phase",
        Pipeline_disable_phase
    },
    {
        "disable_parent",
        Pipeline_disable_parent
    },
    {
        "multi_threaded_no_staging_w_add_after_read",
        Pipeline_multi_threaded_no_staging_w_add_after_read
    },
    {
        "multi_threaded_tasks_no_staging_w_add_after_read",
        Pipeline_multi_threaded_tasks_no_staging_w_add_after_read
    },
    {
        "1_startup_system",
        Pipeline_1_startup_system
    },
    {
        "2_startup_systems",
        Pipeline_2_startup_systems
    },
    {
        "2_startup_phases",
        Pipeline_2_startup_phases
    },
    {
        "2_startup_systems_w_merge",
        Pipeline_2_startup_systems_w_merge
    },
    {
        "inactive_last_system_merge_count",
        Pipeline_inactive_last_system_merge_count
    },
    {
        "inactive_middle_system_merge_count",
        Pipeline_inactive_middle_system_merge_count
    },
    {
        "last_no_readonly_system_merge_count",
        Pipeline_last_no_readonly_system_merge_count
    },
    {
        "2_pipelines_1_system",
        Pipeline_2_pipelines_1_system
    },
    {
        "builtin_pipeline_w_self_system_term",
        Pipeline_builtin_pipeline_w_self_system_term
    },
    {
        "custom_pipeline_w_self_system_term",
        Pipeline_custom_pipeline_w_self_system_term
    },
    {
        "switch_from_threads_to_tasks",
        Pipeline_switch_from_threads_to_tasks
    },
    {
        "switch_from_tasks_to_threads",
        Pipeline_switch_from_tasks_to_threads
    },
    {
        "run_pipeline_multithreaded",
        Pipeline_run_pipeline_multithreaded
    },
    {
        "run_pipeline_multithreaded_tasks",
        Pipeline_run_pipeline_multithreaded_tasks
    },
    {
        "pipeline_init_no_terms",
        Pipeline_pipeline_init_no_terms
    },
    {
        "pipeline_init_no_system_term",
        Pipeline_pipeline_init_no_system_term
    },
    {
        "disable_component_from_immediate_system",
        Pipeline_disable_component_from_immediate_system
    },
    {
        "run_w_empty_query",
        Pipeline_run_w_empty_query
    },
    {
        "run_w_0_src_query",
        Pipeline_run_w_0_src_query
    },
    {
        "inout_none_after_write",
        Pipeline_inout_none_after_write
    },
    {
        "empty_pipeline_after_disable_phase",
        Pipeline_empty_pipeline_after_disable_phase
    },
    {
        "set_time_scale_w_stage",
        Pipeline_set_time_scale_w_stage
    },
    {
        "set_time_scale_w_readonly",
        Pipeline_set_time_scale_w_readonly
    },
    {
        "init_failure_preserves_user_entity",
        Pipeline_init_failure_preserves_user_entity
    },
    {
        "update_pipeline_replaces_existing",
        Pipeline_update_pipeline_replaces_existing
    },
    {
        "write_wildcard_w_fixed_src_term",
        Pipeline_write_wildcard_w_fixed_src_term
    },
    {
        "write_wildcard_w_var_src_term",
        Pipeline_write_wildcard_w_var_src_term
    },
    {
        "write_id_w_fixed_src_read_term",
        Pipeline_write_id_w_fixed_src_read_term
    },
    {
        "write_wildcard_w_fixed_src_term_merge_next_system",
        Pipeline_write_wildcard_w_fixed_src_term_merge_next_system
    },
    {
        "system_tag_wo_poly",
        Pipeline_system_tag_wo_poly
    },
    {
        "system_init_fail_w_entity",
        Pipeline_system_init_fail_w_entity
    },
    {
        "custom_pipeline_optional_system_term",
        Pipeline_custom_pipeline_optional_system_term
    },
    {
        "run_pipeline_wo_state",
        Pipeline_run_pipeline_wo_state
    },
    {
        "run_pipeline_after_update_invalid_query",
        Pipeline_run_pipeline_after_update_invalid_query
    },
    {
        "run_pipeline_from_system_w_task_threads",
        Pipeline_run_pipeline_from_system_w_task_threads
    },
    {
        "run_pipeline_after_all_systems_removed",
        Pipeline_run_pipeline_after_all_systems_removed
    },
    {
        "run_pipeline_after_all_systems_deleted",
        Pipeline_run_pipeline_after_all_systems_deleted
    },
    {
        "progress_w_stage_count",
        Pipeline_progress_w_stage_count
    },
    {
        "progress_w_stage_count_after_threads",
        Pipeline_progress_w_stage_count_after_threads
    }
};

bake_test_case SystemMisc_testcases[] = {
    {
        "invalid_not_without_id",
        SystemMisc_invalid_not_without_id
    },
    {
        "invalid_optional_without_id",
        SystemMisc_invalid_optional_without_id
    },
    {
        "invalid_entity_without_id",
        SystemMisc_invalid_entity_without_id
    },
    {
        "invalid_empty_element",
        SystemMisc_invalid_empty_element
    },
    {
        "invalid_empty_or",
        SystemMisc_invalid_empty_or
    },
    {
        "invalid_or_w_not",
        SystemMisc_invalid_or_w_not
    },
    {
        "invalid_not_w_or",
        SystemMisc_invalid_not_w_or
    },
    {
        "invalid_0_w_and",
        SystemMisc_invalid_0_w_and
    },
    {
        "invalid_0_w_from_entity",
        SystemMisc_invalid_0_w_from_entity
    },
    {
        "invalid_component_id",
        SystemMisc_invalid_component_id
    },
    {
        "invalid_entity_id",
        SystemMisc_invalid_entity_id
    },
    {
        "invalid_null_string",
        SystemMisc_invalid_null_string
    },
    {
        "invalid_empty_string",
        SystemMisc_invalid_empty_string
    },
    {
        "invalid_empty_string_w_space",
        SystemMisc_invalid_empty_string_w_space
    },
    {
        "redefine_row_system",
        SystemMisc_redefine_row_system
    },
    {
        "update_row_system",
        SystemMisc_update_row_system
    },
    {
        "system_w_or_prefab",
        SystemMisc_system_w_or_prefab
    },
    {
        "system_w_or_disabled",
        SystemMisc_system_w_or_disabled
    },
    {
        "system_w_or_disabled_and_prefab",
        SystemMisc_system_w_or_disabled_and_prefab
    },
    {
        "table_columns_access",
        SystemMisc_table_columns_access
    },
    {
        "dont_enable_after_rematch",
        SystemMisc_dont_enable_after_rematch
    },
    {
        "ensure_single_merge",
        SystemMisc_ensure_single_merge
    },
    {
        "match_system",
        SystemMisc_match_system
    },
    {
        "system_initial_state",
        SystemMisc_system_initial_state
    },
    {
        "add_own_component",
        SystemMisc_add_own_component
    },
    {
        "change_system_action",
        SystemMisc_change_system_action
    },
    {
        "system_readeactivate",
        SystemMisc_system_readeactivate
    },
    {
        "system_readeactivate_w_2_systems",
        SystemMisc_system_readeactivate_w_2_systems
    },
    {
        "add_to_system_in_progress",
        SystemMisc_add_to_system_in_progress
    },
    {
        "redefine_null_signature",
        SystemMisc_redefine_null_signature
    },
    {
        "redefine_0_signature",
        SystemMisc_redefine_0_signature
    },
    {
        "redeclare_system_explicit_id",
        SystemMisc_redeclare_system_explicit_id
    },
    {
        "redeclare_system_explicit_id_null_expr",
        SystemMisc_redeclare_system_explicit_id_null_expr
    },
    {
        "redeclare_system_explicit_id_no_name",
        SystemMisc_redeclare_system_explicit_id_no_name
    },
    {
        "update_null_signature",
        SystemMisc_update_null_signature
    },
    {
        "update_0_signature",
        SystemMisc_update_0_signature
    },
    {
        "update_system_explicit_id",
        SystemMisc_update_system_explicit_id
    },
    {
        "update_system_explicit_id_null_expr",
        SystemMisc_update_system_explicit_id_null_expr
    },
    {
        "update_system_explicit_id_no_name",
        SystemMisc_update_system_explicit_id_no_name
    },
    {
        "declare_different_id_same_name",
        SystemMisc_declare_different_id_same_name
    },
    {
        "declare_different_id_same_name_w_scope",
        SystemMisc_declare_different_id_same_name_w_scope
    },
    {
        "rw_in_implicit_any",
        SystemMisc_rw_in_implicit_any
    },
    {
        "rw_in_implicit_shared",
        SystemMisc_rw_in_implicit_shared
    },
    {
        "rw_in_implicit_from_empty",
        SystemMisc_rw_in_implicit_from_empty
    },
    {
        "rw_in_implicit_from_entity",
        SystemMisc_rw_in_implicit_from_entity
    },
    {
        "rw_out_explicit_any",
        SystemMisc_rw_out_explicit_any
    },
    {
        "rw_out_explicit_shared",
        SystemMisc_rw_out_explicit_shared
    },
    {
        "rw_out_explicit_from_empty",
        SystemMisc_rw_out_explicit_from_empty
    },
    {
        "rw_out_explicit_from_entity",
        SystemMisc_rw_out_explicit_from_entity
    },
    {
        "activate_system_for_table_w_n_pairs",
        SystemMisc_activate_system_for_table_w_n_pairs
    },
    {
        "get_query",
        SystemMisc_get_query
    },
    {
        "set_get_context",
        SystemMisc_set_get_context
    },
    {
        "set_get_binding_context",
        SystemMisc_set_get_binding_context
    },
    {
        "deactivate_after_disable",
        SystemMisc_deactivate_after_disable
    },
    {
        "delete_system",
        SystemMisc_delete_system
    },
    {
        "delete_pipeline_system",
        SystemMisc_delete_pipeline_system
    },
    {
        "delete_system_w_ctx",
        SystemMisc_delete_system_w_ctx
    },
    {
        "update_ctx",
        SystemMisc_update_ctx
    },
    {
        "partial_update_preserves_ctx",
        SystemMisc_partial_update_preserves_ctx
    },
    {
        "run_custom_run_action",
        SystemMisc_run_custom_run_action
    },
    {
        "pipeline_custom_run_action",
        SystemMisc_pipeline_custom_run_action
    },
    {
        "change_custom_run_action",
        SystemMisc_change_custom_run_action
    },
    {
        "custom_run_action_call_next",
        SystemMisc_custom_run_action_call_next
    },
    {
        "system_w_short_notation",
        SystemMisc_system_w_short_notation
    },
    {
        "update_interval_w_system_init",
        SystemMisc_update_interval_w_system_init
    },
    {
        "update_rate_w_system_init",
        SystemMisc_update_rate_w_system_init
    },
    {
        "system_w_interval_rate_stop_timer",
        SystemMisc_system_w_interval_rate_stop_timer
    },
    {
        "system_w_rate_filter_self",
        SystemMisc_system_w_rate_filter_self
    },
    {
        "system_same_interval_same_tick",
        SystemMisc_system_same_interval_same_tick
    },
    {
        "system_no_id_in_scope",
        SystemMisc_system_no_id_in_scope
    },
    {
        "register_callback_after_run",
        SystemMisc_register_callback_after_run
    },
    {
        "register_run_after_callback",
        SystemMisc_register_run_after_callback
    },
    {
        "register_callback_after_run_ctx",
        SystemMisc_register_callback_after_run_ctx
    },
    {
        "register_run_after_callback_ctx",
        SystemMisc_register_run_after_callback_ctx
    },
    {
        "set_group",
        SystemMisc_set_group
    },
    {
        "run_w_query_next",
        SystemMisc_run_w_query_next
    },
    {
        "missing_callback",
        SystemMisc_missing_callback
    },
    {
        "locked_storage_cached",
        SystemMisc_locked_storage_cached
    },
    {
        "locked_storage_mixed",
        SystemMisc_locked_storage_mixed
    },
    {
        "locked_storage_cached_immediate",
        SystemMisc_locked_storage_cached_immediate
    },
    {
        "locked_storage_mixed_immediate",
        SystemMisc_locked_storage_mixed_immediate
    },
    {
        "locked_storage_cached_immediate_w_stage",
        SystemMisc_locked_storage_cached_immediate_w_stage
    },
    {
        "locked_storage_mixed_immediate_w_stage",
        SystemMisc_locked_storage_mixed_immediate_w_stage
    },
    {
        "locked_storage_cached_other",
        SystemMisc_locked_storage_cached_other
    },
    {
        "locked_storage_mixed_other",
        SystemMisc_locked_storage_mixed_other
    },
    {
        "locked_storage_cached_immediate_other",
        SystemMisc_locked_storage_cached_immediate_other
    },
    {
        "locked_storage_mixed_immediate_other",
        SystemMisc_locked_storage_mixed_immediate_other
    },
    {
        "locked_storage_cached_immediate_w_stage_other",
        SystemMisc_locked_storage_cached_immediate_w_stage_other
    },
    {
        "locked_storage_mixed_immediate_w_stage_other",
        SystemMisc_locked_storage_mixed_immediate_w_stage_other
    },
    {
        "init_error_keeps_existing_entity",
        SystemMisc_init_error_keeps_existing_entity
    },
    {
        "instantiate_prefab_w_child_system",
        SystemMisc_instantiate_prefab_w_child_system
    }
};

bake_test_case SystemPeriodic_testcases[] = {
    {
        "1_type_1_component",
        SystemPeriodic_1_type_1_component
    },
    {
        "1_type_3_component",
        SystemPeriodic_1_type_3_component
    },
    {
        "3_type_1_component",
        SystemPeriodic_3_type_1_component
    },
    {
        "2_type_3_component",
        SystemPeriodic_2_type_3_component
    },
    {
        "1_type_1_component_1_tag",
        SystemPeriodic_1_type_1_component_1_tag
    },
    {
        "2_type_1_component_1_tag",
        SystemPeriodic_2_type_1_component_1_tag
    },
    {
        "2_type_1_and_1_not",
        SystemPeriodic_2_type_1_and_1_not
    },
    {
        "2_type_2_and_1_not",
        SystemPeriodic_2_type_2_and_1_not
    },
    {
        "2_type_2_and_2_not",
        SystemPeriodic_2_type_2_and_2_not
    },
    {
        "4_type_1_and_1_or",
        SystemPeriodic_4_type_1_and_1_or
    },
    {
        "4_type_1_and_1_or_of_3",
        SystemPeriodic_4_type_1_and_1_or_of_3
    },
    {
        "1_type_1_and_1_or",
        SystemPeriodic_1_type_1_and_1_or
    },
    {
        "2_type_1_and_1_optional",
        SystemPeriodic_2_type_1_and_1_optional
    },
    {
        "2_type_2_and_1_optional",
        SystemPeriodic_2_type_2_and_1_optional
    },
    {
        "6_type_1_and_2_optional",
        SystemPeriodic_6_type_1_and_2_optional
    },
    {
        "ensure_optional_is_unset_column",
        SystemPeriodic_ensure_optional_is_unset_column
    },
    {
        "ensure_optional_is_null_shared",
        SystemPeriodic_ensure_optional_is_null_shared
    },
    {
        "match_2_systems_w_populated_table",
        SystemPeriodic_match_2_systems_w_populated_table
    },
    {
        "on_period",
        SystemPeriodic_on_period
    },
    {
        "on_period_long_delta",
        SystemPeriodic_on_period_long_delta
    },
    {
        "disabled",
        SystemPeriodic_disabled
    },
    {
        "2_disabled",
        SystemPeriodic_2_disabled
    },
    {
        "two_refs",
        SystemPeriodic_two_refs
    },
    {
        "filter_disabled",
        SystemPeriodic_filter_disabled
    },
    {
        "match_disabled",
        SystemPeriodic_match_disabled
    },
    {
        "match_disabled_and_enabled",
        SystemPeriodic_match_disabled_and_enabled
    },
    {
        "match_prefab",
        SystemPeriodic_match_prefab
    },
    {
        "match_prefab_and_normal",
        SystemPeriodic_match_prefab_and_normal
    },
    {
        "is_shared_on_column_not_set",
        SystemPeriodic_is_shared_on_column_not_set
    },
    {
        "owned_column",
        SystemPeriodic_owned_column
    },
    {
        "owned_not_column",
        SystemPeriodic_owned_not_column
    },
    {
        "owned_or_column",
        SystemPeriodic_owned_or_column
    },
    {
        "shared_column",
        SystemPeriodic_shared_column
    },
    {
        "shared_not_column",
        SystemPeriodic_shared_not_column
    },
    {
        "shared_or_column",
        SystemPeriodic_shared_or_column
    },
    {
        "container_dont_match_inheritance",
        SystemPeriodic_container_dont_match_inheritance
    },
    {
        "cascade_dont_match_inheritance",
        SystemPeriodic_cascade_dont_match_inheritance
    },
    {
        "not_from_entity",
        SystemPeriodic_not_from_entity
    },
    {
        "sys_context",
        SystemPeriodic_sys_context
    },
    {
        "get_sys_context_from_param",
        SystemPeriodic_get_sys_context_from_param
    },
    {
        "owned_only",
        SystemPeriodic_owned_only
    },
    {
        "shared_only",
        SystemPeriodic_shared_only
    },
    {
        "is_in_readonly",
        SystemPeriodic_is_in_readonly
    },
    {
        "get_period",
        SystemPeriodic_get_period
    },
    {
        "and_type",
        SystemPeriodic_and_type
    },
    {
        "or_type",
        SystemPeriodic_or_type
    }
};

bake_test_case Timer_testcases[] = {
    {
        "timeout",
        Timer_timeout
    },
    {
        "interval",
        Timer_interval
    },
    {
        "shared_timeout",
        Timer_shared_timeout
    },
    {
        "shared_interval",
        Timer_shared_interval
    },
    {
        "start_stop_one_shot",
        Timer_start_stop_one_shot
    },
    {
        "start_stop_interval",
        Timer_start_stop_interval
    },
    {
        "rate_filter",
        Timer_rate_filter
    },
    {
        "rate_filter_w_rate_filter_src",
        Timer_rate_filter_w_rate_filter_src
    },
    {
        "rate_filter_w_timer_src",
        Timer_rate_filter_w_timer_src
    },
    {
        "rate_filter_with_empty_src",
        Timer_rate_filter_with_empty_src
    },
    {
        "one_shot_timer_entity",
        Timer_one_shot_timer_entity
    },
    {
        "interval_timer_entity",
        Timer_interval_timer_entity
    },
    {
        "rate_entity",
        Timer_rate_entity
    },
    {
        "nested_rate_entity",
        Timer_nested_rate_entity
    },
    {
        "nested_rate_entity_empty_src",
        Timer_nested_rate_entity_empty_src
    },
    {
        "naked_tick_entity",
        Timer_naked_tick_entity
    },
    {
        "stop_timer_w_rate",
        Timer_stop_timer_w_rate
    },
    {
        "stop_timer_w_rate_same_src",
        Timer_stop_timer_w_rate_same_src
    },
    {
        "randomize_timers",
        Timer_randomize_timers
    },
    {
        "rate_filter_wo_rate",
        Timer_rate_filter_wo_rate
    }
};

bake_test_case SystemCascade_testcases[] = {
    {
        "cascade_depth_1",
        SystemCascade_cascade_depth_1
    },
    {
        "cascade_depth_2",
        SystemCascade_cascade_depth_2
    },
    {
        "cascade_depth_2_new_syntax",
        SystemCascade_cascade_depth_2_new_syntax
    },
    {
        "add_after_match",
        SystemCascade_add_after_match
    },
    {
        "adopt_after_match",
        SystemCascade_adopt_after_match
    },
    {
        "custom_relation_cascade_depth_1",
        SystemCascade_custom_relation_cascade_depth_1
    },
    {
        "custom_relation_cascade_depth_2",
        SystemCascade_custom_relation_cascade_depth_2
    },
    {
        "custom_relation_add_after_match",
        SystemCascade_custom_relation_add_after_match
    },
    {
        "custom_relation_adopt_after_match",
        SystemCascade_custom_relation_adopt_after_match
    }
};

bake_test_case SystemManual_testcases[] = {
    {
        "1_type_1_component",
        SystemManual_1_type_1_component
    },
    {
        "dont_run_w_unmatching_entity_query",
        SystemManual_dont_run_w_unmatching_entity_query
    }
};

bake_test_case Tasks_testcases[] = {
    {
        "no_components",
        Tasks_no_components
    },
    {
        "one_tag",
        Tasks_one_tag
    },
    {
        "from_system",
        Tasks_from_system
    },
    {
        "tasks_in_phases",
        Tasks_tasks_in_phases
    }
};

bake_test_case System_w_FromParent_testcases[] = {
    {
        "1_column_from_container",
        System_w_FromParent_1_column_from_container
    },
    {
        "2_column_1_from_container",
        System_w_FromParent_2_column_1_from_container
    },
    {
        "3_column_2_from_container",
        System_w_FromParent_3_column_2_from_container
    },
    {
        "2_column_1_from_container_w_not",
        System_w_FromParent_2_column_1_from_container_w_not
    },
    {
        "2_column_1_from_container_w_not_prefab",
        System_w_FromParent_2_column_1_from_container_w_not_prefab
    },
    {
        "3_column_1_from_container_1_from_container_w_not",
        System_w_FromParent_3_column_1_from_container_1_from_container_w_not
    },
    {
        "2_column_1_from_container_w_or",
        System_w_FromParent_2_column_1_from_container_w_or
    },
    {
        "select_same_from_container",
        System_w_FromParent_select_same_from_container
    },
    {
        "add_component_after_match",
        System_w_FromParent_add_component_after_match
    },
    {
        "add_component_after_match_and_rematch",
        System_w_FromParent_add_component_after_match_and_rematch
    },
    {
        "add_component_after_match_unmatch",
        System_w_FromParent_add_component_after_match_unmatch
    },
    {
        "add_component_after_match_unmatch_match",
        System_w_FromParent_add_component_after_match_unmatch_match
    },
    {
        "add_component_after_match_2_systems",
        System_w_FromParent_add_component_after_match_2_systems
    },
    {
        "add_component_in_progress_after_match",
        System_w_FromParent_add_component_in_progress_after_match
    },
    {
        "add_component_after_match_and_rematch_w_entity_type_expr",
        System_w_FromParent_add_component_after_match_and_rematch_w_entity_type_expr
    },
    {
        "add_component_after_match_and_rematch_w_entity_type_expr_in_progress",
        System_w_FromParent_add_component_after_match_and_rematch_w_entity_type_expr_in_progress
    },
    {
        "adopt_after_match",
        System_w_FromParent_adopt_after_match
    },
    {
        "new_child_after_match",
        System_w_FromParent_new_child_after_match
    },
    {
        "realloc_after_match",
        System_w_FromParent_realloc_after_match
    }
};

bake_test_case System_w_Empty_testcases[] = {
    {
        "2_column_1_from_id",
        System_w_Empty_2_column_1_from_id
    },
    {
        "3_column_2_from_id",
        System_w_Empty_3_column_2_from_id
    },
    {
        "column_type",
        System_w_Empty_column_type
    }
};

bake_test_case System_w_FromSystem_testcases[] = {
    {
        "2_column_1_from_system",
        System_w_FromSystem_2_column_1_from_system
    },
    {
        "3_column_2_from_system",
        System_w_FromSystem_3_column_2_from_system
    },
    {
        "auto_add_tag",
        System_w_FromSystem_auto_add_tag
    }
};

bake_test_case System_w_FromEntity_testcases[] = {
    {
        "2_column_1_from_entity",
        System_w_FromEntity_2_column_1_from_entity
    },
    {
        "task_from_entity",
        System_w_FromEntity_task_from_entity
    },
    {
        "task_not_from_entity",
        System_w_FromEntity_task_not_from_entity
    }
};

bake_test_case Stats_testcases[] = {
    {
        "get_world_stats",
        Stats_get_world_stats
    },
    {
        "get_pipeline_stats_before_progress_mini_world",
        Stats_get_pipeline_stats_before_progress_mini_world
    },
    {
        "get_pipeline_stats_before_progress",
        Stats_get_pipeline_stats_before_progress
    },
    {
        "get_pipeline_stats_after_progress_no_systems",
        Stats_get_pipeline_stats_after_progress_no_systems
    },
    {
        "get_pipeline_stats_after_progress_1_system",
        Stats_get_pipeline_stats_after_progress_1_system
    },
    {
        "get_pipeline_stats_after_progress_1_inactive_system",
        Stats_get_pipeline_stats_after_progress_1_inactive_system
    },
    {
        "get_pipeline_stats_after_progress_2_systems",
        Stats_get_pipeline_stats_after_progress_2_systems
    },
    {
        "get_pipeline_stats_after_progress_2_systems_one_merge",
        Stats_get_pipeline_stats_after_progress_2_systems_one_merge
    },
    {
        "get_entity_count",
        Stats_get_entity_count
    },
    {
        "get_pipeline_stats_w_task_system",
        Stats_get_pipeline_stats_w_task_system
    },
    {
        "get_not_alive_entity_count",
        Stats_get_not_alive_entity_count
    },
    {
        "progress_stats_systems",
        Stats_progress_stats_systems
    },
    {
        "system_time_spent_w_threads",
        Stats_system_time_spent_w_threads
    },
    {
        "system_time_spent_single_threaded_w_threads",
        Stats_system_time_spent_single_threaded_w_threads
    },
    {
        "system_time_spent_reset_each_frame",
        Stats_system_time_spent_reset_each_frame
    },
    {
        "system_time_spent_change_threads",
        Stats_system_time_spent_change_threads
    },
    {
        "progress_stats_w_threads",
        Stats_progress_stats_w_threads
    },
    {
        "get_pipeline_stats_wo_state",
        Stats_get_pipeline_stats_wo_state
    },
    {
        "monitor_w_huge_time_scale",
        Stats_monitor_w_huge_time_scale
    },
    {
        "instantiate_prefab_w_stats_components",
        Stats_instantiate_prefab_w_stats_components
    },
    {
        "prune_stats_of_deleted_system",
        Stats_prune_stats_of_deleted_system
    },
    {
        "prune_stats_of_deleted_pipeline",
        Stats_prune_stats_of_deleted_pipeline
    }
};

bake_test_case Memory_testcases[] = {
    {
        "query_memory_no_cache",
        Memory_query_memory_no_cache
    },
    {
        "query_memory_trivial_cache",
        Memory_query_memory_trivial_cache
    },
    {
        "query_memory_non_trivial_cache",
        Memory_query_memory_non_trivial_cache
    },
    {
        "query_memory_with_groups",
        Memory_query_memory_with_groups
    },
    {
        "query_memory_with_variables",
        Memory_query_memory_with_variables
    },
    {
        "query_memory_with_monitors",
        Memory_query_memory_with_monitors
    },
    {
        "commands_memory",
        Memory_commands_memory
    },
    {
        "table_memory_histogram",
        Memory_table_memory_histogram
    },
    {
        "sparse_component_memory",
        Memory_sparse_component_memory
    },
    {
        "sparse_tag_memory",
        Memory_sparse_tag_memory
    },
    {
        "root_table_memory",
        Memory_root_table_memory
    },
    {
        "toggle_bitset_memory",
        Memory_toggle_bitset_memory
    },
    {
        "wildcard_observer_memory",
        Memory_wildcard_observer_memory
    },
    {
        "entity_range_memory",
        Memory_entity_range_memory
    },
    {
        "world_memory_collection_time",
        Memory_world_memory_collection_time
    }
};

bake_test_case Run_testcases[] = {
    {
        "run",
        Run_run
    },
    {
        "run_w_param",
        Run_run_w_param
    },
    {
        "run_no_match",
        Run_run_no_match
    },
    {
        "run_w_interrupt",
        Run_run_w_interrupt
    },
    {
        "run_staging",
        Run_run_staging
    },
    {
        "run_with_stage",
        Run_run_with_stage
    }
};

bake_test_case MultiThread_testcases[] = {
    {
        "create_query_from_stage",
        MultiThread_create_query_from_stage
    },
    {
        "2_thread_1_entity",
        MultiThread_2_thread_1_entity
    },
    {
        "2_thread_2_entity",
        MultiThread_2_thread_2_entity
    },
    {
        "2_thread_5_entity",
        MultiThread_2_thread_5_entity
    },
    {
        "2_thread_10_entity",
        MultiThread_2_thread_10_entity
    },
    {
        "3_thread_1_entity",
        MultiThread_3_thread_1_entity
    },
    {
        "3_thread_2_entity",
        MultiThread_3_thread_2_entity
    },
    {
        "3_thread_5_entity",
        MultiThread_3_thread_5_entity
    },
    {
        "3_thread_10_entity",
        MultiThread_3_thread_10_entity
    },
    {
        "4_thread_1_entity",
        MultiThread_4_thread_1_entity
    },
    {
        "4_thread_2_entity",
        MultiThread_4_thread_2_entity
    },
    {
        "4_thread_5_entity",
        MultiThread_4_thread_5_entity
    },
    {
        "4_thread_10_entity",
        MultiThread_4_thread_10_entity
    },
    {
        "5_thread_1_entity",
        MultiThread_5_thread_1_entity
    },
    {
        "5_thread_2_entity",
        MultiThread_5_thread_2_entity
    },
    {
        "5_thread_5_entity",
        MultiThread_5_thread_5_entity
    },
    {
        "5_thread_10_entity",
        MultiThread_5_thread_10_entity
    },
    {
        "6_thread_1_entity",
        MultiThread_6_thread_1_entity
    },
    {
        "6_thread_2_entity",
        MultiThread_6_thread_2_entity
    },
    {
        "6_thread_5_entity",
        MultiThread_6_thread_5_entity
    },
    {
        "6_thread_10_entity",
        MultiThread_6_thread_10_entity
    },
    {
        "2_thread_1_entity_instanced",
        MultiThread_2_thread_1_entity_instanced
    },
    {
        "2_thread_5_entity_instanced",
        MultiThread_2_thread_5_entity_instanced
    },
    {
        "2_thread_10_entity_instanced",
        MultiThread_2_thread_10_entity_instanced
    },
    {
        "2_thread_test_combs_100_entity_w_next_worker",
        MultiThread_2_thread_test_combs_100_entity_w_next_worker
    },
    {
        "2_thread_test_combs_100_entity",
        MultiThread_2_thread_test_combs_100_entity
    },
    {
        "3_thread_test_combs_100_entity",
        MultiThread_3_thread_test_combs_100_entity
    },
    {
        "4_thread_test_combs_100_entity",
        MultiThread_4_thread_test_combs_100_entity
    },
    {
        "5_thread_test_combs_100_entity",
        MultiThread_5_thread_test_combs_100_entity
    },
    {
        "6_thread_test_combs_100_entity",
        MultiThread_6_thread_test_combs_100_entity
    },
    {
        "2_thread_test_combs_100_entity_2_types",
        MultiThread_2_thread_test_combs_100_entity_2_types
    },
    {
        "3_thread_test_combs_100_entity_2_types",
        MultiThread_3_thread_test_combs_100_entity_2_types
    },
    {
        "4_thread_test_combs_100_entity_2_types",
        MultiThread_4_thread_test_combs_100_entity_2_types
    },
    {
        "5_thread_test_combs_100_entity_2_types",
        MultiThread_5_thread_test_combs_100_entity_2_types
    },
    {
        "6_thread_test_combs_100_entity_2_types",
        MultiThread_6_thread_test_combs_100_entity_2_types
    },
    {
        "change_thread_count",
        MultiThread_change_thread_count
    },
    {
        "multithread_quit",
        MultiThread_multithread_quit
    },
    {
        "schedule_w_tasks",
        MultiThread_schedule_w_tasks
    },
    {
        "reactive_system",
        MultiThread_reactive_system
    },
    {
        "fini_after_set_threads",
        MultiThread_fini_after_set_threads
    },
    {
        "2_threads_single_threaded_system",
        MultiThread_2_threads_single_threaded_system
    },
    {
        "no_staging_w_multithread",
        MultiThread_no_staging_w_multithread
    },
    {
        "multithread_w_monitor_addon",
        MultiThread_multithread_w_monitor_addon
    },
    {
        "get_ctx",
        MultiThread_get_ctx
    },
    {
        "get_binding_ctx",
        MultiThread_get_binding_ctx
    },
    {
        "get_ctx_w_run",
        MultiThread_get_ctx_w_run
    },
    {
        "get_binding_ctx_w_run",
        MultiThread_get_binding_ctx_w_run
    },
    {
        "bulk_new_in_no_readonly_w_multithread",
        MultiThread_bulk_new_in_no_readonly_w_multithread
    },
    {
        "bulk_new_in_no_readonly_w_multithread_2",
        MultiThread_bulk_new_in_no_readonly_w_multithread_2
    },
    {
        "run_first_worker_on_main",
        MultiThread_run_first_worker_on_main
    },
    {
        "run_single_thread_on_main",
        MultiThread_run_single_thread_on_main
    },
    {
        "run_pipeline_worker_delta_time",
        MultiThread_run_pipeline_worker_delta_time
    },
    {
        "spurious_cond_wakeup",
        MultiThread_spurious_cond_wakeup
    },
    {
        "spurious_worker_cond_wakeup",
        MultiThread_spurious_worker_cond_wakeup
    },
    {
        "spurious_main_cond_wakeup",
        MultiThread_spurious_main_cond_wakeup
    }
};

bake_test_case MultiThreadStaging_testcases[] = {
    {
        "2_threads_add_to_current",
        MultiThreadStaging_2_threads_add_to_current
    },
    {
        "3_threads_add_to_current",
        MultiThreadStaging_3_threads_add_to_current
    },
    {
        "4_threads_add_to_current",
        MultiThreadStaging_4_threads_add_to_current
    },
    {
        "5_threads_add_to_current",
        MultiThreadStaging_5_threads_add_to_current
    },
    {
        "6_threads_add_to_current",
        MultiThreadStaging_6_threads_add_to_current
    },
    {
        "2_threads_on_add",
        MultiThreadStaging_2_threads_on_add
    },
    {
        "custom_thread_auto_merge",
        MultiThreadStaging_custom_thread_auto_merge
    },
    {
        "set_pair_w_new_target_defer",
        MultiThreadStaging_set_pair_w_new_target_defer
    },
    {
        "set_pair_w_new_target_tgt_component_defer",
        MultiThreadStaging_set_pair_w_new_target_tgt_component_defer
    }
};

bake_test_case Modules_testcases[] = {
    {
        "simple_module",
        Modules_simple_module
    },
    {
        "import_module_from_system",
        Modules_import_module_from_system
    },
    {
        "import_again",
        Modules_import_again
    },
    {
        "scoped_component",
        Modules_scoped_component
    },
    {
        "scoped_tag",
        Modules_scoped_tag
    },
    {
        "scoped_system",
        Modules_scoped_system
    },
    {
        "scoped_entity",
        Modules_scoped_entity
    },
    {
        "name_prefix_component",
        Modules_name_prefix_component
    },
    {
        "name_prefix_tag",
        Modules_name_prefix_tag
    },
    {
        "name_prefix_system",
        Modules_name_prefix_system
    },
    {
        "name_prefix_entity",
        Modules_name_prefix_entity
    },
    {
        "name_prefix_prefab",
        Modules_name_prefix_prefab
    },
    {
        "name_prefix_pipeline",
        Modules_name_prefix_pipeline
    },
    {
        "name_prefix_trigger",
        Modules_name_prefix_trigger
    },
    {
        "name_prefix_underscore",
        Modules_name_prefix_underscore
    },
    {
        "lookup_by_symbol",
        Modules_lookup_by_symbol
    },
    {
        "nested_module",
        Modules_nested_module
    },
    {
        "module_tag_on_namespace",
        Modules_module_tag_on_namespace
    },
    {
        "module_tag_on_namespace_on_add",
        Modules_module_tag_on_namespace_on_add
    },
    {
        "module_tag_on_namespace_on_add_2_levels",
        Modules_module_tag_on_namespace_on_add_2_levels
    },
    {
        "import_monitor_2_worlds",
        Modules_import_monitor_2_worlds
    },
    {
        "import_monitor_after_mini",
        Modules_import_monitor_after_mini
    },
    {
        "import_2_worlds",
        Modules_import_2_worlds
    },
    {
        "component_parent_does_not_become_module",
        Modules_component_parent_does_not_become_module
    },
    {
        "module_has_singleton",
        Modules_module_has_singleton
    },
    {
        "import_w_uppercase_name",
        Modules_import_w_uppercase_name
    },
    {
        "import_parent_from_child_module",
        Modules_import_parent_from_child_module
    }
};

bake_test_case App_testcases[] = {
    {
        "app_w_frame_action",
        App_app_w_frame_action
    },
    {
        "app_w_default_frame_action",
        App_app_w_default_frame_action
    },
    {
        "app_w_set_threads",
        App_app_w_set_threads
    },
    {
        "app_w_set_task_threads",
        App_app_w_set_task_threads
    },
    {
        "app_w_set_target_fps",
        App_app_w_set_target_fps
    },
    {
        "app_w_set_frames",
        App_app_w_set_frames
    }
};

bake_test_case Http_testcases[] = {
    {
        "teardown",
        Http_teardown
    },
    {
        "teardown_started",
        Http_teardown_started
    },
    {
        "teardown_stopped",
        Http_teardown_stopped
    },
    {
        "stop_start",
        Http_stop_start
    },
    {
        "decode_plus",
        Http_decode_plus
    },
    {
        "query_params_max",
        Http_query_params_max
    },
    {
        "headers_and_body",
        Http_headers_and_body
    },
    {
        "headers_max_with_body",
        Http_headers_max_with_body
    },
    {
        "empty_target_encoded_path",
        Http_empty_target_encoded_path
    },
    {
        "stop_double_close",
        Http_stop_double_close
    },
    {
        "request_headers_then_body",
        Http_request_headers_then_body
    },
    {
        "request_body_in_chunks",
        Http_request_body_in_chunks
    },
    {
        "request_not_handled",
        Http_request_not_handled
    },
    {
        "cached_reply_content_type",
        Http_cached_reply_content_type
    },
    {
        "cached_reply_status",
        Http_cached_reply_status
    },
    {
        "request_after_delay",
        Http_request_after_delay
    },
    {
        "request_after_dequeues",
        Http_request_after_dequeues
    },
    {
        "idle_connection_does_not_block",
        Http_idle_connection_does_not_block
    },
    {
        "recv_timeout",
        Http_recv_timeout
    },
    {
        "deferred_reply_not_on_connection",
        Http_deferred_reply_not_on_connection
    },
    {
        "deferred_reply",
        Http_deferred_reply
    },
    {
        "deferred_reply_after_write_shutdown",
        Http_deferred_reply_after_write_shutdown
    },
    {
        "deferred_reply_does_not_block",
        Http_deferred_reply_does_not_block
    },
    {
        "deferred_reply_cancel_on_close",
        Http_deferred_reply_cancel_on_close
    },
    {
        "invalid_send_queue_wait",
        Http_invalid_send_queue_wait
    },
    {
        "send_queue_wait_over_1s",
        Http_send_queue_wait_over_1s
    },
    {
        "cached_reply_status_after_purge",
        Http_cached_reply_status_after_purge
    },
    {
        "in_process_request_locks_cache",
        Http_in_process_request_locks_cache
    },
    {
        "slow_client_does_not_block_others",
        Http_slow_client_does_not_block_others
    },
    {
        "unread_reply_does_not_block_others",
        Http_unread_reply_does_not_block_others
    },
    {
        "invalid_request_closes_connection",
        Http_invalid_request_closes_connection
    },
    {
        "unsupported_method_closes_connection",
        Http_unsupported_method_closes_connection
    },
    {
        "unsupported_method_counts_as_invalid",
        Http_unsupported_method_counts_as_invalid
    },
    {
        "half_closed_request_closes_connection",
        Http_half_closed_request_closes_connection
    },
    {
        "unread_reply_closed_after_deadline",
        Http_unread_reply_closed_after_deadline
    },
    {
        "unread_reply_does_not_exhaust_send_queue",
        Http_unread_reply_does_not_exhaust_send_queue
    },
    {
        "fini_in_request",
        Http_fini_in_request
    }
};

bake_test_case Rest_testcases[] = {
    {
        "teardown",
        Rest_teardown
    },
    {
        "get",
        Rest_get
    },
    {
        "get_cached",
        Rest_get_cached
    },
    {
        "get_cached_invalid",
        Rest_get_cached_invalid
    },
    {
        "try_query",
        Rest_try_query
    },
    {
        "query",
        Rest_query
    },
    {
        "named_query",
        Rest_named_query
    },
    {
        "query_error_restores_log",
        Rest_query_error_restores_log
    },
    {
        "call",
        Rest_call
    },
    {
        "call_string",
        Rest_call_string
    },
    {
        "call_zero_arguments",
        Rest_call_zero_arguments
    },
    {
        "call_invalid_argument_after_string",
        Rest_call_invalid_argument_after_string
    },
    {
        "call_argument_expression",
        Rest_call_argument_expression
    },
    {
        "call_return_type_ctor_illegal",
        Rest_call_return_type_ctor_illegal
    },
    {
        "call_missing_argument",
        Rest_call_missing_argument
    },
    {
        "call_not_found",
        Rest_call_not_found
    },
    {
        "entity_not_found_w_dot_sep",
        Rest_entity_not_found_w_dot_sep
    },
    {
        "tables",
        Rest_tables
    },
    {
        "components",
        Rest_components
    },
    {
        "type_info_non_existing_entity",
        Rest_type_info_non_existing_entity
    },
    {
        "type_info_not_component",
        Rest_type_info_not_component
    },
    {
        "type_info_component_without_reflection",
        Rest_type_info_component_without_reflection
    },
    {
        "type_info_component_with_reflection",
        Rest_type_info_component_with_reflection
    },
    {
        "request_commands",
        Rest_request_commands
    },
    {
        "request_commands_2_syncs",
        Rest_request_commands_2_syncs
    },
    {
        "request_commands_no_frames",
        Rest_request_commands_no_frames
    },
    {
        "request_commands_no_commands",
        Rest_request_commands_no_commands
    },
    {
        "request_commands_garbage_collect",
        Rest_request_commands_garbage_collect
    },
    {
        "script_error",
        Rest_script_error
    },
    {
        "script_error_new_script_deferred",
        Rest_script_error_new_script_deferred
    },
    {
        "script_update",
        Rest_script_update
    },
    {
        "script_update_w_body",
        Rest_script_update_w_body
    },
    {
        "put_entity_invalid_id",
        Rest_put_entity_invalid_id
    },
    {
        "script_update_new_script",
        Rest_script_update_new_script
    },
    {
        "import_rest_after_mini",
        Rest_import_rest_after_mini
    },
    {
        "get_pipeline_stats_after_delete_system",
        Rest_get_pipeline_stats_after_delete_system
    },
    {
        "request_world_summary_before_monitor_sys_run",
        Rest_request_world_summary_before_monitor_sys_run
    },
    {
        "escape_backslash",
        Rest_escape_backslash
    },
    {
        "entity_name_w_spaces",
        Rest_entity_name_w_spaces
    },
    {
        "query_w_spaces",
        Rest_query_w_spaces
    },
    {
        "request_small_buffer_plus_one",
        Rest_request_small_buffer_plus_one
    },
    {
        "request_ending_in_pct",
        Rest_request_ending_in_pct
    },
    {
        "request_ending_in_2_pct",
        Rest_request_ending_in_2_pct
    },
    {
        "request_ending_in_pct_single_digit",
        Rest_request_ending_in_pct_single_digit
    },
    {
        "request_ending_in_pct_invalid_code",
        Rest_request_ending_in_pct_invalid_code
    },
    {
        "world_has_build_info",
        Rest_world_has_build_info
    },
    {
        "world_default",
        Rest_world_default
    },
    {
        "world_builtin",
        Rest_world_builtin
    },
    {
        "world_modules",
        Rest_world_modules
    },
    {
        "world_builtin_and_modules",
        Rest_world_builtin_and_modules
    },
    {
        "world_explicit_false",
        Rest_world_explicit_false
    },
    {
        "app_enable_rest",
        Rest_app_enable_rest
    },
    {
        "readonly",
        Rest_readonly
    },
    {
        "command_new_session",
        Rest_command_new_session
    },
    {
        "command_run",
        Rest_command_run
    },
    {
        "command_run_error",
        Rest_command_run_error
    },
    {
        "command_run_offset_limit",
        Rest_command_run_offset_limit
    },
    {
        "command_run_string_lines",
        Rest_command_run_string_lines
    },
    {
        "command_history",
        Rest_command_history
    },
    {
        "command_history_results",
        Rest_command_history_results
    },
    {
        "command_delete_session",
        Rest_command_delete_session
    },
    {
        "command_invalid_session",
        Rest_command_invalid_session
    },
    {
        "shell_resource",
        Rest_shell_resource
    },
    {
        "shell_resource_binary",
        Rest_shell_resource_binary
    },
    {
        "shell_resource_unknown",
        Rest_shell_resource_unknown
    },
    {
        "shell_resource_other_session",
        Rest_shell_resource_other_session
    },
    {
        "shell_resource_deleted_session",
        Rest_shell_resource_deleted_session
    },
    {
        "shell_resource_command",
        Rest_shell_resource_command
    },
    {
        "command_run_multiple",
        Rest_command_run_multiple
    },
    {
        "command_run_multiple_error",
        Rest_command_run_multiple_error
    },
    {
        "command_run_multiple_offset_limit",
        Rest_command_run_multiple_offset_limit
    },
    {
        "root_shell_instructions",
        Rest_root_shell_instructions
    },
    {
        "get_stats_wo_stats_import",
        Rest_get_stats_wo_stats_import
    },
    {
        "get_pretty",
        Rest_get_pretty
    },
    {
        "query_pretty",
        Rest_query_pretty
    },
    {
        "world_pretty",
        Rest_world_pretty
    },
    {
        "put_component_copy_illegal",
        Rest_put_component_copy_illegal
    },
    {
        "put_component_copy_ctor_illegal",
        Rest_put_component_copy_ctor_illegal
    },
    {
        "put_component_script",
        Rest_put_component_script
    },
    {
        "put_component_ctor_illegal",
        Rest_put_component_ctor_illegal
    },
    {
        "set_twice_releases_server",
        Rest_set_twice_releases_server
    },
    {
        "command_async_sync_request",
        Rest_command_async_sync_request
    },
    {
        "command_async_resolve",
        Rest_command_async_resolve
    },
    {
        "command_async_timeout",
        Rest_command_async_timeout
    },
    {
        "command_async_cancel_on_disconnect",
        Rest_command_async_cancel_on_disconnect
    },
    {
        "command_async_concurrent_sessions",
        Rest_command_async_concurrent_sessions
    },
    {
        "command_async_server_fini",
        Rest_command_async_server_fini
    },
    {
        "put_component_size_in_use",
        Rest_put_component_size_in_use
    },
    {
        "request_commands_nested_sync",
        Rest_request_commands_nested_sync
    },
    {
        "script_save_file",
        Rest_script_save_file
    },
    {
        "script_save_file_open_fails",
        Rest_script_save_file_open_fails
    },
    {
        "get_world_stats_missing_period",
        Rest_get_world_stats_missing_period
    },
    {
        "query_invalid_offset_limit",
        Rest_query_invalid_offset_limit
    },
    {
        "error_escapes_json",
        Rest_error_escapes_json
    },
    {
        "readonly_get_does_not_modify",
        Rest_readonly_get_does_not_modify
    },
    {
        "put_component_name_wo_value",
        Rest_put_component_name_wo_value
    },
    {
        "put_component_parent_wo_value",
        Rest_put_component_parent_wo_value
    },
    {
        "command_history_offset_overflow",
        Rest_command_history_offset_overflow
    },
    {
        "component_endpoint_errors",
        Rest_component_endpoint_errors
    },
    {
        "shell_script_sync_deleted_component",
        Rest_shell_script_sync_deleted_component
    },
    {
        "query_or_component_then_tag",
        Rest_query_or_component_then_tag
    },
    {
        "shell_input_state_removed",
        Rest_shell_input_state_removed
    },
    {
        "query_and_from_component",
        Rest_query_and_from_component
    },
    {
        "command_schema_type_wo_kind_component",
        Rest_command_schema_type_wo_kind_component
    },
    {
        "put_component_enum_constant_w_string_value",
        Rest_put_component_enum_constant_w_string_value
    },
    {
        "query_row_field_dont_fragment_inherit_wildcard",
        Rest_query_row_field_dont_fragment_inherit_wildcard
    },
    {
        "toggle_pair_without_component_record",
        Rest_toggle_pair_without_component_record
    },
    {
        "get_pipeline_stats_deleted_system",
        Rest_get_pipeline_stats_deleted_system
    },
    {
        "query_value_pair_transitive_relationship",
        Rest_query_value_pair_transitive_relationship
    },
    {
        "query_member_term_without_struct_parent",
        Rest_query_member_term_without_struct_parent
    },
    {
        "query_member_term_without_target",
        Rest_query_member_term_without_target
    },
    {
        "put_component_value_dtor_illegal",
        Rest_put_component_value_dtor_illegal
    },
    {
        "query_member_optional_any_target",
        Rest_query_member_optional_any_target
    },
    {
        "put_component_exclusive_pair_on_builtin_entity",
        Rest_put_component_exclusive_pair_on_builtin_entity
    },
    {
        "delete_component_childof_from_core_module",
        Rest_delete_component_childof_from_core_module
    },
    {
        "delete_dont_fragment_component_from_builtin_entity",
        Rest_delete_dont_fragment_component_from_builtin_entity
    },
    {
        "delete_dont_fragment_wildcard_pair_from_builtin_entity",
        Rest_delete_dont_fragment_wildcard_pair_from_builtin_entity
    },
    {
        "put_component_childof_self",
        Rest_put_component_childof_self
    },
    {
        "put_component_isa_self",
        Rest_put_component_isa_self
    },
    {
        "query_cached_wildcard_dont_fragment",
        Rest_query_cached_wildcard_dont_fragment
    },
    {
        "query_cache_wildcard_childof_after_wildcard",
        Rest_query_cache_wildcard_childof_after_wildcard
    },
    {
        "query_transitive_lookup_var_src",
        Rest_query_transitive_lookup_var_src
    },
    {
        "put_component_opaque_collection_without_ensure_element",
        Rest_put_component_opaque_collection_without_ensure_element
    },
    {
        "toggle_id_with_flags",
        Rest_toggle_id_with_flags
    },
    {
        "query_value_pair_source",
        Rest_query_value_pair_source
    },
    {
        "put_component_value_copy_illegal_type",
        Rest_put_component_value_copy_illegal_type
    },
    {
        "query_name_poly_observer_without_observer",
        Rest_query_name_poly_observer_without_observer
    },
    {
        "put_component_wildcard_id",
        Rest_put_component_wildcard_id
    },
    {
        "query_match_entity_w_empty_name",
        Rest_query_match_entity_w_empty_name
    },
    {
        "call_param_type_ctor_illegal",
        Rest_call_param_type_ctor_illegal
    },
    {
        "get_component_id_zero",
        Rest_get_component_id_zero
    },
    {
        "query_named_dont_fragment_invalid_vars",
        Rest_query_named_dont_fragment_invalid_vars
    },
    {
        "disable_module_rest_without_server",
        Rest_disable_module_rest_without_server
    },
    {
        "delete_component_from_builtin_entity",
        Rest_delete_component_from_builtin_entity
    },
    {
        "request_commands_frame_negative",
        Rest_request_commands_frame_negative
    },
    {
        "shell_get_copy_illegal_component",
        Rest_shell_get_copy_illegal_component
    },
    {
        "put_component_value_poly_copy",
        Rest_put_component_value_poly_copy
    },
    {
        "shell_session_parent_deleted",
        Rest_shell_session_parent_deleted
    },
    {
        "put_component_opaque_array_elem_out_of_bounds",
        Rest_put_component_opaque_array_elem_out_of_bounds
    },
    {
        "query_not_dont_fragment_wildcard_src",
        Rest_query_not_dont_fragment_wildcard_src
    },
    {
        "shell_mv_wildcard_parent",
        Rest_shell_mv_wildcard_parent
    },
    {
        "put_component_opaque_collection_runtime_struct_elem_without_ensure_element",
        Rest_put_component_opaque_collection_runtime_struct_elem_without_ensure_element
    },
    {
        "put_component_opaque_collection_struct_elem_without_ensure_element",
        Rest_put_component_opaque_collection_struct_elem_without_ensure_element
    },
    {
        "shell_set_value_ctor_illegal",
        Rest_shell_set_value_ctor_illegal
    },
    {
        "shell_result_type_deleted_in_batch",
        Rest_shell_result_type_deleted_in_batch
    },
    {
        "query_toggle_after_this_entity_var",
        Rest_query_toggle_after_this_entity_var
    },
    {
        "query_this_entity_src_up_cached",
        Rest_query_this_entity_src_up_cached
    },
    {
        "put_component_value_member_dtor_illegal",
        Rest_put_component_value_member_dtor_illegal
    },
    {
        "put_component_isa_parent_prefab",
        Rest_put_component_isa_parent_prefab
    },
    {
        "type_info_opaque_as_type_reset",
        Rest_type_info_opaque_as_type_reset
    },
    {
        "instantiate_prefab_w_failed_script_observer",
        Rest_instantiate_prefab_w_failed_script_observer
    },
    {
        "call_map_param_vector_expr",
        Rest_call_map_param_vector_expr
    },
    {
        "call_map_param_non_numeric_key_cast",
        Rest_call_map_param_non_numeric_key_cast
    },
    {
        "query_value_pair_oneof_relationship",
        Rest_query_value_pair_oneof_relationship
    },
    {
        "query_info_value_pair_target",
        Rest_query_info_value_pair_target
    },
    {
        "shell_query_none_sparse_field",
        Rest_shell_query_none_sparse_field
    },
    {
        "delete_component_invalid_pair",
        Rest_delete_component_invalid_pair
    },
    {
        "query_toggle_non_this_src",
        Rest_query_toggle_non_this_src
    },
    {
        "query_row_field_derived_sparse_component",
        Rest_query_row_field_derived_sparse_component
    },
    {
        "query_not_scope_this_entity_then_this_term",
        Rest_query_not_scope_this_entity_then_this_term
    },
    {
        "shell_add_childof_cycle",
        Rest_shell_add_childof_cycle
    },
    {
        "call_function_without_return_type",
        Rest_call_function_without_return_type
    },
    {
        "query_member_term_non_entity_value_as_var",
        Rest_query_member_term_non_entity_value_as_var
    },
    {
        "put_entity_wildcard_parent",
        Rest_put_entity_wildcard_parent
    },
    {
        "shell_script_write_wildcard_entity",
        Rest_shell_script_write_wildcard_entity
    },
    {
        "put_component_invalid_parent_value",
        Rest_put_component_invalid_parent_value
    },
    {
        "put_component_parent_value_descendant",
        Rest_put_component_parent_value_descendant
    },
    {
        "put_component_parent_value_0",
        Rest_put_component_parent_value_0
    },
    {
        "put_component_parent_value_not_alive",
        Rest_put_component_parent_value_not_alive
    },
    {
        "put_component_vector_elem_dtor_illegal",
        Rest_put_component_vector_elem_dtor_illegal
    },
    {
        "shell_emit_wildcard_event",
        Rest_shell_emit_wildcard_event
    },
    {
        "shell_script_remove_zero_component",
        Rest_shell_script_remove_zero_component
    },
    {
        "shell_schema_value_ctor_illegal",
        Rest_shell_schema_value_ctor_illegal
    },
    {
        "toggle_builtin_entity",
        Rest_toggle_builtin_entity
    },
    {
        "query_cache_many_up_traversals",
        Rest_query_cache_many_up_traversals
    },
    {
        "delete_entity_cached_up_term_traversal_target",
        Rest_delete_entity_cached_up_term_traversal_target
    },
    {
        "shell_mv_builtin_entity",
        Rest_shell_mv_builtin_entity
    },
    {
        "request_commands_capture_after_server_fini",
        Rest_request_commands_capture_after_server_fini
    },
    {
        "query_cache_up_trav_and_isa_same_table",
        Rest_query_cache_up_trav_and_isa_same_table
    },
    {
        "put_component_parent_without_value",
        Rest_put_component_parent_without_value
    },
    {
        "query_member_term_sparse_component",
        Rest_query_member_term_sparse_component
    },
    {
        "delete_ordered_children_w_parent_component_children",
        Rest_delete_ordered_children_w_parent_component_children
    },
    {
        "delete_wildcard_w_ordered_children_w_parent_component_children",
        Rest_delete_wildcard_w_ordered_children_w_parent_component_children
    },
    {
        "query_row_field_sparse_mismatch_derived_component",
        Rest_query_row_field_sparse_mismatch_derived_component
    },
    {
        "query_pair_target_var_value_pair",
        Rest_query_pair_target_var_value_pair
    },
    {
        "put_component_value_deleted_constraint",
        Rest_put_component_value_deleted_constraint
    },
    {
        "delete_entity_w_on_delete_panic",
        Rest_delete_entity_w_on_delete_panic
    },
    {
        "toggle_enable_builtin_entity_not_disabled",
        Rest_toggle_enable_builtin_entity_not_disabled
    },
    {
        "get_component_invalid_pair",
        Rest_get_component_invalid_pair
    },
    {
        "put_component_invalid_id_0",
        Rest_put_component_invalid_id_0
    },
    {
        "toggle_invalid_id_0",
        Rest_toggle_invalid_id_0
    },
    {
        "put_entity_while_world_readonly",
        Rest_put_entity_while_world_readonly
    },
    {
        "delete_entity_builtin",
        Rest_delete_entity_builtin
    },
    {
        "script_interpolated_query_unresolved_identifier",
        Rest_script_interpolated_query_unresolved_identifier
    },
    {
        "components_wo_stats_module_in_other_world",
        Rest_components_wo_stats_module_in_other_world
    },
    {
        "tables_wo_stats_module_in_other_world",
        Rest_tables_wo_stats_module_in_other_world
    },
    {
        "queries_wo_stats_module_in_other_world",
        Rest_queries_wo_stats_module_in_other_world
    },
    {
        "put_script_wo_script_module",
        Rest_put_script_wo_script_module
    },
    {
        "call_wo_script_module",
        Rest_call_wo_script_module
    },
    {
        "shell_session_wo_script_module",
        Rest_shell_session_wo_script_module
    },
    {
        "shell_session_mini_world",
        Rest_shell_session_mini_world
    },
    {
        "put_entity_path_exceeds_max_depth",
        Rest_put_entity_path_exceeds_max_depth
    },
    {
        "put_script_clear_child_of_instantiated_prefab",
        Rest_put_script_clear_child_of_instantiated_prefab
    },
    {
        "get_world_component_build_info_null_lists",
        Rest_get_world_component_build_info_null_lists
    },
    {
        "put_component_parent_on_builtin_entity",
        Rest_put_component_parent_on_builtin_entity
    },
    {
        "components_pair_is_tag",
        Rest_components_pair_is_tag
    },
    {
        "put_component_singleton_on_other_entity",
        Rest_put_component_singleton_on_other_entity
    }
};

bake_test_case Metrics_testcases[] = {
    {
        "member_gauge_1_entity",
        Metrics_member_gauge_1_entity
    },
    {
        "member_gauge_2_entities",
        Metrics_member_gauge_2_entities
    },
    {
        "member_gauge_2_entities_1_existing",
        Metrics_member_gauge_2_entities_1_existing
    },
    {
        "member_gauge_2_entities_update",
        Metrics_member_gauge_2_entities_update
    },
    {
        "member_gauge_w_remove",
        Metrics_member_gauge_w_remove
    },
    {
        "member_gauge_w_clear",
        Metrics_member_gauge_w_clear
    },
    {
        "member_gauge_w_delete",
        Metrics_member_gauge_w_delete
    },
    {
        "id_gauge_1_entity",
        Metrics_id_gauge_1_entity
    },
    {
        "id_gauge_2_entities",
        Metrics_id_gauge_2_entities
    },
    {
        "id_gauge_2_entities_1_existing",
        Metrics_id_gauge_2_entities_1_existing
    },
    {
        "id_gauge_w_remove",
        Metrics_id_gauge_w_remove
    },
    {
        "id_gauge_w_clear",
        Metrics_id_gauge_w_clear
    },
    {
        "id_gauge_w_delete",
        Metrics_id_gauge_w_delete
    },
    {
        "oneof_gauge_3_entities",
        Metrics_oneof_gauge_3_entities
    },
    {
        "oneof_gauge_3_entities_1_existing",
        Metrics_oneof_gauge_3_entities_1_existing
    },
    {
        "oneof_gauge_w_remove",
        Metrics_oneof_gauge_w_remove
    },
    {
        "oneof_gauge_w_clear",
        Metrics_oneof_gauge_w_clear
    },
    {
        "oneof_gauge_w_delete",
        Metrics_oneof_gauge_w_delete
    },
    {
        "oneof_to_snake_case",
        Metrics_oneof_to_snake_case
    },
    {
        "member_counter",
        Metrics_member_counter
    },
    {
        "member_auto_counter",
        Metrics_member_auto_counter
    },
    {
        "id_counter",
        Metrics_id_counter
    },
    {
        "oneof_counter",
        Metrics_oneof_counter
    },
    {
        "metric_description",
        Metrics_metric_description
    },
    {
        "id_count",
        Metrics_id_count
    },
    {
        "id_target_count",
        Metrics_id_target_count
    },
    {
        "metric_instance_has_doc_name",
        Metrics_metric_instance_has_doc_name
    },
    {
        "metric_nested_member",
        Metrics_metric_nested_member
    },
    {
        "metric_nested_member_counter",
        Metrics_metric_nested_member_counter
    },
    {
        "metric_nested_member_counter_increment",
        Metrics_metric_nested_member_counter_increment
    },
    {
        "id_w_member_same_type",
        Metrics_id_w_member_same_type
    },
    {
        "id_w_member_mismatching_type",
        Metrics_id_w_member_mismatching_type
    },
    {
        "pair_member_rel_type",
        Metrics_pair_member_rel_type
    },
    {
        "pair_member_tgt_type",
        Metrics_pair_member_tgt_type
    },
    {
        "pair_dotmember_rel_type",
        Metrics_pair_dotmember_rel_type
    },
    {
        "pair_dotmember_tgt_type",
        Metrics_pair_dotmember_tgt_type
    },
    {
        "pair_member_counter_increment",
        Metrics_pair_member_counter_increment
    },
    {
        "add_internal_components",
        Metrics_add_internal_components
    },
    {
        "member_gauge_large_offset",
        Metrics_member_gauge_large_offset
    },
    {
        "delete_metric_w_sibling_metrics",
        Metrics_delete_metric_w_sibling_metrics
    }
};

bake_test_case Alerts_testcases[] = {
    {
        "one_active_alert",
        Alerts_one_active_alert
    },
    {
        "two_active_alerts",
        Alerts_two_active_alerts
    },
    {
        "alert_message",
        Alerts_alert_message
    },
    {
        "alert_message_w_this_var",
        Alerts_alert_message_w_this_var
    },
    {
        "alert_message_w_var",
        Alerts_alert_message_w_var
    },
    {
        "alert_message_w_changed_var",
        Alerts_alert_message_w_changed_var
    },
    {
        "set_doc_name",
        Alerts_set_doc_name
    },
    {
        "set_brief",
        Alerts_set_brief
    },
    {
        "alert_instance_has_doc_name",
        Alerts_alert_instance_has_doc_name
    },
    {
        "reraise_alert",
        Alerts_reraise_alert
    },
    {
        "info_severity",
        Alerts_info_severity
    },
    {
        "warning_severity",
        Alerts_warning_severity
    },
    {
        "error_severity",
        Alerts_error_severity
    },
    {
        "expire_after_retain",
        Alerts_expire_after_retain
    },
    {
        "revive_w_retain",
        Alerts_revive_w_retain
    },
    {
        "severity_filter",
        Alerts_severity_filter
    },
    {
        "two_severity_filters",
        Alerts_two_severity_filters
    },
    {
        "severity_filter_w_var",
        Alerts_severity_filter_w_var
    },
    {
        "severity_filter_w_var_change_var",
        Alerts_severity_filter_w_var_change_var
    },
    {
        "member_range_warning",
        Alerts_member_range_warning
    },
    {
        "member_range_error",
        Alerts_member_range_error
    },
    {
        "member_range_warning_error",
        Alerts_member_range_warning_error
    },
    {
        "member_range_error_w_warning_severity",
        Alerts_member_range_error_w_warning_severity
    },
    {
        "member_range_error_w_severity_filter",
        Alerts_member_range_error_w_severity_filter
    },
    {
        "member_range_warning_w_severity_filter",
        Alerts_member_range_warning_w_severity_filter
    },
    {
        "member_range_pair_id",
        Alerts_member_range_pair_id
    },
    {
        "member_range_invalid_member",
        Alerts_member_range_invalid_member
    },
    {
        "member_range_invalid_member_child",
        Alerts_member_range_invalid_member_child
    },
    {
        "member_range_invalid_type",
        Alerts_member_range_invalid_type
    },
    {
        "member_range_invalid_member_type",
        Alerts_member_range_invalid_member_type
    },
    {
        "member_range_no_range",
        Alerts_member_range_no_range
    },
    {
        "member_range_alert_two_instances",
        Alerts_member_range_alert_two_instances
    },
    {
        "member_range_from_var",
        Alerts_member_range_from_var
    },
    {
        "member_range_from_var_after_remove",
        Alerts_member_range_from_var_after_remove
    },
    {
        "retained_alert_w_dead_source",
        Alerts_retained_alert_w_dead_source
    },
    {
        "alert_counts",
        Alerts_alert_counts
    },
    {
        "init_error_keeps_existing_entity",
        Alerts_init_error_keeps_existing_entity
    },
    {
        "init_no_this_error_keeps_existing_entity",
        Alerts_init_no_this_error_keeps_existing_entity
    },
    {
        "instance_w_non_alert_parent",
        Alerts_instance_w_non_alert_parent
    },
    {
        "alert_component_wo_severity",
        Alerts_alert_component_wo_severity
    },
    {
        "alert_after_make_alive_deleted_source",
        Alerts_alert_after_make_alive_deleted_source
    }
};

bake_test_case EntityRanges_testcases[] = {
    {
        "make_alive_recycled_id_w_generation",
        EntityRanges_make_alive_recycled_id_w_generation
    },
    {
        "make_alive_delete_recycled_id",
        EntityRanges_make_alive_delete_recycled_id
    },
    {
        "new_from_range_recycled_id_made_alive",
        EntityRanges_new_from_range_recycled_id_made_alive
    }
};

bake_test_case Prefab_testcases[] = {
    {
        "set_parent_prefab_w_parent_child",
        Prefab_set_parent_prefab_w_parent_child
    },
    {
        "instantiate_max_depth_tree",
        Prefab_instantiate_max_depth_tree
    }
};

bake_test_case Log_testcases[] = {
    {
        "parser_error_column_0_at_newline",
        Log_parser_error_column_0_at_newline
    },
    {
        "capture_ignores_error_from_other_thread",
        Log_capture_ignores_error_from_other_thread
    },
    {
        "capture_on_other_thread",
        Log_capture_on_other_thread
    },
    {
        "collect_errors_ignores_error_from_other_thread",
        Log_collect_errors_ignores_error_from_other_thread
    },
    {
        "capture_keeps_log_level_of_other_thread",
        Log_capture_keeps_log_level_of_other_thread
    }
};

bake_test_case Json_testcases[] = {
    {
        "entity_from_json_component_change_alignment_in_use",
        Json_entity_from_json_component_change_alignment_in_use
    },
    {
        "entity_from_json_pair_target_trav_flag",
        Json_entity_from_json_pair_target_trav_flag
    },
    {
        "entity_from_json_member_wo_value",
        Json_entity_from_json_member_wo_value
    },
    {
        "entity_from_json_partially_parsed_component",
        Json_entity_from_json_partially_parsed_component
    },
    {
        "entity_from_json_partially_parsed_component_on_set",
        Json_entity_from_json_partially_parsed_component_on_set
    },
    {
        "entity_from_json_component_change_size_in_use_partially_parsed",
        Json_entity_from_json_component_change_size_in_use_partially_parsed
    }
};

const char* MultiThread_worker_kind_param[] = {"thread", "task"};
bake_test_param MultiThread_params[] = {
    {"worker_kind", (char**)MultiThread_worker_kind_param, 2}
};

const char* MultiThreadStaging_worker_kind_param[] = {"thread", "task"};
bake_test_param MultiThreadStaging_params[] = {
    {"worker_kind", (char**)MultiThreadStaging_worker_kind_param, 2}
};

static bake_test_suite suites[] = {
    {
        "Doc",
        NULL,
        NULL,
        20,
        Doc_testcases
    },
    {
        "Pipeline",
        NULL,
        NULL,
        107,
        Pipeline_testcases
    },
    {
        "SystemMisc",
        NULL,
        NULL,
        91,
        SystemMisc_testcases
    },
    {
        "SystemPeriodic",
        NULL,
        NULL,
        46,
        SystemPeriodic_testcases
    },
    {
        "Timer",
        NULL,
        NULL,
        20,
        Timer_testcases
    },
    {
        "SystemCascade",
        NULL,
        NULL,
        9,
        SystemCascade_testcases
    },
    {
        "SystemManual",
        SystemManual_setup,
        NULL,
        2,
        SystemManual_testcases
    },
    {
        "Tasks",
        NULL,
        NULL,
        4,
        Tasks_testcases
    },
    {
        "System_w_FromParent",
        System_w_FromParent_setup,
        NULL,
        19,
        System_w_FromParent_testcases
    },
    {
        "System_w_Empty",
        NULL,
        NULL,
        3,
        System_w_Empty_testcases
    },
    {
        "System_w_FromSystem",
        NULL,
        NULL,
        3,
        System_w_FromSystem_testcases
    },
    {
        "System_w_FromEntity",
        NULL,
        NULL,
        3,
        System_w_FromEntity_testcases
    },
    {
        "Stats",
        NULL,
        NULL,
        22,
        Stats_testcases
    },
    {
        "Memory",
        NULL,
        NULL,
        15,
        Memory_testcases
    },
    {
        "Run",
        Run_setup,
        NULL,
        6,
        Run_testcases
    },
    {
        "MultiThread",
        MultiThread_setup,
        NULL,
        55,
        MultiThread_testcases,
        1,
        MultiThread_params
    },
    {
        "MultiThreadStaging",
        MultiThreadStaging_setup,
        NULL,
        9,
        MultiThreadStaging_testcases,
        1,
        MultiThreadStaging_params
    },
    {
        "Modules",
        Modules_setup,
        NULL,
        27,
        Modules_testcases
    },
    {
        "App",
        NULL,
        NULL,
        6,
        App_testcases
    },
    {
        "Http",
        NULL,
        NULL,
        37,
        Http_testcases
    },
    {
        "Rest",
        Rest_setup,
        NULL,
        207,
        Rest_testcases
    },
    {
        "Metrics",
        NULL,
        NULL,
        40,
        Metrics_testcases
    },
    {
        "Alerts",
        NULL,
        NULL,
        41,
        Alerts_testcases
    },
    {
        "EntityRanges",
        NULL,
        NULL,
        3,
        EntityRanges_testcases
    },
    {
        "Prefab",
        NULL,
        NULL,
        2,
        Prefab_testcases
    },
    {
        "Log",
        NULL,
        NULL,
        5,
        Log_testcases
    },
    {
        "Json",
        NULL,
        NULL,
        6,
        Json_testcases
    }
};

int main(int argc, char *argv[]) {
    return bake_test_run("addons", argc, argv, suites, 27);
}
