cmake_minimum_required(VERSION 3.24)

project(caocaozhuan_readable_cpp VERSION 0.1.0 LANGUAGES C CXX)

add_library(caocao_core
  src/native/native_module_addresses.cpp
  src/native/bitmap_surface.cpp
  src/native/action_chance.cpp
  src/native/action_area_fill.cpp
  src/native/action_cost.cpp
  src/native/action_data_loading.cpp
  src/native/action_candidates.cpp
  src/native/action_candidate_bonus.cpp
  src/native/action_candidate_selection.cpp
  src/native/action_candidate_aggregate.cpp
  src/native/action_command_dispatch.cpp
  src/native/action_command_handlers.cpp
  src/native/unit_record_commands.cpp
  src/native/unit_record_effect.cpp
  src/native/action_dialog_commands.cpp
  src/native/action_dialog_command_finish.cpp
  src/native/action_dialog_predicates.cpp
  src/native/action_dialog_runtime.cpp
  src/native/action_dialog_entry_helpers.cpp
  src/native/action_dialog_selection_dispatch.cpp
  src/native/action_dialog_quantity_apply.cpp
  src/native/quantity_dialog_initialization.cpp
  src/native/quantity_dialog_input.cpp
  src/native/quantity_dialog_control_setup.cpp
  src/native/text_dialog_dispatch.cpp
  src/native/text_dialog_confirmation.cpp
  src/native/text_dialog_save_load.cpp
  src/native/progress_resource_loading.cpp
  src/native/configuration_block_access.cpp
  src/native/logo_resource_mode.cpp
  src/native/packed_transition_event.cpp
  src/native/packed_map_region_event.cpp
  src/native/packed_effect_event.cpp
  src/native/small_map_window_procedure.cpp
  src/native/command_line_tokenizer.cpp
  src/native/environment_argument_table.cpp
  src/native/startup_command_line.cpp
  src/native/startup_environment_strings.cpp
  src/native/startup_io_handles.cpp
  src/native/runtime_error_report.cpp
  src/native/exception_filter.cpp
  src/native/process_startup.cpp
  src/native/native_startup_initializers.cpp
  src/native/koeicda_cd_audio.cpp
  src/native/koeicda_crt.cpp
  src/native/koeicda_exception_validation.cpp
  src/native/koeicda_runtime.cpp
  src/native/autodll_locks.cpp
  src/native/autodll_crt_memory.cpp
  src/native/autodll_environment.cpp
  src/native/autodll_autosave_configuration.cpp
  src/native/autodll_autosave_hook.cpp
  src/native/autodll_crt_startup.cpp
  src/native/autodll_dll_entry.cpp
  src/native/autodll_stack_overflow.cpp
  src/native/autodll_exception_validation.cpp
  src/native/autodll_code_page.cpp
  src/native/autodll_locale.cpp
  src/native/autodll_locale_cleanup.cpp
  src/native/autodll_thread_cleanup.cpp
  src/native/autodll_thread_record.cpp
  src/native/autodll_thread_initialization.cpp
  src/native/autodll_locale_release.cpp
  src/native/autodll_thread_locale.cpp
  src/native/autodll_runtime_doexit.cpp
  src/native/autodll_runtime_exit.cpp
  src/native/autodll_hook_worker.cpp
  src/native/autodll_process_notification.cpp
  src/native/autodll_runtime_error.cpp
  src/native/autodll_locale_update.cpp
  src/native/autodll_runtime_diagnostics.cpp
  src/native/autodll_runtime_banner.cpp
  src/native/autodll_exception_context.cpp
  src/native/autodll_exception_registration.cpp
  src/native/autodll_local_unwind.cpp
  src/native/autodll_stack_probe.cpp
  src/native/autodll_runtime_support.cpp
  src/native/autodll_runtime_queries.cpp
  src/native/autodll_initializer_tables.cpp
  src/native/autodll_runtime_dispatch.cpp
  src/native/autodll_record_arena.cpp
  src/native/autodll_small_block_heap.cpp
  src/native/autodll_runtime_heap.cpp
  src/native/autodll_runtime_allocator.cpp
  src/native/autodll_realloc.cpp
  src/native/autodll_onexit.cpp
  src/native/autodll_command_line.cpp
  src/native/autodll_calloc.cpp
  src/native/autodll_free.cpp
  src/native/autodll_io_init.cpp
  src/native/koeicda_message_box.cpp
  src/native/koeicda_realloc.cpp
  src/native/koeicda_environment_strings.cpp
  src/native/koeicda_command_line.cpp
  src/native/koeicda_exit.cpp
  src/native/koeicda_crt_init.cpp
  src/native/koeicda_io_init.cpp
  src/native/koeicda_runtime_message.cpp
  src/native/koeicda_exception_filter.cpp
  src/native/koeicda_convert_code_page.cpp
  src/native/koeicda_get_string_type_a.cpp
  src/native/koeicda_lcmap_string_a.cpp
  src/native/koeicda_dll_main_crt_startup.cpp
  src/native/koeicda_security_error.cpp
  src/native/koeicda_stack_probe.cpp
  src/native/koeicda_stack_overflow.cpp
  src/native/koeicda_thread_record.cpp
  src/native/koeicda_multithreading.cpp
  src/native/packed_configuration_override.cpp
  src/native/unit_order_sort.cpp
  src/native/configuration_window_procedure.cpp
  src/native/dialog_owner_selection.cpp
  src/native/action_record_average_level.cpp
  src/native/stage_resource_name.cpp
  src/native/action_resource_grid.cpp
  src/native/action_dialog_window_routing.cpp
  src/native/action_dialog_selection_visuals.cpp
  src/native/action_dialog_mode_toggle.cpp
  src/native/action_dialog_value_initialization.cpp
  src/native/action_dialog_header_initialization.cpp
  src/native/action_dialog_class_list.cpp
  src/native/action_dialog_class_row_render.cpp
  src/native/action_dialog_record_refresh.cpp
  src/native/action_dialog_setup.cpp
  src/native/selected_action_dialog.cpp
  src/native/action_dialog_width_query.cpp
  src/native/action_dialog_list_finalize.cpp
  src/native/action_dialog_list_window.cpp
  src/native/rich_edit_container_message.cpp
  src/native/action_dialog_constructor.cpp
  src/native/action_dialog_record_insert.cpp
  src/native/action_dialog_action_commit.cpp
  src/native/action_dialog_selection_commit.cpp
  src/native/action_dialog_unit_details.cpp
  src/native/action_dialog_enable_state.cpp
  src/native/action_dialog_rectangle_refresh.cpp
  src/native/action_dialog_navigation.cpp
  src/native/action_dialog_selection_notification.cpp
  src/native/action_dialog_hit_test.cpp
  src/native/action_dialog_mouse.cpp
  src/native/action_dialog_action_selection.cpp
  src/native/action_dialog_affordability.cpp
  src/native/action_dialog_detail.cpp
  src/native/action_dialog_finish.cpp
  src/native/action_dialog_paint.cpp
  src/native/action_dialog_window_procedure.cpp
  src/native/action_dialog_visibility_mode.cpp
  src/native/action_dialog_initialization.cpp
  src/native/action_dialog_sizing.cpp
  src/native/action_dialog_reset.cpp
  src/native/action_commands.cpp
  src/native/action_list.cpp
  src/native/action_panel_message.cpp
  src/native/action_panel_runtime.cpp
  src/native/action_commit_sequence.cpp
  src/native/unit_action_refresh.cpp
  src/native/action_form_animation.cpp
  src/native/action_form_tile.cpp
  src/native/action_unit_image_effect.cpp
  src/native/mark_resource_loading.cpp
  src/native/dialog_icon_render.cpp
  src/native/dialog_surface_blits.cpp
  src/native/dialog_pause_layout.cpp
  src/native/dialog_pause_transition.cpp
  src/native/dialog_pause_reveal.cpp
  src/native/dialog_pause_text_panel.cpp
  src/native/dialog_pause_selection_panel.cpp
  src/native/unit_occupancy_marker.cpp
  src/native/unit_map_position.cpp
  src/native/popup_text_body.cpp
  src/native/map_hover_popup.cpp
  src/native/exception_context_capture.cpp
  src/native/exception_unwind_actions.cpp
  src/native/unit_coordinate_placement.cpp
  src/native/scene_control_flags.cpp
  src/native/sequence_candidate_tables.cpp
  src/native/action_candidate_state.cpp
  src/native/action_candidate_update.cpp
  src/native/dialog_configuration_value.cpp
  src/native/action_unit_identity_update.cpp
  src/native/action_region_reset_command.cpp
  src/native/unit_action_record_initialization.cpp
  src/native/unit_action_growth.cpp
  src/native/unit_position_marker.cpp
  src/native/battle_phase_cycle.cpp
  src/native/active_battle_round.cpp
  src/native/battle_side_round.cpp
  src/native/fresh_game_session.cpp
  src/native/saved_game_session.cpp
  src/native/item_use_presentation.cpp
  src/native/session_dialog_message.cpp
  src/native/session_dialog_selection.cpp
  src/native/session_input_message.cpp
  src/native/action_unit_commit_command.cpp
  src/native/action_text_command_dispatch.cpp
  src/native/action_status_dispatch.cpp
  src/native/action_status_text_display.cpp
  src/native/action_unit_facing_update.cpp
  src/native/action_status_selection.cpp
  src/native/action_status_placement.cpp
  src/native/status_marker.cpp
  src/native/sequence_effect_command.cpp
  src/native/positioned_sequence_text.cpp
  src/native/sequence_text_panel_dispatch.cpp
  src/native/unit_frame_command_dispatch.cpp
  src/native/startup_action_text.cpp
  src/native/action_condition_ratios.cpp
  src/native/action_growth_accumulator.cpp
  src/native/action_growth_row.cpp
  src/native/action_growth_selection.cpp
  src/native/action_record_stream.cpp
  src/native/action_value_display.cpp
  src/native/action_score_bars.cpp
  src/native/action_restore_sequence.cpp
  src/native/dialog_display.cpp
  src/native/map_camera_alignment.cpp
  src/native/map_cursor_position.cpp
  src/native/map_interaction_state.cpp
  src/native/map_selection_interaction.cpp
  src/native/unit_action_selection.cpp
  src/native/map_camera_origin_motion.cpp
  src/native/map_unit_camera_focus.cpp
  src/native/map_cursor_scroll.cpp
  src/native/map_unit_hover.cpp
  src/native/map_camera_initialization.cpp
  src/native/map_marker_patterns.cpp
  src/native/map_outline.cpp
  src/native/action_panel_update_sequence.cpp
  src/native/action_dialog_lifecycle.cpp
  src/native/action_window_exit.cpp
  src/native/dialog_value_sync.cpp
  src/native/action_record_count.cpp
  src/native/action_record_order.cpp
  src/native/bitmap_surface_cleanup_wrappers.cpp
  src/native/rich_edit_message_helpers.cpp
  src/native/action_tile_bonus.cpp
  src/native/action_record_variant.cpp
  src/native/action_availability.cpp
  src/native/action_upgrade_requirement.cpp
  src/native/action_target_availability.cpp
  src/native/action_neighbor_occupancy.cpp
  src/native/action_neighbor_decision.cpp
  src/native/select_and_run_neighbor_action.cpp
  src/native/bounded_parameters.cpp
  src/native/editor_condition_refresh.cpp
  src/native/cursor_field_refresh.cpp
  src/native/object_storage_initialization.cpp
  src/native/record_stream_codecs.cpp
  src/native/state_stream_persistence.cpp
  src/native/map_selection_clamp.cpp
  src/native/unit_coordinate_label.cpp
  src/native/unit_frame_rendering.cpp
  src/native/unit_frame_movement.cpp
  src/native/unit_move_animation.cpp
  src/native/campaign_transition_messages.cpp
  src/native/dialog_session_command_state.cpp
  src/native/session_hover_release.cpp
  src/native/campaign_transition_tiles.cpp
  src/native/save_prompt_sequence.cpp
  src/native/save_dialog.cpp
  src/native/load_state_sequence.cpp
  src/native/status_ui_toggle.cpp
  src/native/status_region_dialog.cpp
  src/native/map_region_render.cpp
  src/native/map_region_helpers.cpp
  src/native/unit_sprite_render.cpp
  src/native/unit_effect_dispatch.cpp
  src/native/action_tile_sound.cpp
  src/native/action_mode_choice.cpp
  src/native/action_map_refresh.cpp
  src/native/action_image_refresh.cpp
  src/native/popup_window_toggle.cpp
  src/native/configuration_dialog_sequence.cpp
  src/native/battle_phase_process.cpp
  src/native/cursor_initialization.cpp
  src/native/cursor_resource_loading.cpp
  src/native/action_record_state.cpp
  src/native/action_record_operations.cpp
  src/native/image_context_wrappers.cpp
  src/native/action_candidate_lookup.cpp
  src/native/fixed_exit_registrations.cpp
  src/native/static_lifecycle_sequences.cpp
  src/native/fixed_receiver_wrappers.cpp
  src/native/fixed_dialog.cpp
  src/native/native_message_dialog.cpp
  src/native/application_runtime.cpp
  src/native/main_window_creation.cpp
  src/native/window_resource_setup.cpp
  src/native/character_case_mapping.cpp
  src/native/ansi_character_type.cpp
  src/native/ansi_string_case_mapping.cpp
  src/native/startup_resource_helpers.cpp
  src/native/readable_runtime_wiring.cpp
  src/native/startup_runtime_helpers.cpp
  src/native/runtime_bridge_helpers.cpp
  src/native/event_scene_helpers.cpp
  src/native/action_dispatch_helpers.cpp
  src/native/action_condition_weight.cpp
  src/native/action_effect_score.cpp
  src/native/action_selection_weight.cpp
  src/native/action_record_refresh.cpp
  src/native/application_event_dispatch.cpp
  src/native/action_record_apply.cpp
  src/native/action_record_availability.cpp
  src/native/action_record_removal.cpp
  src/native/action_record_validation.cpp
  src/native/action_record_commit.cpp
  src/native/action_record_stat_value.cpp
  src/native/action_delta_format.cpp
  src/native/action_record_delta_display.cpp
  src/native/action_attack_image_preview.cpp
  src/native/action_special_image_preview.cpp
  src/native/action_unit_preview_sequence.cpp
  src/native/action_ready_check.cpp
  src/native/action_panel_initialize.cpp
  src/native/action_panel_run.cpp
  src/native/action_panel_render.cpp
  src/native/action_panel_secondary.cpp
  src/native/action_panel_tail.cpp
  src/native/action_panel_update.cpp
  src/native/action_unit_selection.cpp
  src/native/action_unit_message.cpp
  src/native/action_unit_label.cpp
  src/native/action_value_record_draw.cpp
  src/native/action_unit_card_draw.cpp
  src/native/action_unit_frame_animation.cpp
  src/native/unit_range_check.cpp
  src/native/loyalty_gauge_animation.cpp
  src/native/action_sound_dispatch.cpp
  src/native/action_unit_attack_sequence.cpp
  src/native/action_unit_movement_sequence.cpp
  src/native/unit_class_change_action.cpp
  src/native/unit_item_action.cpp
  src/native/action_sound_result.cpp
  src/native/action_option_dialogs.cpp
  src/native/dialog_sequence_launchers.cpp
  src/native/action_sound_state.cpp
  src/native/startup_scene_sequences.cpp
  src/native/startup_attract_loop.cpp
  src/native/startup_frame_render.cpp
  src/native/startup_ui_callbacks.cpp
  src/native/startup_unit_gallery.cpp
  src/native/startup_splash.cpp
  src/native/startup_text_render.cpp
  src/native/startup_transition.cpp
  src/native/startup_notice_control.cpp
  src/native/fixed_scene_unit_mode.cpp
  src/native/inactive_unit_cleanup.cpp
  src/native/startup_progress_bar.cpp
  src/native/startup_window_text.cpp
  src/native/centered_fullscreen_text.cpp
  src/native/notice_record_text.cpp
  src/native/weather_resource_text.cpp
  src/native/weather_selection_update.cpp
  src/native/startup_title_text.cpp
  src/native/title_string_dialog.cpp
  src/native/startup_title_scene.cpp
  src/native/title_list_row.cpp
  src/native/small_passthrough_wrappers.cpp
  src/native/small_forwarder_variants.cpp
  src/native/list_control_runtime.cpp
  src/native/list_control_procedures.cpp
  src/native/list_control_grade.cpp
  src/native/list_control_message_pump.cpp
  src/native/list_control_initialization.cpp
  src/native/dialog_tracking_procedures.cpp
  src/native/simple_dialog_forwarders.cpp
  src/native/dialog_message_forwarders.cpp
  src/native/dialog_window_activation.cpp
  src/native/dialog_control_actions.cpp
  src/native/dialog_drag_actions.cpp
  src/native/dialog_fragment_render.cpp
  src/native/dialog_format_render.cpp
  src/native/dialog_owner_forwarding.cpp
  src/native/dialog_purchase_message.cpp
  src/native/dialog_window_positioning.cpp
  src/native/unit_detail_dialog.cpp
  src/native/unit_detail_dialog_population.cpp
  src/native/session_lifecycle_cleanup.cpp
  src/native/battle_phase_state_machine.cpp
  src/native/battle_unit_selection.cpp
  src/native/side_unit_damage.cpp
  src/native/display_format_state.cpp
  src/native/display_capability_state.cpp
  src/native/scene_status_selection_update.cpp
  src/native/status_record_cursor_selection.cpp
  src/native/owner_message_box.cpp
  src/native/rich_edit_dual_panel.cpp
  src/native/rich_edit_choice_dialog.cpp
  src/native/rich_edit_embedded_modal.cpp
  src/native/rich_edit_modal_layout.cpp
  src/native/rich_edit_modal_initialization.cpp
  src/native/rich_edit_mode_switch.cpp
  src/native/status_flag_helpers.cpp
  src/native/sequence_object_lifecycle.cpp
  src/native/sequence_candidate_selection.cpp
  src/native/sequence_control_flow.cpp
  src/native/scene_transition_update.cpp
  src/native/sequence_transition.cpp
  src/native/scene_persistence.cpp
  src/native/sequence_participant_stat.cpp
  src/native/micro_wrappers.cpp
  src/native/resource_bridge_wrappers.cpp
  src/native/icon_image_list.cpp
  src/native/resource_record_loaders.cpp
  src/native/draw_state_wrappers.cpp
  src/native/tile_text_helpers.cpp
  src/native/text_formatting.cpp
  src/native/text_window_lifecycle.cpp
  src/native/native_forwarders.cpp
  src/native/cursor_lifecycle.cpp
  src/native/action_neighbor_relation.cpp
  src/native/action_path_search.cpp
  src/native/action_tile_walk.cpp
  src/native/action_eligibility.cpp
  src/native/action_selection.cpp
  src/native/action_validation.cpp
  src/native/action_transition_initialization.cpp
  src/native/field_action_start.cpp
  src/native/field_action_dispatch.cpp
  src/native/hex_map_resource.cpp
  src/native/hex_map_surface.cpp
  src/native/viewport_coordinate.cpp
  src/native/global_unwind.cpp
  src/native/exception_frame_bridge.cpp
  src/native/exception_register_bridge.cpp
  src/native/exception_call_frame.cpp
  src/native/exception_unwind_restore.cpp
  src/native/exception_frame_handler.cpp
  src/native/ranged_record_lookup.cpp
  src/native/local_unwind.cpp
  src/native/runtime_message_exit.cpp
  src/native/runtime_exit_notice.cpp
  src/native/scene_state_dispatch.cpp
  src/native/run_startup_interaction_loop.cpp
  src/native/initialize_action_visual_layout.cpp
  src/native/initialize_action_slot_layout.cpp
  src/native/prepare_action_choice_presentation.cpp
  src/native/apply_action_cost_preview.cpp
  src/native/initialize_action_candidate_values.cpp
  src/native/initialize_probabilistic_action_candidate_values.cpp
  src/native/initialize_scored_probabilistic_action_candidate_values.cpp
  src/native/initialize_negative_action_candidate_values.cpp
  src/native/initialize_randomized_action_candidate_values.cpp
  src/native/initialize_same_side_action_candidates.cpp
  src/native/configuration_record_loading.cpp
  src/native/configuration_stream_loading.cpp
  src/native/initialize_selected_action_display.cpp
  src/native/scene_resource_refresh.cpp
  src/native/scene_main_loop.cpp
  src/native/scene_resource_selection.cpp
  src/native/status_record_runtime_placement.cpp
  src/native/action_range_cost_map.cpp
  src/native/status_record_word_accessors.cpp
  src/native/action_range.cpp
  src/native/action_range_candidate_score.cpp
  src/native/action_range_propagation.cpp
  src/native/action_range_scoring.cpp
  src/native/action_move_commit.cpp
  src/native/action_route_restore.cpp
  src/native/action_scope_rebuild.cpp
  src/native/complete_action_unit_update.cpp
  src/native/action_dispatch_initialization.cpp
  src/native/action_transition_dispatch.cpp
  src/native/action_unit_outcome_delta.cpp
  src/native/action_adjacent_unit_effect.cpp
  src/native/action_target_selection.cpp
  src/native/selected_unit_action.cpp
  src/native/battle_unit_record_build.cpp
  src/native/battle_action_order_assignment.cpp
  src/native/battle_status_row_render.cpp
  src/native/battle_status_window_layout.cpp
  src/native/battle_status_action_list.cpp
  src/native/game_window_procedure.cpp
  src/native/unit_record_comparison.cpp
  src/native/action_attack_effect_presentation.cpp
  src/native/opposing_action_candidate_values.cpp
  src/native/random_action_candidate_previews.cpp
  src/native/randomized_action_candidate_presentation.cpp
  src/native/action_effect_sequence.cpp
  src/native/action_unit_tile_advance.cpp
  src/native/action_records.cpp
  src/native/action_scores.cpp
  src/native/combat_score.cpp
  src/native/action_priority.cpp
  src/native/action_panel_refresh.cpp
  src/native/action_panel_redraw.cpp
  src/native/action_gauge.cpp
  src/native/action_gauge_render.cpp
  src/native/turn_ratio_bar.cpp
  src/native/action_display_delta.cpp
  src/native/action_panel_text_render.cpp
  src/native/action_status_render.cpp
  src/native/action_panel_main_render.cpp
  src/native/map_region_configure.cpp
  src/native/direct_sound.cpp
  src/native/cd_audio_state.cpp
  src/native/audio_output.cpp
  src/native/draw_state_lifecycle.cpp
  src/native/action_detail_panel.cpp
  src/native/action_detail_hover.cpp
  src/native/action_detail_row.cpp
  src/native/dialog_owner_chain.cpp
  src/native/styled_text_renderer.cpp
  src/native/window_hover_renderer.cpp
  src/native/action_detail_window_procedure.cpp
  src/native/action_window_procedures.cpp
  src/native/settings_tab_switch.cpp
  src/native/settings_window_initialization.cpp
  src/native/settings_window_position.cpp
  src/native/settings_summary_window.cpp
  src/native/settings_dialog.cpp
  src/native/settings_mode_button_draw.cpp
  src/native/settings_sort.cpp
  src/native/suspend_resume.cpp
  src/native/action_equipment_panel.cpp
  src/native/complete_action_layout.cpp
  src/native/action_terrain_panel.cpp
  src/native/action_unit_panel.cpp
  src/native/unit_info_preview.cpp
  src/native/action_summary_panel.cpp
  src/native/action_search.cpp
  src/native/action_unit_record.cpp
  src/native/action_unit_configuration.cpp
  src/native/action_unit_group_assignment.cpp
  src/native/action_unit_region_commit.cpp
  src/native/action_unit_region_reset.cpp
  src/native/action_unit_selection_commit.cpp
  src/native/action_status_text.cpp
  src/native/action_row_paint.cpp
  src/native/action_row_render.cpp
  src/native/action_class_row_render.cpp
  src/native/action_text_render.cpp
  src/native/action_stats.cpp
  src/native/exact_helpers.cpp
  src/native/character_output.cpp
  src/native/character_glyph.cpp
  src/native/dialog_entry.cpp
  src/native/dialog_flow.cpp
  src/native/dialog_session.cpp
  src/native/session_dialog_paint.cpp
  src/native/dialog_stack.cpp
  src/native/dialog_support.cpp
  src/native/dialog_text.cpp
  src/native/dialog_window.cpp
  src/native/formatted_option_selection.cpp
  src/native/action_parameter_edit.cpp
  src/native/action_unit_reset_command.cpp
  src/native/action_unit_placement_command.cpp
  src/native/action_candidate_choice_command.cpp
  src/native/action_candidate_commit.cpp
  src/native/item_use_commit.cpp
  src/native/packed_scene_effect.cpp
  src/native/action_visual_preparation.cpp
  src/native/action_terrain_edit_command.cpp
  src/native/action_unit_blink_command.cpp
  src/native/action_three_slot_update_command.cpp
  src/native/action_unit_progress_command.cpp
  src/native/action_unit_condition_command.cpp
  src/native/action_unit_map_entry_command.cpp
  src/native/action_unit_identity_placement.cpp
  src/native/game_globals.cpp
  src/native/grid_tables.cpp
  src/native/game_lookup_tables.cpp
  src/native/game_record.cpp
  src/native/game_status.cpp
  src/native/game_time.cpp
  src/native/application_menu_extensions.cpp
  src/native/unit_class_attack_editor.cpp
  src/native/image_memory.cpp
  src/native/import_thunks.cpp
  src/native/campaign_transition_overlay.cpp
  src/native/startup_credits_splash.cpp
  src/native/startup_logo.cpp
  src/native/campaign_transition_flow.cpp
  src/native/campaign_transition_first_page.cpp
  src/native/campaign_transition_second_page.cpp
  src/native/campaign_transition_third_page.cpp
  src/native/campaign_transition_fourth_page.cpp
  src/native/campaign_transition_initialization.cpp
  src/native/campaign_transition_followup_actions.cpp
    src/native/dialog_action_query.cpp
  src/native/campaign_transition_event.cpp
  src/native/campaign_transition_action_restore.cpp
  src/native/special_action_selection.cpp
  src/native/special_terrain_assembly.cpp
  src/native/campaign_transition_state.cpp
  src/native/input_queue.cpp
  src/native/lzss.cpp
  src/native/map_camera.cpp
  src/native/map_region_center.cpp
  src/native/map_resource_loading.cpp
  src/native/map_configuration_command.cpp
  src/native/item_card_overlay.cpp
  src/native/item_card_text_metric.cpp
  src/native/map_phase_transition.cpp
  src/native/map_picture_overlay.cpp
  src/native/map_window_geometry.cpp
  src/native/mci_audio.cpp
  src/native/memory_copy.cpp
  src/native/menu_state.cpp
  src/native/mouse_input.cpp
  src/native/native_object.cpp
  src/native/native_object_lifecycle.cpp
  src/native/native_object_wrappers.cpp
  src/native/object_lifecycle.cpp
  src/native/object_table_lifecycles.cpp
  src/native/palette_blend.cpp
  src/native/palette_loading.cpp
  src/native/palette_transition.cpp
  src/native/pixel_operations.cpp
  src/native/record_validation.cpp
  src/native/render_frame_counter.cpp
  src/native/rich_edit_navigation.cpp
  src/native/runtime_primitives.cpp
  src/native/runtime_stack_probe.cpp
  src/native/runtime_exception_resume.cpp
  src/native/runtime_exception_cleanup.cpp
  src/native/runtime_registered_termination.cpp
  src/native/runtime_call_setting_frame.cpp
  src/native/exception_frame_chain_cleanup.cpp
  src/native/exception_handler_cleanup.cpp
  src/native/exception_catch_copy.cpp
  src/native/exception_catch_dispatch.cpp
  src/native/exception_catch_search.cpp
  src/native/exception_dispatch_entry.cpp
  src/native/exception_translation.cpp
  src/native/exit_dispatch.cpp
  src/native/signal_dispatch.cpp
  src/native/runtime_world_reset.cpp
  src/native/unit_status_transfer.cpp
  src/native/scalar_fields.cpp
  src/native/sequence_runtime.cpp
  src/native/sequence_command_dispatch.cpp
  src/native/sequence_status_handler.cpp
  src/native/sequence_storage.cpp
  src/native/selector_lifecycle.cpp
  src/native/session_dialog_layout.cpp
  src/native/session_dialog_procedure.cpp
  src/native/session_dialog_ui.cpp
  src/native/session_detail_background.cpp
  src/native/session_dialog_surfaces.cpp
  src/native/session_status_panel.cpp
  src/native/session_initialization.cpp
  src/native/status_records.cpp
  src/native/status_render.cpp
  src/native/status_occupancy.cpp
  src/native/status_battle_layout.cpp
  src/native/status_world_transition.cpp
  src/native/status_window_command.cpp
  src/native/status_window_setup.cpp
  src/native/status_list_initialization.cpp
  src/native/unit_property_action.cpp
  src/native/unit_slot_action.cpp
  src/native/startup_heap.cpp
  src/native/text_scanning.cpp
  src/native/thread_lifecycle.cpp
  src/native/tile_lookup.cpp
  src/native/timing_wait.cpp
  src/native/trivial_calls.cpp
  src/native/text_layout_cursor.cpp
  src/native/win32_image_wrappers.cpp
  src/native/wrapper_helpers.cpp
  src/native/window_placement.cpp
  src/native/window_layout.cpp
  src/native/window_hide_sequence.cpp
  src/native/file_open.cpp
  src/native/window_initialization.cpp
  src/native/window_state.cpp
  src/native/window_transition.cpp
  src/native/window_runtime.cpp
  src/native/window_client_rectangle.cpp
  src/native/window_dialog_content.cpp
  src/native/window_message_dispatch.cpp
  src/native/window_palette.cpp
  src/native/window_paint_forwarders.cpp
  src/native/window_control_text.cpp
  src/native/window_static_control.cpp
  src/native/window_button_paint.cpp
  src/native/window_paint_methods.cpp
  src/native/window_item_layout.cpp
  src/native/item_label.cpp
  src/native/window_scroll_layout.cpp
  src/native/window_dialog_resize.cpp
  src/native/window_teardown_chain.cpp
  src/native/window_paint_runtime.cpp
  src/native/window_paint_tile_resource.cpp
  src/native/window_paint_tiled.cpp
  src/native/window_child_handlers.cpp
  src/native/window_object_state.cpp
  src/native/native_window_procedures.cpp
  src/native/window_class_registration.cpp
  src/native/window_startup_forwarders.cpp
  src/native/startup_lifecycle_wrappers.cpp
  src/native/startup_allocation_layout.cpp
  src/native/startup_allocation_registration.cpp
  src/native/startup_object_initialization.cpp
  src/native/scene_record_sort.cpp
  src/native/scene_record_collisions.cpp
  src/native/scene_record_addition.cpp
  src/native/scene_resource_loading.cpp
  src/native/scene_group_record_addition.cpp
  src/native/scene_layer_presentation.cpp
  src/native/scene_render_loop.cpp
  src/native/scene_record_presentation.cpp
  src/native/scene_object_table_lifecycle.cpp
  src/native/scene_lifecycle_reset.cpp
  src/native/scene_thread_start.cpp
  src/native/scene_worker_start.cpp
  src/native/scene_resource_table.cpp
  src/native/scene_layer_load.cpp
  src/native/scene_surface_composition.cpp
  src/native/scene_composition_render.cpp
  src/native/scene_character_overlay.cpp
  src/native/atl_destructor_wrappers.cpp
  src/native/action_window_constructors.cpp
  src/native/composite_constructors.cpp
  src/native/startup_object_destruction.cpp
  src/native/scene_lifecycle_members.cpp
  src/native/window_control_helpers.cpp
  src/native/configuration_window_selection.cpp
  src/native/window_frame.cpp
  src/native/window_scrollbar.cpp
)

target_include_directories(caocao_core PUBLIC include)
target_compile_features(caocao_core PUBLIC cxx_std_20)
if(MSVC)
  # This native frame primitive must be the active FS:[0] registration while
  # it calls CallSettingFrame; a compiler-generated wrapper would add a frame.
  set_source_files_properties(
    src/native/exception_call_frame.cpp
    src/native/exception_unwind_restore.cpp
    src/native/exception_frame_handler.cpp
    src/native/local_unwind.cpp
    PROPERTIES COMPILE_OPTIONS "/EHs-c-")
endif()
if(WIN32)
  # _CallSettingFrame is the CRT primitive used by the original Win32 binary.
  target_link_libraries(
    caocao_core PUBLIC user32 gdi32 comctl32 winmm libvcruntime)
endif()

if(MSVC)
  target_compile_options(caocao_core PRIVATE /W4 /WX /permissive-)
else()
  target_compile_options(caocao_core PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

if(WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 4)
  find_package(Python3 COMPONENTS Interpreter REQUIRED)
  set(RECOVERED_DRAFT
      ${CMAKE_CURRENT_BINARY_DIR}/translation-drafts/Ekd5_recovered.c)
  add_custom_command(
    OUTPUT ${RECOVERED_DRAFT}
    COMMAND ${Python3_EXECUTABLE}
      ${CMAKE_CURRENT_SOURCE_DIR}/tools/generate_recovered_cpp_draft.py
      --language c --output ${RECOVERED_DRAFT}
    DEPENDS
      ${CMAKE_CURRENT_SOURCE_DIR}/tools/generate_recovered_cpp_draft.py
      ${CMAKE_CURRENT_SOURCE_DIR}/reference/ghidra/Ekd5/calls.tsv
      ${CMAKE_CURRENT_SOURCE_DIR}/reference/ghidra/Ekd5/functions.tsv
      ${CMAKE_CURRENT_SOURCE_DIR}/reference/recovered/Ekd5/text.asm
      ${CMAKE_CURRENT_SOURCE_DIR}/src/recovered/native_prelude_c.h
    VERBATIM)
  add_library(caocao_host SHARED
    src/native/desktop_host.c
    ${RECOVERED_DRAFT})
  set(IMPORT_LIBRARY_DIR ${CMAKE_CURRENT_BINARY_DIR}/import-libraries)
  set(KOEICDA_IMPORT_LIBRARY ${IMPORT_LIBRARY_DIR}/koeicda.lib)
  set(AUTODLL_IMPORT_LIBRARY ${IMPORT_LIBRARY_DIR}/autodll.lib)
  add_custom_command(
    OUTPUT ${KOEICDA_IMPORT_LIBRARY}
    COMMAND ${CMAKE_COMMAND} -E make_directory ${IMPORT_LIBRARY_DIR}
    COMMAND ${CMAKE_AR} /nologo /machine:x86
      /def:${CMAKE_CURRENT_SOURCE_DIR}/reference/imports/koeicda.def
      /out:${KOEICDA_IMPORT_LIBRARY}
    DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/reference/imports/koeicda.def
    VERBATIM)
  add_custom_command(
    OUTPUT ${AUTODLL_IMPORT_LIBRARY}
    COMMAND ${CMAKE_COMMAND} -E make_directory ${IMPORT_LIBRARY_DIR}
    COMMAND ${CMAKE_AR} /nologo /machine:x86
      /def:${CMAKE_CURRENT_SOURCE_DIR}/reference/imports/autodll.def
      /out:${AUTODLL_IMPORT_LIBRARY}
    DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/reference/imports/autodll.def
    VERBATIM)
  add_custom_target(caocao_import_libraries
    DEPENDS ${KOEICDA_IMPORT_LIBRARY} ${AUTODLL_IMPORT_LIBRARY})
  add_dependencies(caocao_host caocao_import_libraries)
  target_compile_definitions(caocao_host PRIVATE CAOCAO_RECOVERED_HOST)
  set_source_files_properties(${RECOVERED_DRAFT} PROPERTIES LANGUAGE C)
  target_include_directories(caocao_host PRIVATE src/recovered)
  target_link_options(caocao_host PRIVATE
    /BASE:0x10000000
    /DYNAMICBASE:NO
    /MAP
    /DELAYLOAD:koeicda.dll
    /DELAYLOAD:AutoDLL.dll
    /EXPORT:crt_program_entry
    /EXPORT:run_game_application
    /EXPORT:create_game_main_window
    /EXPORT:game_main_window_procedure)
  target_link_libraries(caocao_host PRIVATE
    comctl32 gdi32 shell32 user32 winmm delayimp
    ${KOEICDA_IMPORT_LIBRARY} ${AUTODLL_IMPORT_LIBRARY})

  add_executable(caocao_remake src/native/bootstrap.c)
  target_link_options(caocao_remake PRIVATE
    /BASE:0x00400000
    /DYNAMICBASE:NO
    /MAP)
  target_link_libraries(caocao_remake PRIVATE caocao_host)

  add_library(caocao_readable_host SHARED
    src/native/desktop_host.c
    src/readable_desktop.cpp)
  target_compile_definitions(caocao_readable_host PRIVATE CAOCAO_READABLE_HOST)
  target_link_options(caocao_readable_host PRIVATE
    /BASE:0x10000000
    /DYNAMICBASE:NO
    /FIXED
    /MAP
    /EXPORT:CaocaoHostMain
    /EXPORT:crt_program_entry)
  target_link_libraries(caocao_readable_host PRIVATE
    caocao_core comctl32 gdi32 shell32 user32 winmm)

  add_executable(caocao_readable_remake src/native/bootstrap.c)
  target_link_options(caocao_readable_remake PRIVATE
    /BASE:0x00400000
    /DYNAMICBASE:NO
    /ENTRY:mainCRTStartup
    /SUBSYSTEM:WINDOWS
    /MAP)
  target_link_libraries(caocao_readable_remake PRIVATE caocao_readable_host)
  add_custom_command(TARGET caocao_readable_remake POST_BUILD
    COMMAND powershell.exe -NoProfile -ExecutionPolicy Bypass
      -File ${CMAKE_CURRENT_SOURCE_DIR}/tools/patch-pe-windows-versions.ps1
      -Executable $<TARGET_FILE:caocao_readable_remake>
      -Major 4 -Minor 0
    VERBATIM)
endif()

include(CTest)
if(BUILD_TESTING)
  if(WIN32)
    add_test(NAME runtime_trace_evidence
      COMMAND powershell.exe -NoProfile -ExecutionPolicy Bypass
        -File ${CMAKE_CURRENT_SOURCE_DIR}/tools/test-runtime-trace-evidence.ps1)
    set_tests_properties(runtime_trace_evidence PROPERTIES LABELS core-fast)
    add_test(NAME runtime_acceptance_directory_cache
      COMMAND powershell.exe -NoProfile -ExecutionPolicy Bypass
        -File ${CMAKE_CURRENT_SOURCE_DIR}/tests/runtime_acceptance_directory_cache_test.ps1)
    set_tests_properties(runtime_acceptance_directory_cache
      PROPERTIES LABELS core-fast)
  endif()

  find_package(Python3 COMPONENTS Interpreter QUIET)
  if(Python3_Interpreter_FOUND)
    add_test(NAME reference_corpus
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tools/verify_reference_corpus.py --check)
    add_test(NAME dll_function_ranges
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tools/verify_dll_function_ranges.py --check)
    add_test(NAME recovered_code_targets
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tools/audit_recovered_code_targets.py
        --require-classified)
    add_test(NAME native_address_references
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tools/audit_native_address_references.py
        --require-no-untranslated
        --require-no-function-entry-address-calls)
    add_test(NAME dll_reference_corpus
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tools/verify_dll_reference_corpus.py --check)
    add_test(NAME inferred_return_signatures
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tools/infer_void_return_overrides.py --check)
    add_test(NAME mechanical_draft
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/mechanical_draft_test.py)
    add_test(NAME native_pe
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/native_pe_test.py)
    add_test(NAME native_imports
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/native_imports_test.py)
    add_test(NAME affected_verifier
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/affected_verifier_test.py)
    add_test(NAME small_forwarder_native_cache
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/small_forwarder_native_cache_test.py)
    add_test(NAME native_snapshot_cache
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/native_snapshot_cache_test.py)
    add_test(NAME readable_identifiers
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tools/check_readable_identifiers.py)
    add_test(NAME readable_documentation
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tools/check_readable_documentation.py)
    add_test(NAME readable_function_ledger
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tools/generate_readable_function_ledger.py
        --check)
    add_test(NAME translation_inventory
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tools/report_translation_progress.py
        --check)
    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/build/native-image/Ekd5.image.bin)
      add_test(NAME readable_vtable_coverage
        COMMAND ${Python3_EXECUTABLE}
          ${CMAKE_CURRENT_SOURCE_DIR}/tools/audit_readable_vtable_coverage.py
          --require-complete)
    else()
      message(STATUS
        "Skipping readable_vtable_coverage: native image is not extracted")
    endif()
    add_test(NAME exception_unwind_actions
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tools/generate_exception_unwind_actions.py
        --check)
    add_test(NAME exception_unwind_vectors
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tools/generate_exception_unwind_vectors.py
        --check)
    add_test(NAME exception_unwind_evidence
      COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tools/record_exception_unwind_actions.py
        --check)
  endif()

  add_executable(window_placement_test tests/window_placement_test.cpp)
  target_link_libraries(window_placement_test PRIVATE caocao_core)
  add_test(NAME window_placement COMMAND window_placement_test)

  add_executable(window_placement_probe
    tests/support/window_placement_probe.cpp)
  target_link_libraries(window_placement_probe PRIVATE caocao_core)

  add_executable(window_geometry_test tests/window_geometry_test.cpp)
  target_link_libraries(window_geometry_test PRIVATE caocao_core)
  target_compile_definitions(window_geometry_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_geometry COMMAND window_geometry_test)

  add_executable(window_geometry_probe
    tests/support/window_geometry_probe.cpp)
  target_link_libraries(window_geometry_probe PRIVATE caocao_core)

  add_executable(window_state_test tests/window_state_test.cpp)
  target_link_libraries(window_state_test PRIVATE caocao_core)
  target_compile_definitions(window_state_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_state COMMAND window_state_test)

  add_executable(window_state_probe tests/support/window_state_probe.cpp)
  target_link_libraries(window_state_probe PRIVATE caocao_core)

  add_executable(rich_edit_navigation_test
    tests/rich_edit_navigation_test.cpp)
  target_link_libraries(rich_edit_navigation_test PRIVATE caocao_core)
  target_compile_definitions(rich_edit_navigation_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME rich_edit_navigation COMMAND rich_edit_navigation_test)

  add_executable(rich_edit_navigation_probe
    tests/support/rich_edit_navigation_probe.cpp)
  target_link_libraries(rich_edit_navigation_probe PRIVATE caocao_core)

  add_executable(window_control_helpers_test
    tests/window_control_helpers_test.cpp)
  target_link_libraries(window_control_helpers_test PRIVATE caocao_core)
  add_test(NAME window_control_helpers COMMAND window_control_helpers_test)

  add_executable(window_control_helpers_probe
    tests/support/window_control_helpers_probe.cpp)
  target_link_libraries(window_control_helpers_probe PRIVATE caocao_core)

  add_executable(configuration_window_selection_test
    tests/configuration_window_selection_test.cpp)
  target_link_libraries(configuration_window_selection_test PRIVATE caocao_core)
  target_compile_definitions(configuration_window_selection_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME configuration_window_selection
    COMMAND configuration_window_selection_test)

  add_executable(configuration_window_selection_probe
    tests/support/configuration_window_selection_probe.cpp)
  target_link_libraries(configuration_window_selection_probe PRIVATE caocao_core)

  add_executable(cursor_position_test tests/cursor_position_test.cpp)
  target_link_libraries(cursor_position_test PRIVATE caocao_core)
  target_compile_definitions(cursor_position_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME cursor_position COMMAND cursor_position_test)

  add_executable(cursor_position_probe
    tests/support/cursor_position_probe.cpp)
  target_link_libraries(cursor_position_probe PRIVATE caocao_core)

  add_executable(window_hit_test tests/window_hit_test.cpp)
  target_link_libraries(window_hit_test PRIVATE caocao_core)
  target_compile_definitions(window_hit_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_hit COMMAND window_hit_test)

  add_executable(window_hit_probe tests/support/window_hit_probe.cpp)
  target_link_libraries(window_hit_probe PRIVATE caocao_core)

  add_executable(window_client_rectangle_test
    tests/window_client_rectangle_test.cpp)
  target_link_libraries(window_client_rectangle_test PRIVATE caocao_core)
  target_compile_definitions(window_client_rectangle_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_client_rectangle
    COMMAND window_client_rectangle_test)

  add_executable(window_client_rectangle_probe
    tests/support/window_client_rectangle_probe.cpp)
  target_link_libraries(window_client_rectangle_probe PRIVATE caocao_core)

  add_executable(window_tracker_test tests/window_tracker_test.cpp)
  target_link_libraries(window_tracker_test PRIVATE caocao_core)
  target_compile_definitions(window_tracker_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_tracker COMMAND window_tracker_test)

  add_executable(window_tracker_probe tests/support/window_tracker_probe.cpp)
  target_link_libraries(window_tracker_probe PRIVATE caocao_core)

  add_executable(mouse_input_probe tests/support/mouse_input_probe.cpp)
  target_link_libraries(mouse_input_probe PRIVATE caocao_core)

  add_executable(character_glyph_test tests/character_glyph_test.cpp)
  target_link_libraries(character_glyph_test PRIVATE caocao_core)
  target_compile_definitions(character_glyph_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME character_glyph COMMAND character_glyph_test)

  add_executable(native_text_draw_test tests/native_text_draw_test.cpp)
  target_link_libraries(native_text_draw_test PRIVATE caocao_core)
  add_test(NAME native_text_draw COMMAND native_text_draw_test)

  add_executable(native_text_draw_probe
    tests/support/native_text_draw_probe.cpp)
  target_link_libraries(native_text_draw_probe PRIVATE caocao_core)

  add_executable(action_text_render_test tests/action_text_render_test.cpp)
  target_link_libraries(action_text_render_test PRIVATE caocao_core)
  add_test(NAME action_text_render COMMAND action_text_render_test)

  add_executable(action_row_render_test tests/action_row_render_test.cpp)
  target_link_libraries(action_row_render_test PRIVATE caocao_core)
  add_test(NAME action_row_render COMMAND action_row_render_test)

  add_executable(action_class_row_render_probe
    tests/support/action_class_row_render_probe.cpp)
  target_link_libraries(action_class_row_render_probe PRIVATE caocao_core)
  target_include_directories(action_class_row_render_probe
    PRIVATE tests/support)

  add_executable(action_class_row_render_test
    tests/action_class_row_render_test.cpp)
  target_link_libraries(action_class_row_render_test PRIVATE caocao_core)
  target_include_directories(action_class_row_render_test
    PRIVATE tests/support)
  target_compile_definitions(action_class_row_render_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_class_row_render
    COMMAND action_class_row_render_test)

  add_executable(action_row_paint_test tests/action_row_paint_test.cpp)
  target_link_libraries(action_row_paint_test PRIVATE caocao_core)
  add_test(NAME action_row_paint COMMAND action_row_paint_test)

  add_executable(action_row_paint_probe
    tests/support/action_row_paint_probe.cpp)
  target_link_libraries(action_row_paint_probe PRIVATE caocao_core)

  add_executable(action_panel_message_test
    tests/action_panel_message_test.cpp)
  target_link_libraries(action_panel_message_test PRIVATE caocao_core)
  add_test(NAME action_panel_message COMMAND action_panel_message_test)

  add_executable(native_action_text_render_probe
    tests/support/native_action_text_render_probe.cpp)
  target_link_libraries(native_action_text_render_probe PRIVATE caocao_core)

  add_executable(native_action_row_render_probe
    tests/support/native_action_row_render_probe.cpp)
  target_link_libraries(native_action_row_render_probe PRIVATE caocao_core)

  add_executable(native_action_panel_message_probe
    tests/support/native_action_panel_message_probe.cpp)
  target_link_libraries(native_action_panel_message_probe PRIVATE caocao_core)

  add_executable(native_action_panel_runtime_probe
    tests/support/native_action_panel_runtime_probe.cpp)
  target_link_libraries(native_action_panel_runtime_probe PRIVATE caocao_core)

  add_executable(character_glyph_probe
    tests/support/character_glyph_probe.cpp)
  target_link_libraries(character_glyph_probe PRIVATE caocao_core)

  add_executable(draw_character_glyph_test
    tests/draw_character_glyph_test.cpp)
  target_link_libraries(draw_character_glyph_test PRIVATE caocao_core)
  target_include_directories(draw_character_glyph_test PRIVATE tests)
  target_compile_definitions(draw_character_glyph_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME draw_character_glyph
    COMMAND draw_character_glyph_test)

  add_executable(draw_character_glyph_probe
    tests/support/draw_character_glyph_probe.cpp)
  target_link_libraries(draw_character_glyph_probe PRIVATE caocao_core)
  target_include_directories(draw_character_glyph_probe PRIVATE tests)

  add_executable(glyph_bitmap_test tests/glyph_bitmap_test.cpp)
  target_link_libraries(glyph_bitmap_test PRIVATE caocao_core)
  target_compile_definitions(glyph_bitmap_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME glyph_bitmap COMMAND glyph_bitmap_test)

  add_executable(glyph_bitmap_probe tests/support/glyph_bitmap_probe.cpp)
  target_link_libraries(glyph_bitmap_probe PRIVATE caocao_core)

  add_executable(single_glyph_bitmap_test
    tests/single_glyph_bitmap_test.cpp)
  target_link_libraries(single_glyph_bitmap_test PRIVATE caocao_core)
  target_compile_definitions(single_glyph_bitmap_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME single_glyph_bitmap COMMAND single_glyph_bitmap_test)

  add_executable(single_glyph_bitmap_probe
    tests/support/single_glyph_bitmap_probe.cpp)
  target_link_libraries(single_glyph_bitmap_probe PRIVATE caocao_core)

  add_executable(memory_bitmap_helpers_test
    tests/memory_bitmap_helpers_test.cpp)
  target_link_libraries(memory_bitmap_helpers_test PRIVATE caocao_core)
  target_compile_definitions(memory_bitmap_helpers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME memory_bitmap_helpers COMMAND memory_bitmap_helpers_test)

  add_executable(memory_bitmap_helpers_probe
    tests/support/memory_bitmap_helpers_probe.cpp)
  target_link_libraries(memory_bitmap_helpers_probe PRIVATE caocao_core)

  add_executable(surface_creation_probe
    tests/support/surface_creation_probe.cpp)
  target_link_libraries(surface_creation_probe PRIVATE caocao_core)

  add_executable(surface_creation_test tests/surface_creation_test.cpp)
  target_link_libraries(surface_creation_test PRIVATE caocao_core)
  target_compile_definitions(surface_creation_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME surface_creation COMMAND surface_creation_test)

  add_executable(renderer_setup_probe
    tests/support/renderer_setup_probe.cpp)
  target_link_libraries(renderer_setup_probe PRIVATE caocao_core)

  add_executable(renderer_setup_test tests/renderer_setup_test.cpp)
  target_link_libraries(renderer_setup_test PRIVATE caocao_core)
  target_compile_definitions(renderer_setup_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME renderer_setup COMMAND renderer_setup_test)

  add_executable(renderer_registration_probe
    tests/support/renderer_registration_probe.cpp)
  target_link_libraries(renderer_registration_probe PRIVATE caocao_core)

  add_executable(renderer_registration_test
    tests/renderer_registration_test.cpp)
  target_link_libraries(renderer_registration_test PRIVATE caocao_core)
  target_compile_definitions(renderer_registration_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME renderer_registration COMMAND renderer_registration_test)

  add_executable(text_layout_cursor_test tests/text_layout_cursor_test.cpp)
  target_link_libraries(text_layout_cursor_test PRIVATE caocao_core)
  add_test(NAME text_layout_cursor COMMAND text_layout_cursor_test)

  add_executable(text_layout_cursor_probe
    tests/support/text_layout_cursor_probe.cpp)
  target_link_libraries(text_layout_cursor_probe PRIVATE caocao_core)

  add_executable(text_character_parser_test
    tests/text_character_parser_test.cpp)
  target_link_libraries(text_character_parser_test PRIVATE caocao_core)
  target_compile_definitions(text_character_parser_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME text_character_parser
           COMMAND text_character_parser_test)

  add_executable(text_character_parser_probe
    tests/support/text_character_parser_probe.cpp)
  target_link_libraries(text_character_parser_probe PRIVATE caocao_core)

  add_executable(text_glyph_render_test
    tests/text_glyph_render_test.cpp)
  target_link_libraries(text_glyph_render_test PRIVATE caocao_core)
  target_compile_definitions(text_glyph_render_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME text_glyph_render
           COMMAND text_glyph_render_test)

  add_executable(text_glyph_render_probe
    tests/support/text_glyph_render_probe.cpp)
  target_link_libraries(text_glyph_render_probe PRIVATE caocao_core)

  add_executable(game_record_test tests/game_record_test.cpp)
  target_link_libraries(game_record_test PRIVATE caocao_core)
  add_test(NAME game_record COMMAND game_record_test)

  add_executable(game_record_probe tests/support/game_record_probe.cpp)
  target_link_libraries(game_record_probe PRIVATE caocao_core)

  add_executable(thread_lifecycle_test tests/thread_lifecycle_test.cpp)
  target_link_libraries(thread_lifecycle_test PRIVATE caocao_core)
  add_test(NAME thread_lifecycle COMMAND thread_lifecycle_test)

  add_executable(thread_lifecycle_probe
    tests/support/thread_lifecycle_probe.cpp)
  target_link_libraries(thread_lifecycle_probe PRIVATE caocao_core)

  add_executable(renderer_surface_test tests/renderer_surface_test.cpp)
  target_link_libraries(renderer_surface_test PRIVATE caocao_core)
  add_test(NAME renderer_surface COMMAND renderer_surface_test)

  add_executable(renderer_surface_probe
    tests/support/renderer_surface_probe.cpp)
  target_link_libraries(renderer_surface_probe PRIVATE caocao_core)

  add_executable(palette_rebuild_test tests/palette_rebuild_test.cpp)
  target_link_libraries(palette_rebuild_test PRIVATE caocao_core)
  target_compile_definitions(palette_rebuild_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME palette_rebuild COMMAND palette_rebuild_test)

  add_executable(palette_rebuild_probe
    tests/support/palette_rebuild_probe.cpp)
  target_link_libraries(palette_rebuild_probe PRIVATE caocao_core)

  add_executable(surface_initialization_test
    tests/surface_initialization_test.cpp)
  target_link_libraries(surface_initialization_test PRIVATE caocao_core)
  target_compile_definitions(surface_initialization_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME surface_initialization COMMAND surface_initialization_test)

  add_executable(surface_initialization_probe
    tests/support/surface_initialization_probe.cpp)
  target_link_libraries(surface_initialization_probe PRIVATE caocao_core)

  add_executable(surface_cleanup_test tests/surface_cleanup_test.cpp)
  target_link_libraries(surface_cleanup_test PRIVATE caocao_core)
  target_compile_definitions(surface_cleanup_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME surface_cleanup COMMAND surface_cleanup_test)

  add_executable(surface_cleanup_probe
    tests/support/surface_cleanup_probe.cpp)
  target_link_libraries(surface_cleanup_probe PRIVATE caocao_core)

  add_executable(surface_pixel_test tests/surface_pixel_test.cpp)
  target_link_libraries(surface_pixel_test PRIVATE caocao_core)
  target_compile_definitions(surface_pixel_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME surface_pixel COMMAND surface_pixel_test)

  add_executable(surface_pixel_probe
    tests/support/surface_pixel_probe.cpp)
  target_link_libraries(surface_pixel_probe PRIVATE caocao_core)

  add_executable(surface_horizontal_line_test
    tests/surface_horizontal_line_test.cpp)
  target_link_libraries(surface_horizontal_line_test PRIVATE caocao_core)
  target_compile_definitions(surface_horizontal_line_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME surface_horizontal_line COMMAND surface_horizontal_line_test)

  add_executable(surface_horizontal_line_probe
    tests/support/surface_horizontal_line_probe.cpp)
  target_link_libraries(surface_horizontal_line_probe PRIVATE caocao_core)

  add_executable(surface_vertical_line_test
    tests/surface_vertical_line_test.cpp)
  target_link_libraries(surface_vertical_line_test PRIVATE caocao_core)
  target_compile_definitions(surface_vertical_line_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME surface_vertical_line COMMAND surface_vertical_line_test)

  add_executable(surface_vertical_line_probe
    tests/support/surface_vertical_line_probe.cpp)
  target_link_libraries(surface_vertical_line_probe PRIVATE caocao_core)

  add_executable(surface_rectangle_intersection_test
    tests/surface_rectangle_intersection_test.cpp)
  target_link_libraries(surface_rectangle_intersection_test PRIVATE caocao_core)
  target_compile_definitions(surface_rectangle_intersection_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME surface_rectangle_intersection
    COMMAND surface_rectangle_intersection_test)

  add_executable(surface_rectangle_intersection_probe
    tests/support/surface_rectangle_intersection_probe.cpp)
  target_link_libraries(surface_rectangle_intersection_probe PRIVATE caocao_core)

  add_executable(surface_pattern_pixel_test
    tests/surface_pattern_pixel_test.cpp)
  target_link_libraries(surface_pattern_pixel_test PRIVATE caocao_core)
  target_compile_definitions(surface_pattern_pixel_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME surface_pattern_pixel COMMAND surface_pattern_pixel_test)

  add_executable(surface_pattern_pixel_probe
    tests/support/surface_pattern_pixel_probe.cpp)
  target_link_libraries(surface_pattern_pixel_probe PRIVATE caocao_core)

  add_executable(surface_line_test tests/surface_line_test.cpp)
  target_link_libraries(surface_line_test PRIVATE caocao_core)
  target_compile_definitions(surface_line_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME surface_line COMMAND surface_line_test)

  add_executable(surface_line_probe tests/support/surface_line_probe.cpp)
  target_link_libraries(surface_line_probe PRIVATE caocao_core)

  add_executable(surface_clipped_line_test tests/surface_clipped_line_test.cpp)
  target_link_libraries(surface_clipped_line_test PRIVATE caocao_core)
  target_compile_definitions(surface_clipped_line_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME surface_clipped_line COMMAND surface_clipped_line_test)

  add_executable(surface_clipped_line_probe
    tests/support/surface_clipped_line_probe.cpp)
  target_link_libraries(surface_clipped_line_probe PRIVATE caocao_core)

  add_executable(surface_pattern_fill_test tests/surface_pattern_fill_test.cpp)
  target_link_libraries(surface_pattern_fill_test PRIVATE caocao_core)
  target_compile_definitions(surface_pattern_fill_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME surface_pattern_fill COMMAND surface_pattern_fill_test)

  add_executable(surface_pattern_fill_probe
    tests/support/surface_pattern_fill_probe.cpp)
  target_link_libraries(surface_pattern_fill_probe PRIVATE caocao_core)

  add_executable(surface_outline_test tests/surface_outline_test.cpp)
  target_link_libraries(surface_outline_test PRIVATE caocao_core)
  target_compile_definitions(surface_outline_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME surface_outline COMMAND surface_outline_test)

  add_executable(surface_outline_probe tests/support/surface_outline_probe.cpp)
  target_link_libraries(surface_outline_probe PRIVATE caocao_core)

  add_executable(surface_rectangle_test tests/surface_rectangle_test.cpp)
  target_link_libraries(surface_rectangle_test PRIVATE caocao_core)
  target_compile_definitions(surface_rectangle_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME surface_rectangle COMMAND surface_rectangle_test)

  add_executable(surface_rectangle_probe
    tests/support/surface_rectangle_probe.cpp)
  target_link_libraries(surface_rectangle_probe PRIVATE caocao_core)

  add_executable(surface_bitmap_test tests/surface_bitmap_test.cpp)
  target_link_libraries(surface_bitmap_test PRIVATE caocao_core)
  target_compile_definitions(surface_bitmap_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME surface_bitmap COMMAND surface_bitmap_test)

  add_executable(surface_bitmap_probe tests/support/surface_bitmap_probe.cpp)
  target_link_libraries(surface_bitmap_probe PRIVATE caocao_core)

  add_executable(surface_masked_bitmap_test
    tests/surface_masked_bitmap_test.cpp)
  target_link_libraries(surface_masked_bitmap_test PRIVATE caocao_core)
  target_compile_definitions(surface_masked_bitmap_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME surface_masked_bitmap COMMAND surface_masked_bitmap_test)

  add_executable(surface_masked_bitmap_probe
    tests/support/surface_masked_bitmap_probe.cpp)
  target_link_libraries(surface_masked_bitmap_probe PRIVATE caocao_core)

  add_executable(renderer_palette_frame_test
    tests/renderer_palette_frame_test.cpp)
  target_link_libraries(renderer_palette_frame_test PRIVATE caocao_core)
  target_compile_definitions(renderer_palette_frame_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME renderer_palette_frame COMMAND renderer_palette_frame_test)

  add_executable(renderer_palette_frame_probe
    tests/support/renderer_palette_frame_probe.cpp)
  target_link_libraries(renderer_palette_frame_probe PRIVATE caocao_core)

  add_executable(animated_palette_test tests/animated_palette_test.cpp)
  target_link_libraries(animated_palette_test PRIVATE caocao_core)
  target_compile_definitions(animated_palette_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME animated_palette COMMAND animated_palette_test)

  add_executable(animated_palette_probe
    tests/support/animated_palette_probe.cpp)
  target_link_libraries(animated_palette_probe PRIVATE caocao_core)

  add_executable(window_proc_test tests/window_proc_test.cpp)
  target_link_libraries(window_proc_test PRIVATE caocao_core)
  target_compile_definitions(window_proc_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_proc COMMAND window_proc_test)

  add_executable(window_proc_probe tests/support/window_proc_probe.cpp)
  target_link_libraries(window_proc_probe PRIVATE caocao_core)

  add_executable(window_layout_test tests/window_layout_test.cpp)
  target_link_libraries(window_layout_test PRIVATE caocao_core)
  target_compile_definitions(window_layout_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_layout COMMAND window_layout_test)

  add_executable(window_layout_probe tests/support/window_layout_probe.cpp)
  target_link_libraries(window_layout_probe PRIVATE caocao_core)

  add_executable(mci_audio_test tests/mci_audio_test.cpp)
  target_link_libraries(mci_audio_test PRIVATE caocao_core)
  target_compile_definitions(mci_audio_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME mci_audio COMMAND mci_audio_test)

  add_executable(mci_audio_probe tests/support/mci_audio_probe.cpp)
  target_link_libraries(mci_audio_probe PRIVATE caocao_core)

  add_executable(lzss_test tests/lzss_test.cpp)
  target_link_libraries(lzss_test PRIVATE caocao_core)
  target_compile_definitions(lzss_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME lzss COMMAND lzss_test)

  add_executable(lzss_probe tests/support/lzss_probe.cpp)
  target_link_libraries(lzss_probe PRIVATE caocao_core)

  add_executable(record_validation_probe
    tests/support/record_validation_probe.cpp)
  target_link_libraries(record_validation_probe PRIVATE caocao_core)

  add_executable(record_validation_test tests/record_validation_test.cpp)
  target_link_libraries(record_validation_test PRIVATE caocao_core)
  add_test(NAME record_validation COMMAND record_validation_test)

  add_executable(action_validation_probe
    tests/support/action_validation_probe.cpp)
  target_link_libraries(action_validation_probe PRIVATE caocao_core)

  add_executable(action_validation_test tests/action_validation_test.cpp)
  target_link_libraries(action_validation_test PRIVATE caocao_core)
  target_compile_definitions(action_validation_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_validation COMMAND action_validation_test)

  add_executable(action_eligibility_probe
    tests/support/action_eligibility_probe.cpp)
  target_link_libraries(action_eligibility_probe PRIVATE caocao_core)

  add_executable(action_eligibility_test tests/action_eligibility_test.cpp)
  target_link_libraries(action_eligibility_test PRIVATE caocao_core)
  target_compile_definitions(action_eligibility_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_eligibility COMMAND action_eligibility_test)

  add_executable(action_selection_probe
    tests/support/action_selection_probe.cpp)
  target_link_libraries(action_selection_probe PRIVATE caocao_core)

  add_executable(action_selection_test tests/action_selection_test.cpp)
  target_link_libraries(action_selection_test PRIVATE caocao_core)
  target_compile_definitions(action_selection_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_selection COMMAND action_selection_test)

  add_executable(action_affordability_probe
    tests/support/action_affordability_probe.cpp)
  target_link_libraries(action_affordability_probe PRIVATE caocao_core)

  add_executable(action_affordability_test tests/action_affordability_test.cpp)
  target_link_libraries(action_affordability_test PRIVATE caocao_core)
  target_compile_definitions(action_affordability_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_affordability COMMAND action_affordability_test)

  add_executable(action_candidates_probe
    tests/support/action_candidates_probe.cpp)
  target_link_libraries(action_candidates_probe PRIVATE caocao_core)

  add_executable(action_candidates_test tests/action_candidates_test.cpp)
  target_link_libraries(action_candidates_test PRIVATE caocao_core)
  target_compile_definitions(action_candidates_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_candidates COMMAND action_candidates_test)

  add_executable(action_candidate_dispatch_probe
    tests/support/action_candidate_dispatch_probe.cpp)
  target_link_libraries(action_candidate_dispatch_probe PRIVATE caocao_core)

  add_executable(action_candidate_dispatch_test
    tests/action_candidate_dispatch_test.cpp)
  target_link_libraries(action_candidate_dispatch_test PRIVATE caocao_core)
  target_compile_definitions(action_candidate_dispatch_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_candidate_dispatch
    COMMAND action_candidate_dispatch_test)

  add_executable(action_candidate_aggregate_probe
    tests/support/action_candidate_aggregate_probe.cpp)
  target_link_libraries(action_candidate_aggregate_probe PRIVATE caocao_core)

  add_executable(action_candidate_aggregate_test
    tests/action_candidate_aggregate_test.cpp)
  target_link_libraries(action_candidate_aggregate_test PRIVATE caocao_core)
  target_compile_definitions(action_candidate_aggregate_test PRIVATE
    CAOCAO_SOURCE_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}\")
  add_test(NAME action_candidate_aggregate
    COMMAND action_candidate_aggregate_test)

  add_executable(action_range_recovered_test
    tests/action_range_recovered_test.cpp)
  target_link_libraries(action_range_recovered_test PRIVATE caocao_core)
  add_test(NAME action_range_recovered
    COMMAND action_range_recovered_test)

  add_executable(action_range_propagation_probe
    tests/support/action_range_propagation_probe.cpp)
  target_link_libraries(action_range_propagation_probe PRIVATE caocao_core)

  add_executable(action_range_extension_probe
    tests/support/action_range_extension_probe.cpp)
  target_link_libraries(action_range_extension_probe PRIVATE caocao_core)
  target_include_directories(action_range_extension_probe PRIVATE
    tests/support)

  add_executable(action_range_bonus_probe
    tests/support/action_range_bonus_probe.cpp)
  target_link_libraries(action_range_bonus_probe PRIVATE caocao_core)
  target_include_directories(action_range_bonus_probe PRIVATE
    tests/support)

  add_executable(action_range_candidate_score_probe
    tests/support/action_range_candidate_score_probe.cpp)
  target_link_libraries(action_range_candidate_score_probe PRIVATE caocao_core)
  target_include_directories(action_range_candidate_score_probe PRIVATE
    tests/support)

  add_executable(session_detail_invalidation_probe
    tests/support/session_detail_invalidation_probe.cpp)
  target_link_libraries(session_detail_invalidation_probe PRIVATE caocao_core)
  target_include_directories(session_detail_invalidation_probe PRIVATE
    tests/support)

  add_executable(action_tile_bonus_probe
    tests/support/action_tile_bonus_probe.cpp)
  target_link_libraries(action_tile_bonus_probe PRIVATE caocao_core)

  add_executable(action_tile_bonus_test
    tests/action_tile_bonus_test.cpp)
  target_link_libraries(action_tile_bonus_test PRIVATE caocao_core)
  target_compile_definitions(action_tile_bonus_test PRIVATE
    CAOCAO_SOURCE_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}\")
  add_test(NAME action_tile_bonus
    COMMAND action_tile_bonus_test)

  add_executable(action_record_variant_probe
    tests/support/action_record_variant_probe.cpp)
  target_link_libraries(action_record_variant_probe PRIVATE caocao_core)

  add_executable(action_record_variant_test
    tests/action_record_variant_test.cpp)
  target_link_libraries(action_record_variant_test PRIVATE caocao_core)
  target_compile_definitions(action_record_variant_test PRIVATE
    CAOCAO_SOURCE_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}\")
  add_test(NAME action_record_variant
    COMMAND action_record_variant_test)

  add_executable(action_tile_walk_test
    tests/action_tile_walk_test.cpp)
  target_link_libraries(action_tile_walk_test PRIVATE caocao_core)
  add_test(NAME action_tile_walk
    COMMAND action_tile_walk_test)

  add_executable(action_range_expansion_test
    tests/action_range_expansion_test.cpp)
  target_link_libraries(action_range_expansion_test PRIVATE caocao_core)
  add_test(NAME action_range_expansion
    COMMAND action_range_expansion_test)

  add_executable(action_neighbor_relation_test
    tests/action_neighbor_relation_test.cpp)
  target_link_libraries(action_neighbor_relation_test PRIVATE caocao_core)
  add_test(NAME action_neighbor_relation
    COMMAND action_neighbor_relation_test)

  add_executable(action_path_search_test
    tests/action_path_search_test.cpp)
  target_link_libraries(action_path_search_test PRIVATE caocao_core)
  add_test(NAME action_path_search
    COMMAND action_path_search_test)

  add_executable(action_route_restore_test
    tests/action_route_restore_test.cpp)
  target_link_libraries(action_route_restore_test PRIVATE caocao_core)
  add_test(NAME action_route_restore
    COMMAND action_route_restore_test)

  add_executable(action_route_restore_probe
    tests/support/action_route_restore_probe.cpp)
  target_link_libraries(action_route_restore_probe PRIVATE caocao_core)
  target_include_directories(action_route_restore_probe
    PRIVATE tests/support)

  add_executable(action_move_commit_test
    tests/action_move_commit_test.cpp)
  target_link_libraries(action_move_commit_test PRIVATE caocao_core)
  add_test(NAME action_move_commit
    COMMAND action_move_commit_test)

  add_executable(action_move_commit_probe
    tests/support/action_move_commit_probe.cpp)
  target_link_libraries(action_move_commit_probe PRIVATE caocao_core)
  target_include_directories(action_move_commit_probe
    PRIVATE tests/support)

  add_executable(action_unit_tile_advance_test
    tests/action_unit_tile_advance_test.cpp)
  target_link_libraries(action_unit_tile_advance_test PRIVATE caocao_core)
  target_include_directories(action_unit_tile_advance_test
    PRIVATE tests/support)
  add_test(NAME action_unit_tile_advance
    COMMAND action_unit_tile_advance_test)

  add_executable(action_unit_tile_advance_probe
    tests/support/action_unit_tile_advance_probe.cpp)
  target_link_libraries(action_unit_tile_advance_probe PRIVATE caocao_core)
  target_include_directories(action_unit_tile_advance_probe
    PRIVATE tests/support)

  add_executable(action_scope_rebuild_test
    tests/action_scope_rebuild_test.cpp)
  target_link_libraries(action_scope_rebuild_test PRIVATE caocao_core)
  add_test(NAME action_scope_rebuild
    COMMAND action_scope_rebuild_test)

  add_executable(action_scope_rebuild_probe
    tests/support/action_scope_rebuild_probe.cpp)
  target_link_libraries(action_scope_rebuild_probe PRIVATE caocao_core)
  target_include_directories(action_scope_rebuild_probe
    PRIVATE tests/support)

  add_executable(action_dispatch_initialization_test
    tests/action_dispatch_initialization_test.cpp)
  target_link_libraries(action_dispatch_initialization_test PRIVATE caocao_core)
  target_include_directories(action_dispatch_initialization_test PRIVATE tests)
  add_test(NAME action_dispatch_initialization
    COMMAND action_dispatch_initialization_test)

  add_executable(action_dispatch_initialization_probe
    tests/support/action_dispatch_initialization_probe.cpp)
  target_link_libraries(action_dispatch_initialization_probe PRIVATE caocao_core)
  target_include_directories(action_dispatch_initialization_probe
    PRIVATE tests/support)

  add_executable(action_attack_effect_presentation_test
    tests/action_attack_effect_presentation_test.cpp)
  target_link_libraries(action_attack_effect_presentation_test
    PRIVATE caocao_core)
  target_include_directories(action_attack_effect_presentation_test
    PRIVATE tests/support)
  target_compile_definitions(action_attack_effect_presentation_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_attack_effect_presentation
    COMMAND action_attack_effect_presentation_test)

  add_executable(action_attack_effect_presentation_probe
    tests/support/action_attack_effect_presentation_probe.cpp)
  target_link_libraries(action_attack_effect_presentation_probe
    PRIVATE caocao_core)
  target_include_directories(action_attack_effect_presentation_probe
    PRIVATE tests/support)

  add_executable(opposing_action_candidate_values_test
    tests/opposing_action_candidate_values_test.cpp)
  target_link_libraries(opposing_action_candidate_values_test
    PRIVATE caocao_core)
  target_include_directories(opposing_action_candidate_values_test
    PRIVATE tests/support)
  target_compile_definitions(opposing_action_candidate_values_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME opposing_action_candidate_values
    COMMAND opposing_action_candidate_values_test)

  add_executable(opposing_action_candidate_values_probe
    tests/support/opposing_action_candidate_values_probe.cpp)
  target_link_libraries(opposing_action_candidate_values_probe
    PRIVATE caocao_core)
  target_include_directories(opposing_action_candidate_values_probe
    PRIVATE tests/support)

  add_executable(random_action_candidate_previews_test
    tests/random_action_candidate_previews_test.cpp)
  target_link_libraries(random_action_candidate_previews_test
    PRIVATE caocao_core)
  target_include_directories(random_action_candidate_previews_test
    PRIVATE tests/support)
  target_compile_definitions(random_action_candidate_previews_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME random_action_candidate_previews
    COMMAND random_action_candidate_previews_test)

  add_executable(random_action_candidate_previews_probe
    tests/support/random_action_candidate_previews_probe.cpp)
  target_link_libraries(random_action_candidate_previews_probe
    PRIVATE caocao_core)
  target_include_directories(random_action_candidate_previews_probe
    PRIVATE tests/support)

  add_executable(action_transition_dispatch_test
    tests/action_transition_dispatch_test.cpp)
  target_link_libraries(action_transition_dispatch_test PRIVATE caocao_core)
  target_include_directories(action_transition_dispatch_test
    PRIVATE tests/support)
  target_compile_definitions(action_transition_dispatch_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_transition_dispatch
    COMMAND action_transition_dispatch_test)

  add_executable(action_transition_dispatch_probe
    tests/support/action_transition_dispatch_probe.cpp)
  target_link_libraries(action_transition_dispatch_probe PRIVATE caocao_core)
  target_include_directories(action_transition_dispatch_probe
    PRIVATE tests/support)

  add_executable(action_unit_outcome_delta_test
    tests/action_unit_outcome_delta_test.cpp)
  target_link_libraries(action_unit_outcome_delta_test PRIVATE caocao_core)
  target_include_directories(action_unit_outcome_delta_test
    PRIVATE tests/support)
  target_compile_definitions(action_unit_outcome_delta_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_outcome_delta
    COMMAND action_unit_outcome_delta_test)

  add_executable(action_unit_outcome_delta_probe
    tests/support/action_unit_outcome_delta_probe.cpp)
  target_link_libraries(action_unit_outcome_delta_probe PRIVATE caocao_core)
  target_include_directories(action_unit_outcome_delta_probe
    PRIVATE tests/support)

  add_executable(action_adjacent_unit_effect_test
    tests/action_adjacent_unit_effect_test.cpp)
  target_link_libraries(action_adjacent_unit_effect_test PRIVATE caocao_core)
  target_include_directories(action_adjacent_unit_effect_test
    PRIVATE tests/support)
  target_compile_definitions(action_adjacent_unit_effect_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_adjacent_unit_effect
    COMMAND action_adjacent_unit_effect_test)

  add_executable(action_adjacent_unit_effect_probe
    tests/support/action_adjacent_unit_effect_probe.cpp)
  target_link_libraries(action_adjacent_unit_effect_probe PRIVATE caocao_core)
  target_include_directories(action_adjacent_unit_effect_probe
    PRIVATE tests/support)

  add_executable(action_target_selection_test
    tests/action_target_selection_test.cpp)
  target_link_libraries(action_target_selection_test PRIVATE caocao_core)
  target_include_directories(action_target_selection_test
    PRIVATE tests/support)
  target_compile_definitions(action_target_selection_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_target_selection
    COMMAND action_target_selection_test)

  add_executable(action_target_selection_probe
    tests/support/action_target_selection_probe.cpp)
  target_link_libraries(action_target_selection_probe PRIVATE caocao_core)
  target_include_directories(action_target_selection_probe
    PRIVATE tests/support)

  add_executable(selected_unit_action_test
    tests/selected_unit_action_test.cpp)
  target_link_libraries(selected_unit_action_test PRIVATE caocao_core)
  target_include_directories(selected_unit_action_test
    PRIVATE tests/support)
  target_compile_definitions(selected_unit_action_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME selected_unit_action COMMAND selected_unit_action_test)

  add_executable(selected_unit_action_probe
    tests/support/selected_unit_action_probe.cpp)
  target_link_libraries(selected_unit_action_probe PRIVATE caocao_core)
  target_include_directories(selected_unit_action_probe
    PRIVATE tests/support)

  add_executable(battle_unit_record_build_test
    tests/battle_unit_record_build_test.cpp)
  target_link_libraries(battle_unit_record_build_test PRIVATE caocao_core)
  target_include_directories(battle_unit_record_build_test
    PRIVATE tests/support)
  target_compile_definitions(battle_unit_record_build_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME battle_unit_record_build
    COMMAND battle_unit_record_build_test)

  add_executable(battle_unit_record_build_probe
    tests/support/battle_unit_record_build_probe.cpp)
  target_link_libraries(battle_unit_record_build_probe PRIVATE caocao_core)
  target_include_directories(battle_unit_record_build_probe
    PRIVATE tests/support)

  add_executable(battle_action_order_assignment_test
    tests/battle_action_order_assignment_test.cpp)
  target_link_libraries(battle_action_order_assignment_test PRIVATE caocao_core)
  target_include_directories(battle_action_order_assignment_test
    PRIVATE tests/support)
  target_compile_definitions(battle_action_order_assignment_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME battle_action_order_assignment
    COMMAND battle_action_order_assignment_test)

  add_executable(battle_action_order_assignment_probe
    tests/support/battle_action_order_assignment_probe.cpp)
  target_link_libraries(battle_action_order_assignment_probe PRIVATE caocao_core)
  target_include_directories(battle_action_order_assignment_probe
    PRIVATE tests/support)

  add_executable(battle_status_row_render_test
    tests/battle_status_row_render_test.cpp)
  target_link_libraries(battle_status_row_render_test PRIVATE caocao_core)
  target_include_directories(battle_status_row_render_test
    PRIVATE tests/support)
  target_compile_definitions(battle_status_row_render_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME battle_status_row_render
    COMMAND battle_status_row_render_test)

  add_executable(battle_status_row_render_probe
    tests/support/battle_status_row_render_probe.cpp)
  target_link_libraries(battle_status_row_render_probe PRIVATE caocao_core)
  target_include_directories(battle_status_row_render_probe
    PRIVATE tests/support)

  add_executable(battle_status_window_layout_test
    tests/battle_status_window_layout_test.cpp)
  target_link_libraries(battle_status_window_layout_test PRIVATE caocao_core)
  target_include_directories(battle_status_window_layout_test
    PRIVATE tests/support)
  target_compile_definitions(battle_status_window_layout_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME battle_status_window_layout
    COMMAND battle_status_window_layout_test)

  add_executable(battle_status_window_layout_probe
    tests/support/battle_status_window_layout_probe.cpp)
  target_link_libraries(battle_status_window_layout_probe PRIVATE caocao_core)
  target_include_directories(battle_status_window_layout_probe
    PRIVATE tests/support)

  add_executable(battle_status_action_list_test
    tests/battle_status_action_list_test.cpp)
  target_link_libraries(battle_status_action_list_test PRIVATE caocao_core)
  target_include_directories(battle_status_action_list_test
    PRIVATE tests/support)
  target_compile_definitions(battle_status_action_list_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME battle_status_action_list
    COMMAND battle_status_action_list_test)

  add_executable(battle_status_action_list_probe
    tests/support/battle_status_action_list_probe.cpp)
  target_link_libraries(battle_status_action_list_probe PRIVATE caocao_core)
  target_include_directories(battle_status_action_list_probe
    PRIVATE tests/support)

  add_executable(game_window_procedure_test
    tests/game_window_procedure_test.cpp)
  target_link_libraries(game_window_procedure_test PRIVATE caocao_core)
  target_include_directories(game_window_procedure_test
    PRIVATE tests/support)
  target_compile_definitions(game_window_procedure_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME game_window_procedure
    COMMAND game_window_procedure_test)

  add_executable(game_window_procedure_probe
    tests/support/game_window_procedure_probe.cpp)
  target_link_libraries(game_window_procedure_probe PRIVATE caocao_core)
  target_include_directories(game_window_procedure_probe
    PRIVATE tests/support)

  add_executable(unit_record_comparison_test
    tests/unit_record_comparison_test.cpp)
  target_link_libraries(unit_record_comparison_test PRIVATE caocao_core)
  target_include_directories(unit_record_comparison_test
    PRIVATE tests/support)
  target_compile_definitions(unit_record_comparison_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME unit_record_comparison
    COMMAND unit_record_comparison_test)

  add_executable(unit_record_comparison_probe
    tests/support/unit_record_comparison_probe.cpp)
  target_link_libraries(unit_record_comparison_probe PRIVATE caocao_core)
  target_include_directories(unit_record_comparison_probe
    PRIVATE tests/support)

  add_executable(action_effect_sequence_test
    tests/action_effect_sequence_test.cpp)
  target_link_libraries(action_effect_sequence_test PRIVATE caocao_core)
  target_include_directories(action_effect_sequence_test PRIVATE tests)
  add_test(NAME action_effect_sequence COMMAND action_effect_sequence_test)

  add_executable(action_effect_sequence_probe
    tests/support/action_effect_sequence_probe.cpp)
  target_link_libraries(action_effect_sequence_probe PRIVATE caocao_core)
  target_include_directories(action_effect_sequence_probe PRIVATE tests/support)

  add_executable(action_area_fill_test
    tests/action_area_fill_test.cpp)
  target_link_libraries(action_area_fill_test PRIVATE caocao_core)
  add_test(NAME action_area_fill
    COMMAND action_area_fill_test)

  add_executable(action_cost_test tests/action_cost_test.cpp)
  target_link_libraries(action_cost_test PRIVATE caocao_core)
  add_test(NAME action_cost COMMAND action_cost_test)

  add_executable(turn_ratio_bar_test tests/turn_ratio_bar_test.cpp)
  target_link_libraries(turn_ratio_bar_test PRIVATE caocao_core)
  add_test(NAME turn_ratio_bar COMMAND turn_ratio_bar_test)

  add_executable(turn_ratio_bar_probe
    tests/support/turn_ratio_bar_probe.cpp)
  target_link_libraries(turn_ratio_bar_probe PRIVATE caocao_core)

  add_executable(action_record_state_test
    tests/action_record_state_test.cpp)
  target_link_libraries(action_record_state_test PRIVATE caocao_core)
  add_test(NAME action_record_state
    COMMAND action_record_state_test)

  add_executable(action_record_operations_test
    tests/action_record_operations_test.cpp)
  target_link_libraries(action_record_operations_test PRIVATE caocao_core)
  add_test(NAME action_record_operations
    COMMAND action_record_operations_test)

  add_executable(image_context_wrappers_test
    tests/image_context_wrappers_test.cpp)
  target_link_libraries(image_context_wrappers_test PRIVATE caocao_core)
  add_test(NAME image_context_wrappers
    COMMAND image_context_wrappers_test)

  add_executable(action_candidate_lookup_test
    tests/action_candidate_lookup_test.cpp)
  target_link_libraries(action_candidate_lookup_test PRIVATE caocao_core)
  add_test(NAME action_candidate_lookup
    COMMAND action_candidate_lookup_test)

  add_executable(fixed_exit_registrations_test
    tests/fixed_exit_registrations_test.cpp)
  target_link_libraries(fixed_exit_registrations_test PRIVATE caocao_core)
  add_test(NAME fixed_exit_registrations
    COMMAND fixed_exit_registrations_test)

  add_executable(static_lifecycle_sequences_test
    tests/static_lifecycle_sequences_test.cpp)
  target_link_libraries(static_lifecycle_sequences_test PRIVATE caocao_core)
  add_test(NAME static_lifecycle_sequences
    COMMAND static_lifecycle_sequences_test)

  add_executable(fixed_receiver_wrappers_test
    tests/fixed_receiver_wrappers_test.cpp)
  target_link_libraries(fixed_receiver_wrappers_test PRIVATE caocao_core)
  target_compile_definitions(fixed_receiver_wrappers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME fixed_receiver_wrappers
    COMMAND fixed_receiver_wrappers_test)

  add_executable(fixed_receiver_wrappers_probe
    tests/support/fixed_receiver_wrappers_probe.cpp)
  target_link_libraries(fixed_receiver_wrappers_probe PRIVATE caocao_core)

  add_executable(finalize_renderer_state_test
    tests/finalize_renderer_state_test.cpp)
  target_link_libraries(finalize_renderer_state_test PRIVATE caocao_core)
  target_include_directories(finalize_renderer_state_test PRIVATE tests)
  add_test(NAME finalize_renderer_state
    COMMAND finalize_renderer_state_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/finalize_renderer_state.tsv)

  add_executable(finalize_renderer_state_probe
    tests/support/finalize_renderer_state_probe.cpp)
  target_link_libraries(finalize_renderer_state_probe PRIVATE caocao_core)
  target_include_directories(finalize_renderer_state_probe PRIVATE tests)

  add_executable(native_message_dialog_test
    tests/native_message_dialog_test.cpp)
  target_link_libraries(native_message_dialog_test PRIVATE caocao_core)
  target_compile_definitions(native_message_dialog_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME native_message_dialog
    COMMAND native_message_dialog_test)

  add_executable(native_message_dialog_probe
    tests/support/native_message_dialog_probe.cpp)
  target_link_libraries(native_message_dialog_probe PRIVATE caocao_core)

  add_executable(fixed_dialog_test
    tests/fixed_dialog_test.cpp)
  target_link_libraries(fixed_dialog_test PRIVATE caocao_core)
  target_compile_definitions(fixed_dialog_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME fixed_dialog
    COMMAND fixed_dialog_test)

  add_executable(fixed_dialog_probe
    tests/support/fixed_dialog_probe.cpp)
  target_link_libraries(fixed_dialog_probe PRIVATE caocao_core)

  add_executable(exit_confirmation_test
    tests/exit_confirmation_test.cpp)
  target_link_libraries(exit_confirmation_test PRIVATE caocao_core)
  target_compile_definitions(exit_confirmation_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME exit_confirmation
    COMMAND exit_confirmation_test)

  add_executable(exit_confirmation_probe
    tests/support/exit_confirmation_probe.cpp)
  target_link_libraries(exit_confirmation_probe PRIVATE caocao_core)

  add_executable(program_exit_test
    tests/program_exit_test.cpp)
  target_link_libraries(program_exit_test PRIVATE caocao_core)
  target_compile_definitions(program_exit_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME program_exit
    COMMAND program_exit_test)

  add_executable(program_exit_probe
    tests/support/program_exit_probe.cpp)
  target_link_libraries(program_exit_probe PRIVATE caocao_core)

  add_executable(cd_audio_state_test
    tests/cd_audio_state_test.cpp)
  target_link_libraries(cd_audio_state_test PRIVATE caocao_core)
  target_compile_definitions(cd_audio_state_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME cd_audio_state
    COMMAND cd_audio_state_test)

  add_executable(cd_audio_state_probe
    tests/support/cd_audio_state_probe.cpp)
  target_link_libraries(cd_audio_state_probe PRIVATE caocao_core)

  add_executable(draw_state_lifecycle_test
    tests/draw_state_lifecycle_test.cpp)
  target_link_libraries(draw_state_lifecycle_test PRIVATE caocao_core)
  target_compile_definitions(draw_state_lifecycle_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME draw_state_lifecycle
    COMMAND draw_state_lifecycle_test)

  add_executable(draw_state_lifecycle_probe
    tests/support/draw_state_lifecycle_probe.cpp)
  target_link_libraries(draw_state_lifecycle_probe PRIVATE caocao_core)

  add_executable(startup_resource_helpers_test
    tests/startup_resource_helpers_test.cpp)
  target_link_libraries(startup_resource_helpers_test PRIVATE caocao_core)
  target_compile_definitions(startup_resource_helpers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_resource_helpers
    COMMAND startup_resource_helpers_test)

  add_executable(startup_resource_helpers_probe
    tests/support/startup_resource_helpers_probe.cpp)
  target_link_libraries(startup_resource_helpers_probe PRIVATE caocao_core)

  add_executable(application_runtime_test
    tests/application_runtime_test.cpp)
  target_link_libraries(application_runtime_test PRIVATE caocao_core)
  target_include_directories(application_runtime_test
    PRIVATE tests/support)
  target_compile_definitions(application_runtime_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME application_runtime COMMAND application_runtime_test)

  add_executable(application_runtime_probe
    tests/support/application_runtime_probe.cpp)
  target_link_libraries(application_runtime_probe PRIVATE caocao_core)
  target_include_directories(application_runtime_probe
    PRIVATE tests/support)

  add_executable(main_window_creation_test
    tests/main_window_creation_test.cpp)
  target_link_libraries(main_window_creation_test PRIVATE caocao_core)
  target_include_directories(main_window_creation_test
    PRIVATE tests/support)
  target_compile_definitions(main_window_creation_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME main_window_creation COMMAND main_window_creation_test)

  add_executable(main_window_creation_probe
    tests/support/main_window_creation_probe.cpp)
  target_link_libraries(main_window_creation_probe PRIVATE caocao_core)
  target_include_directories(main_window_creation_probe
    PRIVATE tests/support)

  add_executable(window_resource_setup_test
    tests/window_resource_setup_test.cpp)
  target_link_libraries(window_resource_setup_test PRIVATE caocao_core)
  target_include_directories(window_resource_setup_test
    PRIVATE tests/support)
  target_compile_definitions(window_resource_setup_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_resource_setup COMMAND window_resource_setup_test)

  add_executable(window_resource_setup_probe
    tests/support/window_resource_setup_probe.cpp)
  target_link_libraries(window_resource_setup_probe PRIVATE caocao_core)
  target_include_directories(window_resource_setup_probe
    PRIVATE tests/support)

  add_executable(character_case_mapping_test
    tests/character_case_mapping_test.cpp)
  target_link_libraries(character_case_mapping_test PRIVATE caocao_core)
  target_include_directories(character_case_mapping_test
    PRIVATE tests/support)
  target_compile_definitions(character_case_mapping_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME character_case_mapping COMMAND character_case_mapping_test)

  add_executable(character_case_mapping_probe
    tests/support/character_case_mapping_probe.cpp)
  target_link_libraries(character_case_mapping_probe PRIVATE caocao_core)
  target_include_directories(character_case_mapping_probe
    PRIVATE tests/support)

  add_executable(ansi_character_flags_test
    tests/ansi_character_flags_test.cpp)
  target_link_libraries(ansi_character_flags_test PRIVATE caocao_core)
  target_include_directories(ansi_character_flags_test
    PRIVATE tests/support)
  target_compile_definitions(ansi_character_flags_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME ansi_character_flags COMMAND ansi_character_flags_test)

  add_executable(ansi_character_flags_probe
    tests/support/ansi_character_flags_probe.cpp)
  target_link_libraries(ansi_character_flags_probe PRIVATE caocao_core)
  target_include_directories(ansi_character_flags_probe
    PRIVATE tests/support)

  add_executable(ansi_character_type_test
    tests/ansi_character_type_test.cpp)
  target_link_libraries(ansi_character_type_test PRIVATE caocao_core)
  target_include_directories(ansi_character_type_test
    PRIVATE tests/support)
  target_compile_definitions(ansi_character_type_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME ansi_character_type COMMAND ansi_character_type_test)

  add_executable(ansi_character_type_probe
    tests/support/ansi_character_type_probe.cpp)
  target_link_libraries(ansi_character_type_probe PRIVATE caocao_core)
  target_include_directories(ansi_character_type_probe
    PRIVATE tests/support)

  add_executable(ansi_string_case_mapping_test
    tests/ansi_string_case_mapping_test.cpp)
  target_link_libraries(ansi_string_case_mapping_test PRIVATE caocao_core)
  target_include_directories(ansi_string_case_mapping_test
    PRIVATE tests/support)
  target_compile_definitions(ansi_string_case_mapping_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME ansi_string_case_mapping
    COMMAND ansi_string_case_mapping_test)

  add_executable(ansi_string_case_mapping_probe
    tests/support/ansi_string_case_mapping_probe.cpp)
  target_link_libraries(ansi_string_case_mapping_probe PRIVATE caocao_core)
  target_include_directories(ansi_string_case_mapping_probe
    PRIVATE tests/support)

  add_executable(startup_scene_sequences_test
    tests/startup_scene_sequences_test.cpp)
  target_link_libraries(startup_scene_sequences_test PRIVATE caocao_core)
  target_compile_definitions(startup_scene_sequences_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_scene_sequences
    COMMAND startup_scene_sequences_test)

  add_executable(startup_scene_sequences_probe
    tests/support/startup_scene_sequences_probe.cpp)
  target_link_libraries(startup_scene_sequences_probe PRIVATE caocao_core)

  add_executable(startup_attract_loop_test
    tests/startup_attract_loop_test.cpp)
  target_link_options(startup_attract_loop_test PRIVATE
    /BASE:0x00400000
    /DYNAMICBASE:NO)
  target_link_libraries(startup_attract_loop_test PRIVATE caocao_core)
  target_compile_definitions(startup_attract_loop_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_attract_loop
    COMMAND startup_attract_loop_test)

  add_executable(startup_attract_loop_probe
    tests/support/startup_attract_loop_probe.cpp)
  target_link_libraries(startup_attract_loop_probe PRIVATE caocao_core)

  add_executable(startup_notice_control_test
    tests/startup_notice_control_test.cpp)
  target_link_libraries(startup_notice_control_test PRIVATE caocao_core)
  target_include_directories(startup_notice_control_test PRIVATE tests)
  target_compile_definitions(startup_notice_control_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_notice_control
    COMMAND startup_notice_control_test)

  add_executable(startup_notice_control_probe
    tests/support/startup_notice_control_probe.cpp)
  target_link_libraries(startup_notice_control_probe PRIVATE caocao_core)
  target_include_directories(startup_notice_control_probe PRIVATE tests/support)

  add_executable(fixed_scene_unit_mode_test
    tests/fixed_scene_unit_mode_test.cpp)
  target_link_libraries(fixed_scene_unit_mode_test PRIVATE caocao_core)
  target_include_directories(fixed_scene_unit_mode_test PRIVATE tests)
  target_compile_definitions(fixed_scene_unit_mode_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME fixed_scene_unit_mode
    COMMAND fixed_scene_unit_mode_test)

  add_executable(fixed_scene_unit_mode_probe
    tests/support/fixed_scene_unit_mode_probe.cpp)
  target_link_libraries(fixed_scene_unit_mode_probe PRIVATE caocao_core)
  target_include_directories(fixed_scene_unit_mode_probe PRIVATE tests/support)

  add_executable(inactive_unit_cleanup_test
    tests/inactive_unit_cleanup_test.cpp)
  target_link_libraries(inactive_unit_cleanup_test PRIVATE caocao_core)
  target_include_directories(inactive_unit_cleanup_test PRIVATE tests)
  target_compile_definitions(inactive_unit_cleanup_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME inactive_unit_cleanup
    COMMAND inactive_unit_cleanup_test)

  add_executable(inactive_unit_cleanup_probe
    tests/support/inactive_unit_cleanup_probe.cpp)
  target_link_libraries(inactive_unit_cleanup_probe PRIVATE caocao_core)
  target_include_directories(inactive_unit_cleanup_probe PRIVATE tests/support)

  add_executable(startup_window_text_test
    tests/startup_window_text_test.cpp)
  target_link_libraries(startup_window_text_test PRIVATE caocao_core)
  target_include_directories(startup_window_text_test PRIVATE tests)
  target_compile_definitions(startup_window_text_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_window_text COMMAND startup_window_text_test)

  add_executable(startup_window_text_probe
    tests/support/startup_window_text_probe.cpp)
  target_link_libraries(startup_window_text_probe PRIVATE caocao_core)
  target_include_directories(startup_window_text_probe PRIVATE tests/support)

  add_executable(centered_fullscreen_text_test
    tests/centered_fullscreen_text_test.cpp)
  target_link_libraries(centered_fullscreen_text_test PRIVATE caocao_core)
  target_include_directories(centered_fullscreen_text_test PRIVATE tests)
  target_compile_definitions(centered_fullscreen_text_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME centered_fullscreen_text
    COMMAND centered_fullscreen_text_test)

  add_executable(centered_fullscreen_text_probe
    tests/support/centered_fullscreen_text_probe.cpp)
  target_link_libraries(centered_fullscreen_text_probe PRIVATE caocao_core)
  target_include_directories(centered_fullscreen_text_probe PRIVATE tests/support)

  add_executable(notice_record_text_test tests/notice_record_text_test.cpp)
  target_link_libraries(notice_record_text_test PRIVATE caocao_core)
  target_include_directories(notice_record_text_test PRIVATE tests)
  target_compile_definitions(notice_record_text_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME notice_record_text COMMAND notice_record_text_test)

  add_executable(notice_record_text_probe
    tests/support/notice_record_text_probe.cpp)
  target_link_libraries(notice_record_text_probe PRIVATE caocao_core)
  target_include_directories(notice_record_text_probe PRIVATE tests/support)

  add_executable(weather_resource_text_test
    tests/weather_resource_text_test.cpp)
  target_link_libraries(weather_resource_text_test PRIVATE caocao_core)
  target_include_directories(weather_resource_text_test PRIVATE tests)
  target_compile_definitions(weather_resource_text_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME weather_resource_text COMMAND weather_resource_text_test)

  add_executable(weather_resource_text_probe
    tests/support/weather_resource_text_probe.cpp)
  target_link_libraries(weather_resource_text_probe PRIVATE caocao_core)
  target_include_directories(weather_resource_text_probe PRIVATE tests/support)

  add_executable(weather_selection_update_test
    tests/weather_selection_update_test.cpp)
  target_link_libraries(weather_selection_update_test PRIVATE caocao_core)
  target_include_directories(weather_selection_update_test PRIVATE tests)
  target_compile_definitions(weather_selection_update_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME weather_selection_update
    COMMAND weather_selection_update_test)

  add_executable(weather_selection_update_probe
    tests/support/weather_selection_update_probe.cpp)
  target_link_libraries(weather_selection_update_probe PRIVATE caocao_core)
  target_include_directories(weather_selection_update_probe PRIVATE tests/support)

  add_executable(startup_runtime_helpers_test
    tests/startup_runtime_helpers_test.cpp)
  target_link_libraries(startup_runtime_helpers_test PRIVATE caocao_core)
  target_include_directories(startup_runtime_helpers_test PRIVATE tests)
  target_compile_definitions(startup_runtime_helpers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_runtime_helpers
    COMMAND startup_runtime_helpers_test)

  add_executable(startup_runtime_helpers_probe
    tests/support/startup_runtime_helpers_probe.cpp)
  target_link_libraries(startup_runtime_helpers_probe PRIVATE caocao_core)
  target_include_directories(startup_runtime_helpers_probe PRIVATE tests/support)

  add_executable(runtime_bridge_helpers_test
    tests/runtime_bridge_helpers_test.cpp)
  target_link_libraries(runtime_bridge_helpers_test PRIVATE caocao_core)
  target_include_directories(runtime_bridge_helpers_test PRIVATE tests)
  target_compile_definitions(runtime_bridge_helpers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME runtime_bridge_helpers
    COMMAND runtime_bridge_helpers_test)

  add_executable(runtime_bridge_helpers_probe
    tests/support/runtime_bridge_helpers_probe.cpp)
  target_link_libraries(runtime_bridge_helpers_probe PRIVATE caocao_core)
  target_include_directories(runtime_bridge_helpers_probe PRIVATE tests/support)

  add_executable(event_scene_helpers_test
    tests/event_scene_helpers_test.cpp)
  target_link_libraries(event_scene_helpers_test PRIVATE caocao_core)
  target_include_directories(event_scene_helpers_test PRIVATE tests)
  target_compile_definitions(event_scene_helpers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME event_scene_helpers
    COMMAND event_scene_helpers_test)

  add_executable(event_scene_helpers_probe
    tests/support/event_scene_helpers_probe.cpp)
  target_link_libraries(event_scene_helpers_probe PRIVATE caocao_core)
  target_include_directories(event_scene_helpers_probe PRIVATE tests/support)

  add_executable(action_dispatch_helpers_test
    tests/action_dispatch_helpers_test.cpp)
  target_link_libraries(action_dispatch_helpers_test PRIVATE caocao_core)
  target_include_directories(action_dispatch_helpers_test PRIVATE tests)
  target_compile_definitions(action_dispatch_helpers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dispatch_helpers
    COMMAND action_dispatch_helpers_test)

  add_executable(action_dispatch_helpers_probe
    tests/support/action_dispatch_helpers_probe.cpp)
  target_link_libraries(action_dispatch_helpers_probe PRIVATE caocao_core)
  target_include_directories(action_dispatch_helpers_probe PRIVATE tests/support)

  add_executable(action_condition_weight_test
    tests/action_condition_weight_test.cpp)
  target_link_libraries(action_condition_weight_test PRIVATE caocao_core)
  target_include_directories(action_condition_weight_test PRIVATE tests)
  target_compile_definitions(action_condition_weight_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_condition_weight
    COMMAND action_condition_weight_test)

  add_executable(action_condition_weight_probe
    tests/support/action_condition_weight_probe.cpp)
  target_link_libraries(action_condition_weight_probe PRIVATE caocao_core)
  target_include_directories(action_condition_weight_probe PRIVATE tests/support)

  add_executable(action_effect_score_test
    tests/action_effect_score_test.cpp)
  target_link_libraries(action_effect_score_test PRIVATE caocao_core)
  target_include_directories(action_effect_score_test PRIVATE tests)
  target_compile_definitions(action_effect_score_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_effect_score COMMAND action_effect_score_test)

  add_executable(action_effect_score_probe
    tests/support/action_effect_score_probe.cpp)
  target_link_libraries(action_effect_score_probe PRIVATE caocao_core)
  target_include_directories(action_effect_score_probe PRIVATE tests/support)

  add_executable(action_selection_weight_test
    tests/action_selection_weight_test.cpp)
  target_link_libraries(action_selection_weight_test PRIVATE caocao_core)
  target_include_directories(action_selection_weight_test PRIVATE tests)
  target_compile_definitions(action_selection_weight_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_selection_weight
    COMMAND action_selection_weight_test)

  add_executable(action_selection_weight_probe
    tests/support/action_selection_weight_probe.cpp)
  target_link_libraries(action_selection_weight_probe PRIVATE caocao_core)
  target_include_directories(action_selection_weight_probe PRIVATE tests/support)

  add_executable(action_record_apply_test
    tests/action_record_apply_test.cpp)
  target_link_libraries(action_record_apply_test PRIVATE caocao_core)
  target_include_directories(action_record_apply_test PRIVATE tests)
  target_compile_definitions(action_record_apply_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_record_apply
    COMMAND action_record_apply_test)

  add_executable(action_record_apply_probe
    tests/support/action_record_apply_probe.cpp)
  target_link_libraries(action_record_apply_probe PRIVATE caocao_core)
  target_include_directories(action_record_apply_probe PRIVATE tests/support)

  add_executable(action_record_availability_test
    tests/action_record_availability_test.cpp)
  target_link_libraries(action_record_availability_test PRIVATE caocao_core)
  target_include_directories(action_record_availability_test PRIVATE tests)
  target_compile_definitions(action_record_availability_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_record_availability
    COMMAND action_record_availability_test)

  add_executable(action_record_availability_probe
    tests/support/action_record_availability_probe.cpp)
  target_link_libraries(action_record_availability_probe PRIVATE caocao_core)
  target_include_directories(action_record_availability_probe PRIVATE tests/support)

  add_executable(action_record_removal_test
    tests/action_record_removal_test.cpp)
  target_link_libraries(action_record_removal_test PRIVATE caocao_core)
  target_include_directories(action_record_removal_test PRIVATE tests)
  target_compile_definitions(action_record_removal_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_record_removal
    COMMAND action_record_removal_test)

  add_executable(action_record_removal_probe
    tests/support/action_record_removal_probe.cpp)
  target_link_libraries(action_record_removal_probe PRIVATE caocao_core)
  target_include_directories(action_record_removal_probe PRIVATE tests/support)

  add_executable(action_record_validation_test
    tests/action_record_validation_test.cpp)
  target_link_libraries(action_record_validation_test PRIVATE caocao_core)
  target_include_directories(action_record_validation_test PRIVATE tests)
  target_compile_definitions(action_record_validation_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_record_validation
    COMMAND action_record_validation_test)

  add_executable(action_record_validation_probe
    tests/support/action_record_validation_probe.cpp)
  target_link_libraries(action_record_validation_probe PRIVATE caocao_core)
  target_include_directories(action_record_validation_probe PRIVATE tests/support)

  add_executable(action_record_refresh_test
    tests/action_record_refresh_test.cpp)
  target_link_libraries(action_record_refresh_test PRIVATE caocao_core)
  target_include_directories(action_record_refresh_test PRIVATE tests)
  target_compile_definitions(action_record_refresh_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_record_refresh
    COMMAND action_record_refresh_test)

  add_executable(action_record_refresh_probe
    tests/support/action_record_refresh_probe.cpp)
  target_link_libraries(action_record_refresh_probe PRIVATE caocao_core)
  target_include_directories(action_record_refresh_probe PRIVATE tests/support)

  add_executable(action_record_commit_test
    tests/action_record_commit_test.cpp)
  target_link_libraries(action_record_commit_test PRIVATE caocao_core)
  target_include_directories(action_record_commit_test PRIVATE tests)
  target_compile_definitions(action_record_commit_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_record_commit
    COMMAND action_record_commit_test)

  add_executable(action_record_commit_probe
    tests/support/action_record_commit_probe.cpp)
  target_link_libraries(action_record_commit_probe PRIVATE caocao_core)
  target_include_directories(action_record_commit_probe PRIVATE tests/support)

  add_executable(action_record_stat_value_test
    tests/action_record_stat_value_test.cpp)
  target_link_libraries(action_record_stat_value_test PRIVATE caocao_core)
  target_include_directories(action_record_stat_value_test PRIVATE tests)
  target_compile_definitions(action_record_stat_value_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_record_stat_value
    COMMAND action_record_stat_value_test)

  add_executable(action_record_stat_value_probe
    tests/support/action_record_stat_value_probe.cpp)
  target_link_libraries(action_record_stat_value_probe PRIVATE caocao_core)
  target_include_directories(action_record_stat_value_probe PRIVATE tests/support)

  add_executable(action_delta_format_test tests/action_delta_format_test.cpp)
  target_link_libraries(action_delta_format_test PRIVATE caocao_core)
  target_include_directories(action_delta_format_test PRIVATE tests)
  target_compile_definitions(action_delta_format_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_delta_format COMMAND action_delta_format_test)

  add_executable(action_delta_format_probe
    tests/support/action_delta_format_probe.cpp)
  target_link_libraries(action_delta_format_probe PRIVATE caocao_core)
  target_include_directories(action_delta_format_probe PRIVATE tests/support)

  add_executable(action_record_delta_display_test
    tests/action_record_delta_display_test.cpp)
  target_link_libraries(action_record_delta_display_test PRIVATE caocao_core)
  target_include_directories(action_record_delta_display_test PRIVATE tests)
  target_compile_definitions(action_record_delta_display_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_record_delta_display
    COMMAND action_record_delta_display_test)

  add_executable(action_record_delta_display_probe
    tests/support/action_record_delta_display_probe.cpp)
  target_link_libraries(action_record_delta_display_probe PRIVATE caocao_core)
  target_include_directories(action_record_delta_display_probe PRIVATE tests/support)

  add_executable(action_record_delta_selection_test
    tests/action_record_delta_selection_test.cpp)
  target_link_libraries(action_record_delta_selection_test PRIVATE caocao_core)
  target_include_directories(action_record_delta_selection_test PRIVATE tests/support)
  target_compile_definitions(action_record_delta_selection_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_record_delta_selection
    COMMAND action_record_delta_selection_test)

  add_executable(action_record_delta_selection_probe
    tests/support/action_record_delta_selection_probe.cpp)
  target_link_libraries(action_record_delta_selection_probe PRIVATE caocao_core)
  target_include_directories(action_record_delta_selection_probe PRIVATE tests/support)

  add_executable(action_attack_image_preview_test
    tests/action_attack_image_preview_test.cpp)
  target_link_libraries(action_attack_image_preview_test PRIVATE caocao_core)
  target_include_directories(action_attack_image_preview_test PRIVATE tests)
  target_compile_definitions(action_attack_image_preview_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_attack_image_preview
    COMMAND action_attack_image_preview_test)

  add_executable(action_attack_image_preview_probe
    tests/support/action_attack_image_preview_probe.cpp)
  target_link_libraries(action_attack_image_preview_probe PRIVATE caocao_core)
  target_include_directories(action_attack_image_preview_probe PRIVATE tests/support)

  add_executable(action_special_image_preview_test
    tests/action_special_image_preview_test.cpp)
  target_link_libraries(action_special_image_preview_test PRIVATE caocao_core)
  target_include_directories(action_special_image_preview_test PRIVATE tests)
  target_compile_definitions(action_special_image_preview_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_special_image_preview
    COMMAND action_special_image_preview_test)

  add_executable(action_special_image_preview_probe
    tests/support/action_special_image_preview_probe.cpp)
  target_link_libraries(action_special_image_preview_probe PRIVATE caocao_core)
  target_include_directories(action_special_image_preview_probe PRIVATE tests/support)

  add_executable(scene_character_overlay_test
    tests/scene_character_overlay_test.cpp)
  target_link_libraries(scene_character_overlay_test PRIVATE caocao_core)
  target_include_directories(scene_character_overlay_test PRIVATE tests/support)
  target_compile_definitions(scene_character_overlay_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME scene_character_overlay COMMAND scene_character_overlay_test)

  add_executable(scene_character_overlay_probe
    tests/support/scene_character_overlay_probe.cpp)
  target_link_libraries(scene_character_overlay_probe PRIVATE caocao_core)
  target_include_directories(scene_character_overlay_probe PRIVATE tests/support)

  add_executable(action_unit_preview_sequence_test
    tests/action_unit_preview_sequence_test.cpp)
  target_link_libraries(action_unit_preview_sequence_test PRIVATE caocao_core)
  target_include_directories(action_unit_preview_sequence_test PRIVATE tests)
  target_compile_definitions(action_unit_preview_sequence_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_preview_sequence
    COMMAND action_unit_preview_sequence_test)

  add_executable(action_unit_preview_sequence_probe
    tests/support/action_unit_preview_sequence_probe.cpp)
  target_link_libraries(action_unit_preview_sequence_probe PRIVATE caocao_core)
  target_include_directories(action_unit_preview_sequence_probe PRIVATE tests/support)

  add_executable(action_ready_check_test tests/action_ready_check_test.cpp)
  target_link_libraries(action_ready_check_test PRIVATE caocao_core)
  target_include_directories(action_ready_check_test PRIVATE tests)
  target_compile_definitions(action_ready_check_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_ready_check COMMAND action_ready_check_test)

  add_executable(action_ready_check_probe
    tests/support/action_ready_check_probe.cpp)
  target_link_libraries(action_ready_check_probe PRIVATE caocao_core)
  target_include_directories(action_ready_check_probe PRIVATE tests/support)

  add_executable(action_panel_initialize_test
    tests/action_panel_initialize_test.cpp)
  target_link_libraries(action_panel_initialize_test PRIVATE caocao_core)
  target_include_directories(action_panel_initialize_test PRIVATE tests)
  target_compile_definitions(action_panel_initialize_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_panel_initialize COMMAND action_panel_initialize_test)

  add_executable(action_panel_initialize_probe
    tests/support/action_panel_initialize_probe.cpp)
  target_link_libraries(action_panel_initialize_probe PRIVATE caocao_core)
  target_include_directories(action_panel_initialize_probe PRIVATE tests/support)

  add_executable(action_panel_run_test tests/action_panel_run_test.cpp)
  target_link_libraries(action_panel_run_test PRIVATE caocao_core)
  target_include_directories(action_panel_run_test PRIVATE tests)
  target_compile_definitions(action_panel_run_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_panel_run COMMAND action_panel_run_test)

  add_executable(action_panel_run_probe
    tests/support/action_panel_run_probe.cpp)
  target_link_libraries(action_panel_run_probe PRIVATE caocao_core)
  target_include_directories(action_panel_run_probe PRIVATE tests/support)

  add_executable(action_panel_render_probe
    tests/support/action_panel_render_probe.cpp)
  target_link_libraries(action_panel_render_probe PRIVATE caocao_core)
  target_include_directories(action_panel_render_probe PRIVATE tests/support)

  add_executable(action_panel_render_test tests/action_panel_render_test.cpp)
  target_link_libraries(action_panel_render_test PRIVATE caocao_core)
  target_include_directories(action_panel_render_test PRIVATE tests)
  target_compile_definitions(action_panel_render_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_panel_render COMMAND action_panel_render_test)

  add_executable(action_panel_secondary_probe
    tests/support/action_panel_secondary_probe.cpp)
  target_link_libraries(action_panel_secondary_probe PRIVATE caocao_core)
  target_include_directories(action_panel_secondary_probe PRIVATE tests/support)

  add_executable(action_panel_secondary_test
    tests/action_panel_secondary_test.cpp)
  target_link_libraries(action_panel_secondary_test PRIVATE caocao_core)
  target_include_directories(action_panel_secondary_test PRIVATE tests)
  target_compile_definitions(action_panel_secondary_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_panel_secondary COMMAND action_panel_secondary_test)

  add_executable(action_value_record_draw_probe
    tests/support/action_value_record_draw_probe.cpp)
  target_link_libraries(action_value_record_draw_probe PRIVATE caocao_core)
  target_include_directories(action_value_record_draw_probe PRIVATE tests/support)

  add_executable(action_value_record_draw_test
    tests/action_value_record_draw_test.cpp)
  target_link_libraries(action_value_record_draw_test PRIVATE caocao_core)
  target_include_directories(action_value_record_draw_test PRIVATE tests)
  target_compile_definitions(action_value_record_draw_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_value_record_draw
    COMMAND action_value_record_draw_test)

  add_executable(action_unit_card_draw_probe
    tests/support/action_unit_card_draw_probe.cpp)
  target_link_libraries(action_unit_card_draw_probe PRIVATE caocao_core)
  target_include_directories(action_unit_card_draw_probe PRIVATE tests/support)

  add_executable(action_unit_card_draw_test
    tests/action_unit_card_draw_test.cpp)
  target_link_libraries(action_unit_card_draw_test PRIVATE caocao_core)
  target_include_directories(action_unit_card_draw_test PRIVATE tests)
  target_compile_definitions(action_unit_card_draw_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_card_draw
    COMMAND action_unit_card_draw_test)

  add_executable(action_unit_frame_animation_probe
    tests/support/action_unit_frame_animation_probe.cpp)
  target_link_libraries(action_unit_frame_animation_probe PRIVATE caocao_core)
  target_include_directories(action_unit_frame_animation_probe
    PRIVATE tests/support)

  add_executable(action_unit_frame_animation_test
    tests/action_unit_frame_animation_test.cpp)
  target_link_libraries(action_unit_frame_animation_test PRIVATE caocao_core)
  target_include_directories(action_unit_frame_animation_test PRIVATE tests)
  add_test(NAME action_unit_frame_animation
    COMMAND action_unit_frame_animation_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/action_unit_frame_animation.tsv)

  add_executable(unit_range_check_probe
    tests/support/unit_range_check_probe.cpp)
  target_link_libraries(unit_range_check_probe PRIVATE caocao_core)
  target_include_directories(unit_range_check_probe PRIVATE tests/support)

  add_executable(unit_range_check_test
    tests/unit_range_check_test.cpp)
  target_link_libraries(unit_range_check_test PRIVATE caocao_core)
  target_include_directories(unit_range_check_test PRIVATE tests)
  add_test(NAME unit_range_check
    COMMAND unit_range_check_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/unit_range_check.tsv)

  add_executable(loyalty_gauge_animation_probe
    tests/support/loyalty_gauge_animation_probe.cpp)
  target_link_libraries(loyalty_gauge_animation_probe PRIVATE caocao_core)
  target_include_directories(loyalty_gauge_animation_probe PRIVATE tests/support)

  add_executable(loyalty_gauge_animation_test
    tests/loyalty_gauge_animation_test.cpp)
  target_link_libraries(loyalty_gauge_animation_test PRIVATE caocao_core)
  target_include_directories(loyalty_gauge_animation_test PRIVATE tests)
  add_test(NAME loyalty_gauge_animation
    COMMAND loyalty_gauge_animation_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/loyalty_gauge_animation.tsv)

  add_executable(action_panel_update_probe
    tests/support/action_panel_update_probe.cpp)
  target_link_libraries(action_panel_update_probe PRIVATE caocao_core)
  target_include_directories(action_panel_update_probe PRIVATE tests/support)

  add_executable(action_panel_update_test
    tests/action_panel_update_test.cpp)
  target_link_libraries(action_panel_update_test PRIVATE caocao_core)
  target_include_directories(action_panel_update_test PRIVATE tests)
  target_compile_definitions(action_panel_update_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_panel_update COMMAND action_panel_update_test)

  add_executable(action_unit_selection_probe
    tests/support/action_unit_selection_probe.cpp)
  target_link_libraries(action_unit_selection_probe PRIVATE caocao_core)
  target_include_directories(action_unit_selection_probe PRIVATE tests/support)

  add_executable(action_unit_selection_test
    tests/action_unit_selection_test.cpp)
  target_link_libraries(action_unit_selection_test PRIVATE caocao_core)
  target_include_directories(action_unit_selection_test PRIVATE tests)
  target_compile_definitions(action_unit_selection_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_selection COMMAND action_unit_selection_test)

  add_executable(action_unit_message_probe
    tests/support/action_unit_message_probe.cpp)
  target_link_libraries(action_unit_message_probe PRIVATE caocao_core)
  target_include_directories(action_unit_message_probe PRIVATE tests/support)

  add_executable(action_unit_message_test
    tests/action_unit_message_test.cpp)
  target_link_libraries(action_unit_message_test PRIVATE caocao_core)
  target_include_directories(action_unit_message_test PRIVATE tests)
  target_compile_definitions(action_unit_message_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_message COMMAND action_unit_message_test)

  add_executable(action_unit_label_probe
    tests/support/action_unit_label_probe.cpp)
  target_link_libraries(action_unit_label_probe PRIVATE caocao_core)
  target_include_directories(action_unit_label_probe PRIVATE tests/support)

  add_executable(action_unit_label_test
    tests/action_unit_label_test.cpp)
  target_link_libraries(action_unit_label_test PRIVATE caocao_core)
  target_include_directories(action_unit_label_test PRIVATE tests)
  target_compile_definitions(action_unit_label_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_label COMMAND action_unit_label_test)

  add_executable(action_sound_dispatch_probe
    tests/support/action_sound_dispatch_probe.cpp)
  target_link_libraries(action_sound_dispatch_probe PRIVATE caocao_core)
  target_include_directories(action_sound_dispatch_probe PRIVATE tests/support)

  add_executable(action_sound_dispatch_test
    tests/action_sound_dispatch_test.cpp)
  target_link_libraries(action_sound_dispatch_test PRIVATE caocao_core)
  target_include_directories(action_sound_dispatch_test PRIVATE tests)
  target_compile_definitions(action_sound_dispatch_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_sound_dispatch COMMAND action_sound_dispatch_test)

  add_executable(action_sound_result_probe
    tests/support/action_sound_result_probe.cpp)
  target_link_libraries(action_sound_result_probe PRIVATE caocao_core)
  target_include_directories(action_sound_result_probe PRIVATE tests/support)

  add_executable(action_sound_result_test
    tests/action_sound_result_test.cpp)
  target_link_libraries(action_sound_result_test PRIVATE caocao_core)
  target_include_directories(action_sound_result_test PRIVATE tests)
  target_compile_definitions(action_sound_result_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_sound_result COMMAND action_sound_result_test)

  add_executable(action_option_dialogs_probe
    tests/support/action_option_dialogs_probe.cpp)
  target_link_libraries(action_option_dialogs_probe PRIVATE caocao_core)
  target_include_directories(action_option_dialogs_probe PRIVATE tests/support)

  add_executable(action_option_dialogs_test
    tests/action_option_dialogs_test.cpp)
  target_link_libraries(action_option_dialogs_test PRIVATE caocao_core)
  target_include_directories(action_option_dialogs_test PRIVATE tests)
  target_compile_definitions(action_option_dialogs_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_option_dialogs COMMAND action_option_dialogs_test)

  add_executable(dialog_sequence_launchers_probe
    tests/support/dialog_sequence_launchers_probe.cpp)
  target_link_libraries(dialog_sequence_launchers_probe PRIVATE caocao_core)
  target_include_directories(dialog_sequence_launchers_probe PRIVATE tests/support)

  add_executable(dialog_sequence_launchers_test
    tests/dialog_sequence_launchers_test.cpp)
  target_link_libraries(dialog_sequence_launchers_test PRIVATE caocao_core)
  target_include_directories(dialog_sequence_launchers_test PRIVATE tests)
  target_compile_definitions(dialog_sequence_launchers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_sequence_launchers
    COMMAND dialog_sequence_launchers_test)

  add_executable(tracked_window_routing_probe
    tests/support/tracked_window_routing_probe.cpp)
  target_link_libraries(tracked_window_routing_probe PRIVATE caocao_core)
  target_include_directories(tracked_window_routing_probe PRIVATE tests/support)

  add_executable(tracked_window_routing_test
    tests/tracked_window_routing_test.cpp)
  target_link_libraries(tracked_window_routing_test PRIVATE caocao_core)
  target_include_directories(tracked_window_routing_test PRIVATE tests)
  target_compile_definitions(tracked_window_routing_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME tracked_window_routing COMMAND tracked_window_routing_test)

  add_executable(item_detail_format_probe
    tests/support/item_detail_format_probe.cpp)
  target_link_libraries(item_detail_format_probe PRIVATE caocao_core)
  target_include_directories(item_detail_format_probe PRIVATE tests/support)

  add_executable(item_detail_format_test tests/item_detail_format_test.cpp)
  target_link_libraries(item_detail_format_test PRIVATE caocao_core)
  target_include_directories(item_detail_format_test PRIVATE tests)
  target_compile_definitions(item_detail_format_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME item_detail_format COMMAND item_detail_format_test)

  add_executable(dialog_surface_blit_probe
    tests/support/dialog_surface_blit_probe.cpp)
  target_link_libraries(dialog_surface_blit_probe PRIVATE caocao_core)
  target_include_directories(dialog_surface_blit_probe PRIVATE tests/support)

  add_executable(dialog_surface_blit_test
    tests/dialog_surface_blit_test.cpp)
  target_link_libraries(dialog_surface_blit_test PRIVATE caocao_core)
  target_include_directories(dialog_surface_blit_test PRIVATE tests)
  target_compile_definitions(dialog_surface_blit_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
  add_test(NAME dialog_surface_blit COMMAND dialog_surface_blit_test)

  add_executable(dialog_icon_render_probe
    tests/support/dialog_icon_render_probe.cpp)
  target_link_libraries(dialog_icon_render_probe PRIVATE caocao_core)
  target_include_directories(dialog_icon_render_probe PRIVATE tests/support)

  add_executable(dialog_icon_render_test
    tests/dialog_icon_render_test.cpp)
  target_link_libraries(dialog_icon_render_test PRIVATE caocao_core)
  target_include_directories(dialog_icon_render_test PRIVATE tests)
  add_test(NAME dialog_icon_render COMMAND dialog_icon_render_test
    ${CMAKE_SOURCE_DIR}/tests/vectors/dialog_icon_render.tsv)

  add_executable(action_sound_state_probe
    tests/support/action_sound_state_probe.cpp)
  target_link_libraries(action_sound_state_probe PRIVATE caocao_core)
  target_include_directories(action_sound_state_probe PRIVATE tests/support)

  add_executable(action_sound_state_test
    tests/action_sound_state_test.cpp)
  target_link_libraries(action_sound_state_test PRIVATE caocao_core)
  target_include_directories(action_sound_state_test PRIVATE tests)
  target_compile_definitions(action_sound_state_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_sound_state COMMAND action_sound_state_test)

  add_executable(action_panel_tail_probe
    tests/support/action_panel_tail_probe.cpp)
  target_link_libraries(action_panel_tail_probe PRIVATE caocao_core)
  target_include_directories(action_panel_tail_probe PRIVATE tests/support)

  add_executable(action_panel_tail_test tests/action_panel_tail_test.cpp)
  target_link_libraries(action_panel_tail_test PRIVATE caocao_core)
  target_include_directories(action_panel_tail_test PRIVATE tests)
  target_compile_definitions(action_panel_tail_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_panel_tail COMMAND action_panel_tail_test)

  add_executable(startup_progress_bar_test
    tests/startup_progress_bar_test.cpp)
  target_link_libraries(startup_progress_bar_test PRIVATE caocao_core)
  target_include_directories(startup_progress_bar_test PRIVATE tests)
  target_compile_definitions(startup_progress_bar_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_progress_bar COMMAND startup_progress_bar_test)

  add_executable(startup_progress_bar_probe
    tests/support/startup_progress_bar_probe.cpp)
  target_link_libraries(startup_progress_bar_probe PRIVATE caocao_core)
  target_include_directories(startup_progress_bar_probe PRIVATE tests/support)

  add_executable(map_camera_test tests/map_camera_test.cpp)
  target_link_libraries(map_camera_test PRIVATE caocao_core)
  target_include_directories(map_camera_test PRIVATE tests)
  target_compile_definitions(map_camera_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_camera COMMAND map_camera_test)

  add_executable(map_camera_probe tests/support/map_camera_probe.cpp)
  target_link_libraries(map_camera_probe PRIVATE caocao_core)
  target_include_directories(map_camera_probe PRIVATE tests/support)

  add_executable(map_state_refresh_test tests/map_state_refresh_test.cpp)
  target_link_libraries(map_state_refresh_test PRIVATE caocao_core)
  target_include_directories(map_state_refresh_test PRIVATE tests)
  target_compile_definitions(map_state_refresh_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_state_refresh COMMAND map_state_refresh_test)

  add_executable(map_state_refresh_probe
    tests/support/map_state_refresh_probe.cpp)
  target_link_libraries(map_state_refresh_probe PRIVATE caocao_core)
  target_include_directories(map_state_refresh_probe PRIVATE tests/support)

  add_executable(map_region_center_test tests/map_region_center_test.cpp)
  target_link_libraries(map_region_center_test PRIVATE caocao_core)
  target_include_directories(map_region_center_test PRIVATE tests)
  target_compile_definitions(map_region_center_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_region_center COMMAND map_region_center_test)

  add_executable(map_region_center_probe
    tests/support/map_region_center_probe.cpp)
  target_link_libraries(map_region_center_probe PRIVATE caocao_core)
  target_include_directories(map_region_center_probe PRIVATE tests/support)

  add_executable(status_region_dialog_test tests/status_region_dialog_test.cpp)
  target_link_libraries(status_region_dialog_test PRIVATE caocao_core)
  target_include_directories(status_region_dialog_test PRIVATE tests)
  target_compile_definitions(status_region_dialog_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME status_region_dialog COMMAND status_region_dialog_test)

  add_executable(status_region_dialog_probe
    tests/support/status_region_dialog_probe.cpp)
  target_link_libraries(status_region_dialog_probe PRIVATE caocao_core)
  target_include_directories(status_region_dialog_probe PRIVATE tests/support)

  add_executable(map_region_render_test tests/map_region_render_test.cpp)
  target_link_libraries(map_region_render_test PRIVATE caocao_core)
  target_include_directories(map_region_render_test PRIVATE tests)
  target_compile_definitions(map_region_render_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_region_render COMMAND map_region_render_test)

  add_executable(map_region_render_probe
    tests/support/map_region_render_probe.cpp)
  target_link_libraries(map_region_render_probe PRIVATE caocao_core)
  target_include_directories(map_region_render_probe PRIVATE tests/support)

  add_executable(map_region_helpers_test tests/map_region_helpers_test.cpp)
  target_link_libraries(map_region_helpers_test PRIVATE caocao_core)
  target_include_directories(map_region_helpers_test PRIVATE tests)
  target_compile_definitions(map_region_helpers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_region_helpers COMMAND map_region_helpers_test)

  add_executable(map_region_helpers_probe
    tests/support/map_region_helpers_probe.cpp)
  target_link_libraries(map_region_helpers_probe PRIVATE caocao_core)
  target_include_directories(map_region_helpers_probe PRIVATE tests/support)

  add_executable(unit_sprite_render_test tests/unit_sprite_render_test.cpp)
  target_link_libraries(unit_sprite_render_test PRIVATE caocao_core)
  target_include_directories(unit_sprite_render_test PRIVATE tests)
  target_compile_definitions(unit_sprite_render_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME unit_sprite_render COMMAND unit_sprite_render_test)

  add_executable(unit_sprite_render_probe
    tests/support/unit_sprite_render_probe.cpp)
  target_link_libraries(unit_sprite_render_probe PRIVATE caocao_core)
  target_include_directories(unit_sprite_render_probe PRIVATE tests/support)

  add_executable(unit_effect_dispatch_test tests/unit_effect_dispatch_test.cpp)
  target_link_libraries(unit_effect_dispatch_test PRIVATE caocao_core)
  target_include_directories(unit_effect_dispatch_test PRIVATE tests)
  target_compile_definitions(unit_effect_dispatch_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME unit_effect_dispatch COMMAND unit_effect_dispatch_test)

  add_executable(unit_effect_dispatch_probe
    tests/support/unit_effect_dispatch_probe.cpp)
  target_link_libraries(unit_effect_dispatch_probe PRIVATE caocao_core)
  target_include_directories(unit_effect_dispatch_probe PRIVATE tests/support)

  add_executable(unit_record_commands_test
    tests/unit_record_commands_test.cpp)
  target_link_libraries(unit_record_commands_test PRIVATE caocao_core)
  target_include_directories(unit_record_commands_test PRIVATE tests/support)
  target_compile_definitions(unit_record_commands_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME unit_record_commands COMMAND unit_record_commands_test)

  add_executable(unit_record_commands_probe
    tests/support/unit_record_commands_probe.cpp)
  target_link_libraries(unit_record_commands_probe PRIVATE caocao_core)
  target_include_directories(unit_record_commands_probe PRIVATE tests/support)

  add_executable(unit_record_effect_probe
    tests/support/unit_record_effect_probe.cpp)
  target_link_libraries(unit_record_effect_probe PRIVATE caocao_core)
  target_include_directories(unit_record_effect_probe PRIVATE tests/support)

  add_executable(dialog_session_command_state_test
    tests/dialog_session_command_state_test.cpp)
  target_link_libraries(dialog_session_command_state_test PRIVATE caocao_core)
  target_include_directories(dialog_session_command_state_test PRIVATE tests/support)
  target_compile_definitions(dialog_session_command_state_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_session_command_state
    COMMAND dialog_session_command_state_test)

  add_executable(dialog_session_command_state_probe
    tests/support/dialog_session_command_state_probe.cpp)
  target_link_libraries(dialog_session_command_state_probe PRIVATE caocao_core)
  target_include_directories(dialog_session_command_state_probe PRIVATE tests/support)

  add_executable(action_tile_sound_test tests/action_tile_sound_test.cpp)
  target_link_libraries(action_tile_sound_test PRIVATE caocao_core)
  target_include_directories(action_tile_sound_test PRIVATE tests)
  target_compile_definitions(action_tile_sound_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_tile_sound COMMAND action_tile_sound_test)

  add_executable(action_tile_sound_probe
    tests/support/action_tile_sound_probe.cpp)
  target_link_libraries(action_tile_sound_probe PRIVATE caocao_core)
  target_include_directories(action_tile_sound_probe PRIVATE tests/support)

  add_executable(action_pointer_sound_test tests/action_pointer_sound_test.cpp)
  target_link_libraries(action_pointer_sound_test PRIVATE caocao_core)
  target_include_directories(action_pointer_sound_test PRIVATE tests)
  target_compile_definitions(action_pointer_sound_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_pointer_sound COMMAND action_pointer_sound_test)

  add_executable(action_pointer_sound_probe
    tests/support/action_pointer_sound_probe.cpp)
  target_link_libraries(action_pointer_sound_probe PRIVATE caocao_core)
  target_include_directories(action_pointer_sound_probe PRIVATE tests/support)

  add_executable(action_mode_choice_test tests/action_mode_choice_test.cpp)
  target_link_libraries(action_mode_choice_test PRIVATE caocao_core)
  target_include_directories(action_mode_choice_test PRIVATE tests)
  target_compile_definitions(action_mode_choice_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_mode_choice COMMAND action_mode_choice_test)

  add_executable(action_mode_choice_probe
    tests/support/action_mode_choice_probe.cpp)
  target_link_libraries(action_mode_choice_probe PRIVATE caocao_core)
  target_include_directories(action_mode_choice_probe PRIVATE tests/support)

  add_executable(action_map_refresh_test tests/action_map_refresh_test.cpp)
  target_link_libraries(action_map_refresh_test PRIVATE caocao_core)
  target_include_directories(action_map_refresh_test PRIVATE tests)
  target_compile_definitions(action_map_refresh_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_map_refresh COMMAND action_map_refresh_test)

  add_executable(action_map_refresh_probe
    tests/support/action_map_refresh_probe.cpp)
  target_link_libraries(action_map_refresh_probe PRIVATE caocao_core)
  target_include_directories(action_map_refresh_probe PRIVATE tests/support)

  add_executable(action_image_refresh_test tests/action_image_refresh_test.cpp)
  target_link_libraries(action_image_refresh_test PRIVATE caocao_core)
  target_include_directories(action_image_refresh_test PRIVATE tests)
  target_compile_definitions(action_image_refresh_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_image_refresh COMMAND action_image_refresh_test)

  add_executable(action_image_refresh_probe
    tests/support/action_image_refresh_probe.cpp)
  target_link_libraries(action_image_refresh_probe PRIVATE caocao_core)
  target_include_directories(action_image_refresh_probe PRIVATE tests/support)

  add_executable(action_movement_image_test tests/action_movement_image_test.cpp)
  target_link_libraries(action_movement_image_test PRIVATE caocao_core)
  target_include_directories(action_movement_image_test PRIVATE tests)
  target_compile_definitions(action_movement_image_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_movement_image COMMAND action_movement_image_test)

  add_executable(action_movement_image_probe
    tests/support/action_movement_image_probe.cpp)
  target_link_libraries(action_movement_image_probe PRIVATE caocao_core)
  target_include_directories(action_movement_image_probe PRIVATE tests/support)

  add_executable(map_camera_move_test tests/map_camera_move_test.cpp)
  target_link_libraries(map_camera_move_test PRIVATE caocao_core)
  target_include_directories(map_camera_move_test PRIVATE tests)
  target_compile_definitions(map_camera_move_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_camera_move COMMAND map_camera_move_test)

  add_executable(map_camera_move_probe
    tests/support/map_camera_move_probe.cpp)
  target_link_libraries(map_camera_move_probe PRIVATE caocao_core)
  target_include_directories(map_camera_move_probe PRIVATE tests/support)

  add_executable(map_viewport_test tests/map_viewport_test.cpp)
  target_link_libraries(map_viewport_test PRIVATE caocao_core)
  target_include_directories(map_viewport_test PRIVATE tests)
  target_compile_definitions(map_viewport_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_viewport COMMAND map_viewport_test)

  add_executable(map_viewport_probe tests/support/map_viewport_probe.cpp)
  target_link_libraries(map_viewport_probe PRIVATE caocao_core)
  target_include_directories(map_viewport_probe PRIVATE tests/support)

  add_executable(map_drag_finish_test tests/map_drag_finish_test.cpp)
  target_link_libraries(map_drag_finish_test PRIVATE caocao_core)
  target_include_directories(map_drag_finish_test PRIVATE tests)
  target_compile_definitions(map_drag_finish_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_drag_finish COMMAND map_drag_finish_test)

  add_executable(map_drag_finish_probe tests/support/map_drag_finish_probe.cpp)
  target_link_libraries(map_drag_finish_probe PRIVATE caocao_core)
  target_include_directories(map_drag_finish_probe PRIVATE tests/support)

  add_executable(map_reachable_area_test
    tests/map_reachable_area_test.cpp)
  target_link_libraries(map_reachable_area_test PRIVATE caocao_core)
  target_include_directories(map_reachable_area_test PRIVATE tests)
  target_compile_definitions(map_reachable_area_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_reachable_area COMMAND map_reachable_area_test)

  add_executable(map_reachable_area_probe
    tests/support/map_reachable_area_probe.cpp)
  target_link_libraries(map_reachable_area_probe PRIVATE caocao_core)
  target_include_directories(map_reachable_area_probe PRIVATE tests/support)

  add_executable(map_initialization_test
    tests/map_initialization_test.cpp)
  target_link_libraries(map_initialization_test PRIVATE caocao_core)
  target_include_directories(map_initialization_test PRIVATE tests)
  target_compile_definitions(map_initialization_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_initialization COMMAND map_initialization_test)

  add_executable(map_initialization_probe
    tests/support/map_initialization_probe.cpp)
  target_link_libraries(map_initialization_probe PRIVATE caocao_core)
  target_include_directories(map_initialization_probe PRIVATE tests/support)

  add_executable(map_phase_transition_test
    tests/map_phase_transition_test.cpp)
  target_link_libraries(map_phase_transition_test PRIVATE caocao_core)
  target_include_directories(map_phase_transition_test PRIVATE tests)
  target_compile_definitions(map_phase_transition_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_phase_transition COMMAND map_phase_transition_test)

  add_executable(map_phase_transition_probe
    tests/support/map_phase_transition_probe.cpp)
  target_link_libraries(map_phase_transition_probe PRIVATE caocao_core)
  target_include_directories(map_phase_transition_probe PRIVATE tests/support)

  add_executable(item_card_overlay_test
    tests/item_card_overlay_test.cpp)
  target_link_libraries(item_card_overlay_test PRIVATE caocao_core)
  target_include_directories(item_card_overlay_test PRIVATE tests)
  target_compile_definitions(item_card_overlay_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME item_card_overlay COMMAND item_card_overlay_test)

  add_executable(item_card_overlay_probe
    tests/support/item_card_overlay_probe.cpp)
  target_link_libraries(item_card_overlay_probe PRIVATE caocao_core)
  target_include_directories(item_card_overlay_probe PRIVATE tests/support)

  add_executable(item_card_text_metric_test
    tests/item_card_text_metric_test.cpp)
  target_link_libraries(item_card_text_metric_test PRIVATE caocao_core)
  target_include_directories(item_card_text_metric_test PRIVATE tests/support)
  add_test(NAME item_card_text_metric
    COMMAND item_card_text_metric_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/item_card_text_metric.tsv)

  add_executable(item_card_text_metric_differential_test
    tests/item_card_text_metric_differential_test.cpp)
  target_link_libraries(item_card_text_metric_differential_test
    PRIVATE caocao_core)
  target_include_directories(item_card_text_metric_differential_test
    PRIVATE tests/support)
  add_test(NAME item_card_text_metric_differential
    COMMAND item_card_text_metric_differential_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/item_card_text_metric.tsv)

  add_executable(item_card_text_metric_probe
    tests/support/item_card_text_metric_probe.cpp)
  target_link_libraries(item_card_text_metric_probe PRIVATE caocao_core)
  target_include_directories(item_card_text_metric_probe PRIVATE tests/support)

  add_executable(session_unit_detail_refresh_test
    tests/session_unit_detail_refresh_test.cpp)
  target_link_libraries(session_unit_detail_refresh_test PRIVATE caocao_core)
  target_include_directories(session_unit_detail_refresh_test
    PRIVATE tests/support)
  add_test(NAME session_unit_detail_refresh
    COMMAND session_unit_detail_refresh_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/session_unit_detail_refresh.tsv)

  add_executable(session_unit_detail_refresh_probe
    tests/support/session_unit_detail_refresh_probe.cpp)
  target_link_libraries(session_unit_detail_refresh_probe PRIVATE caocao_core)
  target_include_directories(session_unit_detail_refresh_probe
    PRIVATE tests/support)

  add_executable(session_dialog_dispatch_test
    tests/session_dialog_dispatch_test.cpp)
  target_link_libraries(session_dialog_dispatch_test PRIVATE caocao_core)
  target_include_directories(session_dialog_dispatch_test
    PRIVATE tests/support)
  add_test(NAME session_dialog_dispatch
    COMMAND session_dialog_dispatch_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/session_dialog_dispatch.tsv)

  add_executable(session_dialog_dispatch_probe
    tests/support/session_dialog_dispatch_probe.cpp)
  target_link_libraries(session_dialog_dispatch_probe PRIVATE caocao_core)
  target_include_directories(session_dialog_dispatch_probe
    PRIVATE tests/support)

  add_executable(session_dialog_layout_initialization_test
    tests/session_dialog_layout_initialization_test.cpp)
  target_link_libraries(session_dialog_layout_initialization_test
    PRIVATE caocao_core)
  target_include_directories(session_dialog_layout_initialization_test
    PRIVATE tests/support)
  add_test(NAME session_dialog_layout_initialization
    COMMAND session_dialog_layout_initialization_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/session_dialog_layout_initialization.tsv)

  add_executable(session_dialog_layout_initialization_probe
    tests/support/session_dialog_layout_initialization_probe.cpp)
  target_link_libraries(session_dialog_layout_initialization_probe
    PRIVATE caocao_core)
  target_include_directories(session_dialog_layout_initialization_probe
    PRIVATE tests/support)

  add_executable(pause_transition_test
    tests/pause_transition_test.cpp)
  target_link_libraries(pause_transition_test PRIVATE caocao_core)
  target_include_directories(pause_transition_test PRIVATE tests)
  target_compile_definitions(pause_transition_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME pause_transition COMMAND pause_transition_test)

  add_executable(pause_transition_probe
    tests/support/pause_transition_probe.cpp)
  target_link_libraries(pause_transition_probe PRIVATE caocao_core)
  target_include_directories(pause_transition_probe PRIVATE tests/support)

  add_executable(dialog_pause_layout_test
    tests/dialog_pause_layout_test.cpp)
  target_link_libraries(dialog_pause_layout_test PRIVATE caocao_core)
  target_include_directories(dialog_pause_layout_test PRIVATE tests)
  target_compile_definitions(dialog_pause_layout_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_pause_layout COMMAND dialog_pause_layout_test)

  add_executable(dialog_pause_layout_probe
    tests/support/dialog_pause_layout_probe.cpp)
  target_link_libraries(dialog_pause_layout_probe PRIVATE caocao_core)
  target_include_directories(dialog_pause_layout_probe PRIVATE tests/support)

  add_executable(dialog_pause_finalize_test
    tests/dialog_pause_finalize_test.cpp)
  target_link_libraries(dialog_pause_finalize_test PRIVATE caocao_core)
  target_include_directories(dialog_pause_finalize_test PRIVATE tests/support)
  add_test(NAME dialog_pause_finalize
    COMMAND dialog_pause_finalize_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/dialog_pause_finalize.tsv)

  add_executable(dialog_pause_finalize_probe
    tests/support/dialog_pause_finalize_probe.cpp)
  target_link_libraries(dialog_pause_finalize_probe PRIVATE caocao_core)
  target_include_directories(dialog_pause_finalize_probe PRIVATE tests/support)

  add_executable(dialog_pause_build_test
    tests/dialog_pause_build_test.cpp)
  target_link_libraries(dialog_pause_build_test PRIVATE caocao_core)
  target_include_directories(dialog_pause_build_test PRIVATE tests/support)
  add_test(NAME dialog_pause_build
    COMMAND dialog_pause_build_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/dialog_pause_build.tsv)

  add_executable(dialog_pause_build_probe
    tests/support/dialog_pause_build_probe.cpp)
  target_link_libraries(dialog_pause_build_probe PRIVATE caocao_core)
  target_include_directories(dialog_pause_build_probe PRIVATE tests/support)

  add_executable(dialog_pause_transition_test
    tests/dialog_pause_transition_test.cpp)
  target_link_libraries(dialog_pause_transition_test PRIVATE caocao_core)
  target_include_directories(dialog_pause_transition_test PRIVATE tests/support)
  add_test(NAME dialog_pause_transition
    COMMAND dialog_pause_transition_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/dialog_pause_transition.tsv)

  add_executable(dialog_pause_transition_probe
    tests/support/dialog_pause_transition_probe.cpp)
  target_link_libraries(dialog_pause_transition_probe PRIVATE caocao_core)
  target_include_directories(dialog_pause_transition_probe PRIVATE tests/support)

  add_executable(dialog_pause_reveal_test
    tests/dialog_pause_reveal_test.cpp)
  target_link_libraries(dialog_pause_reveal_test PRIVATE caocao_core)
  target_include_directories(dialog_pause_reveal_test PRIVATE tests/support)
  add_test(NAME dialog_pause_reveal
    COMMAND dialog_pause_reveal_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/dialog_pause_reveal.tsv)

  add_executable(dialog_pause_reveal_probe
    tests/support/dialog_pause_reveal_probe.cpp)
  target_link_libraries(dialog_pause_reveal_probe PRIVATE caocao_core)
  target_include_directories(dialog_pause_reveal_probe PRIVATE tests/support)

  add_executable(dialog_pause_text_panel_test
    tests/dialog_pause_text_panel_test.cpp)
  target_link_libraries(dialog_pause_text_panel_test PRIVATE caocao_core)
  target_include_directories(dialog_pause_text_panel_test PRIVATE tests/support)
  add_test(NAME dialog_pause_text_panel
    COMMAND dialog_pause_text_panel_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/dialog_pause_text_panel.tsv)

  add_executable(dialog_pause_text_panel_probe
    tests/support/dialog_pause_text_panel_probe.cpp)
  target_link_libraries(dialog_pause_text_panel_probe PRIVATE caocao_core)
  target_include_directories(dialog_pause_text_panel_probe PRIVATE tests/support)

  add_executable(dialog_pause_selection_panel_test
    tests/dialog_pause_selection_panel_test.cpp)
  target_link_libraries(dialog_pause_selection_panel_test PRIVATE caocao_core)
  target_include_directories(dialog_pause_selection_panel_test
    PRIVATE tests/support)
  add_test(NAME dialog_pause_selection_panel
    COMMAND dialog_pause_selection_panel_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/dialog_pause_selection_panel.tsv)

  add_executable(dialog_pause_selection_panel_probe
    tests/support/dialog_pause_selection_panel_probe.cpp)
  target_link_libraries(dialog_pause_selection_panel_probe PRIVATE caocao_core)
  target_include_directories(dialog_pause_selection_panel_probe
    PRIVATE tests/support)

  add_executable(unit_occupancy_marker_test
    tests/unit_occupancy_marker_test.cpp)
  target_link_libraries(unit_occupancy_marker_test PRIVATE caocao_core)
  target_include_directories(unit_occupancy_marker_test
    PRIVATE tests/support)
  add_test(NAME unit_occupancy_marker
    COMMAND unit_occupancy_marker_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/unit_occupancy_marker.tsv)

  add_executable(unit_occupancy_marker_probe
    tests/support/unit_occupancy_marker_probe.cpp)
  target_link_libraries(unit_occupancy_marker_probe PRIVATE caocao_core)
  target_include_directories(unit_occupancy_marker_probe
    PRIVATE tests/support)

  add_executable(popup_text_body_test tests/popup_text_body_test.cpp)
  target_link_libraries(popup_text_body_test PRIVATE caocao_core)
  target_include_directories(popup_text_body_test PRIVATE tests/support)
  add_test(NAME popup_text_body
    COMMAND popup_text_body_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/popup_text_body.tsv)

  add_executable(popup_text_body_probe tests/support/popup_text_body_probe.cpp)
  target_link_libraries(popup_text_body_probe PRIVATE caocao_core)
  target_include_directories(popup_text_body_probe PRIVATE tests/support)

  add_executable(map_hover_popup_test tests/map_hover_popup_test.cpp)
  target_link_libraries(map_hover_popup_test PRIVATE caocao_core)
  target_include_directories(map_hover_popup_test PRIVATE tests/support)
  add_test(NAME map_hover_popup
    COMMAND map_hover_popup_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/map_hover_popup.tsv)

  add_executable(map_hover_popup_probe
    tests/support/map_hover_popup_probe.cpp)
  target_link_libraries(map_hover_popup_probe PRIVATE caocao_core)
  target_include_directories(map_hover_popup_probe PRIVATE tests/support)

  add_executable(unit_coordinate_placement_test
    tests/unit_coordinate_placement_test.cpp)
  target_link_libraries(unit_coordinate_placement_test PRIVATE caocao_core)
  target_include_directories(unit_coordinate_placement_test
    PRIVATE tests/support)
  add_test(NAME unit_coordinate_placement
    COMMAND unit_coordinate_placement_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/unit_coordinate_placement.tsv)

  add_executable(unit_coordinate_placement_probe
    tests/support/unit_coordinate_placement_probe.cpp)
  target_link_libraries(unit_coordinate_placement_probe PRIVATE caocao_core)
  target_include_directories(unit_coordinate_placement_probe
    PRIVATE tests/support)

  add_executable(exception_context_capture_test
    tests/exception_context_capture_test.cpp)
  target_link_libraries(exception_context_capture_test PRIVATE caocao_core)
  target_include_directories(exception_context_capture_test
    PRIVATE tests/support)
  add_test(NAME exception_context_capture
    COMMAND exception_context_capture_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/exception_context_capture.tsv)

  add_executable(exception_context_capture_probe
    tests/support/exception_context_capture_probe.cpp)
  target_link_libraries(exception_context_capture_probe PRIVATE caocao_core)
  target_include_directories(exception_context_capture_probe
    PRIVATE tests/support)

  add_executable(exception_unwind_actions_test
    tests/exception_unwind_actions_test.cpp)
  target_link_libraries(exception_unwind_actions_test PRIVATE caocao_core)
  target_include_directories(exception_unwind_actions_test
    PRIVATE tests/support)
  add_test(NAME exception_unwind_actions_execute
    COMMAND exception_unwind_actions_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/exception_unwind_actions.tsv)

  add_executable(exception_unwind_actions_probe
    tests/support/exception_unwind_actions_probe.cpp)
  target_link_libraries(exception_unwind_actions_probe PRIVATE caocao_core)
  target_include_directories(exception_unwind_actions_probe
    PRIVATE tests/support)

  add_executable(scene_control_flags_test
    tests/scene_control_flags_test.cpp)
  target_link_libraries(scene_control_flags_test PRIVATE caocao_core)
  target_include_directories(scene_control_flags_test PRIVATE tests/support)
  add_test(NAME scene_control_flags
    COMMAND scene_control_flags_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/scene_control_flags.tsv)

  add_executable(scene_control_flags_probe
    tests/support/scene_control_flags_probe.cpp)
  target_link_libraries(scene_control_flags_probe PRIVATE caocao_core)
  target_include_directories(scene_control_flags_probe PRIVATE tests/support)

  add_executable(sequence_candidate_tables_test
    tests/sequence_candidate_tables_test.cpp)
  target_link_libraries(sequence_candidate_tables_test PRIVATE caocao_core)
  target_include_directories(sequence_candidate_tables_test
    PRIVATE tests/support)
  add_test(NAME sequence_candidate_tables
    COMMAND sequence_candidate_tables_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/sequence_candidate_tables.tsv)

  add_executable(sequence_candidate_tables_probe
    tests/support/sequence_candidate_tables_probe.cpp)
  target_link_libraries(sequence_candidate_tables_probe PRIVATE caocao_core)
  target_include_directories(sequence_candidate_tables_probe
    PRIVATE tests/support)

  add_executable(sequence_candidate_preferences_test
    tests/sequence_candidate_preferences_test.cpp)
  target_link_libraries(sequence_candidate_preferences_test PRIVATE caocao_core)
  target_include_directories(sequence_candidate_preferences_test
    PRIVATE tests/support)
  add_test(NAME sequence_candidate_preferences
    COMMAND sequence_candidate_preferences_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/sequence_candidate_preferences.tsv)

  add_executable(sequence_candidate_preferences_probe
    tests/support/sequence_candidate_preferences_probe.cpp)
  target_link_libraries(sequence_candidate_preferences_probe PRIVATE caocao_core)
  target_include_directories(sequence_candidate_preferences_probe
    PRIVATE tests/support)

  add_executable(action_candidate_state_test
    tests/action_candidate_state_test.cpp)
  target_link_libraries(action_candidate_state_test PRIVATE caocao_core)
  target_include_directories(action_candidate_state_test PRIVATE tests/support)
  add_test(NAME action_candidate_state
    COMMAND action_candidate_state_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/action_candidate_state.tsv)

  add_executable(action_candidate_state_probe
    tests/support/action_candidate_state_probe.cpp)
  target_link_libraries(action_candidate_state_probe PRIVATE caocao_core)
  target_include_directories(action_candidate_state_probe PRIVATE tests/support)

  add_executable(action_candidate_update_test
    tests/action_candidate_update_test.cpp)
  target_link_libraries(action_candidate_update_test PRIVATE caocao_core)
  target_include_directories(action_candidate_update_test PRIVATE tests/support)
  add_test(NAME action_candidate_update
    COMMAND action_candidate_update_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/action_candidate_update.tsv)

  add_executable(action_candidate_update_probe
    tests/support/action_candidate_update_probe.cpp)
  target_link_libraries(action_candidate_update_probe PRIVATE caocao_core)
  target_include_directories(action_candidate_update_probe PRIVATE tests/support)

  add_executable(dialog_configuration_value_test
    tests/dialog_configuration_value_test.cpp)
  target_link_libraries(dialog_configuration_value_test PRIVATE caocao_core)
  target_include_directories(dialog_configuration_value_test
    PRIVATE tests/support)
  add_test(NAME dialog_configuration_value
    COMMAND dialog_configuration_value_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/dialog_configuration_value.tsv)

  add_executable(dialog_configuration_value_probe
    tests/support/dialog_configuration_value_probe.cpp)
  target_link_libraries(dialog_configuration_value_probe PRIVATE caocao_core)
  target_include_directories(dialog_configuration_value_probe
    PRIVATE tests/support)

  add_executable(action_unit_identity_update_test
    tests/action_unit_identity_update_test.cpp)
  target_link_libraries(action_unit_identity_update_test PRIVATE caocao_core)
  target_include_directories(action_unit_identity_update_test
    PRIVATE tests/support)
  add_test(NAME action_unit_identity_update
    COMMAND action_unit_identity_update_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/action_unit_identity_update.tsv)

  add_executable(action_unit_identity_update_probe
    tests/support/action_unit_identity_update_probe.cpp)
  target_link_libraries(action_unit_identity_update_probe PRIVATE caocao_core)
  target_include_directories(action_unit_identity_update_probe
    PRIVATE tests/support)

  add_executable(action_status_dispatch_test
    tests/action_status_dispatch_test.cpp)
  target_link_libraries(action_status_dispatch_test PRIVATE caocao_core)
  target_include_directories(action_status_dispatch_test
    PRIVATE tests/support)
  add_test(NAME action_status_dispatch
    COMMAND action_status_dispatch_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/action_status_dispatch.tsv)

  add_executable(action_text_command_test
    tests/action_text_command_test.cpp)
  target_link_libraries(action_text_command_test PRIVATE caocao_core)
  target_include_directories(action_text_command_test PRIVATE tests/support)
  target_compile_definitions(action_text_command_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_text_command COMMAND action_text_command_test)

  add_executable(action_text_command_probe
    tests/support/action_text_command_probe.cpp)
  target_link_libraries(action_text_command_probe PRIVATE caocao_core)
  target_include_directories(action_text_command_probe PRIVATE tests/support)

  add_executable(action_region_reset_command_test
    tests/action_region_reset_command_test.cpp)
  target_link_libraries(action_region_reset_command_test PRIVATE caocao_core)
  target_include_directories(action_region_reset_command_test PRIVATE
    tests/support)
  target_compile_definitions(action_region_reset_command_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_region_reset_command
    COMMAND action_region_reset_command_test)

  add_executable(action_region_reset_command_probe
    tests/support/action_region_reset_command_probe.cpp)
  target_link_libraries(action_region_reset_command_probe PRIVATE caocao_core)
  target_include_directories(action_region_reset_command_probe PRIVATE
    tests/support)

  add_executable(unit_action_record_initialization_test
    tests/unit_action_record_initialization_test.cpp)
  target_link_libraries(unit_action_record_initialization_test
    PRIVATE caocao_core)
  target_include_directories(unit_action_record_initialization_test PRIVATE
    tests/support)
  target_compile_definitions(unit_action_record_initialization_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME unit_action_record_initialization
    COMMAND unit_action_record_initialization_test)

  add_executable(unit_action_record_initialization_probe
    tests/support/unit_action_record_initialization_probe.cpp)
  target_link_libraries(unit_action_record_initialization_probe
    PRIVATE caocao_core)
  target_include_directories(unit_action_record_initialization_probe PRIVATE
    tests/support)

  add_executable(unit_action_growth_test
    tests/unit_action_growth_test.cpp)
  target_link_libraries(unit_action_growth_test PRIVATE caocao_core)
  target_include_directories(unit_action_growth_test PRIVATE tests/support)
  target_compile_definitions(unit_action_growth_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME unit_action_growth COMMAND unit_action_growth_test)

  add_executable(unit_action_growth_probe
    tests/support/unit_action_growth_probe.cpp)
  target_link_libraries(unit_action_growth_probe PRIVATE caocao_core)
  target_include_directories(unit_action_growth_probe PRIVATE tests/support)

  add_executable(unit_position_marker_test
    tests/unit_position_marker_test.cpp)
  target_link_libraries(unit_position_marker_test PRIVATE caocao_core)
  target_include_directories(unit_position_marker_test PRIVATE tests/support)
  target_compile_definitions(unit_position_marker_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME unit_position_marker COMMAND unit_position_marker_test)

  add_executable(unit_position_marker_probe
    tests/support/unit_position_marker_probe.cpp)
  target_link_libraries(unit_position_marker_probe PRIVATE caocao_core)
  target_include_directories(unit_position_marker_probe PRIVATE tests/support)

  add_executable(battle_phase_cycle_test
    tests/battle_phase_cycle_test.cpp)
  target_link_libraries(battle_phase_cycle_test PRIVATE caocao_core)
  target_include_directories(battle_phase_cycle_test PRIVATE tests/support)
  target_compile_definitions(battle_phase_cycle_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME battle_phase_cycle COMMAND battle_phase_cycle_test)

  add_executable(battle_phase_cycle_probe
    tests/support/battle_phase_cycle_probe.cpp)
  target_link_libraries(battle_phase_cycle_probe PRIVATE caocao_core)
  target_include_directories(battle_phase_cycle_probe PRIVATE tests/support)

  add_executable(active_battle_round_test
    tests/active_battle_round_test.cpp)
  target_link_libraries(active_battle_round_test PRIVATE caocao_core)
  target_include_directories(active_battle_round_test PRIVATE tests/support)
  target_compile_definitions(active_battle_round_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME active_battle_round COMMAND active_battle_round_test)

  add_executable(active_battle_round_probe
    tests/support/active_battle_round_probe.cpp)
  target_link_libraries(active_battle_round_probe PRIVATE caocao_core)
  target_include_directories(active_battle_round_probe PRIVATE tests/support)

  add_executable(battle_side_round_test tests/battle_side_round_test.cpp)
  target_link_libraries(battle_side_round_test PRIVATE caocao_core)
  target_include_directories(battle_side_round_test PRIVATE tests/support)
  target_compile_definitions(battle_side_round_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME battle_side_round COMMAND battle_side_round_test)

  add_executable(battle_side_round_probe
    tests/support/battle_side_round_probe.cpp)
  target_link_libraries(battle_side_round_probe PRIVATE caocao_core)
  target_include_directories(battle_side_round_probe PRIVATE tests/support)

  add_executable(fresh_game_session_test tests/fresh_game_session_test.cpp)
  target_link_libraries(fresh_game_session_test PRIVATE caocao_core)
  target_include_directories(fresh_game_session_test PRIVATE tests/support)
  target_compile_definitions(fresh_game_session_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME fresh_game_session COMMAND fresh_game_session_test)

  add_executable(fresh_game_session_probe
    tests/support/fresh_game_session_probe.cpp)
  target_link_libraries(fresh_game_session_probe PRIVATE caocao_core)
  target_include_directories(fresh_game_session_probe PRIVATE tests/support)

  add_executable(saved_game_session_test tests/saved_game_session_test.cpp)
  target_link_libraries(saved_game_session_test PRIVATE caocao_core)
  target_include_directories(saved_game_session_test PRIVATE tests/support)
  target_compile_definitions(saved_game_session_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME saved_game_session COMMAND saved_game_session_test)

  add_executable(saved_game_session_probe
    tests/support/saved_game_session_probe.cpp)
  target_link_libraries(saved_game_session_probe PRIVATE caocao_core)
  target_include_directories(saved_game_session_probe PRIVATE tests/support)

  add_executable(item_use_presentation_test
    tests/item_use_presentation_test.cpp)
  target_link_libraries(item_use_presentation_test PRIVATE caocao_core)
  target_include_directories(item_use_presentation_test PRIVATE tests/support)
  target_compile_definitions(item_use_presentation_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME item_use_presentation COMMAND item_use_presentation_test)

  add_executable(item_use_presentation_probe
    tests/support/item_use_presentation_probe.cpp)
  target_link_libraries(item_use_presentation_probe PRIVATE caocao_core)
  target_include_directories(item_use_presentation_probe PRIVATE tests/support)

  add_executable(session_dialog_message_test
    tests/session_dialog_message_test.cpp)
  target_link_libraries(session_dialog_message_test PRIVATE caocao_core)
  target_include_directories(session_dialog_message_test PRIVATE tests/support)
  target_compile_definitions(session_dialog_message_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME session_dialog_message COMMAND session_dialog_message_test)

  add_executable(session_dialog_message_probe
    tests/support/session_dialog_message_probe.cpp)
  target_link_libraries(session_dialog_message_probe PRIVATE caocao_core)
  target_include_directories(session_dialog_message_probe PRIVATE tests/support)

  add_executable(session_dialog_selection_test
    tests/session_dialog_selection_test.cpp)
  target_link_libraries(session_dialog_selection_test PRIVATE caocao_core)
  target_include_directories(session_dialog_selection_test PRIVATE tests/support)
  target_compile_definitions(session_dialog_selection_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME session_dialog_selection COMMAND session_dialog_selection_test)

  add_executable(session_dialog_selection_probe
    tests/support/session_dialog_selection_probe.cpp)
  target_link_libraries(session_dialog_selection_probe PRIVATE caocao_core)
  target_include_directories(session_dialog_selection_probe PRIVATE tests/support)

  add_executable(session_input_message_test
    tests/session_input_message_test.cpp)
  target_link_libraries(session_input_message_test PRIVATE caocao_core)
  target_include_directories(session_input_message_test PRIVATE tests/support)
  target_compile_definitions(session_input_message_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME session_input_message COMMAND session_input_message_test)

  add_executable(session_input_message_probe
    tests/support/session_input_message_probe.cpp)
  target_link_libraries(session_input_message_probe PRIVATE caocao_core)
  target_include_directories(session_input_message_probe PRIVATE tests/support)

  add_executable(action_unit_commit_command_test
    tests/action_unit_commit_command_test.cpp)
  target_link_libraries(action_unit_commit_command_test PRIVATE caocao_core)
  target_include_directories(action_unit_commit_command_test PRIVATE
    tests/support)
  target_compile_definitions(action_unit_commit_command_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_commit_command
    COMMAND action_unit_commit_command_test)

  add_executable(action_unit_commit_command_probe
    tests/support/action_unit_commit_command_probe.cpp)
  target_link_libraries(action_unit_commit_command_probe PRIVATE caocao_core)
  target_include_directories(action_unit_commit_command_probe PRIVATE
    tests/support)

  add_executable(action_status_dispatch_probe
    tests/support/action_status_dispatch_probe.cpp)
  target_link_libraries(action_status_dispatch_probe PRIVATE caocao_core)
  target_include_directories(action_status_dispatch_probe
    PRIVATE tests/support)

  add_executable(action_status_text_display_test
    tests/action_status_text_display_test.cpp)
  target_link_libraries(action_status_text_display_test PRIVATE caocao_core)
  target_include_directories(action_status_text_display_test
    PRIVATE tests/support)
  add_test(NAME action_status_text_display
    COMMAND action_status_text_display_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/action_status_text_display.tsv)

  add_executable(action_status_text_display_probe
    tests/support/action_status_text_display_probe.cpp)
  target_link_libraries(action_status_text_display_probe PRIVATE caocao_core)
  target_include_directories(action_status_text_display_probe
    PRIVATE tests/support)

  add_executable(action_unit_facing_update_test
    tests/action_unit_facing_update_test.cpp)
  target_link_libraries(action_unit_facing_update_test PRIVATE caocao_core)
  target_include_directories(action_unit_facing_update_test
    PRIVATE tests/support)
  add_test(NAME action_unit_facing_update
    COMMAND action_unit_facing_update_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/action_unit_facing_update.tsv)

  add_executable(action_unit_facing_update_probe
    tests/support/action_unit_facing_update_probe.cpp)
  target_link_libraries(action_unit_facing_update_probe PRIVATE caocao_core)
  target_include_directories(action_unit_facing_update_probe
    PRIVATE tests/support)

  add_executable(unit_map_position_test tests/unit_map_position_test.cpp)
  target_link_libraries(unit_map_position_test PRIVATE caocao_core)
  target_include_directories(unit_map_position_test PRIVATE tests/support)
  add_test(NAME unit_map_position
    COMMAND unit_map_position_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/unit_map_position.tsv)

  add_executable(unit_map_position_probe
    tests/support/unit_map_position_probe.cpp)
  target_link_libraries(unit_map_position_probe PRIVATE caocao_core)
  target_include_directories(unit_map_position_probe PRIVATE tests/support)

  add_executable(action_unit_image_effect_test
    tests/action_unit_image_effect_test.cpp)
  target_link_libraries(action_unit_image_effect_test PRIVATE caocao_core)
  target_include_directories(action_unit_image_effect_test
    PRIVATE tests/support)
  target_compile_definitions(action_unit_image_effect_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_image_effect
    COMMAND action_unit_image_effect_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/action_unit_image_effect.tsv)

  add_executable(action_unit_image_effect_probe
    tests/support/action_unit_image_effect_probe.cpp)
  target_link_libraries(action_unit_image_effect_probe PRIVATE caocao_core)
  target_include_directories(action_unit_image_effect_probe
    PRIVATE tests/support)

  add_executable(mark_resource_load_test
    tests/mark_resource_load_test.cpp)
  target_link_libraries(mark_resource_load_test PRIVATE caocao_core)
  add_test(NAME mark_resource_load COMMAND mark_resource_load_test)

  add_executable(mark_resource_load_probe
    tests/support/mark_resource_load_probe.cpp)
  target_link_libraries(mark_resource_load_probe PRIVATE caocao_core)

  add_executable(action_status_selection_test
    tests/action_status_selection_test.cpp)
  target_link_libraries(action_status_selection_test PRIVATE caocao_core)
  target_include_directories(action_status_selection_test
    PRIVATE tests/support)
  add_test(NAME action_status_selection
    COMMAND action_status_selection_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/action_status_selection.tsv)

  add_executable(action_status_selection_probe
    tests/support/action_status_selection_probe.cpp)
  target_link_libraries(action_status_selection_probe PRIVATE caocao_core)
  target_include_directories(action_status_selection_probe
    PRIVATE tests/support)

  add_executable(action_status_placement_test
    tests/action_status_placement_test.cpp)
  target_link_libraries(action_status_placement_test PRIVATE caocao_core)
  target_include_directories(action_status_placement_test
    PRIVATE tests/support)
  add_test(NAME action_status_placement
    COMMAND action_status_placement_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/action_status_placement.tsv)

  add_executable(action_status_placement_probe
    tests/support/action_status_placement_probe.cpp)
  target_link_libraries(action_status_placement_probe PRIVATE caocao_core)
  target_include_directories(action_status_placement_probe
    PRIVATE tests/support)

  add_executable(status_marker_test
    tests/status_marker_test.cpp)
  target_link_libraries(status_marker_test PRIVATE caocao_core)
  add_test(NAME status_marker COMMAND status_marker_test)

  add_executable(status_marker_command_probe
    tests/support/status_marker_command_probe.cpp)
  target_link_libraries(status_marker_command_probe PRIVATE caocao_core)
  target_include_directories(status_marker_command_probe
    PRIVATE tests/support)

  add_executable(status_marker_command_test
    tests/status_marker_command_test.cpp)
  target_link_libraries(status_marker_command_test PRIVATE caocao_core)
  target_include_directories(status_marker_command_test
    PRIVATE tests/support)
  target_compile_definitions(status_marker_command_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME status_marker_command
    COMMAND status_marker_command_test)

  add_executable(campaign_transition_event_test
    tests/campaign_transition_event_test.cpp)
  target_link_libraries(campaign_transition_event_test PRIVATE caocao_core)
  add_test(NAME campaign_transition_event
    COMMAND campaign_transition_event_test)

  add_executable(campaign_transition_event_probe
    tests/support/campaign_transition_event_probe.cpp)
  target_link_libraries(campaign_transition_event_probe PRIVATE caocao_core)

  add_executable(campaign_transition_action_restore_test
    tests/campaign_transition_action_restore_test.cpp)
  target_link_libraries(campaign_transition_action_restore_test PRIVATE caocao_core)
  target_include_directories(campaign_transition_action_restore_test PRIVATE tests)
  target_compile_definitions(campaign_transition_action_restore_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME campaign_transition_action_restore
    COMMAND campaign_transition_action_restore_test)

  add_executable(campaign_transition_action_restore_probe
    tests/support/campaign_transition_action_restore_probe.cpp)
  target_link_libraries(campaign_transition_action_restore_probe PRIVATE caocao_core)
  target_include_directories(campaign_transition_action_restore_probe
    PRIVATE tests/support)

  add_executable(special_action_selection_test
    tests/special_action_selection_test.cpp)
  target_link_libraries(special_action_selection_test PRIVATE caocao_core)
  target_include_directories(special_action_selection_test PRIVATE tests)
  target_compile_definitions(special_action_selection_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME special_action_selection
    COMMAND special_action_selection_test)

  add_executable(special_action_selection_probe
    tests/support/special_action_selection_probe.cpp)
  target_link_libraries(special_action_selection_probe PRIVATE caocao_core)
  target_include_directories(special_action_selection_probe
    PRIVATE tests/support)

  add_executable(special_terrain_assembly_test
    tests/special_terrain_assembly_test.cpp)
  target_link_libraries(special_terrain_assembly_test PRIVATE caocao_core)
  target_include_directories(special_terrain_assembly_test PRIVATE tests)
  target_compile_definitions(special_terrain_assembly_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME special_terrain_assembly
    COMMAND special_terrain_assembly_test)

  add_executable(special_terrain_assembly_probe
    tests/support/special_terrain_assembly_probe.cpp)
  target_link_libraries(special_terrain_assembly_probe PRIVATE caocao_core)
  target_include_directories(special_terrain_assembly_probe
    PRIVATE tests/support)

  add_executable(unit_detail_dialog_population_test
    tests/unit_detail_dialog_population_test.cpp)
  target_link_libraries(unit_detail_dialog_population_test PRIVATE caocao_core)
  target_include_directories(unit_detail_dialog_population_test PRIVATE tests)
  target_compile_definitions(unit_detail_dialog_population_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME unit_detail_dialog_population
    COMMAND unit_detail_dialog_population_test)

  add_executable(unit_detail_dialog_population_probe
    tests/support/unit_detail_dialog_population_probe.cpp)
  target_link_libraries(unit_detail_dialog_population_probe PRIVATE caocao_core)
  target_include_directories(unit_detail_dialog_population_probe
    PRIVATE tests/support)

  add_executable(session_lifecycle_cleanup_test
    tests/session_lifecycle_cleanup_test.cpp)
  target_link_libraries(session_lifecycle_cleanup_test PRIVATE caocao_core)
  target_include_directories(session_lifecycle_cleanup_test PRIVATE tests)
  target_compile_definitions(session_lifecycle_cleanup_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME session_lifecycle_cleanup
    COMMAND session_lifecycle_cleanup_test)

  add_executable(session_lifecycle_cleanup_probe
    tests/support/session_lifecycle_cleanup_probe.cpp)
  target_link_libraries(session_lifecycle_cleanup_probe PRIVATE caocao_core)
  target_include_directories(session_lifecycle_cleanup_probe
    PRIVATE tests/support)

  add_executable(battle_phase_state_machine_test
    tests/battle_phase_state_machine_test.cpp)
  target_link_libraries(battle_phase_state_machine_test PRIVATE caocao_core)
  target_include_directories(battle_phase_state_machine_test PRIVATE tests)
  target_compile_definitions(battle_phase_state_machine_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME battle_phase_state_machine
    COMMAND battle_phase_state_machine_test)

  add_executable(battle_phase_state_machine_probe
    tests/support/battle_phase_state_machine_probe.cpp)
  target_link_libraries(battle_phase_state_machine_probe PRIVATE caocao_core)
  target_include_directories(battle_phase_state_machine_probe
    PRIVATE tests/support)

  add_executable(battle_unit_selection_test
    tests/battle_unit_selection_test.cpp)
  target_link_libraries(battle_unit_selection_test PRIVATE caocao_core)
  target_include_directories(battle_unit_selection_test PRIVATE tests)
  target_compile_definitions(battle_unit_selection_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME battle_unit_selection
    COMMAND battle_unit_selection_test)

  add_executable(battle_unit_selection_probe
    tests/support/battle_unit_selection_probe.cpp)
  target_link_libraries(battle_unit_selection_probe PRIVATE caocao_core)
  target_include_directories(battle_unit_selection_probe
    PRIVATE tests/support)

  add_executable(side_unit_damage_test
    tests/side_unit_damage_test.cpp)
  target_link_libraries(side_unit_damage_test PRIVATE caocao_core)
  target_include_directories(side_unit_damage_test PRIVATE tests)
  target_compile_definitions(side_unit_damage_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME side_unit_damage
    COMMAND side_unit_damage_test)

  add_executable(side_unit_damage_probe
    tests/support/side_unit_damage_probe.cpp)
  target_link_libraries(side_unit_damage_probe PRIVATE caocao_core)
  target_include_directories(side_unit_damage_probe
    PRIVATE tests/support)

  add_executable(display_format_state_test
    tests/display_format_state_test.cpp)
  target_link_libraries(display_format_state_test PRIVATE caocao_core)
  target_include_directories(display_format_state_test PRIVATE tests)
  target_compile_definitions(display_format_state_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME display_format_state
    COMMAND display_format_state_test)

  add_executable(display_format_state_probe
    tests/support/display_format_state_probe.cpp)
  target_link_libraries(display_format_state_probe PRIVATE caocao_core)
  target_include_directories(display_format_state_probe
    PRIVATE tests/support)

  add_executable(display_capability_state_test
    tests/display_capability_state_test.cpp)
  target_link_libraries(display_capability_state_test PRIVATE caocao_core)
  target_include_directories(display_capability_state_test PRIVATE tests)
  target_compile_definitions(display_capability_state_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME display_capability_state
    COMMAND display_capability_state_test)

  add_executable(display_capability_state_probe
    tests/support/display_capability_state_probe.cpp)
  target_link_libraries(display_capability_state_probe PRIVATE caocao_core)
  target_include_directories(display_capability_state_probe
    PRIVATE tests/support)

  add_executable(scene_status_selection_update_test
    tests/scene_status_selection_update_test.cpp)
  target_link_libraries(scene_status_selection_update_test PRIVATE caocao_core)
  target_include_directories(scene_status_selection_update_test PRIVATE tests)
  target_compile_definitions(scene_status_selection_update_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME scene_status_selection_update
    COMMAND scene_status_selection_update_test)

  add_executable(scene_status_selection_update_probe
    tests/support/scene_status_selection_update_probe.cpp)
  target_link_libraries(scene_status_selection_update_probe PRIVATE caocao_core)
  target_include_directories(scene_status_selection_update_probe
    PRIVATE tests/support)

  add_executable(status_record_cursor_selection_test
    tests/status_record_cursor_selection_test.cpp)
  target_link_libraries(status_record_cursor_selection_test PRIVATE caocao_core)
  target_include_directories(status_record_cursor_selection_test PRIVATE tests)
  target_compile_definitions(status_record_cursor_selection_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME status_record_cursor_selection
    COMMAND status_record_cursor_selection_test)

  add_executable(status_record_cursor_selection_probe
    tests/support/status_record_cursor_selection_probe.cpp)
  target_link_libraries(status_record_cursor_selection_probe
    PRIVATE caocao_core)
  target_include_directories(status_record_cursor_selection_probe
    PRIVATE tests/support)

  add_executable(owner_message_box_test
    tests/owner_message_box_test.cpp)
  target_link_libraries(owner_message_box_test PRIVATE caocao_core)
  target_include_directories(owner_message_box_test PRIVATE tests)
  target_compile_definitions(owner_message_box_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME owner_message_box COMMAND owner_message_box_test)

  add_executable(owner_message_box_probe
    tests/support/owner_message_box_probe.cpp)
  target_link_libraries(owner_message_box_probe PRIVATE caocao_core)
  target_include_directories(owner_message_box_probe PRIVATE tests/support)

  add_executable(koeicda_crt_message_box_test
    tests/koeicda_crt_message_box_test.cpp)
  target_link_libraries(koeicda_crt_message_box_test PRIVATE caocao_core)
  target_include_directories(koeicda_crt_message_box_test PRIVATE tests)
  target_compile_definitions(koeicda_crt_message_box_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME koeicda_crt_message_box
    COMMAND koeicda_crt_message_box_test)

  add_executable(koeicda_crt_message_box_probe
    tests/support/koeicda_crt_message_box_probe.cpp)
  target_link_libraries(koeicda_crt_message_box_probe PRIVATE caocao_core)
  target_include_directories(koeicda_crt_message_box_probe
    PRIVATE tests/support)

  add_executable(koeicda_realloc_probe
    tests/support/koeicda_realloc_probe.cpp)
  target_link_libraries(koeicda_realloc_probe PRIVATE caocao_core)
  target_include_directories(koeicda_realloc_probe PRIVATE tests/support)

  add_executable(koeicda_realloc_test
    tests/koeicda_realloc_test.cpp)
  target_link_libraries(koeicda_realloc_test PRIVATE caocao_core)
  target_include_directories(koeicda_realloc_test PRIVATE tests/support)
  add_test(NAME koeicda_realloc
    COMMAND koeicda_realloc_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/koeicda_realloc.tsv)

  add_executable(koeicda_stack_probe_test
    tests/koeicda_stack_probe_test.cpp)
  target_link_libraries(koeicda_stack_probe_test PRIVATE caocao_core)
  add_test(NAME koeicda_stack_probe
    COMMAND koeicda_stack_probe_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/koeicda_stack_probe.tsv)

  add_executable(koeicda_stack_probe_probe
    tests/support/koeicda_stack_probe_probe.cpp)
  target_link_libraries(koeicda_stack_probe_probe PRIVATE caocao_core)

  add_executable(koeicda_thread_record_test
    tests/koeicda_thread_record_test.cpp)
  target_link_libraries(koeicda_thread_record_test PRIVATE caocao_core)
  target_include_directories(koeicda_thread_record_test PRIVATE tests/support)
  add_test(NAME koeicda_thread_record
    COMMAND koeicda_thread_record_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/koeicda_thread_record.tsv)

  add_executable(koeicda_thread_record_probe
    tests/support/koeicda_thread_record_probe.cpp)
  target_link_libraries(koeicda_thread_record_probe PRIVATE caocao_core)
  target_include_directories(koeicda_thread_record_probe PRIVATE tests/support)

  add_executable(koeicda_multithreading_test
    tests/koeicda_multithreading_test.cpp)
  target_link_libraries(koeicda_multithreading_test PRIVATE caocao_core)
  target_include_directories(koeicda_multithreading_test PRIVATE tests/support)
  add_test(NAME koeicda_multithreading
    COMMAND koeicda_multithreading_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/koeicda_multithreading.tsv)

  add_executable(koeicda_multithreading_probe
    tests/support/koeicda_multithreading_probe.cpp)
  target_link_libraries(koeicda_multithreading_probe PRIVATE caocao_core)
  target_include_directories(koeicda_multithreading_probe PRIVATE tests/support)

  add_executable(koeicda_security_error_test
    tests/koeicda_security_error_test.cpp)
  target_link_libraries(koeicda_security_error_test PRIVATE caocao_core)
  target_include_directories(koeicda_security_error_test PRIVATE tests/support)
  add_test(NAME koeicda_security_error
    COMMAND koeicda_security_error_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/koeicda_security_error.tsv)

  add_executable(koeicda_security_error_probe
    tests/support/koeicda_security_error_probe.cpp)
  target_link_libraries(koeicda_security_error_probe PRIVATE caocao_core)
  target_include_directories(koeicda_security_error_probe PRIVATE tests/support)

  add_executable(koeicda_environment_strings_test
    tests/koeicda_environment_strings_test.cpp)
  target_link_libraries(koeicda_environment_strings_test PRIVATE caocao_core)
  target_include_directories(koeicda_environment_strings_test PRIVATE tests/support)
  add_test(NAME koeicda_environment_strings
    COMMAND koeicda_environment_strings_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/koeicda_environment_strings.tsv)

  add_executable(koeicda_environment_strings_probe
    tests/support/koeicda_environment_strings_probe.cpp)
  target_link_libraries(koeicda_environment_strings_probe PRIVATE caocao_core)
  target_include_directories(koeicda_environment_strings_probe PRIVATE tests/support)

  add_executable(koeicda_command_line_test
    tests/koeicda_command_line_test.cpp)
  target_link_libraries(koeicda_command_line_test PRIVATE caocao_core)
  target_include_directories(koeicda_command_line_test PRIVATE tests/support)
  add_test(NAME koeicda_command_line
    COMMAND koeicda_command_line_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/command_line_tokenizer.tsv)

  add_executable(koeicda_command_line_probe
    tests/support/koeicda_command_line_probe.cpp)
  target_link_libraries(koeicda_command_line_probe PRIVATE caocao_core)
  target_include_directories(koeicda_command_line_probe PRIVATE tests/support)

  add_executable(koeicda_setargv_test
    tests/koeicda_setargv_test.cpp)
  target_link_libraries(koeicda_setargv_test PRIVATE caocao_core)
  target_include_directories(koeicda_setargv_test PRIVATE tests/support)
  add_test(NAME koeicda_setargv
    COMMAND koeicda_setargv_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/koeicda_setargv.tsv)

  add_executable(koeicda_setargv_probe
    tests/support/koeicda_setargv_probe.cpp)
  target_link_libraries(koeicda_setargv_probe PRIVATE caocao_core)
  target_include_directories(koeicda_setargv_probe PRIVATE tests/support)

  add_executable(koeicda_stack_overflow_test
    tests/koeicda_stack_overflow_test.cpp)
  target_link_libraries(koeicda_stack_overflow_test PRIVATE caocao_core)
  target_include_directories(koeicda_stack_overflow_test PRIVATE tests/support)
  add_test(NAME koeicda_stack_overflow
    COMMAND koeicda_stack_overflow_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/koeicda_stack_overflow.tsv)

  add_executable(koeicda_stack_overflow_probe
    tests/support/koeicda_stack_overflow_probe.cpp)
  target_link_libraries(koeicda_stack_overflow_probe PRIVATE caocao_core)
  target_include_directories(koeicda_stack_overflow_probe PRIVATE tests/support)

  add_executable(koeicda_exit_test
    tests/koeicda_exit_test.cpp)
  target_link_libraries(koeicda_exit_test PRIVATE caocao_core)
  target_include_directories(koeicda_exit_test PRIVATE tests/support)
  add_test(NAME koeicda_exit
    COMMAND koeicda_exit_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/koeicda_exit.tsv)

  add_executable(koeicda_exit_probe
    tests/support/koeicda_exit_probe.cpp)
  target_link_libraries(koeicda_exit_probe PRIVATE caocao_core)
  target_include_directories(koeicda_exit_probe PRIVATE tests/support)

  add_executable(koeicda_crt_init_test
    tests/koeicda_crt_init_test.cpp)
  target_link_libraries(koeicda_crt_init_test PRIVATE caocao_core)
  target_include_directories(koeicda_crt_init_test PRIVATE tests/support)
  add_test(NAME koeicda_crt_init
    COMMAND koeicda_crt_init_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/koeicda_crt_init.tsv)

  add_executable(koeicda_crt_init_probe
    tests/support/koeicda_crt_init_probe.cpp)
  target_link_libraries(koeicda_crt_init_probe PRIVATE caocao_core)
  target_include_directories(koeicda_crt_init_probe PRIVATE tests/support)

  add_executable(koeicda_dll_main_crt_startup_test
    tests/koeicda_dll_main_crt_startup_test.cpp)
  target_link_libraries(koeicda_dll_main_crt_startup_test PRIVATE caocao_core)
  target_include_directories(koeicda_dll_main_crt_startup_test PRIVATE tests/support)
  add_test(NAME koeicda_dll_main_crt_startup
    COMMAND koeicda_dll_main_crt_startup_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/koeicda_dll_main_crt_startup.tsv)

  add_executable(koeicda_dll_main_crt_startup_probe
    tests/support/koeicda_dll_main_crt_startup_probe.cpp)
  target_link_libraries(koeicda_dll_main_crt_startup_probe PRIVATE caocao_core)
  target_include_directories(koeicda_dll_main_crt_startup_probe PRIVATE tests/support)

  add_executable(koeicda_io_init_test tests/koeicda_io_init_test.cpp)
  target_link_libraries(koeicda_io_init_test PRIVATE caocao_core)
  target_include_directories(koeicda_io_init_test PRIVATE tests/support)
  add_test(NAME koeicda_io_init
    COMMAND koeicda_io_init_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/koeicda_io_init.tsv)

  add_executable(koeicda_io_init_probe
    tests/support/koeicda_io_init_probe.cpp)
  target_link_libraries(koeicda_io_init_probe PRIVATE caocao_core)
  target_include_directories(koeicda_io_init_probe PRIVATE tests/support)

  add_executable(koeicda_runtime_message_test
    tests/koeicda_runtime_message_test.cpp)
  target_link_libraries(koeicda_runtime_message_test PRIVATE caocao_core)
  target_include_directories(koeicda_runtime_message_test PRIVATE tests/support)
  add_test(NAME koeicda_runtime_message
    COMMAND koeicda_runtime_message_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/koeicda_runtime_message.tsv)

  add_executable(koeicda_runtime_message_probe
    tests/support/koeicda_runtime_message_probe.cpp)
  target_link_libraries(koeicda_runtime_message_probe PRIVATE caocao_core)
  target_include_directories(koeicda_runtime_message_probe PRIVATE tests/support)

  add_executable(koeicda_exception_filter_test
    tests/koeicda_exception_filter_test.cpp)
  target_link_libraries(koeicda_exception_filter_test PRIVATE caocao_core)
  target_include_directories(koeicda_exception_filter_test PRIVATE tests/support)
  target_compile_definitions(koeicda_exception_filter_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME koeicda_exception_filter
    COMMAND koeicda_exception_filter_test)

  add_executable(koeicda_exception_filter_probe
    tests/support/koeicda_exception_filter_probe.cpp)
  target_link_libraries(koeicda_exception_filter_probe PRIVATE caocao_core)
  target_include_directories(koeicda_exception_filter_probe PRIVATE tests/support)

  add_executable(koeicda_convert_code_page_test
    tests/koeicda_convert_code_page_test.cpp)
  target_link_libraries(koeicda_convert_code_page_test PRIVATE caocao_core)
  target_include_directories(koeicda_convert_code_page_test PRIVATE tests/support)
  add_test(NAME koeicda_convert_code_page
    COMMAND koeicda_convert_code_page_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/koeicda_convert_code_page.tsv)

  add_executable(koeicda_convert_code_page_probe
    tests/support/koeicda_convert_code_page_probe.cpp)
  target_link_libraries(koeicda_convert_code_page_probe PRIVATE caocao_core)
  target_include_directories(koeicda_convert_code_page_probe PRIVATE tests/support)

  add_executable(koeicda_get_string_type_a_test
    tests/koeicda_get_string_type_a_test.cpp)
  target_link_libraries(koeicda_get_string_type_a_test PRIVATE caocao_core)
  target_include_directories(koeicda_get_string_type_a_test PRIVATE tests/support)
  add_test(NAME koeicda_get_string_type_a
    COMMAND koeicda_get_string_type_a_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/koeicda_get_string_type_a.tsv)

  add_executable(koeicda_get_string_type_a_probe
    tests/support/koeicda_get_string_type_a_probe.cpp)
  target_link_libraries(koeicda_get_string_type_a_probe PRIVATE caocao_core)
  target_include_directories(koeicda_get_string_type_a_probe PRIVATE tests/support)

  add_executable(koeicda_lcmap_string_a_test
    tests/koeicda_lcmap_string_a_test.cpp)
  target_link_libraries(koeicda_lcmap_string_a_test PRIVATE caocao_core)
  target_include_directories(koeicda_lcmap_string_a_test PRIVATE tests/support)
  add_test(NAME koeicda_lcmap_string_a
    COMMAND koeicda_lcmap_string_a_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/koeicda_lcmap_string_a.tsv)

  add_executable(koeicda_lcmap_string_a_probe
    tests/support/koeicda_lcmap_string_a_probe.cpp)
  target_link_libraries(koeicda_lcmap_string_a_probe PRIVATE caocao_core)
  target_include_directories(koeicda_lcmap_string_a_probe PRIVATE tests/support)

  add_executable(dialog_action_query_test
    tests/dialog_action_query_test.cpp)
  target_link_libraries(dialog_action_query_test PRIVATE caocao_core)
  add_test(NAME dialog_action_query
    COMMAND dialog_action_query_test)

  add_executable(dialog_action_query_differential_test
    tests/dialog_action_query_differential_test.cpp)
  target_link_libraries(dialog_action_query_differential_test PRIVATE caocao_core)
  target_include_directories(dialog_action_query_differential_test
    PRIVATE tests/support)
  target_compile_definitions(dialog_action_query_differential_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_action_query_differential
    COMMAND dialog_action_query_differential_test)

  add_executable(dialog_action_query_probe
    tests/support/dialog_action_query_probe.cpp)
  target_link_libraries(dialog_action_query_probe PRIVATE caocao_core)
  target_include_directories(dialog_action_query_probe PRIVATE tests/support)

  add_executable(sequence_effect_command_test
    tests/sequence_effect_command_test.cpp)
  target_link_libraries(sequence_effect_command_test PRIVATE caocao_core)
  target_include_directories(sequence_effect_command_test
    PRIVATE tests/support)
  add_test(NAME sequence_effect_command
    COMMAND sequence_effect_command_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/sequence_effect_command.tsv)

  add_executable(sequence_effect_command_probe
    tests/support/sequence_effect_command_probe.cpp)
  target_link_libraries(sequence_effect_command_probe PRIVATE caocao_core)
  target_include_directories(sequence_effect_command_probe
    PRIVATE tests/support)

  add_executable(sequence_effect_mutation_test
    tests/sequence_effect_mutation_test.cpp)
  target_link_libraries(sequence_effect_mutation_test PRIVATE caocao_core)
  target_include_directories(sequence_effect_mutation_test
    PRIVATE tests/support)
  add_test(NAME sequence_effect_mutation
    COMMAND sequence_effect_mutation_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/sequence_effect_mutation.tsv)

  add_executable(sequence_effect_mutation_probe
    tests/support/sequence_effect_mutation_probe.cpp)
  target_link_libraries(sequence_effect_mutation_probe PRIVATE caocao_core)
  target_include_directories(sequence_effect_mutation_probe
    PRIVATE tests/support)

  add_executable(sequence_effect_target_reset_test
    tests/sequence_effect_target_reset_test.cpp)
  target_link_libraries(sequence_effect_target_reset_test PRIVATE caocao_core)
  target_include_directories(sequence_effect_target_reset_test
    PRIVATE tests/support)
  add_test(NAME sequence_effect_target_reset
    COMMAND sequence_effect_target_reset_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/sequence_effect_target_reset.tsv)

  add_executable(sequence_effect_target_reset_probe
    tests/support/sequence_effect_target_reset_probe.cpp)
  target_link_libraries(sequence_effect_target_reset_probe PRIVATE caocao_core)
  target_include_directories(sequence_effect_target_reset_probe
    PRIVATE tests/support)

  add_executable(sequence_effect_playback_test
    tests/sequence_effect_playback_test.cpp)
  target_link_libraries(sequence_effect_playback_test PRIVATE caocao_core)
  target_include_directories(sequence_effect_playback_test
    PRIVATE tests/support)
  add_test(NAME sequence_effect_playback
    COMMAND sequence_effect_playback_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/sequence_effect_playback.tsv)

  add_executable(sequence_effect_playback_probe
    tests/support/sequence_effect_playback_probe.cpp)
  target_link_libraries(sequence_effect_playback_probe PRIVATE caocao_core)
  target_include_directories(sequence_effect_playback_probe
    PRIVATE tests/support)

  add_executable(action_unit_attack_sequence_test
    tests/action_unit_attack_sequence_test.cpp)
  target_link_libraries(action_unit_attack_sequence_test PRIVATE caocao_core)
  target_include_directories(action_unit_attack_sequence_test
    PRIVATE tests/support)
  add_test(NAME action_unit_attack_sequence
    COMMAND action_unit_attack_sequence_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/action_unit_attack_sequence.tsv)

  add_executable(action_unit_attack_sequence_probe
    tests/support/action_unit_attack_sequence_probe.cpp)
  target_link_libraries(action_unit_attack_sequence_probe PRIVATE caocao_core)
  target_include_directories(action_unit_attack_sequence_probe
    PRIVATE tests/support)

  add_executable(action_unit_movement_sequence_test
    tests/action_unit_movement_sequence_test.cpp)
  target_link_libraries(action_unit_movement_sequence_test PRIVATE caocao_core)
  target_include_directories(action_unit_movement_sequence_test
    PRIVATE tests/support)
  add_test(NAME action_unit_movement_sequence
    COMMAND action_unit_movement_sequence_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/action_unit_movement_sequence.tsv)

  add_executable(action_unit_movement_sequence_probe
    tests/support/action_unit_movement_sequence_probe.cpp)
  target_link_libraries(action_unit_movement_sequence_probe PRIVATE caocao_core)
  target_include_directories(action_unit_movement_sequence_probe
    PRIVATE tests/support)

  add_executable(positioned_sequence_text_test
    tests/positioned_sequence_text_test.cpp)
  target_link_libraries(positioned_sequence_text_test PRIVATE caocao_core)
  target_include_directories(positioned_sequence_text_test
    PRIVATE tests/support)
  add_test(NAME positioned_sequence_text
    COMMAND positioned_sequence_text_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/positioned_sequence_text.tsv)

  add_executable(positioned_sequence_text_draw_test
    tests/positioned_sequence_text_draw_test.cpp)
  target_link_libraries(positioned_sequence_text_draw_test PRIVATE caocao_core)
  target_include_directories(positioned_sequence_text_draw_test
    PRIVATE tests/support)
  add_test(NAME positioned_sequence_text_draw
    COMMAND positioned_sequence_text_draw_test)

  add_executable(positioned_sequence_text_render_test
    tests/positioned_sequence_text_render_test.cpp)
  target_link_libraries(positioned_sequence_text_render_test PRIVATE caocao_core)
  target_include_directories(positioned_sequence_text_render_test
    PRIVATE tests/support)
  add_test(NAME positioned_sequence_text_render
    COMMAND positioned_sequence_text_render_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/positioned_sequence_text_render.tsv)

  add_executable(positioned_sequence_text_render_probe
    tests/support/positioned_sequence_text_render_probe.cpp)
  target_link_libraries(positioned_sequence_text_render_probe PRIVATE caocao_core)
  target_include_directories(positioned_sequence_text_render_probe
    PRIVATE tests/support)

  add_executable(positioned_sequence_text_probe
    tests/support/positioned_sequence_text_probe.cpp)
  target_link_libraries(positioned_sequence_text_probe PRIVATE caocao_core)
  target_include_directories(positioned_sequence_text_probe
    PRIVATE tests/support)

  add_executable(sequence_text_panel_dispatch_test
    tests/sequence_text_panel_dispatch_test.cpp)
  target_link_libraries(sequence_text_panel_dispatch_test PRIVATE caocao_core)
  target_include_directories(sequence_text_panel_dispatch_test
    PRIVATE tests/support)
  add_test(NAME sequence_text_panel_dispatch
    COMMAND sequence_text_panel_dispatch_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/sequence_text_panel_dispatch.tsv)

  add_executable(sequence_text_panel_dispatch_probe
    tests/support/sequence_text_panel_dispatch_probe.cpp)
  target_link_libraries(sequence_text_panel_dispatch_probe PRIVATE caocao_core)
  target_include_directories(sequence_text_panel_dispatch_probe
    PRIVATE tests/support)

  add_executable(unit_frame_command_dispatch_test
    tests/unit_frame_command_dispatch_test.cpp)
  target_link_libraries(unit_frame_command_dispatch_test PRIVATE caocao_core)
  target_include_directories(unit_frame_command_dispatch_test
    PRIVATE tests/support)
  add_test(NAME unit_frame_command_dispatch
    COMMAND unit_frame_command_dispatch_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/unit_frame_command_dispatch.tsv)

  add_executable(unit_frame_command_dispatch_probe
    tests/support/unit_frame_command_dispatch_probe.cpp)
  target_link_libraries(unit_frame_command_dispatch_probe PRIVATE caocao_core)
  target_include_directories(unit_frame_command_dispatch_probe
    PRIVATE tests/support)

  add_executable(startup_action_text_test
    tests/startup_action_text_test.cpp)
  target_link_libraries(startup_action_text_test PRIVATE caocao_core)
  target_include_directories(startup_action_text_test PRIVATE tests/support)
  add_test(NAME startup_action_text
    COMMAND startup_action_text_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/startup_action_text.tsv)

  add_executable(startup_action_text_probe
    tests/support/startup_action_text_probe.cpp)
  target_link_libraries(startup_action_text_probe PRIVATE caocao_core)
  target_include_directories(startup_action_text_probe PRIVATE tests/support)

  add_executable(campaign_transition_overlay_test
    tests/campaign_transition_overlay_test.cpp)
  target_link_libraries(campaign_transition_overlay_test PRIVATE caocao_core)
  target_include_directories(campaign_transition_overlay_test PRIVATE tests)
  target_compile_definitions(campaign_transition_overlay_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME campaign_transition_overlay
    COMMAND campaign_transition_overlay_test)

  add_executable(campaign_transition_overlay_probe
    tests/support/campaign_transition_overlay_probe.cpp)
  target_link_libraries(campaign_transition_overlay_probe PRIVATE caocao_core)
  target_include_directories(campaign_transition_overlay_probe
    PRIVATE tests/support)

  add_executable(startup_credits_splash_test
    tests/startup_credits_splash_test.cpp)
  target_link_libraries(startup_credits_splash_test PRIVATE caocao_core)
  target_include_directories(startup_credits_splash_test PRIVATE tests)
  add_test(NAME startup_credits_splash
    COMMAND startup_credits_splash_test)

  add_executable(startup_logo_test
    tests/startup_logo_test.cpp)
  target_link_libraries(startup_logo_test PRIVATE caocao_core)
  add_test(NAME startup_logo
    COMMAND startup_logo_test)

  add_executable(startup_logo_text_probe
    tests/support/startup_logo_text_probe.cpp)
  target_link_libraries(startup_logo_text_probe PRIVATE caocao_core)
  target_include_directories(startup_logo_text_probe
    PRIVATE tests/support)

  add_executable(startup_logo_frame_probe
    tests/support/startup_logo_frame_probe.cpp)
  target_link_libraries(startup_logo_frame_probe PRIVATE caocao_core)
  target_include_directories(startup_logo_frame_probe
    PRIVATE tests/support)

  add_executable(startup_logo_page_probe
    tests/support/startup_logo_page_probe.cpp)
  target_link_libraries(startup_logo_page_probe PRIVATE caocao_core)
  target_include_directories(startup_logo_page_probe
      PRIVATE tests/support)

  add_executable(startup_logo_layout_probe
    tests/support/startup_logo_layout_probe.cpp)
  target_link_libraries(startup_logo_layout_probe PRIVATE caocao_core)
  target_include_directories(startup_logo_layout_probe
      PRIVATE tests/support)

  add_executable(action_transition_initialization_probe
    tests/support/action_transition_initialization_probe.cpp)
  target_link_libraries(action_transition_initialization_probe
    PRIVATE caocao_core)
  target_include_directories(action_transition_initialization_probe
    PRIVATE tests/support)

  add_executable(field_action_start_probe
    tests/support/field_action_start_probe.cpp)
  target_link_libraries(field_action_start_probe PRIVATE caocao_core)
  target_include_directories(field_action_start_probe
    PRIVATE tests/support)

  add_executable(complete_action_unit_update_test
    tests/complete_action_unit_update_test.cpp)
  target_link_libraries(complete_action_unit_update_test PRIVATE caocao_core)
  target_include_directories(complete_action_unit_update_test
    PRIVATE tests/support)
  target_compile_definitions(complete_action_unit_update_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME complete_action_unit_update
    COMMAND complete_action_unit_update_test)

  add_executable(complete_action_unit_update_probe
    tests/support/complete_action_unit_update_probe.cpp)
  target_link_libraries(complete_action_unit_update_probe PRIVATE caocao_core)
  target_include_directories(complete_action_unit_update_probe
    PRIVATE tests/support)

  add_executable(run_startup_interaction_loop_test
    tests/run_startup_interaction_loop_test.cpp)
  target_link_libraries(run_startup_interaction_loop_test PRIVATE caocao_core)
  target_include_directories(run_startup_interaction_loop_test
    PRIVATE tests/support)
  add_test(NAME run_startup_interaction_loop
    COMMAND run_startup_interaction_loop_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/run_startup_interaction_loop.tsv)

  add_executable(run_startup_interaction_loop_probe
    tests/support/run_startup_interaction_loop_probe.cpp)
  target_link_libraries(run_startup_interaction_loop_probe PRIVATE caocao_core)
  target_include_directories(run_startup_interaction_loop_probe
    PRIVATE tests/support)

  add_executable(initialize_action_visual_layout_test
    tests/initialize_action_visual_layout_test.cpp)
  target_link_libraries(initialize_action_visual_layout_test PRIVATE caocao_core)
  target_include_directories(initialize_action_visual_layout_test
    PRIVATE tests/support)
  add_test(NAME initialize_action_visual_layout
    COMMAND initialize_action_visual_layout_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/initialize_action_visual_layout.tsv)

  add_executable(prepare_action_choice_presentation_test
    tests/prepare_action_choice_presentation_test.cpp)
  target_link_libraries(prepare_action_choice_presentation_test
    PRIVATE caocao_core)
  target_include_directories(prepare_action_choice_presentation_test
    PRIVATE tests/support)
  add_test(NAME prepare_action_choice_presentation
    COMMAND prepare_action_choice_presentation_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/prepare_action_choice_presentation.tsv)

  add_executable(prepare_action_choice_presentation_probe
    tests/support/prepare_action_choice_presentation_probe.cpp)
  target_link_libraries(prepare_action_choice_presentation_probe
    PRIVATE caocao_core)
  target_include_directories(prepare_action_choice_presentation_probe
    PRIVATE tests/support)

  add_executable(apply_action_cost_preview_test
    tests/apply_action_cost_preview_test.cpp)
  target_link_libraries(apply_action_cost_preview_test PRIVATE caocao_core)
  target_include_directories(apply_action_cost_preview_test
    PRIVATE tests/support)
  add_test(NAME apply_action_cost_preview
    COMMAND apply_action_cost_preview_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/apply_action_cost_preview.tsv)

  add_executable(apply_action_cost_preview_probe
    tests/support/apply_action_cost_preview_probe.cpp)
  target_link_libraries(apply_action_cost_preview_probe PRIVATE caocao_core)
  target_include_directories(apply_action_cost_preview_probe
    PRIVATE tests/support)

  add_executable(initialize_action_candidate_values_test
    tests/initialize_action_candidate_values_test.cpp)
  target_link_libraries(initialize_action_candidate_values_test
    PRIVATE caocao_core)
  target_include_directories(initialize_action_candidate_values_test
    PRIVATE tests/support)
  add_test(NAME initialize_action_candidate_values
    COMMAND initialize_action_candidate_values_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/initialize_action_candidate_values.tsv)

  add_executable(initialize_action_candidate_values_probe
    tests/support/initialize_action_candidate_values_probe.cpp)
  target_link_libraries(initialize_action_candidate_values_probe
    PRIVATE caocao_core)
  target_include_directories(initialize_action_candidate_values_probe
    PRIVATE tests/support)

  add_executable(initialize_probabilistic_action_candidate_values_test
    tests/initialize_probabilistic_action_candidate_values_test.cpp)
  target_link_libraries(initialize_probabilistic_action_candidate_values_test
    PRIVATE caocao_core)
  target_include_directories(
    initialize_probabilistic_action_candidate_values_test
    PRIVATE tests/support)
  add_test(NAME initialize_probabilistic_action_candidate_values
    COMMAND initialize_probabilistic_action_candidate_values_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/initialize_probabilistic_action_candidate_values.tsv)

  add_executable(initialize_probabilistic_action_candidate_values_probe
    tests/support/initialize_probabilistic_action_candidate_values_probe.cpp)
  target_link_libraries(
    initialize_probabilistic_action_candidate_values_probe
    PRIVATE caocao_core)
  target_include_directories(
    initialize_probabilistic_action_candidate_values_probe
    PRIVATE tests/support)

  add_executable(initialize_scored_probabilistic_action_candidate_values_test
    tests/initialize_scored_probabilistic_action_candidate_values_test.cpp)
  target_link_libraries(
    initialize_scored_probabilistic_action_candidate_values_test
    PRIVATE caocao_core)
  target_include_directories(
    initialize_scored_probabilistic_action_candidate_values_test
    PRIVATE tests/support)
  add_test(NAME initialize_scored_probabilistic_action_candidate_values
    COMMAND initialize_scored_probabilistic_action_candidate_values_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/initialize_scored_probabilistic_action_candidate_values.tsv)

  add_executable(initialize_scored_probabilistic_action_candidate_values_probe
    tests/support/initialize_scored_probabilistic_action_candidate_values_probe.cpp)
  target_link_libraries(
    initialize_scored_probabilistic_action_candidate_values_probe
    PRIVATE caocao_core)
  target_include_directories(
    initialize_scored_probabilistic_action_candidate_values_probe
    PRIVATE tests/support)

  add_executable(initialize_negative_action_candidate_values_test
    tests/initialize_negative_action_candidate_values_test.cpp)
  target_link_libraries(initialize_negative_action_candidate_values_test
    PRIVATE caocao_core)
  target_include_directories(
    initialize_negative_action_candidate_values_test
    PRIVATE tests/support)
  add_test(NAME initialize_negative_action_candidate_values
    COMMAND initialize_negative_action_candidate_values_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/initialize_negative_action_candidate_values.tsv)

  add_executable(initialize_negative_action_candidate_values_probe
    tests/support/initialize_negative_action_candidate_values_probe.cpp)
  target_link_libraries(initialize_negative_action_candidate_values_probe
    PRIVATE caocao_core)
  target_include_directories(initialize_negative_action_candidate_values_probe
    PRIVATE tests/support)

  add_executable(initialize_randomized_action_candidate_values_test
    tests/initialize_randomized_action_candidate_values_test.cpp)
  target_link_libraries(initialize_randomized_action_candidate_values_test
    PRIVATE caocao_core)
  target_include_directories(initialize_randomized_action_candidate_values_test
    PRIVATE tests/support)
  add_test(NAME initialize_randomized_action_candidate_values
    COMMAND initialize_randomized_action_candidate_values_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/initialize_randomized_action_candidate_values.tsv)

  add_executable(initialize_randomized_action_candidate_values_probe
    tests/support/initialize_randomized_action_candidate_values_probe.cpp)
  target_link_libraries(initialize_randomized_action_candidate_values_probe
    PRIVATE caocao_core)
  target_include_directories(initialize_randomized_action_candidate_values_probe
    PRIVATE tests/support)

  add_executable(randomized_action_candidate_presentation_test
    tests/randomized_action_candidate_presentation_test.cpp)
  target_link_libraries(randomized_action_candidate_presentation_test
    PRIVATE caocao_core)
  target_include_directories(randomized_action_candidate_presentation_test
    PRIVATE tests/support)
  add_test(NAME randomized_action_candidate_presentation
    COMMAND randomized_action_candidate_presentation_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/randomized_action_candidate_presentation.tsv)

  add_executable(randomized_action_candidate_presentation_probe
    tests/support/randomized_action_candidate_presentation_probe.cpp)
  target_link_libraries(randomized_action_candidate_presentation_probe
    PRIVATE caocao_core)
  target_include_directories(randomized_action_candidate_presentation_probe
    PRIVATE tests/support)

  add_executable(initialize_same_side_action_candidates_test
    tests/initialize_same_side_action_candidates_test.cpp)
  target_link_libraries(initialize_same_side_action_candidates_test
    PRIVATE caocao_core)
  target_include_directories(initialize_same_side_action_candidates_test
    PRIVATE tests/support)
  add_test(NAME initialize_same_side_action_candidates
    COMMAND initialize_same_side_action_candidates_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/initialize_same_side_action_candidates.tsv)

  add_executable(initialize_same_side_action_candidates_probe
    tests/support/initialize_same_side_action_candidates_probe.cpp)
  target_link_libraries(initialize_same_side_action_candidates_probe
    PRIVATE caocao_core)
  target_include_directories(initialize_same_side_action_candidates_probe
    PRIVATE tests/support)

  add_executable(initialize_selected_action_display_test
    tests/initialize_selected_action_display_test.cpp)
  target_link_libraries(initialize_selected_action_display_test
    PRIVATE caocao_core)
  target_include_directories(initialize_selected_action_display_test
    PRIVATE tests/support)
  add_test(NAME initialize_selected_action_display
    COMMAND initialize_selected_action_display_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/initialize_selected_action_display.tsv)

  add_executable(initialize_selected_action_display_probe
    tests/support/initialize_selected_action_display_probe.cpp)
  target_link_libraries(initialize_selected_action_display_probe
    PRIVATE caocao_core)
  target_include_directories(initialize_selected_action_display_probe
    PRIVATE tests/support)

  add_executable(initialize_action_visual_layout_probe
    tests/support/initialize_action_visual_layout_probe.cpp)
  target_link_libraries(initialize_action_visual_layout_probe PRIVATE caocao_core)
  target_include_directories(initialize_action_visual_layout_probe
    PRIVATE tests/support)

  add_executable(initialize_action_slot_layout_test
    tests/initialize_action_slot_layout_test.cpp)
  target_link_libraries(initialize_action_slot_layout_test PRIVATE caocao_core)
  target_include_directories(initialize_action_slot_layout_test
    PRIVATE tests/support)
  add_test(NAME initialize_action_slot_layout
    COMMAND initialize_action_slot_layout_test
      ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/initialize_action_slot_layout.tsv)

  add_executable(initialize_action_slot_layout_probe
    tests/support/initialize_action_slot_layout_probe.cpp)
  target_link_libraries(initialize_action_slot_layout_probe PRIVATE caocao_core)
  target_include_directories(initialize_action_slot_layout_probe
    PRIVATE tests/support)

  add_executable(field_action_dispatch_probe
    tests/support/field_action_dispatch_probe.cpp)
  target_link_libraries(field_action_dispatch_probe PRIVATE caocao_core)
  target_include_directories(field_action_dispatch_probe
    PRIVATE tests/support)

  add_executable(hex_map_surface_probe
    tests/support/hex_map_surface_probe.cpp)
  target_link_libraries(hex_map_surface_probe PRIVATE caocao_core)
  target_include_directories(hex_map_surface_probe
    PRIVATE tests/support)

  add_executable(hex_map_resource_probe
    tests/support/hex_map_resource_probe.cpp)
  target_link_libraries(hex_map_resource_probe PRIVATE caocao_core)
  target_include_directories(hex_map_resource_probe
    PRIVATE tests/support)

  add_executable(viewport_coordinate_probe
    tests/support/viewport_coordinate_probe.cpp)
  target_link_libraries(viewport_coordinate_probe PRIVATE caocao_core)
  target_include_directories(viewport_coordinate_probe
    PRIVATE tests/support)

  add_executable(global_unwind_probe
    tests/support/global_unwind_probe.cpp)
  target_link_libraries(global_unwind_probe PRIVATE caocao_core)
  target_include_directories(global_unwind_probe
    PRIVATE tests/support)

  add_executable(exception_frame_bridge_probe
    tests/support/exception_frame_bridge_probe.cpp)
  target_link_libraries(exception_frame_bridge_probe PRIVATE caocao_core)
  target_include_directories(exception_frame_bridge_probe
    PRIVATE tests/support)

  add_executable(exception_register_bridge_probe
    tests/support/exception_register_bridge_probe.cpp)
  target_link_libraries(exception_register_bridge_probe PRIVATE caocao_core)
  target_include_directories(exception_register_bridge_probe
    PRIVATE tests/support)

  add_executable(exception_call_frame_probe
    tests/support/exception_call_frame_probe.cpp)
  target_link_libraries(exception_call_frame_probe PRIVATE caocao_core)
  target_include_directories(exception_call_frame_probe
    PRIVATE tests/support)

  add_executable(exception_unwind_restore_probe
    tests/support/exception_unwind_restore_probe.cpp)
  target_link_libraries(exception_unwind_restore_probe PRIVATE caocao_core)
  target_include_directories(exception_unwind_restore_probe
    PRIVATE tests/support)

  add_executable(exception_frame_handler_probe
    tests/support/exception_frame_handler_probe.cpp)
  target_link_libraries(exception_frame_handler_probe PRIVATE caocao_core)
  target_include_directories(exception_frame_handler_probe
    PRIVATE tests/support)

  add_executable(ranged_record_lookup_probe
    tests/support/ranged_record_lookup_probe.cpp)
  target_link_libraries(ranged_record_lookup_probe PRIVATE caocao_core)
  target_include_directories(ranged_record_lookup_probe
    PRIVATE tests/support)

  add_executable(local_unwind_probe tests/support/local_unwind_probe.cpp)
  target_link_libraries(local_unwind_probe PRIVATE caocao_core)
  target_include_directories(local_unwind_probe PRIVATE tests/support)

  add_executable(runtime_message_exit_probe
    tests/support/runtime_message_exit_probe.cpp)
  target_link_libraries(runtime_message_exit_probe PRIVATE caocao_core)
  target_include_directories(runtime_message_exit_probe PRIVATE tests/support)

  add_executable(system_message_exit_probe
    tests/support/system_message_exit_probe.cpp)
  target_link_libraries(system_message_exit_probe PRIVATE caocao_core)
  target_include_directories(system_message_exit_probe PRIVATE tests/support)

  add_executable(runtime_exit_notice_probe
    tests/support/runtime_exit_notice_probe.cpp)
  target_link_libraries(runtime_exit_notice_probe PRIVATE caocao_core)
  target_include_directories(runtime_exit_notice_probe PRIVATE tests/support)

  add_executable(scene_state_dispatch_probe
    tests/support/scene_state_dispatch_probe.cpp)
  target_link_libraries(scene_state_dispatch_probe PRIVATE caocao_core)
  target_include_directories(scene_state_dispatch_probe PRIVATE tests/support)

  add_executable(scene_resource_refresh_probe
    tests/support/scene_resource_refresh_probe.cpp)
  target_link_libraries(scene_resource_refresh_probe PRIVATE caocao_core)
  target_include_directories(scene_resource_refresh_probe PRIVATE tests/support)

  add_executable(scene_main_loop_probe
    tests/support/scene_main_loop_probe.cpp)
  target_link_libraries(scene_main_loop_probe PRIVATE caocao_core)
  target_include_directories(scene_main_loop_probe PRIVATE tests/support)

  add_executable(scene_runtime_defaults_test
    tests/scene_runtime_defaults_test.cpp)
  target_link_libraries(scene_runtime_defaults_test PRIVATE caocao_core)
  add_test(NAME scene_runtime_defaults
    COMMAND scene_runtime_defaults_test)

  add_executable(scene_resource_selection_probe
    tests/support/scene_resource_selection_probe.cpp)
  target_link_libraries(scene_resource_selection_probe PRIVATE caocao_core)
  target_include_directories(scene_resource_selection_probe PRIVATE tests/support)

  add_executable(status_record_runtime_placement_probe
    tests/support/status_record_runtime_placement_probe.cpp)
  target_link_libraries(status_record_runtime_placement_probe PRIVATE caocao_core)
  target_include_directories(status_record_runtime_placement_probe
    PRIVATE tests/support)

  add_executable(action_range_cost_map_probe
    tests/support/action_range_cost_map_probe.cpp)
  target_link_libraries(action_range_cost_map_probe PRIVATE caocao_core)
  target_include_directories(action_range_cost_map_probe PRIVATE tests/support)

  add_executable(status_record_word_accessors_probe
    tests/support/status_record_word_accessors_probe.cpp)
  target_link_libraries(status_record_word_accessors_probe PRIVATE caocao_core)
  target_include_directories(status_record_word_accessors_probe
    PRIVATE tests/support)

  add_executable(action_dialog_command_finish_probe
    tests/support/action_dialog_command_finish_probe.cpp)
  target_link_libraries(action_dialog_command_finish_probe PRIVATE caocao_core)
  target_include_directories(action_dialog_command_finish_probe
    PRIVATE tests/support)

  add_executable(current_class_command_fill_probe
    tests/support/current_class_command_fill_probe.cpp)
  target_link_libraries(current_class_command_fill_probe PRIVATE caocao_core)
  target_include_directories(current_class_command_fill_probe
    PRIVATE tests/support)

  add_executable(startup_credits_splash_probe
    tests/support/startup_credits_splash_probe.cpp)
  target_link_libraries(startup_credits_splash_probe PRIVATE caocao_core)
  target_include_directories(startup_credits_splash_probe
    PRIVATE tests/support)

  add_executable(campaign_transition_flow_test
    tests/campaign_transition_flow_test.cpp)
  target_link_libraries(campaign_transition_flow_test PRIVATE caocao_core)
  target_include_directories(campaign_transition_flow_test PRIVATE tests)
  target_compile_definitions(campaign_transition_flow_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME campaign_transition_flow
    COMMAND campaign_transition_flow_test)

  add_executable(campaign_transition_flow_probe
    tests/support/campaign_transition_flow_probe.cpp)
  target_link_libraries(campaign_transition_flow_probe PRIVATE caocao_core)
  target_include_directories(campaign_transition_flow_probe
    PRIVATE tests/support)

  add_executable(campaign_transition_first_page_test
    tests/campaign_transition_first_page_test.cpp)
  target_link_libraries(campaign_transition_first_page_test PRIVATE caocao_core)
  target_include_directories(campaign_transition_first_page_test PRIVATE tests)
  target_compile_definitions(campaign_transition_first_page_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME campaign_transition_first_page
    COMMAND campaign_transition_first_page_test)

  add_executable(campaign_transition_first_page_probe
    tests/support/campaign_transition_first_page_probe.cpp)
  target_link_libraries(campaign_transition_first_page_probe PRIVATE caocao_core)
  target_include_directories(campaign_transition_first_page_probe
    PRIVATE tests/support)

  add_executable(campaign_transition_second_page_test
    tests/campaign_transition_second_page_test.cpp)
  target_link_libraries(campaign_transition_second_page_test PRIVATE caocao_core)
  target_include_directories(campaign_transition_second_page_test PRIVATE tests)
  target_compile_definitions(campaign_transition_second_page_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME campaign_transition_second_page
    COMMAND campaign_transition_second_page_test)

  add_executable(campaign_transition_second_page_probe
    tests/support/campaign_transition_second_page_probe.cpp)
  target_link_libraries(campaign_transition_second_page_probe PRIVATE caocao_core)
  target_include_directories(campaign_transition_second_page_probe
    PRIVATE tests/support)

  add_executable(campaign_transition_third_page_test
    tests/campaign_transition_third_page_test.cpp)
  target_link_libraries(campaign_transition_third_page_test PRIVATE caocao_core)
  target_include_directories(campaign_transition_third_page_test PRIVATE tests)
  target_compile_definitions(campaign_transition_third_page_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME campaign_transition_third_page
    COMMAND campaign_transition_third_page_test)

  add_executable(campaign_transition_third_page_probe
    tests/support/campaign_transition_third_page_probe.cpp)
  target_link_libraries(campaign_transition_third_page_probe PRIVATE caocao_core)
  target_include_directories(campaign_transition_third_page_probe
    PRIVATE tests/support)

  add_executable(campaign_transition_fourth_page_probe
    tests/support/campaign_transition_fourth_page_probe.cpp)
  target_link_libraries(campaign_transition_fourth_page_probe PRIVATE caocao_core)
  target_include_directories(campaign_transition_fourth_page_probe
    PRIVATE tests/support)

  add_executable(campaign_transition_fourth_page_test
    tests/campaign_transition_fourth_page_test.cpp)
  target_link_libraries(campaign_transition_fourth_page_test PRIVATE caocao_core)
  target_include_directories(campaign_transition_fourth_page_test PRIVATE tests)
  target_compile_definitions(campaign_transition_fourth_page_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME campaign_transition_fourth_page
    COMMAND campaign_transition_fourth_page_test)

  add_executable(campaign_transition_initialization_probe
    tests/support/campaign_transition_initialization_probe.cpp)
  target_link_libraries(campaign_transition_initialization_probe
    PRIVATE caocao_core)
  target_include_directories(campaign_transition_initialization_probe
    PRIVATE tests/support)

  add_executable(campaign_transition_initialization_test
    tests/campaign_transition_initialization_test.cpp)
  target_link_libraries(campaign_transition_initialization_test
    PRIVATE caocao_core)
  target_include_directories(campaign_transition_initialization_test
    PRIVATE tests)
  target_compile_definitions(campaign_transition_initialization_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME campaign_transition_initialization
    COMMAND campaign_transition_initialization_test)

  add_executable(campaign_transition_state_test
    tests/campaign_transition_state_test.cpp)
  target_link_libraries(campaign_transition_state_test
    PRIVATE caocao_core)
  add_test(NAME campaign_transition_state
    COMMAND campaign_transition_state_test)

  add_executable(campaign_transition_followup_actions_probe
    tests/support/campaign_transition_followup_actions_probe.cpp)
  target_link_libraries(campaign_transition_followup_actions_probe
    PRIVATE caocao_core)
  target_include_directories(campaign_transition_followup_actions_probe
    PRIVATE tests/support)

  add_executable(campaign_transition_followup_actions_test
    tests/campaign_transition_followup_actions_test.cpp)
  target_link_libraries(campaign_transition_followup_actions_test
    PRIVATE caocao_core)
  target_include_directories(campaign_transition_followup_actions_test
    PRIVATE tests)
  target_compile_definitions(campaign_transition_followup_actions_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME campaign_transition_followup_actions
    COMMAND campaign_transition_followup_actions_test)

  add_executable(campaign_transition_request_probe
    tests/support/campaign_transition_request_probe.cpp)
  target_link_libraries(campaign_transition_request_probe
    PRIVATE caocao_core)
  target_include_directories(campaign_transition_request_probe
    PRIVATE tests/support)

  add_executable(campaign_transition_request_test
    tests/campaign_transition_request_test.cpp)
  target_link_libraries(campaign_transition_request_test
    PRIVATE caocao_core)
  target_include_directories(campaign_transition_request_test
    PRIVATE tests/support)
  target_compile_definitions(campaign_transition_request_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME campaign_transition_request
    COMMAND campaign_transition_request_test)

  add_executable(action_dialog_entry_helpers_probe
    tests/support/action_dialog_entry_helpers_probe.cpp)
  target_link_libraries(action_dialog_entry_helpers_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_entry_helpers_probe
    PRIVATE tests/support)

  add_executable(action_dialog_entry_helpers_test
    tests/action_dialog_entry_helpers_test.cpp)
  target_link_libraries(action_dialog_entry_helpers_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_entry_helpers_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_entry_helpers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_entry_helpers
    COMMAND action_dialog_entry_helpers_test)

  add_executable(action_dialog_selection_dispatch_probe
    tests/support/action_dialog_selection_dispatch_probe.cpp)
  target_link_libraries(action_dialog_selection_dispatch_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_selection_dispatch_probe
    PRIVATE tests/support)

  add_executable(action_dialog_selection_dispatch_test
    tests/action_dialog_selection_dispatch_test.cpp)
  target_link_libraries(action_dialog_selection_dispatch_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_selection_dispatch_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_selection_dispatch_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_selection_dispatch
    COMMAND action_dialog_selection_dispatch_test)

  add_executable(action_dialog_selection_visuals_probe
    tests/support/action_dialog_selection_visuals_probe.cpp)
  target_link_libraries(action_dialog_selection_visuals_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_selection_visuals_probe
    PRIVATE tests/support)

  add_executable(action_dialog_selection_visuals_test
    tests/action_dialog_selection_visuals_test.cpp)
  target_link_libraries(action_dialog_selection_visuals_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_selection_visuals_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_selection_visuals_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_selection_visuals
    COMMAND action_dialog_selection_visuals_test)

  add_executable(action_dialog_mode_toggle_probe
    tests/support/action_dialog_mode_toggle_probe.cpp)
  target_link_libraries(action_dialog_mode_toggle_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_mode_toggle_probe
    PRIVATE tests/support)

  add_executable(action_dialog_mode_toggle_test
    tests/action_dialog_mode_toggle_test.cpp)
  target_link_libraries(action_dialog_mode_toggle_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_mode_toggle_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_mode_toggle_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_mode_toggle
    COMMAND action_dialog_mode_toggle_test)

  add_executable(action_dialog_visibility_mode_probe
    tests/support/action_dialog_visibility_mode_probe.cpp)
  target_link_libraries(action_dialog_visibility_mode_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_visibility_mode_probe
    PRIVATE tests/support)

  add_executable(action_dialog_visibility_mode_test
    tests/action_dialog_visibility_mode_test.cpp)
  target_link_libraries(action_dialog_visibility_mode_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_visibility_mode_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_visibility_mode_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_visibility_mode
    COMMAND action_dialog_visibility_mode_test)

  add_executable(action_dialog_initialization_probe
    tests/support/action_dialog_initialization_probe.cpp)
  target_link_libraries(action_dialog_initialization_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_initialization_probe
    PRIVATE tests/support)

  add_executable(action_dialog_initialization_test
    tests/action_dialog_initialization_test.cpp)
  target_link_libraries(action_dialog_initialization_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_initialization_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_initialization_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_initialization
    COMMAND action_dialog_initialization_test)

  add_executable(action_dialog_sizing_probe
    tests/support/action_dialog_sizing_probe.cpp)
  target_link_libraries(action_dialog_sizing_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_sizing_probe
    PRIVATE tests/support)

  add_executable(action_dialog_sizing_test
    tests/action_dialog_sizing_test.cpp)
  target_link_libraries(action_dialog_sizing_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_sizing_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_sizing_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_sizing
    COMMAND action_dialog_sizing_test)

  add_executable(action_dialog_reset_probe
    tests/support/action_dialog_reset_probe.cpp)
  target_link_libraries(action_dialog_reset_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_reset_probe
    PRIVATE tests/support)

  add_executable(action_dialog_reset_test
    tests/action_dialog_reset_test.cpp)
  target_link_libraries(action_dialog_reset_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_reset_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_reset_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_reset
    COMMAND action_dialog_reset_test)

  add_executable(action_dialog_paint_probe
    tests/support/action_dialog_paint_probe.cpp)
  target_link_libraries(action_dialog_paint_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_paint_probe
    PRIVATE tests/support)

  add_executable(action_dialog_paint_test
    tests/action_dialog_paint_test.cpp)
  target_link_libraries(action_dialog_paint_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_paint_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_paint_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_paint
    COMMAND action_dialog_paint_test)

  add_executable(action_dialog_finish_probe
    tests/support/action_dialog_finish_probe.cpp)
  target_link_libraries(action_dialog_finish_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_finish_probe
    PRIVATE tests/support)

  add_executable(action_dialog_finish_test
    tests/action_dialog_finish_test.cpp)
  target_link_libraries(action_dialog_finish_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_finish_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_finish_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_finish
    COMMAND action_dialog_finish_test)

  add_executable(action_dialog_detail_probe
    tests/support/action_dialog_detail_probe.cpp)
  target_link_libraries(action_dialog_detail_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_detail_probe
    PRIVATE tests/support)

  add_executable(action_dialog_detail_test
    tests/action_dialog_detail_test.cpp)
  target_link_libraries(action_dialog_detail_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_detail_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_detail_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_detail
    COMMAND action_dialog_detail_test)

  add_executable(action_dialog_affordability_probe
    tests/support/action_dialog_affordability_probe.cpp)
  target_link_libraries(action_dialog_affordability_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_affordability_probe
    PRIVATE tests/support)

  add_executable(action_dialog_affordability_test
    tests/action_dialog_affordability_test.cpp)
  target_link_libraries(action_dialog_affordability_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_affordability_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_affordability_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_affordability
    COMMAND action_dialog_affordability_test)

  add_executable(action_dialog_value_initialization_probe
    tests/support/action_dialog_value_initialization_probe.cpp)
  target_link_libraries(action_dialog_value_initialization_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_value_initialization_probe
    PRIVATE tests/support)

  add_executable(action_dialog_value_initialization_test
    tests/action_dialog_value_initialization_test.cpp)
  target_link_libraries(action_dialog_value_initialization_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_value_initialization_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_value_initialization_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_value_initialization
    COMMAND action_dialog_value_initialization_test)

  add_executable(action_dialog_header_initialization_probe
    tests/support/action_dialog_header_initialization_probe.cpp)
  target_link_libraries(action_dialog_header_initialization_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_header_initialization_probe
    PRIVATE tests/support)

  add_executable(action_dialog_header_initialization_test
    tests/action_dialog_header_initialization_test.cpp)
  target_link_libraries(action_dialog_header_initialization_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_header_initialization_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_header_initialization_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_header_initialization
    COMMAND action_dialog_header_initialization_test)

  add_executable(action_dialog_record_refresh_probe
    tests/support/action_dialog_record_refresh_probe.cpp)
  target_link_libraries(action_dialog_record_refresh_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_record_refresh_probe
    PRIVATE tests/support)

  add_executable(action_dialog_record_refresh_test
    tests/action_dialog_record_refresh_test.cpp)
  target_link_libraries(action_dialog_record_refresh_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_record_refresh_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_record_refresh_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_record_refresh
    COMMAND action_dialog_record_refresh_test)

  add_executable(action_dialog_setup_probe
    tests/support/action_dialog_setup_probe.cpp)
  target_link_libraries(action_dialog_setup_probe PRIVATE caocao_core)
  target_include_directories(action_dialog_setup_probe
    PRIVATE tests/support)

  add_executable(action_dialog_setup_test
    tests/action_dialog_setup_test.cpp)
  target_link_libraries(action_dialog_setup_test PRIVATE caocao_core)
  target_include_directories(action_dialog_setup_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_setup_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_setup COMMAND action_dialog_setup_test)

  add_executable(class_action_dialog_initialization_probe
    tests/support/class_action_dialog_initialization_probe.cpp)
  target_link_libraries(class_action_dialog_initialization_probe
    PRIVATE caocao_core)
  target_include_directories(class_action_dialog_initialization_probe
    PRIVATE tests/support)

  add_executable(class_action_dialog_initialization_test
    tests/class_action_dialog_initialization_test.cpp)
  target_link_libraries(class_action_dialog_initialization_test
    PRIVATE caocao_core)
  target_include_directories(class_action_dialog_initialization_test
    PRIVATE tests/support)
  target_compile_definitions(class_action_dialog_initialization_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME class_action_dialog_initialization
    COMMAND class_action_dialog_initialization_test)

  add_executable(action_dialog_class_list_probe
    tests/support/action_dialog_class_list_probe.cpp)
  target_link_libraries(action_dialog_class_list_probe PRIVATE caocao_core)
  target_include_directories(action_dialog_class_list_probe
    PRIVATE tests/support)

  add_executable(action_dialog_class_list_test
    tests/action_dialog_class_list_test.cpp)
  target_link_libraries(action_dialog_class_list_test PRIVATE caocao_core)
  target_include_directories(action_dialog_class_list_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_class_list_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_class_list
    COMMAND action_dialog_class_list_test)

  add_executable(action_dialog_class_row_render_probe
    tests/support/action_dialog_class_row_render_probe.cpp)
  target_link_libraries(action_dialog_class_row_render_probe PRIVATE caocao_core)
  target_include_directories(action_dialog_class_row_render_probe
    PRIVATE tests/support)

  add_executable(action_dialog_class_row_render_test
    tests/action_dialog_class_row_render_test.cpp)
  target_link_libraries(action_dialog_class_row_render_test PRIVATE caocao_core)
  target_include_directories(action_dialog_class_row_render_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_class_row_render_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_class_row_render
    COMMAND action_dialog_class_row_render_test)

  add_executable(application_event_dispatch_probe
    tests/support/application_event_dispatch_probe.cpp)
  target_link_libraries(application_event_dispatch_probe PRIVATE caocao_core)
  target_include_directories(application_event_dispatch_probe
    PRIVATE tests/support)

  add_executable(application_event_dispatch_test
    tests/application_event_dispatch_test.cpp)
  target_link_libraries(application_event_dispatch_test PRIVATE caocao_core)
  target_include_directories(application_event_dispatch_test
    PRIVATE tests/support)
  target_compile_definitions(application_event_dispatch_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME application_event_dispatch
    COMMAND application_event_dispatch_test)

  add_executable(formatted_option_selection_probe
    tests/support/formatted_option_selection_probe.cpp)
  target_link_libraries(formatted_option_selection_probe PRIVATE caocao_core)
  target_include_directories(formatted_option_selection_probe
    PRIVATE tests/support)

  add_executable(formatted_option_selection_test
    tests/formatted_option_selection_test.cpp)
  target_link_libraries(formatted_option_selection_test PRIVATE caocao_core)
  target_include_directories(formatted_option_selection_test
    PRIVATE tests/support)
  target_compile_definitions(formatted_option_selection_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME formatted_option_selection
    COMMAND formatted_option_selection_test)

  add_executable(action_parameter_edit_probe
    tests/support/action_parameter_edit_probe.cpp)
  target_link_libraries(action_parameter_edit_probe PRIVATE caocao_core)
  target_include_directories(action_parameter_edit_probe
    PRIVATE tests/support)

  add_executable(action_parameter_edit_test
    tests/action_parameter_edit_test.cpp)
  target_link_libraries(action_parameter_edit_test PRIVATE caocao_core)
  target_include_directories(action_parameter_edit_test
    PRIVATE tests/support)
  target_compile_definitions(action_parameter_edit_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_parameter_edit
    COMMAND action_parameter_edit_test)

  add_executable(action_unit_reset_command_probe
    tests/support/action_unit_reset_command_probe.cpp)
  target_link_libraries(action_unit_reset_command_probe PRIVATE caocao_core)
  target_include_directories(action_unit_reset_command_probe
    PRIVATE tests/support)

  add_executable(action_unit_reset_command_test
    tests/action_unit_reset_command_test.cpp)
  target_link_libraries(action_unit_reset_command_test PRIVATE caocao_core)
  target_include_directories(action_unit_reset_command_test
    PRIVATE tests/support)
  target_compile_definitions(action_unit_reset_command_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_reset_command
    COMMAND action_unit_reset_command_test)

  add_executable(action_unit_placement_command_probe
    tests/support/action_unit_placement_command_probe.cpp)
  target_link_libraries(action_unit_placement_command_probe
    PRIVATE caocao_core)
  target_include_directories(action_unit_placement_command_probe
    PRIVATE tests/support)

  add_executable(action_unit_placement_command_test
    tests/action_unit_placement_command_test.cpp)
  target_link_libraries(action_unit_placement_command_test
    PRIVATE caocao_core)
  target_include_directories(action_unit_placement_command_test
    PRIVATE tests/support)
  target_compile_definitions(action_unit_placement_command_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_placement_command
    COMMAND action_unit_placement_command_test)

  add_executable(action_candidate_choice_command_probe
    tests/support/action_candidate_choice_command_probe.cpp)
  target_link_libraries(action_candidate_choice_command_probe
    PRIVATE caocao_core)
  target_include_directories(action_candidate_choice_command_probe
    PRIVATE tests/support)

  add_executable(action_candidate_choice_command_test
    tests/action_candidate_choice_command_test.cpp)
  target_link_libraries(action_candidate_choice_command_test
    PRIVATE caocao_core)
  target_include_directories(action_candidate_choice_command_test
    PRIVATE tests/support)
  target_compile_definitions(action_candidate_choice_command_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_candidate_choice_command
    COMMAND action_candidate_choice_command_test)

  add_executable(action_candidate_commit_probe
    tests/support/action_candidate_commit_probe.cpp)
  target_link_libraries(action_candidate_commit_probe
    PRIVATE caocao_core)
  target_include_directories(action_candidate_commit_probe
    PRIVATE tests/support)

  add_executable(action_candidate_commit_test
    tests/action_candidate_commit_test.cpp)
  target_link_libraries(action_candidate_commit_test
    PRIVATE caocao_core)
  target_include_directories(action_candidate_commit_test
    PRIVATE tests/support)
  target_compile_definitions(action_candidate_commit_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_candidate_commit
    COMMAND action_candidate_commit_test)

  add_executable(action_candidate_commit_command_integration_test
    tests/action_candidate_commit_command_integration_test.cpp)
  target_link_libraries(action_candidate_commit_command_integration_test
    PRIVATE caocao_core)
  target_include_directories(action_candidate_commit_command_integration_test
    PRIVATE tests/support)
  add_test(NAME action_candidate_commit_command_integration
    COMMAND action_candidate_commit_command_integration_test)

  add_executable(item_use_commit_probe
    tests/support/item_use_commit_probe.cpp)
  target_link_libraries(item_use_commit_probe PRIVATE caocao_core)
  target_include_directories(item_use_commit_probe PRIVATE tests/support)

  add_executable(item_use_commit_test
    tests/item_use_commit_test.cpp)
  target_link_libraries(item_use_commit_test PRIVATE caocao_core)
  target_include_directories(item_use_commit_test PRIVATE tests/support)
  target_compile_definitions(item_use_commit_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME item_use_commit COMMAND item_use_commit_test)

  add_executable(packed_scene_effect_probe
    tests/support/packed_scene_effect_probe.cpp)
  target_link_libraries(packed_scene_effect_probe PRIVATE caocao_core)
  target_include_directories(packed_scene_effect_probe PRIVATE tests/support)

  add_executable(packed_scene_effect_test
    tests/packed_scene_effect_test.cpp)
  target_link_libraries(packed_scene_effect_test PRIVATE caocao_core)
  target_include_directories(packed_scene_effect_test PRIVATE tests/support)
  target_compile_definitions(packed_scene_effect_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME packed_scene_effect COMMAND packed_scene_effect_test)

  add_executable(action_visual_preparation_probe
    tests/support/action_visual_preparation_probe.cpp)
  target_link_libraries(action_visual_preparation_probe PRIVATE caocao_core)
  target_include_directories(action_visual_preparation_probe PRIVATE tests/support)

  add_executable(action_visual_preparation_test
    tests/action_visual_preparation_test.cpp)
  target_link_libraries(action_visual_preparation_test PRIVATE caocao_core)
  target_include_directories(action_visual_preparation_test PRIVATE tests/support)
  target_compile_definitions(action_visual_preparation_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_visual_preparation
    COMMAND action_visual_preparation_test)

  add_executable(action_terrain_edit_command_probe
    tests/support/action_terrain_edit_command_probe.cpp)
  target_link_libraries(action_terrain_edit_command_probe
    PRIVATE caocao_core)
  target_include_directories(action_terrain_edit_command_probe
    PRIVATE tests/support)

  add_executable(action_terrain_edit_command_test
    tests/action_terrain_edit_command_test.cpp)
  target_link_libraries(action_terrain_edit_command_test
    PRIVATE caocao_core)
  target_include_directories(action_terrain_edit_command_test
    PRIVATE tests/support)
  target_compile_definitions(action_terrain_edit_command_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_terrain_edit_command
    COMMAND action_terrain_edit_command_test)

  add_executable(action_unit_blink_command_probe
    tests/support/action_unit_blink_command_probe.cpp)
  target_link_libraries(action_unit_blink_command_probe
    PRIVATE caocao_core)
  target_include_directories(action_unit_blink_command_probe
    PRIVATE tests/support)

  add_executable(action_unit_blink_command_test
    tests/action_unit_blink_command_test.cpp)
  target_link_libraries(action_unit_blink_command_test
    PRIVATE caocao_core)
  target_include_directories(action_unit_blink_command_test
    PRIVATE tests/support)
  target_compile_definitions(action_unit_blink_command_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_blink_command
    COMMAND action_unit_blink_command_test)

  add_executable(action_three_slot_update_command_probe
    tests/support/action_three_slot_update_command_probe.cpp)
  target_link_libraries(action_three_slot_update_command_probe
    PRIVATE caocao_core)
  target_include_directories(action_three_slot_update_command_probe
    PRIVATE tests/support)

  add_executable(action_three_slot_update_command_test
    tests/action_three_slot_update_command_test.cpp)
  target_link_libraries(action_three_slot_update_command_test
    PRIVATE caocao_core)
  target_include_directories(action_three_slot_update_command_test
    PRIVATE tests/support)
  target_compile_definitions(action_three_slot_update_command_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_three_slot_update_command
    COMMAND action_three_slot_update_command_test)

  add_executable(action_unit_progress_command_probe
    tests/support/action_unit_progress_command_probe.cpp)
  target_link_libraries(action_unit_progress_command_probe
    PRIVATE caocao_core)
  target_include_directories(action_unit_progress_command_probe
    PRIVATE tests/support)

  add_executable(action_unit_progress_command_test
    tests/action_unit_progress_command_test.cpp)
  target_link_libraries(action_unit_progress_command_test
    PRIVATE caocao_core)
  target_include_directories(action_unit_progress_command_test
    PRIVATE tests/support)
  target_compile_definitions(action_unit_progress_command_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_progress_command
    COMMAND action_unit_progress_command_test)

  add_executable(action_unit_condition_command_probe
    tests/support/action_unit_condition_command_probe.cpp)
  target_link_libraries(action_unit_condition_command_probe
    PRIVATE caocao_core)
  target_include_directories(action_unit_condition_command_probe
    PRIVATE tests/support)

  add_executable(action_unit_condition_command_test
    tests/action_unit_condition_command_test.cpp)
  target_link_libraries(action_unit_condition_command_test
    PRIVATE caocao_core)
  target_include_directories(action_unit_condition_command_test
    PRIVATE tests/support)
  target_compile_definitions(action_unit_condition_command_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_condition_command
    COMMAND action_unit_condition_command_test)

  add_executable(action_unit_map_entry_command_probe
    tests/support/action_unit_map_entry_command_probe.cpp)
  target_link_libraries(action_unit_map_entry_command_probe
    PRIVATE caocao_core)
  target_include_directories(action_unit_map_entry_command_probe
    PRIVATE tests/support)

  add_executable(action_unit_map_entry_command_test
    tests/action_unit_map_entry_command_test.cpp)
  target_link_libraries(action_unit_map_entry_command_test
    PRIVATE caocao_core)
  target_include_directories(action_unit_map_entry_command_test
    PRIVATE tests/support)
  target_compile_definitions(action_unit_map_entry_command_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_map_entry_command
    COMMAND action_unit_map_entry_command_test)

  add_executable(action_unit_identity_placement_probe
    tests/support/action_unit_identity_placement_probe.cpp)
  target_link_libraries(action_unit_identity_placement_probe
    PRIVATE caocao_core)
  target_include_directories(action_unit_identity_placement_probe
    PRIVATE tests/support)

  add_executable(action_unit_identity_placement_test
    tests/action_unit_identity_placement_test.cpp)
  target_link_libraries(action_unit_identity_placement_test
    PRIVATE caocao_core)
  target_include_directories(action_unit_identity_placement_test
    PRIVATE tests/support)
  target_compile_definitions(action_unit_identity_placement_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_identity_placement
    COMMAND action_unit_identity_placement_test)

  add_executable(action_dialog_command_fill_probe
    tests/support/action_dialog_command_fill_probe.cpp)
  target_link_libraries(action_dialog_command_fill_probe PRIVATE caocao_core)
  target_include_directories(action_dialog_command_fill_probe
    PRIVATE tests/support)

  add_executable(action_dialog_command_fill_test
    tests/action_dialog_command_fill_test.cpp)
  target_link_libraries(action_dialog_command_fill_test PRIVATE caocao_core)
  target_include_directories(action_dialog_command_fill_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_command_fill_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_command_fill
    COMMAND action_dialog_command_fill_test)

  add_executable(action_dialog_record_fill_probe
    tests/support/action_dialog_record_fill_probe.cpp)
  target_link_libraries(action_dialog_record_fill_probe PRIVATE caocao_core)
  target_include_directories(action_dialog_record_fill_probe
    PRIVATE tests/support)

  add_executable(action_dialog_record_fill_test
    tests/action_dialog_record_fill_test.cpp)
  target_link_libraries(action_dialog_record_fill_test PRIVATE caocao_core)
  target_include_directories(action_dialog_record_fill_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_record_fill_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_record_fill
    COMMAND action_dialog_record_fill_test)

  add_executable(action_dialog_class_selection_fill_probe
    tests/support/action_dialog_class_selection_fill_probe.cpp)
  target_link_libraries(action_dialog_class_selection_fill_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_class_selection_fill_probe
    PRIVATE tests/support)

  add_executable(action_dialog_class_selection_fill_test
    tests/action_dialog_class_selection_fill_test.cpp)
  target_link_libraries(action_dialog_class_selection_fill_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_class_selection_fill_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_class_selection_fill_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_class_selection_fill
    COMMAND action_dialog_class_selection_fill_test)

  add_executable(selected_action_dialog_probe
    tests/support/selected_action_dialog_probe.cpp)
  target_link_libraries(selected_action_dialog_probe PRIVATE caocao_core)
  target_include_directories(selected_action_dialog_probe
    PRIVATE tests/support)

  add_executable(selected_action_dialog_test
    tests/selected_action_dialog_test.cpp)
  target_link_libraries(selected_action_dialog_test PRIVATE caocao_core)
  target_include_directories(selected_action_dialog_test
    PRIVATE tests/support)
  target_compile_definitions(selected_action_dialog_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME selected_action_dialog COMMAND selected_action_dialog_test)

  add_executable(action_dialog_role_reset_probe
    tests/support/action_dialog_role_reset_probe.cpp)
  target_link_libraries(action_dialog_role_reset_probe PRIVATE caocao_core)
  target_include_directories(action_dialog_role_reset_probe
    PRIVATE tests/support)

  add_executable(action_dialog_role_reset_test
    tests/action_dialog_role_reset_test.cpp)
  target_link_libraries(action_dialog_role_reset_test PRIVATE caocao_core)
  target_include_directories(action_dialog_role_reset_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_role_reset_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_role_reset
    COMMAND action_dialog_role_reset_test)

  add_executable(action_dialog_record_order_probe
    tests/support/action_dialog_record_order_probe.cpp)
  target_link_libraries(action_dialog_record_order_probe PRIVATE caocao_core)
  target_include_directories(action_dialog_record_order_probe
    PRIVATE tests/support)

  add_executable(action_dialog_record_order_test
    tests/action_dialog_record_order_test.cpp)
  target_link_libraries(action_dialog_record_order_test PRIVATE caocao_core)
  target_include_directories(action_dialog_record_order_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_record_order_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_record_order
    COMMAND action_dialog_record_order_test)

  add_executable(action_dialog_command_reset_probe
    tests/support/action_dialog_command_reset_probe.cpp)
  target_link_libraries(action_dialog_command_reset_probe PRIVATE caocao_core)
  target_include_directories(action_dialog_command_reset_probe
    PRIVATE tests/support)

  add_executable(action_dialog_command_reset_test
    tests/action_dialog_command_reset_test.cpp)
  target_link_libraries(action_dialog_command_reset_test PRIVATE caocao_core)
  target_include_directories(action_dialog_command_reset_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_command_reset_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_command_reset
    COMMAND action_dialog_command_reset_test)

  add_executable(action_dialog_quantity_apply_probe
    tests/support/action_dialog_quantity_apply_probe.cpp)
  target_link_libraries(action_dialog_quantity_apply_probe PRIVATE caocao_core)
  target_include_directories(action_dialog_quantity_apply_probe
    PRIVATE tests/support)

  add_executable(action_dialog_quantity_apply_test
    tests/action_dialog_quantity_apply_test.cpp)
  target_link_libraries(action_dialog_quantity_apply_test PRIVATE caocao_core)
  target_include_directories(action_dialog_quantity_apply_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_quantity_apply_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_quantity_apply
    COMMAND action_dialog_quantity_apply_test)

  add_executable(action_dialog_window_routing_probe
    tests/support/action_dialog_window_routing_probe.cpp)
  target_link_libraries(action_dialog_window_routing_probe PRIVATE caocao_core)
  target_include_directories(action_dialog_window_routing_probe
    PRIVATE tests/support)

  add_executable(action_dialog_window_routing_test
    tests/action_dialog_window_routing_test.cpp)
  target_link_libraries(action_dialog_window_routing_test PRIVATE caocao_core)
  target_include_directories(action_dialog_window_routing_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_window_routing_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_window_routing
    COMMAND action_dialog_window_routing_test)

  add_executable(action_dialog_width_query_probe
    tests/support/action_dialog_width_query_probe.cpp)
  target_link_libraries(action_dialog_width_query_probe PRIVATE caocao_core)
  target_include_directories(action_dialog_width_query_probe
    PRIVATE tests/support)

  add_executable(action_dialog_width_query_test
    tests/action_dialog_width_query_test.cpp)
  target_link_libraries(action_dialog_width_query_test PRIVATE caocao_core)
  target_include_directories(action_dialog_width_query_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_width_query_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_width_query
    COMMAND action_dialog_width_query_test)

  add_executable(action_dialog_list_finalize_probe
    tests/support/action_dialog_list_finalize_probe.cpp)
  target_link_libraries(action_dialog_list_finalize_probe PRIVATE caocao_core)
  target_include_directories(action_dialog_list_finalize_probe
    PRIVATE tests/support)

  add_executable(action_dialog_list_finalize_test
    tests/action_dialog_list_finalize_test.cpp)
  target_link_libraries(action_dialog_list_finalize_test PRIVATE caocao_core)
  target_include_directories(action_dialog_list_finalize_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_list_finalize_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_list_finalize
    COMMAND action_dialog_list_finalize_test)

  add_executable(action_dialog_constructor_probe
    tests/support/action_dialog_constructor_probe.cpp)
  target_link_libraries(action_dialog_constructor_probe PRIVATE caocao_core)
  target_include_directories(action_dialog_constructor_probe
    PRIVATE tests/support)

  add_executable(action_dialog_constructor_test
    tests/action_dialog_constructor_test.cpp)
  target_link_libraries(action_dialog_constructor_test PRIVATE caocao_core)
  target_include_directories(action_dialog_constructor_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_constructor_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_constructor
    COMMAND action_dialog_constructor_test)

  add_executable(action_dialog_container_probe
    tests/support/action_dialog_container_probe.cpp)
  target_link_libraries(action_dialog_container_probe PRIVATE caocao_core)
  target_include_directories(action_dialog_container_probe
    PRIVATE tests/support)

  add_executable(action_dialog_container_test
    tests/action_dialog_container_test.cpp)
  target_link_libraries(action_dialog_container_test PRIVATE caocao_core)
  target_include_directories(action_dialog_container_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_container_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_container
    COMMAND action_dialog_container_test)

  add_executable(action_dialog_window_procedure_probe
    tests/support/action_dialog_window_procedure_probe.cpp)
  target_link_libraries(action_dialog_window_procedure_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_window_procedure_probe
    PRIVATE tests/support)

  add_executable(action_dialog_window_procedure_test
    tests/action_dialog_window_procedure_test.cpp)
  target_link_libraries(action_dialog_window_procedure_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_window_procedure_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_window_procedure_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_window_procedure
    COMMAND action_dialog_window_procedure_test)

  add_executable(action_dialog_list_window_probe
    tests/support/action_dialog_list_window_probe.cpp)
  target_link_libraries(action_dialog_list_window_probe PRIVATE caocao_core)
  target_include_directories(action_dialog_list_window_probe
    PRIVATE tests/support)

  add_executable(action_dialog_list_window_test
    tests/action_dialog_list_window_test.cpp)
  target_link_libraries(action_dialog_list_window_test PRIVATE caocao_core)
  target_include_directories(action_dialog_list_window_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_list_window_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_list_window
    COMMAND action_dialog_list_window_test)

  add_executable(rich_edit_container_message_probe
    tests/support/rich_edit_container_message_probe.cpp)
  target_link_libraries(rich_edit_container_message_probe PRIVATE caocao_core)
  target_include_directories(rich_edit_container_message_probe
    PRIVATE tests/support)

  add_executable(rich_edit_container_message_test
    tests/rich_edit_container_message_test.cpp)
  target_link_libraries(rich_edit_container_message_test PRIVATE caocao_core)
  target_include_directories(rich_edit_container_message_test
    PRIVATE tests/support)
  target_compile_definitions(rich_edit_container_message_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME rich_edit_container_message
    COMMAND rich_edit_container_message_test)

  add_executable(action_dialog_record_insert_probe
    tests/support/action_dialog_record_insert_probe.cpp)
  target_link_libraries(action_dialog_record_insert_probe PRIVATE caocao_core)
  target_include_directories(action_dialog_record_insert_probe
    PRIVATE tests/support)

  add_executable(action_dialog_record_insert_test
    tests/action_dialog_record_insert_test.cpp)
  target_link_libraries(action_dialog_record_insert_test PRIVATE caocao_core)
  target_include_directories(action_dialog_record_insert_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_record_insert_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_record_insert
    COMMAND action_dialog_record_insert_test)

  add_executable(action_dialog_slot_locate_probe
    tests/support/action_dialog_slot_locate_probe.cpp)
  target_link_libraries(action_dialog_slot_locate_probe PRIVATE caocao_core)
  target_include_directories(action_dialog_slot_locate_probe
    PRIVATE tests/support)

  add_executable(action_dialog_slot_locate_test
    tests/action_dialog_slot_locate_test.cpp)
  target_link_libraries(action_dialog_slot_locate_test PRIVATE caocao_core)
  target_include_directories(action_dialog_slot_locate_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_slot_locate_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_slot_locate
    COMMAND action_dialog_slot_locate_test)

  add_executable(action_dialog_action_commit_probe
    tests/support/action_dialog_action_commit_probe.cpp)
  target_link_libraries(action_dialog_action_commit_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_action_commit_probe
    PRIVATE tests/support)

  add_executable(action_dialog_action_commit_test
    tests/action_dialog_action_commit_test.cpp)
  target_link_libraries(action_dialog_action_commit_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_action_commit_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_action_commit_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_action_commit
    COMMAND action_dialog_action_commit_test)

  add_executable(action_dialog_selection_commit_probe
    tests/support/action_dialog_selection_commit_probe.cpp)
  target_link_libraries(action_dialog_selection_commit_probe PRIVATE caocao_core)
  target_include_directories(action_dialog_selection_commit_probe
    PRIVATE tests/support)

  add_executable(action_dialog_selection_commit_test
    tests/action_dialog_selection_commit_test.cpp)
  target_link_libraries(action_dialog_selection_commit_test PRIVATE caocao_core)
  target_include_directories(action_dialog_selection_commit_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_selection_commit_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_selection_commit
    COMMAND action_dialog_selection_commit_test)

  add_executable(action_dialog_unit_details_probe
    tests/support/action_dialog_unit_details_probe.cpp)
  target_link_libraries(action_dialog_unit_details_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_unit_details_probe
    PRIVATE tests/support)

  add_executable(action_dialog_unit_details_test
    tests/action_dialog_unit_details_test.cpp)
  target_link_libraries(action_dialog_unit_details_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_unit_details_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_unit_details_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_unit_details
    COMMAND action_dialog_unit_details_test)

  add_executable(action_dialog_enable_state_probe
    tests/support/action_dialog_enable_state_probe.cpp)
  target_link_libraries(action_dialog_enable_state_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_enable_state_probe
    PRIVATE tests/support)

  add_executable(action_dialog_enable_state_test
    tests/action_dialog_enable_state_test.cpp)
  target_link_libraries(action_dialog_enable_state_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_enable_state_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_enable_state_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_enable_state
    COMMAND action_dialog_enable_state_test)

  add_executable(action_dialog_rectangle_refresh_probe
    tests/support/action_dialog_rectangle_refresh_probe.cpp)
  target_link_libraries(action_dialog_rectangle_refresh_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_rectangle_refresh_probe
    PRIVATE tests/support)

  add_executable(action_dialog_rectangle_refresh_test
    tests/action_dialog_rectangle_refresh_test.cpp)
  target_link_libraries(action_dialog_rectangle_refresh_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_rectangle_refresh_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_rectangle_refresh_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_rectangle_refresh
    COMMAND action_dialog_rectangle_refresh_test)

  add_executable(action_dialog_navigation_probe
    tests/support/action_dialog_navigation_probe.cpp)
  target_link_libraries(action_dialog_navigation_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_navigation_probe
    PRIVATE tests/support)

  add_executable(action_dialog_navigation_test
    tests/action_dialog_navigation_test.cpp)
  target_link_libraries(action_dialog_navigation_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_navigation_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_navigation_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_navigation
    COMMAND action_dialog_navigation_test)

  add_executable(action_dialog_selection_notification_probe
    tests/support/action_dialog_selection_notification_probe.cpp)
  target_link_libraries(action_dialog_selection_notification_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_selection_notification_probe
    PRIVATE tests/support)

  add_executable(action_dialog_selection_notification_test
    tests/action_dialog_selection_notification_test.cpp)
  target_link_libraries(action_dialog_selection_notification_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_selection_notification_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_selection_notification_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_selection_notification
    COMMAND action_dialog_selection_notification_test)

  add_executable(action_dialog_hit_test_probe
    tests/support/action_dialog_hit_test_probe.cpp)
  target_link_libraries(action_dialog_hit_test_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_hit_test_probe
    PRIVATE tests/support)

  add_executable(action_dialog_hit_test_test
    tests/action_dialog_hit_test_test.cpp)
  target_link_libraries(action_dialog_hit_test_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_hit_test_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_hit_test_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_hit_test
    COMMAND action_dialog_hit_test_test)

  add_executable(action_dialog_mouse_probe
    tests/support/action_dialog_mouse_probe.cpp)
  target_link_libraries(action_dialog_mouse_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_mouse_probe
    PRIVATE tests/support)

  add_executable(action_dialog_mouse_test
    tests/action_dialog_mouse_test.cpp)
  target_link_libraries(action_dialog_mouse_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_mouse_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_mouse_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_mouse
    COMMAND action_dialog_mouse_test)

  add_executable(action_dialog_action_selection_probe
    tests/support/action_dialog_action_selection_probe.cpp)
  target_link_libraries(action_dialog_action_selection_probe
    PRIVATE caocao_core)
  target_include_directories(action_dialog_action_selection_probe
    PRIVATE tests/support)

  add_executable(action_dialog_action_selection_test
    tests/action_dialog_action_selection_test.cpp)
  target_link_libraries(action_dialog_action_selection_test
    PRIVATE caocao_core)
  target_include_directories(action_dialog_action_selection_test
    PRIVATE tests/support)
  target_compile_definitions(action_dialog_action_selection_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_action_selection
    COMMAND action_dialog_action_selection_test)

  add_executable(map_picture_overlay_test
    tests/map_picture_overlay_test.cpp)
  target_link_libraries(map_picture_overlay_test PRIVATE caocao_core)
  target_include_directories(map_picture_overlay_test PRIVATE tests)
  target_compile_definitions(map_picture_overlay_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_picture_overlay COMMAND map_picture_overlay_test)

  add_executable(map_picture_overlay_probe
    tests/support/map_picture_overlay_probe.cpp)
  target_link_libraries(map_picture_overlay_probe PRIVATE caocao_core)
  target_include_directories(map_picture_overlay_probe PRIVATE tests/support)

  add_executable(map_window_geometry_test
    tests/map_window_geometry_test.cpp)
  target_link_libraries(map_window_geometry_test PRIVATE caocao_core)
  target_include_directories(map_window_geometry_test PRIVATE tests)
  target_compile_definitions(map_window_geometry_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_window_geometry COMMAND map_window_geometry_test)

  add_executable(map_window_geometry_probe
    tests/support/map_window_geometry_probe.cpp)
  target_link_libraries(map_window_geometry_probe PRIVATE caocao_core)
  target_include_directories(map_window_geometry_probe PRIVATE tests/support)

  add_executable(startup_transition_test
    tests/startup_transition_test.cpp)
  target_link_libraries(startup_transition_test PRIVATE caocao_core)
  target_include_directories(startup_transition_test PRIVATE tests)
  target_compile_definitions(startup_transition_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_transition COMMAND startup_transition_test)

  add_executable(startup_transition_probe
    tests/support/startup_transition_probe.cpp)
  target_link_libraries(startup_transition_probe PRIVATE caocao_core)
  target_include_directories(startup_transition_probe PRIVATE tests/support)

  add_executable(startup_splash_test
    tests/startup_splash_test.cpp)
  target_link_libraries(startup_splash_test PRIVATE caocao_core)
  target_include_directories(startup_splash_test PRIVATE tests)
  target_compile_definitions(startup_splash_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_splash COMMAND startup_splash_test)

  add_executable(startup_splash_probe
    tests/support/startup_splash_probe.cpp)
  target_link_libraries(startup_splash_probe PRIVATE caocao_core)
  target_include_directories(startup_splash_probe PRIVATE tests/support)

  add_executable(startup_frame_render_test
    tests/startup_frame_render_test.cpp)
  target_link_libraries(startup_frame_render_test PRIVATE caocao_core)
  target_include_directories(startup_frame_render_test PRIVATE tests)
  target_compile_definitions(startup_frame_render_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_frame_render COMMAND startup_frame_render_test)

  add_executable(startup_frame_render_probe
    tests/support/startup_frame_render_probe.cpp)
  target_link_libraries(startup_frame_render_probe PRIVATE caocao_core)
  target_include_directories(startup_frame_render_probe PRIVATE tests/support)

  add_executable(startup_ui_callbacks_test
    tests/startup_ui_callbacks_test.cpp)
  target_link_libraries(startup_ui_callbacks_test PRIVATE caocao_core)
  target_include_directories(startup_ui_callbacks_test PRIVATE tests)
  target_compile_definitions(startup_ui_callbacks_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_ui_callbacks COMMAND startup_ui_callbacks_test)

  add_executable(startup_ui_callbacks_probe
    tests/support/startup_ui_callbacks_probe.cpp)
  target_link_libraries(startup_ui_callbacks_probe PRIVATE caocao_core)
  target_include_directories(startup_ui_callbacks_probe PRIVATE tests/support)

  add_executable(startup_unit_gallery_test
    tests/startup_unit_gallery_test.cpp)
  target_link_libraries(startup_unit_gallery_test PRIVATE caocao_core)
  target_include_directories(startup_unit_gallery_test PRIVATE tests)
  target_compile_definitions(startup_unit_gallery_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_unit_gallery COMMAND startup_unit_gallery_test)

  add_executable(startup_unit_gallery_probe
    tests/support/startup_unit_gallery_probe.cpp)
  target_link_libraries(startup_unit_gallery_probe PRIVATE caocao_core)
  target_include_directories(startup_unit_gallery_probe PRIVATE tests/support)

  add_executable(window_hide_sequence_test tests/window_hide_sequence_test.cpp)
  target_link_libraries(window_hide_sequence_test PRIVATE caocao_core)
  target_include_directories(window_hide_sequence_test PRIVATE tests)
  target_compile_definitions(window_hide_sequence_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_hide_sequence COMMAND window_hide_sequence_test)

  add_executable(window_hide_sequence_probe
    tests/support/window_hide_sequence_probe.cpp)
  target_link_libraries(window_hide_sequence_probe PRIVATE caocao_core)
  target_include_directories(window_hide_sequence_probe PRIVATE tests/support)

  add_executable(file_open_test tests/file_open_test.cpp)
  target_link_libraries(file_open_test PRIVATE caocao_core)
  target_include_directories(file_open_test PRIVATE tests)
  target_compile_definitions(file_open_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME file_open COMMAND file_open_test)

  add_executable(file_open_probe tests/support/file_open_probe.cpp)
  target_link_libraries(file_open_probe PRIVATE caocao_core)
  target_include_directories(file_open_probe PRIVATE tests/support)

  add_executable(startup_text_render_test
    tests/startup_text_render_test.cpp)
  target_link_libraries(startup_text_render_test PRIVATE caocao_core)
  target_include_directories(startup_text_render_test PRIVATE tests)
  target_compile_definitions(startup_text_render_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_text_render COMMAND startup_text_render_test)

  add_executable(startup_text_render_probe
    tests/support/startup_text_render_probe.cpp)
  target_link_libraries(startup_text_render_probe PRIVATE caocao_core)
  target_include_directories(startup_text_render_probe PRIVATE tests/support)

  add_executable(startup_title_prepare_test
    tests/startup_title_prepare_test.cpp)
  target_link_libraries(startup_title_prepare_test PRIVATE caocao_core)
  target_compile_definitions(startup_title_prepare_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_title_prepare
    COMMAND startup_title_prepare_test)

  add_executable(startup_title_prepare_probe
    tests/support/startup_title_prepare_probe.cpp)
  target_link_libraries(startup_title_prepare_probe PRIVATE caocao_core)

  add_executable(startup_title_text_test
    tests/startup_title_text_test.cpp)
  target_link_libraries(startup_title_text_test PRIVATE caocao_core)
  target_include_directories(startup_title_text_test PRIVATE tests)
  add_test(NAME startup_title_text
    COMMAND startup_title_text_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

  add_executable(startup_title_text_probe
    tests/support/startup_title_text_probe.cpp)
  target_link_libraries(startup_title_text_probe PRIVATE caocao_core)
  target_include_directories(startup_title_text_probe PRIVATE tests/support)

  add_executable(startup_title_scene_test
    tests/startup_title_scene_test.cpp)
  target_link_libraries(startup_title_scene_test PRIVATE caocao_core)
  target_include_directories(startup_title_scene_test PRIVATE tests)
  add_test(NAME startup_title_scene
    COMMAND startup_title_scene_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

  add_executable(startup_title_scene_probe
    tests/support/startup_title_scene_probe.cpp)
  target_link_libraries(startup_title_scene_probe PRIVATE caocao_core)
  target_include_directories(startup_title_scene_probe PRIVATE tests/support)

  add_executable(startup_title_list_row_test
    tests/startup_title_list_row_test.cpp)
  target_link_libraries(startup_title_list_row_test PRIVATE caocao_core)
  target_include_directories(startup_title_list_row_test PRIVATE tests)
  target_compile_definitions(startup_title_list_row_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_title_list_row
    COMMAND startup_title_list_row_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

  add_executable(startup_title_list_row_probe
    tests/support/startup_title_list_row_probe.cpp)
  target_link_libraries(startup_title_list_row_probe PRIVATE caocao_core)
  target_include_directories(startup_title_list_row_probe PRIVATE tests/support)

  add_executable(startup_title_string_dialog_test
    tests/startup_title_string_dialog_test.cpp)
  target_link_libraries(startup_title_string_dialog_test PRIVATE caocao_core)
  target_include_directories(startup_title_string_dialog_test PRIVATE tests)
  target_compile_definitions(startup_title_string_dialog_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_title_string_dialog
    COMMAND startup_title_string_dialog_test
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

  add_executable(startup_title_string_dialog_probe
    tests/support/startup_title_string_dialog_probe.cpp)
  target_link_libraries(startup_title_string_dialog_probe PRIVATE caocao_core)
  target_include_directories(startup_title_string_dialog_probe PRIVATE tests/support)

  add_executable(small_passthrough_wrappers_test
    tests/small_passthrough_wrappers_test.cpp)
  target_link_libraries(small_passthrough_wrappers_test PRIVATE caocao_core)
  target_compile_definitions(small_passthrough_wrappers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME small_passthrough_wrappers
    COMMAND small_passthrough_wrappers_test)

  add_executable(small_passthrough_wrappers_probe
    tests/support/small_passthrough_wrappers_probe.cpp)
  target_link_libraries(small_passthrough_wrappers_probe PRIVATE caocao_core)

  add_executable(audio_wrapper_wiring_test
    tests/audio_wrapper_wiring_test.cpp)
  target_link_libraries(audio_wrapper_wiring_test PRIVATE caocao_core)
  add_test(NAME audio_wrapper_wiring
    COMMAND audio_wrapper_wiring_test)

  add_executable(small_forwarder_variants_test
    tests/small_forwarder_variants_test.cpp)
  target_link_libraries(small_forwarder_variants_test PRIVATE caocao_core)
  target_compile_definitions(small_forwarder_variants_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME small_forwarder_variants
    COMMAND small_forwarder_variants_test)

  add_executable(file_io_helpers_test tests/file_io_helpers_test.cpp)
  target_link_libraries(file_io_helpers_test PRIVATE caocao_core)
  target_compile_definitions(file_io_helpers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME file_io_helpers COMMAND file_io_helpers_test)

  add_executable(status_flag_helpers_test tests/status_flag_helpers_test.cpp)
  target_link_libraries(status_flag_helpers_test PRIVATE caocao_core)
  target_compile_definitions(status_flag_helpers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME status_flag_helpers COMMAND status_flag_helpers_test)

  add_executable(sequence_object_lifecycle_test
    tests/sequence_object_lifecycle_test.cpp)
  target_link_libraries(sequence_object_lifecycle_test PRIVATE caocao_core)
  target_compile_definitions(sequence_object_lifecycle_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME sequence_object_lifecycle
    COMMAND sequence_object_lifecycle_test)

  add_executable(sequence_participant_stat_test
    tests/sequence_participant_stat_test.cpp)
  target_link_libraries(sequence_participant_stat_test PRIVATE caocao_core)
  target_compile_definitions(sequence_participant_stat_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME sequence_participant_stat
    COMMAND sequence_participant_stat_test)

  add_executable(sequence_candidate_selection_test
    tests/sequence_candidate_selection_test.cpp)
  target_link_libraries(sequence_candidate_selection_test PRIVATE caocao_core)
  target_compile_definitions(sequence_candidate_selection_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME sequence_candidate_selection
    COMMAND sequence_candidate_selection_test)

  add_executable(sequence_control_flow_test
    tests/sequence_control_flow_test.cpp)
  target_link_libraries(sequence_control_flow_test PRIVATE caocao_core)
  add_test(NAME sequence_control_flow
    COMMAND sequence_control_flow_test)

  add_executable(scene_transition_update_test
    tests/scene_transition_update_test.cpp)
  target_link_libraries(scene_transition_update_test PRIVATE caocao_core)
  target_include_directories(scene_transition_update_test PRIVATE tests)
  target_compile_definitions(scene_transition_update_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME scene_transition_update COMMAND scene_transition_update_test)

  add_executable(scene_transition_update_probe
    tests/support/scene_transition_update_probe.cpp)
  target_link_libraries(scene_transition_update_probe PRIVATE caocao_core)
  target_include_directories(scene_transition_update_probe PRIVATE tests/support)

  add_executable(sequence_transition_test
    tests/sequence_transition_test.cpp)
  target_link_libraries(sequence_transition_test PRIVATE caocao_core)
  add_test(NAME sequence_transition
    COMMAND sequence_transition_test)

  add_executable(scene_persistence_test
    tests/scene_persistence_test.cpp)
  target_link_libraries(scene_persistence_test PRIVATE caocao_core)
  add_test(NAME scene_persistence
    COMMAND scene_persistence_test)

  add_executable(small_forwarder_variants_probe
    tests/support/small_forwarder_variants_probe.cpp)
  target_link_libraries(small_forwarder_variants_probe PRIVATE caocao_core)

  add_executable(list_control_runtime_test
    tests/list_control_runtime_test.cpp)
  target_link_libraries(list_control_runtime_test PRIVATE caocao_core)
  target_compile_definitions(list_control_runtime_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME list_control_runtime COMMAND list_control_runtime_test)

  add_executable(list_control_runtime_probe
    tests/support/list_control_runtime_probe.cpp)
  target_link_libraries(list_control_runtime_probe PRIVATE caocao_core)

  add_executable(list_control_procedures_test
    tests/list_control_procedures_test.cpp)
  target_link_libraries(list_control_procedures_test PRIVATE caocao_core)
  target_compile_definitions(list_control_procedures_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME list_control_procedures COMMAND list_control_procedures_test)

  add_executable(list_control_grade_probe
    tests/support/list_control_grade_probe.cpp)
  target_link_libraries(list_control_grade_probe PRIVATE caocao_core)
  target_include_directories(list_control_grade_probe PRIVATE tests/support)

  add_executable(list_control_grade_test
    tests/list_control_grade_test.cpp)
  target_link_libraries(list_control_grade_test PRIVATE caocao_core)
  target_include_directories(list_control_grade_test PRIVATE tests/support)
  target_compile_definitions(list_control_grade_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME list_control_grade COMMAND list_control_grade_test)

  add_executable(quantity_dialog_initialization_probe
    tests/support/quantity_dialog_initialization_probe.cpp)
  target_link_libraries(quantity_dialog_initialization_probe PRIVATE caocao_core)
  target_include_directories(quantity_dialog_initialization_probe PRIVATE tests/support)

  add_executable(quantity_dialog_initialization_test
    tests/quantity_dialog_initialization_test.cpp)
  target_link_libraries(quantity_dialog_initialization_test PRIVATE caocao_core)
  target_include_directories(quantity_dialog_initialization_test PRIVATE tests/support)
  target_compile_definitions(quantity_dialog_initialization_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME quantity_dialog_initialization
    COMMAND quantity_dialog_initialization_test)

  add_executable(quantity_dialog_runtime_probe
    tests/quantity_dialog_runtime_probe.cpp)
  target_link_libraries(quantity_dialog_runtime_probe PRIVATE caocao_core)
  target_include_directories(quantity_dialog_runtime_probe PRIVATE tests/support)

  add_executable(quantity_dialog_runtime_test
    tests/quantity_dialog_runtime_test.cpp)
  target_link_libraries(quantity_dialog_runtime_test PRIVATE caocao_core)
  target_include_directories(quantity_dialog_runtime_test PRIVATE tests/support)
  target_compile_definitions(quantity_dialog_runtime_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME quantity_dialog_runtime COMMAND quantity_dialog_runtime_test)

  add_executable(list_control_message_pump_probe
    tests/support/list_control_message_pump_probe.cpp)
  target_link_libraries(list_control_message_pump_probe PRIVATE caocao_core)
  target_include_directories(list_control_message_pump_probe PRIVATE tests/support)

  add_executable(list_control_message_pump_test
    tests/list_control_message_pump_test.cpp)
  target_link_libraries(list_control_message_pump_test PRIVATE caocao_core)
  target_include_directories(list_control_message_pump_test PRIVATE tests/support)
  target_compile_definitions(list_control_message_pump_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME list_control_message_pump
    COMMAND list_control_message_pump_test)

  add_executable(list_control_initialization_probe
    tests/support/list_control_initialization_probe.cpp)
  target_link_libraries(list_control_initialization_probe PRIVATE caocao_core)
  target_include_directories(list_control_initialization_probe PRIVATE tests/support)

  add_executable(list_control_initialization_test
    tests/list_control_initialization_test.cpp)
  target_link_libraries(list_control_initialization_test PRIVATE caocao_core)
  target_include_directories(list_control_initialization_test PRIVATE tests/support)
  target_compile_definitions(list_control_initialization_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME list_control_initialization
    COMMAND list_control_initialization_test)

  add_executable(quantity_dialog_input_probe
    tests/support/quantity_dialog_input_probe.cpp)
  target_link_libraries(quantity_dialog_input_probe PRIVATE caocao_core)
  target_include_directories(quantity_dialog_input_probe PRIVATE tests/support)

  add_executable(quantity_dialog_input_test
    tests/quantity_dialog_input_test.cpp)
  target_link_libraries(quantity_dialog_input_test PRIVATE caocao_core)
  target_include_directories(quantity_dialog_input_test PRIVATE tests/support)
  target_compile_definitions(quantity_dialog_input_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME quantity_dialog_input
    COMMAND quantity_dialog_input_test)

  add_executable(quantity_dialog_control_setup_probe
    tests/support/quantity_dialog_control_setup_probe.cpp)
  target_link_libraries(quantity_dialog_control_setup_probe PRIVATE caocao_core)
  target_include_directories(quantity_dialog_control_setup_probe PRIVATE tests/support)

  add_executable(quantity_dialog_control_setup_test
    tests/quantity_dialog_control_setup_test.cpp)
  target_link_libraries(quantity_dialog_control_setup_test PRIVATE caocao_core)
  target_include_directories(quantity_dialog_control_setup_test PRIVATE tests/support)
  target_compile_definitions(quantity_dialog_control_setup_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME quantity_dialog_control_setup
    COMMAND quantity_dialog_control_setup_test)

  add_executable(text_dialog_dispatch_probe
    tests/support/text_dialog_dispatch_probe.cpp)
  target_link_libraries(text_dialog_dispatch_probe PRIVATE caocao_core)
  target_include_directories(text_dialog_dispatch_probe PRIVATE tests/support)

  add_executable(text_dialog_dispatch_test
    tests/text_dialog_dispatch_test.cpp)
  target_link_libraries(text_dialog_dispatch_test PRIVATE caocao_core)
  target_include_directories(text_dialog_dispatch_test PRIVATE tests/support)
  target_compile_definitions(text_dialog_dispatch_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME text_dialog_dispatch COMMAND text_dialog_dispatch_test)

  add_executable(text_dialog_confirmation_probe
    tests/support/text_dialog_confirmation_probe.cpp)
  target_link_libraries(text_dialog_confirmation_probe PRIVATE caocao_core)
  target_include_directories(text_dialog_confirmation_probe PRIVATE tests/support)

  add_executable(text_dialog_confirmation_test
    tests/text_dialog_confirmation_test.cpp)
  target_link_libraries(text_dialog_confirmation_test PRIVATE caocao_core)
  target_include_directories(text_dialog_confirmation_test PRIVATE tests/support)
  target_compile_definitions(text_dialog_confirmation_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME text_dialog_confirmation COMMAND text_dialog_confirmation_test)

  add_executable(text_dialog_save_load_probe
    tests/support/text_dialog_save_load_probe.cpp)
  target_link_libraries(text_dialog_save_load_probe PRIVATE caocao_core)
  target_include_directories(text_dialog_save_load_probe PRIVATE tests/support)

  add_executable(text_dialog_save_load_test
    tests/text_dialog_save_load_test.cpp)
  target_link_libraries(text_dialog_save_load_test PRIVATE caocao_core)
  target_include_directories(text_dialog_save_load_test PRIVATE tests/support)
  target_compile_definitions(text_dialog_save_load_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME text_dialog_save_load COMMAND text_dialog_save_load_test)

  add_executable(text_dialog_save_progress_probe
    tests/support/text_dialog_save_progress_probe.cpp)
  target_link_libraries(text_dialog_save_progress_probe PRIVATE caocao_core)
  target_include_directories(text_dialog_save_progress_probe PRIVATE tests/support)

  add_executable(text_dialog_save_progress_test
    tests/text_dialog_save_progress_test.cpp)
  target_link_libraries(text_dialog_save_progress_test PRIVATE caocao_core)
  target_include_directories(text_dialog_save_progress_test PRIVATE tests/support)
  target_compile_definitions(text_dialog_save_progress_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
  add_test(NAME text_dialog_save_progress COMMAND text_dialog_save_progress_test)

  add_executable(progress_resource_loading_probe
    tests/support/progress_resource_loading_probe.cpp)
  target_link_libraries(progress_resource_loading_probe PRIVATE caocao_core)
  target_include_directories(progress_resource_loading_probe PRIVATE tests/support)

  add_executable(progress_resource_loading_test
    tests/progress_resource_loading_test.cpp)
  target_link_libraries(progress_resource_loading_test PRIVATE caocao_core)
  target_include_directories(progress_resource_loading_test PRIVATE tests/support)
  target_compile_definitions(progress_resource_loading_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
  add_test(NAME progress_resource_loading COMMAND progress_resource_loading_test)

  add_executable(configuration_block_access_probe
    tests/support/configuration_block_access_probe.cpp)
  target_link_libraries(configuration_block_access_probe PRIVATE caocao_core)
  target_include_directories(configuration_block_access_probe PRIVATE tests/support)

  add_executable(configuration_block_access_test
    tests/configuration_block_access_test.cpp)
  target_link_libraries(configuration_block_access_test PRIVATE caocao_core)
  target_include_directories(configuration_block_access_test PRIVATE tests/support)
  target_compile_definitions(configuration_block_access_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
  add_test(NAME configuration_block_access
    COMMAND configuration_block_access_test)

  add_executable(configuration_window_procedure_probe
    tests/support/configuration_window_procedure_probe.cpp)
  target_link_libraries(configuration_window_procedure_probe PRIVATE caocao_core)
  target_include_directories(configuration_window_procedure_probe
    PRIVATE tests/support)

  add_executable(configuration_window_procedure_test
    tests/configuration_window_procedure_test.cpp)
  target_link_libraries(configuration_window_procedure_test PRIVATE caocao_core)
  target_include_directories(configuration_window_procedure_test
    PRIVATE tests/support)
  target_compile_definitions(configuration_window_procedure_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
  add_test(NAME configuration_window_procedure
    COMMAND configuration_window_procedure_test)

  add_executable(dialog_owner_selection_probe
    tests/support/dialog_owner_selection_probe.cpp)
  target_link_libraries(dialog_owner_selection_probe PRIVATE caocao_core)
  target_include_directories(dialog_owner_selection_probe PRIVATE tests/support)

  add_executable(dialog_owner_selection_test
    tests/dialog_owner_selection_test.cpp)
  target_link_libraries(dialog_owner_selection_test PRIVATE caocao_core)
  target_include_directories(dialog_owner_selection_test PRIVATE tests/support)
  target_compile_definitions(dialog_owner_selection_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_owner_selection COMMAND dialog_owner_selection_test)

  add_executable(action_record_average_level_probe
    tests/support/action_record_average_level_probe.cpp)
  target_link_libraries(action_record_average_level_probe PRIVATE caocao_core)
  target_include_directories(action_record_average_level_probe PRIVATE tests/support)

  add_executable(action_record_average_level_test
    tests/action_record_average_level_test.cpp)
  target_link_libraries(action_record_average_level_test PRIVATE caocao_core)
  target_include_directories(action_record_average_level_test PRIVATE tests/support)
  target_compile_definitions(action_record_average_level_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_record_average_level
    COMMAND action_record_average_level_test)

  add_executable(stage_resource_name_probe
    tests/support/stage_resource_name_probe.cpp)
  target_link_libraries(stage_resource_name_probe PRIVATE caocao_core)
  target_include_directories(stage_resource_name_probe PRIVATE tests/support)

  add_executable(stage_resource_name_test
    tests/stage_resource_name_test.cpp)
  target_link_libraries(stage_resource_name_test PRIVATE caocao_core)
  target_include_directories(stage_resource_name_test PRIVATE tests/support)
  target_compile_definitions(stage_resource_name_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME stage_resource_name COMMAND stage_resource_name_test)

  add_executable(action_resource_grid_probe
    tests/support/action_resource_grid_probe.cpp)
  target_link_libraries(action_resource_grid_probe PRIVATE caocao_core)
  target_include_directories(action_resource_grid_probe PRIVATE tests/support)

  add_executable(action_resource_grid_test
    tests/action_resource_grid_test.cpp)
  target_link_libraries(action_resource_grid_test PRIVATE caocao_core)
  target_include_directories(action_resource_grid_test PRIVATE tests/support)
  target_compile_definitions(action_resource_grid_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_resource_grid COMMAND action_resource_grid_test)

  add_executable(list_control_procedures_probe
    tests/support/list_control_procedures_probe.cpp)
  target_link_libraries(list_control_procedures_probe PRIVATE caocao_core)

  add_executable(dialog_tracking_procedures_test
    tests/dialog_tracking_procedures_test.cpp)
  target_link_libraries(dialog_tracking_procedures_test PRIVATE caocao_core)
  target_compile_definitions(dialog_tracking_procedures_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_tracking_procedures
    COMMAND dialog_tracking_procedures_test)

  add_executable(dialog_tracking_procedures_probe
    tests/support/dialog_tracking_procedures_probe.cpp)
  target_link_libraries(dialog_tracking_procedures_probe PRIVATE caocao_core)

  add_executable(simple_dialog_forwarders_test
    tests/simple_dialog_forwarders_test.cpp)
  target_link_libraries(simple_dialog_forwarders_test PRIVATE caocao_core)
  target_compile_definitions(simple_dialog_forwarders_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME simple_dialog_forwarders
    COMMAND simple_dialog_forwarders_test)

  add_executable(simple_dialog_forwarders_probe
    tests/support/simple_dialog_forwarders_probe.cpp)
  target_link_libraries(simple_dialog_forwarders_probe PRIVATE caocao_core)

  add_executable(dialog_message_forwarders_test
    tests/dialog_message_forwarders_test.cpp)
  target_link_libraries(dialog_message_forwarders_test PRIVATE caocao_core)
  target_compile_definitions(dialog_message_forwarders_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_message_forwarders
    COMMAND dialog_message_forwarders_test)

  add_executable(dialog_message_forwarders_probe
    tests/support/dialog_message_forwarders_probe.cpp)
  target_link_libraries(dialog_message_forwarders_probe PRIVATE caocao_core)

  add_executable(dialog_window_activation_test
    tests/dialog_window_activation_test.cpp)
  target_link_libraries(dialog_window_activation_test PRIVATE caocao_core)
  target_compile_definitions(dialog_window_activation_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_window_activation
    COMMAND dialog_window_activation_test)

  add_executable(dialog_window_activation_probe
    tests/support/dialog_window_activation_probe.cpp)
  target_link_libraries(dialog_window_activation_probe PRIVATE caocao_core)

  add_executable(dialog_control_actions_test
    tests/dialog_control_actions_test.cpp)
  target_link_libraries(dialog_control_actions_test PRIVATE caocao_core)
  target_compile_definitions(dialog_control_actions_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_control_actions
    COMMAND dialog_control_actions_test)

  add_executable(dialog_control_actions_probe
    tests/support/dialog_control_actions_probe.cpp)
  target_link_libraries(dialog_control_actions_probe PRIVATE caocao_core)

  add_executable(dialog_drag_actions_test
    tests/dialog_drag_actions_test.cpp)
  target_link_libraries(dialog_drag_actions_test PRIVATE caocao_core)
  target_compile_definitions(dialog_drag_actions_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_drag_actions
    COMMAND dialog_drag_actions_test)

  add_executable(dialog_drag_actions_probe
    tests/support/dialog_drag_actions_probe.cpp)
  target_link_libraries(dialog_drag_actions_probe PRIVATE caocao_core)

  add_executable(dialog_fragment_render_test
    tests/dialog_fragment_render_test.cpp)
  target_link_libraries(dialog_fragment_render_test PRIVATE caocao_core)
  target_compile_definitions(dialog_fragment_render_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_fragment_render
    COMMAND dialog_fragment_render_test)

  add_executable(dialog_fragment_render_probe
    tests/support/dialog_fragment_render_probe.cpp)
  target_link_libraries(dialog_fragment_render_probe PRIVATE caocao_core)

  add_executable(dialog_format_render_test
    tests/dialog_format_render_test.cpp)
  target_link_libraries(dialog_format_render_test PRIVATE caocao_core)
  target_compile_definitions(dialog_format_render_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_format_render
    COMMAND dialog_format_render_test)

  add_executable(dialog_format_render_probe
    tests/support/dialog_format_render_probe.cpp)
  target_link_libraries(dialog_format_render_probe PRIVATE caocao_core)

  add_executable(dialog_purchase_message_test
    tests/dialog_purchase_message_test.cpp)
  target_link_libraries(dialog_purchase_message_test PRIVATE caocao_core)
  target_compile_definitions(dialog_purchase_message_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_purchase_message
    COMMAND dialog_purchase_message_test)

  add_executable(dialog_purchase_message_probe
    tests/support/dialog_purchase_message_probe.cpp)
  target_link_libraries(dialog_purchase_message_probe PRIVATE caocao_core)

  add_executable(dialog_owner_forwarding_test
    tests/dialog_owner_forwarding_test.cpp)
  target_link_libraries(dialog_owner_forwarding_test PRIVATE caocao_core)
  target_compile_definitions(dialog_owner_forwarding_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_owner_forwarding
    COMMAND dialog_owner_forwarding_test)

  add_executable(dialog_owner_forwarding_probe
    tests/support/dialog_owner_forwarding_probe.cpp)
  target_link_libraries(dialog_owner_forwarding_probe PRIVATE caocao_core)

  add_executable(dialog_window_positioning_test
    tests/dialog_window_positioning_test.cpp)
  target_link_libraries(dialog_window_positioning_test PRIVATE caocao_core)
  target_compile_definitions(dialog_window_positioning_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_window_positioning
    COMMAND dialog_window_positioning_test)

  add_executable(dialog_window_positioning_probe
    tests/support/dialog_window_positioning_probe.cpp)
  target_link_libraries(dialog_window_positioning_probe PRIVATE caocao_core)

  add_executable(unit_detail_dialog_test
    tests/unit_detail_dialog_test.cpp)
  target_link_libraries(unit_detail_dialog_test PRIVATE caocao_core)
  target_compile_definitions(unit_detail_dialog_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME unit_detail_dialog
    COMMAND unit_detail_dialog_test)

  add_executable(unit_detail_dialog_probe
    tests/support/unit_detail_dialog_probe.cpp)
  target_link_libraries(unit_detail_dialog_probe PRIVATE caocao_core)

  add_executable(rich_edit_mode_switch_test
    tests/rich_edit_mode_switch_test.cpp)
  target_link_libraries(rich_edit_mode_switch_test PRIVATE caocao_core)
  target_compile_definitions(rich_edit_mode_switch_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME rich_edit_mode_switch
    COMMAND rich_edit_mode_switch_test)

  add_executable(rich_edit_mode_switch_probe
    tests/support/rich_edit_mode_switch_probe.cpp)
  target_link_libraries(rich_edit_mode_switch_probe PRIVATE caocao_core)

  add_executable(rich_edit_dual_panel_test
    tests/rich_edit_dual_panel_test.cpp)
  target_link_libraries(rich_edit_dual_panel_test PRIVATE caocao_core)
  target_compile_definitions(rich_edit_dual_panel_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME rich_edit_dual_panel
    COMMAND rich_edit_dual_panel_test)

  add_executable(rich_edit_dual_panel_probe
    tests/support/rich_edit_dual_panel_probe.cpp)
  target_link_libraries(rich_edit_dual_panel_probe PRIVATE caocao_core)

  add_executable(rich_edit_embedded_modal_test
    tests/rich_edit_embedded_modal_test.cpp)
  target_link_libraries(rich_edit_embedded_modal_test PRIVATE caocao_core)
  target_compile_definitions(rich_edit_embedded_modal_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME rich_edit_embedded_modal
    COMMAND rich_edit_embedded_modal_test)

  add_executable(rich_edit_embedded_modal_probe
    tests/support/rich_edit_embedded_modal_probe.cpp)
  target_link_libraries(rich_edit_embedded_modal_probe PRIVATE caocao_core)

  add_executable(rich_edit_choice_dialog_test
    tests/rich_edit_choice_dialog_test.cpp)
  target_link_libraries(rich_edit_choice_dialog_test PRIVATE caocao_core)
  target_compile_definitions(rich_edit_choice_dialog_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME rich_edit_choice_dialog
    COMMAND rich_edit_choice_dialog_test)

  add_executable(rich_edit_choice_dialog_probe
    tests/support/rich_edit_choice_dialog_probe.cpp)
  target_link_libraries(rich_edit_choice_dialog_probe PRIVATE caocao_core)

  add_executable(rich_edit_modal_initialization_test
    tests/rich_edit_modal_initialization_test.cpp)
  target_link_libraries(rich_edit_modal_initialization_test PRIVATE caocao_core)
  target_compile_definitions(rich_edit_modal_initialization_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME rich_edit_modal_initialization
    COMMAND rich_edit_modal_initialization_test)

  add_executable(rich_edit_modal_initialization_probe
    tests/support/rich_edit_modal_initialization_probe.cpp)
  target_link_libraries(rich_edit_modal_initialization_probe PRIVATE caocao_core)

  add_executable(rich_edit_modal_layout_probe
    tests/support/rich_edit_modal_layout_probe.cpp)
  target_link_libraries(rich_edit_modal_layout_probe PRIVATE caocao_core)

  add_executable(rich_edit_modal_layout_test
    tests/rich_edit_modal_layout_test.cpp)
  target_link_libraries(rich_edit_modal_layout_test PRIVATE caocao_core)
  target_compile_definitions(rich_edit_modal_layout_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME rich_edit_modal_layout
    COMMAND rich_edit_modal_layout_test)

  add_executable(unit_info_preview_test
    tests/unit_info_preview_test.cpp)
  target_link_libraries(unit_info_preview_test PRIVATE caocao_core)
  target_compile_definitions(unit_info_preview_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME unit_info_preview COMMAND unit_info_preview_test)

  add_executable(unit_info_preview_probe
    tests/support/unit_info_preview_probe.cpp)
  target_link_libraries(unit_info_preview_probe PRIVATE caocao_core)

  add_executable(action_class_predicates_test
    tests/action_class_predicates_test.cpp)
  target_link_libraries(action_class_predicates_test PRIVATE caocao_core)
  target_compile_definitions(action_class_predicates_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_class_predicates
    COMMAND action_class_predicates_test)

  add_executable(action_class_predicates_probe
    tests/support/action_class_predicates_probe.cpp)
  target_link_libraries(action_class_predicates_probe PRIVATE caocao_core)

  add_executable(action_target_availability_test
    tests/action_target_availability_test.cpp)
  target_link_libraries(action_target_availability_test PRIVATE caocao_core)
  target_compile_definitions(action_target_availability_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_target_availability
    COMMAND action_target_availability_test)

  add_executable(action_target_availability_probe
    tests/support/action_target_availability_probe.cpp)
  target_link_libraries(action_target_availability_probe PRIVATE caocao_core)

  add_executable(action_neighbor_occupancy_test
    tests/action_neighbor_occupancy_test.cpp)
  target_link_libraries(action_neighbor_occupancy_test PRIVATE caocao_core)
  target_compile_definitions(action_neighbor_occupancy_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_neighbor_occupancy
    COMMAND action_neighbor_occupancy_test)

  add_executable(action_neighbor_occupancy_probe
    tests/support/action_neighbor_occupancy_probe.cpp)
  target_link_libraries(action_neighbor_occupancy_probe PRIVATE caocao_core)

  add_executable(action_neighbor_decision_test
    tests/action_neighbor_decision_test.cpp)
  target_link_libraries(action_neighbor_decision_test PRIVATE caocao_core)
  target_compile_definitions(action_neighbor_decision_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_neighbor_decision
    COMMAND action_neighbor_decision_test)

  add_executable(action_neighbor_decision_probe
    tests/support/action_neighbor_decision_probe.cpp)
  target_link_libraries(action_neighbor_decision_probe PRIVATE caocao_core)

  add_executable(bounded_parameters_test
    tests/bounded_parameters_test.cpp)
  target_link_libraries(bounded_parameters_test PRIVATE caocao_core)
  target_compile_definitions(bounded_parameters_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME bounded_parameters COMMAND bounded_parameters_test)

  add_executable(bounded_parameters_probe
    tests/support/bounded_parameters_probe.cpp)
  target_link_libraries(bounded_parameters_probe PRIVATE caocao_core)

  add_executable(editor_condition_refresh_test
    tests/editor_condition_refresh_test.cpp)
  target_link_libraries(editor_condition_refresh_test PRIVATE caocao_core)
  target_compile_definitions(editor_condition_refresh_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME editor_condition_refresh
    COMMAND editor_condition_refresh_test)

  add_executable(editor_condition_refresh_probe
    tests/support/editor_condition_refresh_probe.cpp)
  target_link_libraries(editor_condition_refresh_probe PRIVATE caocao_core)

  add_executable(action_panel_update_sequence_test
    tests/action_panel_update_sequence_test.cpp)
  target_link_libraries(action_panel_update_sequence_test PRIVATE caocao_core)
  target_compile_definitions(action_panel_update_sequence_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_panel_update_sequence
    COMMAND action_panel_update_sequence_test)

  add_executable(select_and_run_neighbor_action_test
    tests/select_and_run_neighbor_action_test.cpp)
  target_link_libraries(select_and_run_neighbor_action_test PRIVATE caocao_core)
  add_test(NAME select_and_run_neighbor_action
    COMMAND select_and_run_neighbor_action_test)

  add_executable(select_and_run_neighbor_action_probe
    tests/support/select_and_run_neighbor_action_probe.cpp)
  target_link_libraries(select_and_run_neighbor_action_probe PRIVATE caocao_core)
  target_include_directories(select_and_run_neighbor_action_probe
    PRIVATE tests/support)

  add_executable(action_commit_sequence_test
    tests/action_commit_sequence_test.cpp)
  target_link_libraries(action_commit_sequence_test PRIVATE caocao_core)
  target_compile_definitions(action_commit_sequence_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_commit_sequence
    COMMAND action_commit_sequence_test)

  add_executable(unit_action_refresh_test
    tests/unit_action_refresh_test.cpp)
  target_link_libraries(unit_action_refresh_test PRIVATE caocao_core)
  target_compile_definitions(unit_action_refresh_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME unit_action_refresh
    COMMAND unit_action_refresh_test)

  add_executable(action_form_animation_test
    tests/action_form_animation_test.cpp)
  target_link_libraries(action_form_animation_test PRIVATE caocao_core)
  target_compile_definitions(action_form_animation_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_form_animation
    COMMAND action_form_animation_test)

  add_executable(action_form_tile_test
    tests/action_form_tile_test.cpp)
  target_link_libraries(action_form_tile_test PRIVATE caocao_core)
  target_compile_definitions(action_form_tile_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_form_tile COMMAND action_form_tile_test)

  add_executable(action_panel_update_sequence_probe
    tests/support/action_panel_update_sequence_probe.cpp)
  target_link_libraries(action_panel_update_sequence_probe PRIVATE caocao_core)
  add_executable(action_commit_sequence_probe
    tests/support/action_commit_sequence_probe.cpp)
  target_link_libraries(action_commit_sequence_probe PRIVATE caocao_core)
  add_executable(unit_action_refresh_probe
    tests/support/unit_action_refresh_probe.cpp)
  target_link_libraries(unit_action_refresh_probe PRIVATE caocao_core)
  add_executable(action_form_animation_probe
    tests/support/action_form_animation_probe.cpp)
  target_link_libraries(action_form_animation_probe PRIVATE caocao_core)
  add_executable(action_form_tile_probe
    tests/support/action_form_tile_probe.cpp)
  target_link_libraries(action_form_tile_probe PRIVATE caocao_core)

  add_executable(action_score_bars_test
    tests/action_score_bars_test.cpp)
  target_link_libraries(action_score_bars_test PRIVATE caocao_core)
  target_compile_definitions(action_score_bars_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_score_bars COMMAND action_score_bars_test)

  add_executable(action_score_bars_probe
    tests/support/action_score_bars_probe.cpp)
  target_link_libraries(action_score_bars_probe PRIVATE caocao_core)

  add_executable(action_condition_ratios_test
    tests/action_condition_ratios_test.cpp)
  target_link_libraries(action_condition_ratios_test PRIVATE caocao_core)
  target_compile_definitions(action_condition_ratios_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_condition_ratios
    COMMAND action_condition_ratios_test)

  add_executable(action_condition_ratios_probe
    tests/support/action_condition_ratios_probe.cpp)
  target_link_libraries(action_condition_ratios_probe PRIVATE caocao_core)

  add_executable(action_value_display_probe
    tests/support/action_value_display_probe.cpp)
  target_link_libraries(action_value_display_probe PRIVATE caocao_core)

  add_executable(action_record_stream_test tests/action_record_stream_test.cpp)
  target_link_libraries(action_record_stream_test PRIVATE caocao_core)
  add_test(NAME action_record_stream COMMAND action_record_stream_test)

  add_executable(action_record_stream_probe
    tests/support/action_record_stream_probe.cpp)
  target_link_libraries(action_record_stream_probe PRIVATE caocao_core)

  add_executable(action_growth_accumulator_test
    tests/action_growth_accumulator_test.cpp)
  target_link_libraries(action_growth_accumulator_test PRIVATE caocao_core)
  target_compile_definitions(action_growth_accumulator_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_growth_accumulator
    COMMAND action_growth_accumulator_test)

  add_executable(action_growth_accumulator_probe
    tests/support/action_growth_accumulator_probe.cpp)
  target_link_libraries(action_growth_accumulator_probe PRIVATE caocao_core)

  add_executable(action_growth_selection_test
    tests/action_growth_selection_test.cpp)
  target_link_libraries(action_growth_selection_test PRIVATE caocao_core)
  target_compile_definitions(action_growth_selection_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_growth_selection
    COMMAND action_growth_selection_test)

  add_executable(action_growth_selection_probe
    tests/support/action_growth_selection_probe.cpp)
  target_link_libraries(action_growth_selection_probe PRIVATE caocao_core)

  add_executable(action_growth_request_test
    tests/action_growth_request_test.cpp)
  target_link_libraries(action_growth_request_test PRIVATE caocao_core)
  target_compile_definitions(action_growth_request_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_growth_request
    COMMAND action_growth_request_test)

  add_executable(action_growth_request_probe
    tests/support/action_growth_request_probe.cpp)
  target_link_libraries(action_growth_request_probe PRIVATE caocao_core)

  add_executable(logo_resource_mode_test
    tests/logo_resource_mode_test.cpp)
  target_link_libraries(logo_resource_mode_test PRIVATE caocao_core)
  target_compile_definitions(logo_resource_mode_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME logo_resource_mode COMMAND logo_resource_mode_test)

  add_executable(logo_resource_mode_probe
    tests/support/logo_resource_mode_probe.cpp)
  target_link_libraries(logo_resource_mode_probe PRIVATE caocao_core)

  add_executable(packed_transition_event_test
    tests/packed_transition_event_test.cpp)
  target_link_libraries(packed_transition_event_test PRIVATE caocao_core)
  target_compile_definitions(packed_transition_event_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME packed_transition_event
    COMMAND packed_transition_event_test)

  add_executable(packed_transition_event_probe
    tests/support/packed_transition_event_probe.cpp)
  target_link_libraries(packed_transition_event_probe PRIVATE caocao_core)

  add_executable(native_string_compare_test
    tests/native_string_compare_test.cpp)
  target_link_libraries(native_string_compare_test PRIVATE caocao_core)
  target_compile_definitions(native_string_compare_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME native_string_compare COMMAND native_string_compare_test)

  add_executable(native_string_compare_probe
    tests/support/native_string_compare_probe.cpp)
  target_link_libraries(native_string_compare_probe PRIVATE caocao_core)

  add_executable(session_hover_release_test
    tests/session_hover_release_test.cpp)
  target_link_libraries(session_hover_release_test PRIVATE caocao_core)
  target_compile_definitions(session_hover_release_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME session_hover_release COMMAND session_hover_release_test)

  add_executable(session_hover_release_probe
    tests/support/session_hover_release_probe.cpp)
  target_link_libraries(session_hover_release_probe PRIVATE caocao_core)

  add_executable(packed_map_region_event_test
    tests/packed_map_region_event_test.cpp)
  target_link_libraries(packed_map_region_event_test PRIVATE caocao_core)
  target_compile_definitions(packed_map_region_event_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME packed_map_region_event COMMAND packed_map_region_event_test)

  add_executable(packed_map_region_event_probe
    tests/support/packed_map_region_event_probe.cpp)
  target_link_libraries(packed_map_region_event_probe PRIVATE caocao_core)

  add_executable(packed_effect_event_test
    tests/packed_effect_event_test.cpp)
  target_link_libraries(packed_effect_event_test PRIVATE caocao_core)
  target_compile_definitions(packed_effect_event_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME packed_effect_event COMMAND packed_effect_event_test)

  add_executable(packed_effect_event_probe
    tests/support/packed_effect_event_probe.cpp)
  target_link_libraries(packed_effect_event_probe PRIVATE caocao_core)

  add_executable(small_map_window_procedure_test
    tests/small_map_window_procedure_test.cpp)
  target_link_libraries(small_map_window_procedure_test PRIVATE caocao_core)
  target_compile_definitions(small_map_window_procedure_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME small_map_window_procedure
    COMMAND small_map_window_procedure_test)

  add_executable(small_map_window_procedure_probe
    tests/support/small_map_window_procedure_probe.cpp)
  target_link_libraries(small_map_window_procedure_probe PRIVATE caocao_core)

  add_executable(command_line_tokenizer_test
    tests/command_line_tokenizer_test.cpp)
  target_link_libraries(command_line_tokenizer_test PRIVATE caocao_core)
  target_compile_definitions(command_line_tokenizer_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME command_line_tokenizer COMMAND command_line_tokenizer_test)

  add_executable(command_line_tokenizer_probe
    tests/support/command_line_tokenizer_probe.cpp)
  target_link_libraries(command_line_tokenizer_probe PRIVATE caocao_core)

  add_executable(environment_argument_table_test
    tests/environment_argument_table_test.cpp)
  target_link_libraries(environment_argument_table_test PRIVATE caocao_core)
  target_compile_definitions(environment_argument_table_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME environment_argument_table
    COMMAND environment_argument_table_test)

  add_executable(environment_argument_table_probe
    tests/support/environment_argument_table_probe.cpp)
  target_link_libraries(environment_argument_table_probe PRIVATE caocao_core)

  add_executable(startup_command_line_test
    tests/startup_command_line_test.cpp)
  target_link_libraries(startup_command_line_test PRIVATE caocao_core)
  target_compile_definitions(startup_command_line_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_command_line COMMAND startup_command_line_test)

  add_executable(startup_command_line_probe
    tests/support/startup_command_line_probe.cpp)
  target_link_libraries(startup_command_line_probe PRIVATE caocao_core)

  add_executable(startup_environment_strings_test
    tests/startup_environment_strings_test.cpp)
  target_link_libraries(startup_environment_strings_test PRIVATE caocao_core)
  target_compile_definitions(startup_environment_strings_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_environment_strings
    COMMAND startup_environment_strings_test)

  add_executable(startup_environment_strings_probe
    tests/support/startup_environment_strings_probe.cpp)
  target_link_libraries(startup_environment_strings_probe PRIVATE caocao_core)

  add_executable(startup_io_handles_test tests/startup_io_handles_test.cpp)
  target_link_libraries(startup_io_handles_test PRIVATE caocao_core)
  target_compile_definitions(startup_io_handles_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_io_handles COMMAND startup_io_handles_test)

  add_executable(startup_io_handles_probe
    tests/support/startup_io_handles_probe.cpp)
  target_link_libraries(startup_io_handles_probe PRIVATE caocao_core)

  add_executable(autodll_io_init_test tests/autodll_io_init_test.cpp)
  target_link_libraries(autodll_io_init_test PRIVATE caocao_core)
  target_compile_definitions(autodll_io_init_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME autodll_io_init COMMAND autodll_io_init_test)

  add_executable(autodll_io_init_probe
    tests/support/autodll_io_init_probe.cpp)
  target_link_libraries(autodll_io_init_probe PRIVATE caocao_core)

  add_executable(autodll_io_cleanup_test tests/autodll_io_cleanup_test.cpp)
  target_link_libraries(autodll_io_cleanup_test PRIVATE caocao_core)
  target_compile_definitions(autodll_io_cleanup_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME autodll_io_cleanup COMMAND autodll_io_cleanup_test)

  add_executable(autodll_io_cleanup_probe
    tests/support/autodll_io_cleanup_probe.cpp)
  target_link_libraries(autodll_io_cleanup_probe PRIVATE caocao_core)

  add_executable(runtime_error_report_test
    tests/runtime_error_report_test.cpp)
  target_link_libraries(runtime_error_report_test PRIVATE caocao_core)
  target_compile_definitions(runtime_error_report_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME runtime_error_report COMMAND runtime_error_report_test)

  add_executable(runtime_error_report_probe
    tests/support/runtime_error_report_probe.cpp)
  target_link_libraries(runtime_error_report_probe PRIVATE caocao_core)

  add_executable(exception_filter_test tests/exception_filter_test.cpp)
  target_link_libraries(exception_filter_test PRIVATE caocao_core)
  target_compile_definitions(exception_filter_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME exception_filter COMMAND exception_filter_test)

  add_executable(exception_filter_probe
    tests/support/exception_filter_probe.cpp)
  target_link_libraries(exception_filter_probe PRIVATE caocao_core)

  add_executable(process_startup_test tests/process_startup_test.cpp)
  target_link_libraries(process_startup_test PRIVATE caocao_core)
  target_compile_definitions(process_startup_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME process_startup COMMAND process_startup_test)

  add_executable(process_startup_probe
    tests/support/process_startup_probe.cpp)
  target_link_libraries(process_startup_probe PRIVATE caocao_core)

  add_executable(koeicda_cd_audio_test tests/koeicda_cd_audio_test.cpp)
  target_link_libraries(koeicda_cd_audio_test PRIVATE caocao_core)
  target_compile_definitions(koeicda_cd_audio_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME koeicda_cd_audio COMMAND koeicda_cd_audio_test)

  add_executable(koeicda_cd_audio_probe
    tests/support/koeicda_cd_audio_probe.cpp)
  target_link_libraries(koeicda_cd_audio_probe PRIVATE caocao_core)

  add_executable(koeicda_crt_test tests/koeicda_crt_test.cpp)
  target_link_libraries(koeicda_crt_test PRIVATE caocao_core)
  target_compile_definitions(koeicda_crt_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME koeicda_crt COMMAND koeicda_crt_test)

  add_executable(koeicda_crt_probe tests/support/koeicda_crt_probe.cpp)
  target_link_libraries(koeicda_crt_probe PRIVATE caocao_core)

  add_executable(koeicda_runtime_test tests/koeicda_runtime_test.cpp)
  target_link_libraries(koeicda_runtime_test PRIVATE caocao_core)
  target_compile_definitions(koeicda_runtime_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME koeicda_runtime COMMAND koeicda_runtime_test)

  add_executable(koeicda_runtime_probe
    tests/support/koeicda_runtime_probe.cpp)
  target_link_libraries(koeicda_runtime_probe PRIVATE caocao_core)

  add_executable(koeicda_native_state_test
    tests/koeicda_native_state_test.cpp)
  target_link_libraries(koeicda_native_state_test PRIVATE caocao_core)
  add_test(NAME koeicda_native_state COMMAND koeicda_native_state_test)

  add_executable(autodll_locks_test tests/autodll_locks_test.cpp)
  target_link_libraries(autodll_locks_test PRIVATE caocao_core)
  target_compile_definitions(autodll_locks_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME autodll_locks COMMAND autodll_locks_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_locks.tsv)

  add_executable(autodll_locks_probe
    tests/support/autodll_locks_probe.cpp)
  target_link_libraries(autodll_locks_probe PRIVATE caocao_core)

  add_executable(autodll_crt_memory_test tests/autodll_crt_memory_test.cpp)
  target_link_libraries(autodll_crt_memory_test PRIVATE caocao_core)
  add_test(NAME autodll_crt_memory COMMAND autodll_crt_memory_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_crt_memory.tsv)

  add_executable(autodll_crt_memory_probe
    tests/support/autodll_crt_memory_probe.cpp)
  target_link_libraries(autodll_crt_memory_probe PRIVATE caocao_core)

  add_executable(autodll_locale_test tests/autodll_locale_test.cpp)
  target_link_libraries(autodll_locale_test PRIVATE caocao_core)
  add_test(NAME autodll_locale COMMAND autodll_locale_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_locale.tsv)

  add_executable(autodll_locale_probe
    tests/support/autodll_locale_probe.cpp)
  target_link_libraries(autodll_locale_probe PRIVATE caocao_core)

  add_executable(autodll_code_page_test tests/autodll_code_page_test.cpp)
  target_link_libraries(autodll_code_page_test PRIVATE caocao_core)
  add_test(NAME autodll_code_page COMMAND autodll_code_page_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_code_page.tsv)

  add_executable(autodll_code_page_probe
    tests/support/autodll_code_page_probe.cpp)
  target_link_libraries(autodll_code_page_probe PRIVATE caocao_core)

  add_executable(autodll_process_environment_test
    tests/autodll_process_environment_test.cpp)
  target_link_libraries(autodll_process_environment_test PRIVATE caocao_core)
  target_include_directories(autodll_process_environment_test PRIVATE
    tests/support)
  add_test(NAME autodll_process_environment
    COMMAND autodll_process_environment_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_process_environment.tsv)

  add_executable(autodll_process_environment_probe
    tests/support/autodll_process_environment_probe.cpp)
  target_link_libraries(autodll_process_environment_probe PRIVATE caocao_core)
  target_include_directories(autodll_process_environment_probe PRIVATE
    tests/support)

  add_executable(autodll_environment_strings_test
    tests/autodll_environment_strings_test.cpp)
  target_link_libraries(autodll_environment_strings_test PRIVATE caocao_core)
  target_include_directories(autodll_environment_strings_test PRIVATE
    tests/support)
  add_test(NAME autodll_environment_strings
    COMMAND autodll_environment_strings_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_environment_strings.tsv)

  add_executable(autodll_environment_strings_probe
    tests/support/autodll_environment_strings_probe.cpp)
  target_link_libraries(autodll_environment_strings_probe PRIVATE caocao_core)
  target_include_directories(autodll_environment_strings_probe PRIVATE
    tests/support)

  add_executable(autodll_autosave_configuration_test
    tests/autodll_autosave_configuration_test.cpp)
  target_link_libraries(autodll_autosave_configuration_test PRIVATE
    caocao_core)
  target_include_directories(autodll_autosave_configuration_test PRIVATE
    tests/support)
  add_test(NAME autodll_autosave_configuration
    COMMAND autodll_autosave_configuration_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_autosave_configuration.tsv)

  add_executable(autodll_autosave_configuration_probe
    tests/support/autodll_autosave_configuration_probe.cpp)
  target_link_libraries(autodll_autosave_configuration_probe PRIVATE
    caocao_core)
  target_include_directories(autodll_autosave_configuration_probe PRIVATE
    tests/support)

  add_executable(autodll_autosave_hook_test
    tests/autodll_autosave_hook_test.cpp)
  target_link_libraries(autodll_autosave_hook_test PRIVATE caocao_core)
  target_include_directories(autodll_autosave_hook_test PRIVATE tests/support)
  add_test(NAME autodll_autosave_hook
    COMMAND autodll_autosave_hook_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_autosave_hook.tsv)

  add_executable(autodll_autosave_hook_probe
    tests/support/autodll_autosave_hook_probe.cpp)
  target_link_libraries(autodll_autosave_hook_probe PRIVATE caocao_core)
  target_include_directories(autodll_autosave_hook_probe PRIVATE tests/support)

  add_executable(autodll_crt_startup_test
    tests/autodll_crt_startup_test.cpp)
  target_link_libraries(autodll_crt_startup_test PRIVATE caocao_core)
  target_include_directories(autodll_crt_startup_test PRIVATE tests/support)
  add_test(NAME autodll_crt_startup
    COMMAND autodll_crt_startup_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_crt_startup.tsv)

  add_executable(autodll_crt_startup_probe
    tests/support/autodll_crt_startup_probe.cpp)
  target_link_libraries(autodll_crt_startup_probe PRIVATE caocao_core)
  target_include_directories(autodll_crt_startup_probe PRIVATE tests/support)

  add_executable(autodll_dll_entry_test
    tests/autodll_dll_entry_test.cpp)
  target_link_libraries(autodll_dll_entry_test PRIVATE caocao_core)
  target_include_directories(autodll_dll_entry_test PRIVATE tests/support)
  add_test(NAME autodll_dll_entry
    COMMAND autodll_dll_entry_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_dll_entry.tsv)

  add_executable(autodll_dll_entry_probe
    tests/support/autodll_dll_entry_probe.cpp)
  target_link_libraries(autodll_dll_entry_probe PRIVATE caocao_core)
  target_include_directories(autodll_dll_entry_probe PRIVATE tests/support)

  add_executable(autodll_stack_overflow_test
    tests/autodll_stack_overflow_test.cpp)
  target_link_libraries(autodll_stack_overflow_test PRIVATE caocao_core)
  target_include_directories(autodll_stack_overflow_test PRIVATE tests/support)
  add_test(NAME autodll_stack_overflow
    COMMAND autodll_stack_overflow_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_stack_overflow.tsv)

  add_executable(autodll_stack_overflow_probe
    tests/support/autodll_stack_overflow_probe.cpp)
  target_link_libraries(autodll_stack_overflow_probe PRIVATE caocao_core)
  target_include_directories(autodll_stack_overflow_probe PRIVATE tests/support)

  add_executable(autodll_exception_validation_test
    tests/autodll_exception_validation_test.cpp)
  target_link_libraries(autodll_exception_validation_test PRIVATE caocao_core)
  target_include_directories(autodll_exception_validation_test PRIVATE
    tests/support)
  add_test(NAME autodll_exception_validation
    COMMAND autodll_exception_validation_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_exception_validation.tsv)

  add_executable(autodll_exception_validation_probe
    tests/support/autodll_exception_validation_probe.cpp)
  target_link_libraries(autodll_exception_validation_probe PRIVATE caocao_core)
  target_include_directories(autodll_exception_validation_probe PRIVATE
    tests/support)

  add_executable(autodll_locale_cleanup_test
    tests/autodll_locale_cleanup_test.cpp)
  target_link_libraries(autodll_locale_cleanup_test PRIVATE caocao_core)
  add_test(NAME autodll_locale_cleanup
    COMMAND autodll_locale_cleanup_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_locale_cleanup.tsv)

  add_executable(autodll_locale_cleanup_probe
    tests/support/autodll_locale_cleanup_probe.cpp)
  target_link_libraries(autodll_locale_cleanup_probe PRIVATE caocao_core)

  add_executable(autodll_thread_cleanup_test
    tests/autodll_thread_cleanup_test.cpp)
  target_link_libraries(autodll_thread_cleanup_test PRIVATE caocao_core)
  add_test(NAME autodll_thread_cleanup
    COMMAND autodll_thread_cleanup_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_thread_cleanup.tsv)

  add_executable(autodll_thread_cleanup_probe
    tests/support/autodll_thread_cleanup_probe.cpp)
  target_link_libraries(autodll_thread_cleanup_probe PRIVATE caocao_core)

  add_executable(autodll_thread_record_test
    tests/autodll_thread_record_test.cpp)
  target_link_libraries(autodll_thread_record_test PRIVATE caocao_core)
  add_test(NAME autodll_thread_record
    COMMAND autodll_thread_record_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_thread_record.tsv)

  add_executable(autodll_thread_record_probe
    tests/support/autodll_thread_record_probe.cpp)
  target_link_libraries(autodll_thread_record_probe PRIVATE caocao_core)

  add_executable(autodll_thread_release_test
    tests/autodll_thread_release_test.cpp)
  target_link_libraries(autodll_thread_release_test PRIVATE caocao_core)
  add_test(NAME autodll_thread_release
    COMMAND autodll_thread_release_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_thread_release.tsv)

  add_executable(autodll_thread_release_probe
    tests/support/autodll_thread_release_probe.cpp)
  target_link_libraries(autodll_thread_release_probe PRIVATE caocao_core)

  add_executable(autodll_locale_release_test
    tests/autodll_locale_release_test.cpp)
  target_link_libraries(autodll_locale_release_test PRIVATE caocao_core)
  add_test(NAME autodll_locale_release
    COMMAND autodll_locale_release_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_locale_release.tsv)

  add_executable(autodll_locale_release_probe
    tests/support/autodll_locale_release_probe.cpp)
  target_link_libraries(autodll_locale_release_probe PRIVATE caocao_core)

  add_executable(autodll_thread_locale_test
    tests/autodll_thread_locale_test.cpp)
  target_link_libraries(autodll_thread_locale_test PRIVATE caocao_core)
  add_test(NAME autodll_thread_locale
    COMMAND autodll_thread_locale_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_thread_locale.tsv)

  add_executable(autodll_thread_locale_probe
    tests/support/autodll_thread_locale_probe.cpp)
  target_link_libraries(autodll_thread_locale_probe PRIVATE caocao_core)

  add_executable(autodll_runtime_doexit_test
    tests/autodll_runtime_doexit_test.cpp)
  target_link_libraries(autodll_runtime_doexit_test PRIVATE caocao_core)
  add_test(NAME autodll_runtime_doexit
    COMMAND autodll_runtime_doexit_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_runtime_doexit.tsv)

  add_executable(autodll_runtime_doexit_probe
    tests/support/autodll_runtime_doexit_probe.cpp)
  target_link_libraries(autodll_runtime_doexit_probe PRIVATE caocao_core)

  add_executable(autodll_thread_initialization_test
    tests/autodll_thread_initialization_test.cpp)
  target_link_libraries(autodll_thread_initialization_test PRIVATE caocao_core)
  target_include_directories(autodll_thread_initialization_test
    PRIVATE tests/support)
  add_test(NAME autodll_thread_initialization
    COMMAND autodll_thread_initialization_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_thread_initialization.tsv)

  add_executable(autodll_thread_initialization_probe
    tests/support/autodll_thread_initialization_probe.cpp)
  target_link_libraries(autodll_thread_initialization_probe PRIVATE caocao_core)
  target_include_directories(autodll_thread_initialization_probe
    PRIVATE tests/support)

  add_executable(autodll_runtime_exit_test
    tests/autodll_runtime_exit_test.cpp)
  target_link_libraries(autodll_runtime_exit_test PRIVATE caocao_core)
  add_test(NAME autodll_runtime_exit
    COMMAND autodll_runtime_exit_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_runtime_exit.tsv)

  add_executable(autodll_runtime_exit_probe
    tests/support/autodll_runtime_exit_probe.cpp)
  target_link_libraries(autodll_runtime_exit_probe PRIVATE caocao_core)

  add_executable(autodll_hook_worker_test
    tests/autodll_hook_worker_test.cpp)
  target_link_libraries(autodll_hook_worker_test PRIVATE caocao_core)
  add_test(NAME autodll_hook_worker
    COMMAND autodll_hook_worker_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_hook_worker.tsv)

  add_executable(autodll_hook_worker_probe
    tests/support/autodll_hook_worker_probe.cpp)
  target_link_libraries(autodll_hook_worker_probe PRIVATE caocao_core)

  add_executable(autodll_process_notification_test
    tests/autodll_process_notification_test.cpp)
  target_link_libraries(autodll_process_notification_test PRIVATE caocao_core)
  add_test(NAME autodll_process_notification
    COMMAND autodll_process_notification_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_process_notification.tsv)

  add_executable(autodll_process_notification_probe
    tests/support/autodll_process_notification_probe.cpp)
  target_link_libraries(autodll_process_notification_probe PRIVATE caocao_core)

  add_executable(autodll_runtime_error_test
    tests/autodll_runtime_error_test.cpp)
  target_link_libraries(autodll_runtime_error_test PRIVATE caocao_core)
  add_test(NAME autodll_runtime_error
    COMMAND autodll_runtime_error_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_runtime_error.tsv)

  add_executable(autodll_runtime_error_probe
    tests/support/autodll_runtime_error_probe.cpp)
  target_link_libraries(autodll_runtime_error_probe PRIVATE caocao_core)

  add_executable(autodll_locale_update_test
    tests/autodll_locale_update_test.cpp)
  target_link_libraries(autodll_locale_update_test PRIVATE caocao_core)
  add_test(NAME autodll_locale_update
    COMMAND autodll_locale_update_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_locale_update.tsv)

  add_executable(autodll_locale_update_probe
    tests/support/autodll_locale_update_probe.cpp)
  target_link_libraries(autodll_locale_update_probe PRIVATE caocao_core)

  add_executable(autodll_stack_probe_test
    tests/autodll_stack_probe_test.cpp)
  target_link_libraries(autodll_stack_probe_test PRIVATE caocao_core)
  add_test(NAME autodll_stack_probe
    COMMAND autodll_stack_probe_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_stack_probe.tsv)

  add_executable(autodll_stack_probe_probe
    tests/support/autodll_stack_probe_probe.cpp)
  target_link_libraries(autodll_stack_probe_probe PRIVATE caocao_core)

  add_executable(autodll_exception_context_test
    tests/autodll_exception_context_test.cpp)
  target_link_libraries(autodll_exception_context_test PRIVATE caocao_core)
  add_test(NAME autodll_exception_context
    COMMAND autodll_exception_context_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_exception_context.tsv)

  add_executable(autodll_exception_context_probe
    tests/support/autodll_exception_context_probe.cpp)
  target_link_libraries(autodll_exception_context_probe PRIVATE caocao_core)

  add_executable(autodll_exception_registration_test
    tests/autodll_exception_registration_test.cpp)
  target_link_libraries(autodll_exception_registration_test PRIVATE caocao_core)
  add_test(NAME autodll_exception_registration
    COMMAND autodll_exception_registration_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_exception_registration.tsv)

  add_executable(autodll_runtime_banner_test
    tests/autodll_runtime_banner_test.cpp)
  target_link_libraries(autodll_runtime_banner_test PRIVATE caocao_core)
  add_test(NAME autodll_runtime_banner
    COMMAND autodll_runtime_banner_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_runtime_banner.tsv)

  add_executable(autodll_runtime_banner_probe
    tests/support/autodll_runtime_banner_probe.cpp)
  target_link_libraries(autodll_runtime_banner_probe PRIVATE caocao_core)

  add_executable(autodll_local_unwind_test
    tests/autodll_local_unwind_test.cpp)
  target_link_libraries(autodll_local_unwind_test PRIVATE caocao_core)
  add_test(NAME autodll_local_unwind
    COMMAND autodll_local_unwind_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/local_unwind.tsv)

  add_executable(autodll_runtime_diagnostics_test
    tests/autodll_runtime_diagnostics_test.cpp)
  target_link_libraries(autodll_runtime_diagnostics_test PRIVATE caocao_core)
  add_test(NAME autodll_runtime_diagnostics
    COMMAND autodll_runtime_diagnostics_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_runtime_diagnostics.tsv)

  add_executable(autodll_runtime_diagnostics_probe
    tests/support/autodll_runtime_diagnostics_probe.cpp)
  target_link_libraries(autodll_runtime_diagnostics_probe PRIVATE caocao_core)

  add_executable(autodll_runtime_support_test
    tests/autodll_runtime_support_test.cpp)
  target_link_libraries(autodll_runtime_support_test PRIVATE caocao_core)
  add_test(NAME autodll_runtime_support COMMAND autodll_runtime_support_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_runtime_support.tsv)

  add_executable(autodll_runtime_support_probe
    tests/support/autodll_runtime_support_probe.cpp)
  target_link_libraries(autodll_runtime_support_probe PRIVATE caocao_core)

  add_executable(autodll_runtime_queries_test
    tests/autodll_runtime_queries_test.cpp)
  target_link_libraries(autodll_runtime_queries_test PRIVATE caocao_core)
  add_test(NAME autodll_runtime_queries COMMAND autodll_runtime_queries_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_runtime_queries.tsv)

  add_executable(autodll_runtime_queries_probe
    tests/support/autodll_runtime_queries_probe.cpp)
  target_link_libraries(autodll_runtime_queries_probe PRIVATE caocao_core)

  add_executable(autodll_initializer_tables_test
    tests/autodll_initializer_tables_test.cpp)
  target_link_libraries(autodll_initializer_tables_test PRIVATE caocao_core)
  add_test(NAME autodll_initializer_tables
    COMMAND autodll_initializer_tables_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_initializer_tables.tsv)

  add_executable(autodll_initializer_tables_probe
    tests/support/autodll_initializer_tables_probe.cpp)
  target_link_libraries(autodll_initializer_tables_probe PRIVATE caocao_core)

  add_executable(autodll_runtime_dispatch_test
    tests/autodll_runtime_dispatch_test.cpp)
  target_link_libraries(autodll_runtime_dispatch_test PRIVATE caocao_core)
  add_test(NAME autodll_runtime_dispatch COMMAND autodll_runtime_dispatch_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_runtime_dispatch.tsv)

  add_executable(autodll_runtime_dispatch_probe
    tests/support/autodll_runtime_dispatch_probe.cpp)
  target_link_libraries(autodll_runtime_dispatch_probe PRIVATE caocao_core)

  add_executable(autodll_runtime_foundation_test
    tests/autodll_runtime_foundation_test.cpp)
  target_link_libraries(autodll_runtime_foundation_test PRIVATE caocao_core)
  add_test(NAME autodll_runtime_foundation
    COMMAND autodll_runtime_foundation_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_runtime_foundation.tsv)

  add_executable(autodll_runtime_heap_test
    tests/autodll_runtime_heap_test.cpp)
  target_link_libraries(autodll_runtime_heap_test PRIVATE caocao_core)
  target_compile_definitions(autodll_runtime_heap_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME autodll_runtime_heap
    COMMAND autodll_runtime_heap_test)

  add_executable(autodll_runtime_heap_probe
    tests/support/autodll_runtime_heap_probe.cpp)
  target_link_libraries(autodll_runtime_heap_probe PRIVATE caocao_core)

  add_executable(autodll_small_block_heap_test
    tests/autodll_small_block_heap_test.cpp)
  target_link_libraries(autodll_small_block_heap_test PRIVATE caocao_core)
  add_test(NAME autodll_small_block_heap
    COMMAND autodll_small_block_heap_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_small_block_heap.tsv)

  add_executable(autodll_small_block_heap_probe
    tests/support/autodll_small_block_heap_probe.cpp)
  target_link_libraries(autodll_small_block_heap_probe PRIVATE caocao_core)

  add_executable(autodll_runtime_foundation_probe
    tests/support/autodll_runtime_foundation_probe.cpp)
  target_link_libraries(autodll_runtime_foundation_probe PRIVATE caocao_core)

  add_executable(autodll_calloc_test tests/autodll_calloc_test.cpp)
  target_link_libraries(autodll_calloc_test PRIVATE caocao_core)
  add_test(NAME autodll_calloc
    COMMAND autodll_calloc_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_calloc.tsv)

  add_executable(autodll_calloc_probe tests/support/autodll_calloc_probe.cpp)
  target_link_libraries(autodll_calloc_probe PRIVATE caocao_core)

  add_executable(autodll_free_test tests/autodll_free_test.cpp)
  target_link_libraries(autodll_free_test PRIVATE caocao_core)
  add_test(NAME autodll_free
    COMMAND autodll_free_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_free.tsv)

  add_executable(autodll_free_probe tests/support/autodll_free_probe.cpp)
  target_link_libraries(autodll_free_probe PRIVATE caocao_core)

  add_executable(autodll_realloc_test tests/autodll_realloc_test.cpp)
  target_link_libraries(autodll_realloc_test PRIVATE caocao_core)
  add_test(NAME autodll_realloc
    COMMAND autodll_realloc_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_realloc.tsv)

  add_executable(autodll_realloc_probe
    tests/support/autodll_realloc_probe.cpp)
  target_link_libraries(autodll_realloc_probe PRIVATE caocao_core)

  add_executable(autodll_onexit_test tests/autodll_onexit_test.cpp)
  target_link_libraries(autodll_onexit_test PRIVATE caocao_core)
  add_test(NAME autodll_onexit
    COMMAND autodll_onexit_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_onexit.tsv)

  add_executable(autodll_onexit_probe
    tests/support/autodll_onexit_probe.cpp)
  target_link_libraries(autodll_onexit_probe PRIVATE caocao_core)

  add_executable(autodll_command_line_test tests/autodll_command_line_test.cpp)
  target_link_libraries(autodll_command_line_test PRIVATE caocao_core)
  add_test(NAME autodll_command_line
    COMMAND autodll_command_line_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/command_line_tokenizer.tsv)

  add_executable(autodll_command_line_probe
    tests/support/autodll_command_line_probe.cpp)
  target_link_libraries(autodll_command_line_probe PRIVATE caocao_core)

  add_executable(autodll_command_line_initializer_test
    tests/autodll_command_line_initializer_test.cpp)
  target_link_libraries(autodll_command_line_initializer_test PRIVATE
    caocao_core)
  add_test(NAME autodll_command_line_initializer
    COMMAND autodll_command_line_initializer_test
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/autodll_command_line_initializer.tsv)

  add_executable(autodll_command_line_initializer_probe
    tests/support/autodll_command_line_initializer_probe.cpp)
  target_link_libraries(autodll_command_line_initializer_probe PRIVATE
    caocao_core)

  add_executable(dll_module_host tests/support/dll_module_host.cpp)

  add_executable(autodll_crt_init_exception_probe
    tests/support/autodll_crt_init_exception_probe.cpp)

  add_executable(packed_configuration_override_test
    tests/packed_configuration_override_test.cpp)
  target_link_libraries(packed_configuration_override_test PRIVATE caocao_core)
  target_compile_definitions(packed_configuration_override_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME packed_configuration_override
    COMMAND packed_configuration_override_test)

  add_executable(packed_configuration_override_probe
    tests/support/packed_configuration_override_probe.cpp)
  target_link_libraries(packed_configuration_override_probe PRIVATE caocao_core)

  add_executable(campaign_configuration_test
    tests/campaign_configuration_test.cpp)
  target_link_libraries(campaign_configuration_test PRIVATE caocao_core)
  target_compile_definitions(campaign_configuration_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME campaign_configuration COMMAND campaign_configuration_test)

  add_executable(campaign_configuration_probe
    tests/support/campaign_configuration_probe.cpp)
  target_link_libraries(campaign_configuration_probe PRIVATE caocao_core)

  add_executable(unit_order_sort_test tests/unit_order_sort_test.cpp)
  target_link_libraries(unit_order_sort_test PRIVATE caocao_core)
  target_compile_definitions(unit_order_sort_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME unit_order_sort COMMAND unit_order_sort_test)

  add_executable(unit_order_sort_probe tests/support/unit_order_sort_probe.cpp)
  target_link_libraries(unit_order_sort_probe PRIVATE caocao_core)

  add_executable(action_growth_row_test tests/action_growth_row_test.cpp)
  target_link_libraries(action_growth_row_test PRIVATE caocao_core)
  target_compile_definitions(action_growth_row_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_growth_row COMMAND action_growth_row_test)

  add_executable(action_growth_row_probe
    tests/support/action_growth_row_probe.cpp)
  target_link_libraries(action_growth_row_probe PRIVATE caocao_core)

  add_executable(action_data_loading_test tests/action_data_loading_test.cpp)
  target_link_libraries(action_data_loading_test PRIVATE caocao_core)
  target_compile_definitions(action_data_loading_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_data_loading COMMAND action_data_loading_test)

  add_executable(action_data_loading_probe
    tests/support/action_data_loading_probe.cpp)
  target_link_libraries(action_data_loading_probe PRIVATE caocao_core)

  add_executable(unit_record_effect_test tests/unit_record_effect_test.cpp)
  target_link_libraries(unit_record_effect_test PRIVATE caocao_core)
  add_test(NAME unit_record_effect COMMAND unit_record_effect_test)

  add_executable(action_value_display_test
    tests/action_value_display_test.cpp)
  target_link_libraries(action_value_display_test PRIVATE caocao_core)
  target_compile_definitions(action_value_display_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_value_display COMMAND action_value_display_test)

  add_executable(map_camera_initialization_test
    tests/map_camera_initialization_test.cpp)
  target_link_libraries(map_camera_initialization_test PRIVATE caocao_core)
  target_compile_definitions(map_camera_initialization_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_camera_initialization
    COMMAND map_camera_initialization_test)

  add_executable(map_camera_initialization_probe
    tests/support/map_camera_initialization_probe.cpp)
  target_link_libraries(map_camera_initialization_probe PRIVATE caocao_core)

  add_executable(map_marker_patterns_test
    tests/map_marker_patterns_test.cpp)
  target_link_libraries(map_marker_patterns_test PRIVATE caocao_core)
  target_compile_definitions(map_marker_patterns_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_marker_patterns
    COMMAND map_marker_patterns_test)

  add_executable(map_marker_patterns_probe
    tests/support/map_marker_patterns_probe.cpp)
  target_link_libraries(map_marker_patterns_probe PRIVATE caocao_core)

  add_executable(map_outline_test tests/map_outline_test.cpp)
  target_link_libraries(map_outline_test PRIVATE caocao_core)
  target_compile_definitions(map_outline_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_outline COMMAND map_outline_test)

  add_executable(map_outline_probe tests/support/map_outline_probe.cpp)
  target_link_libraries(map_outline_probe PRIVATE caocao_core)

  add_executable(map_marker_entries_test tests/map_marker_entries_test.cpp)
  target_link_libraries(map_marker_entries_test PRIVATE caocao_core)
  target_compile_definitions(map_marker_entries_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_marker_entries COMMAND map_marker_entries_test)

  add_executable(map_marker_entries_probe
    tests/support/map_marker_entries_probe.cpp)
  target_link_libraries(map_marker_entries_probe PRIVATE caocao_core)

  add_executable(map_cursor_resolve_test tests/map_cursor_resolve_test.cpp)
  target_link_libraries(map_cursor_resolve_test PRIVATE caocao_core)
  target_compile_definitions(map_cursor_resolve_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_cursor_resolve COMMAND map_cursor_resolve_test)

  add_executable(map_cursor_resolve_probe
    tests/support/map_cursor_resolve_probe.cpp)
  target_link_libraries(map_cursor_resolve_probe PRIVATE caocao_core)

  add_executable(map_unit_camera_focus_test
    tests/map_unit_camera_focus_test.cpp)
  target_link_libraries(map_unit_camera_focus_test PRIVATE caocao_core)
  target_compile_definitions(map_unit_camera_focus_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_unit_camera_focus
    COMMAND map_unit_camera_focus_test)

  add_executable(map_unit_camera_focus_probe
    tests/support/map_unit_camera_focus_probe.cpp)
  target_link_libraries(map_unit_camera_focus_probe PRIVATE caocao_core)

  add_executable(map_cursor_scroll_test
    tests/map_cursor_scroll_test.cpp)
  target_link_libraries(map_cursor_scroll_test PRIVATE caocao_core)
  target_compile_definitions(map_cursor_scroll_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_cursor_scroll COMMAND map_cursor_scroll_test)

  add_executable(map_cursor_scroll_probe
    tests/support/map_cursor_scroll_probe.cpp)
  target_link_libraries(map_cursor_scroll_probe PRIVATE caocao_core)

  add_executable(map_unit_hover_test
    tests/map_unit_hover_test.cpp)
  target_link_libraries(map_unit_hover_test PRIVATE caocao_core)
  target_compile_definitions(map_unit_hover_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_unit_hover COMMAND map_unit_hover_test)

  add_executable(map_unit_hover_probe
    tests/support/map_unit_hover_probe.cpp)
  target_link_libraries(map_unit_hover_probe PRIVATE caocao_core)

  add_executable(action_restore_sequence_test
    tests/action_restore_sequence_test.cpp)
  target_link_libraries(action_restore_sequence_test PRIVATE caocao_core)
  target_compile_definitions(action_restore_sequence_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_restore_sequence
    COMMAND action_restore_sequence_test)

  add_executable(action_restore_sequence_probe
    tests/support/action_restore_sequence_probe.cpp)
  target_link_libraries(action_restore_sequence_probe PRIVATE caocao_core)

  add_executable(action_unit_restore_test
    tests/action_unit_restore_test.cpp)
  target_link_libraries(action_unit_restore_test PRIVATE caocao_core)
  target_compile_definitions(action_unit_restore_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_restore
    COMMAND action_unit_restore_test)

  add_executable(action_unit_restore_probe
    tests/support/action_unit_restore_probe.cpp)
  target_link_libraries(action_unit_restore_probe PRIVATE caocao_core)

  add_executable(dialog_display_test tests/dialog_display_test.cpp)
  target_link_libraries(dialog_display_test PRIVATE caocao_core)
  target_compile_definitions(dialog_display_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_display COMMAND dialog_display_test)

  add_executable(dialog_display_probe
    tests/support/dialog_display_probe.cpp)
  target_link_libraries(dialog_display_probe PRIVATE caocao_core)

  add_executable(map_camera_alignment_test
    tests/map_camera_alignment_test.cpp)
  target_link_libraries(map_camera_alignment_test PRIVATE caocao_core)
  target_compile_definitions(map_camera_alignment_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_camera_alignment COMMAND map_camera_alignment_test)

  add_executable(map_camera_alignment_probe
    tests/support/map_camera_alignment_probe.cpp)
  target_link_libraries(map_camera_alignment_probe PRIVATE caocao_core)

  add_executable(map_cursor_position_test
    tests/map_cursor_position_test.cpp)
  target_link_libraries(map_cursor_position_test PRIVATE caocao_core)
  target_compile_definitions(map_cursor_position_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_cursor_position COMMAND map_cursor_position_test)

  add_executable(map_cursor_position_probe
    tests/support/map_cursor_position_probe.cpp)
  target_link_libraries(map_cursor_position_probe PRIVATE caocao_core)

  add_executable(map_interaction_state_test
    tests/map_interaction_state_test.cpp)
  target_link_libraries(map_interaction_state_test PRIVATE caocao_core)
  target_compile_definitions(map_interaction_state_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_interaction_state COMMAND map_interaction_state_test)

  add_executable(map_interaction_state_probe
    tests/support/map_interaction_state_probe.cpp)
  target_link_libraries(map_interaction_state_probe PRIVATE caocao_core)

  add_executable(map_selection_interaction_test
    tests/map_selection_interaction_test.cpp)
  target_link_libraries(map_selection_interaction_test PRIVATE caocao_core)
  target_compile_definitions(map_selection_interaction_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_selection_interaction
    COMMAND map_selection_interaction_test)

  add_executable(map_selection_interaction_probe
    tests/support/map_selection_interaction_probe.cpp)
  target_link_libraries(map_selection_interaction_probe PRIVATE caocao_core)

  add_executable(unit_action_selection_test
    tests/unit_action_selection_test.cpp)
  target_link_libraries(unit_action_selection_test PRIVATE caocao_core)
  target_compile_definitions(unit_action_selection_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME unit_action_selection COMMAND unit_action_selection_test)

  add_executable(unit_action_selection_probe
    tests/support/unit_action_selection_probe.cpp)
  target_link_libraries(unit_action_selection_probe PRIVATE caocao_core)

  add_executable(map_camera_origin_motion_test
    tests/map_camera_origin_motion_test.cpp)
  target_link_libraries(map_camera_origin_motion_test PRIVATE caocao_core)
  target_compile_definitions(map_camera_origin_motion_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_camera_origin_motion
    COMMAND map_camera_origin_motion_test)

  add_executable(map_camera_origin_motion_probe
    tests/support/map_camera_origin_motion_probe.cpp)
  target_link_libraries(map_camera_origin_motion_probe PRIVATE caocao_core)

  add_executable(cursor_field_refresh_test
    tests/cursor_field_refresh_test.cpp)
  target_link_libraries(cursor_field_refresh_test PRIVATE caocao_core)
  target_compile_definitions(cursor_field_refresh_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME cursor_field_refresh COMMAND cursor_field_refresh_test)

  add_executable(cursor_field_refresh_probe
    tests/support/cursor_field_refresh_probe.cpp)
  target_link_libraries(cursor_field_refresh_probe PRIVATE caocao_core)

  add_executable(object_storage_initialization_test
    tests/object_storage_initialization_test.cpp)
  target_link_libraries(object_storage_initialization_test PRIVATE caocao_core)
  target_compile_definitions(object_storage_initialization_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME object_storage_initialization
    COMMAND object_storage_initialization_test)

  add_executable(object_storage_initialization_probe
    tests/support/object_storage_initialization_probe.cpp)
  target_link_libraries(object_storage_initialization_probe PRIVATE caocao_core)

  add_executable(record_stream_codecs_test
    tests/record_stream_codecs_test.cpp)
  target_link_libraries(record_stream_codecs_test PRIVATE caocao_core)
  target_compile_definitions(record_stream_codecs_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME record_stream_codecs
    COMMAND record_stream_codecs_test)

  add_executable(record_stream_codecs_probe
    tests/support/record_stream_codecs_probe.cpp)
  target_link_libraries(record_stream_codecs_probe PRIVATE caocao_core)

  add_executable(state_stream_persistence_test
    tests/state_stream_persistence_test.cpp)
  target_link_libraries(state_stream_persistence_test PRIVATE caocao_core)
  target_compile_definitions(state_stream_persistence_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME state_stream_persistence
    COMMAND state_stream_persistence_test)

  add_executable(state_stream_persistence_probe
    tests/support/state_stream_persistence_probe.cpp)
  target_link_libraries(state_stream_persistence_probe PRIVATE caocao_core)

  add_executable(map_selection_clamp_test
    tests/map_selection_clamp_test.cpp)
  target_link_libraries(map_selection_clamp_test PRIVATE caocao_core)
  target_compile_definitions(map_selection_clamp_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_selection_clamp
    COMMAND map_selection_clamp_test)

  add_executable(map_selection_clamp_probe
    tests/support/map_selection_clamp_probe.cpp)
  target_link_libraries(map_selection_clamp_probe PRIVATE caocao_core)

  add_executable(unit_coordinate_label_test
    tests/unit_coordinate_label_test.cpp)
  target_link_libraries(unit_coordinate_label_test PRIVATE caocao_core)
  target_compile_definitions(unit_coordinate_label_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME unit_coordinate_label
    COMMAND unit_coordinate_label_test)

  add_executable(unit_coordinate_label_probe
    tests/support/unit_coordinate_label_probe.cpp)
  target_link_libraries(unit_coordinate_label_probe PRIVATE caocao_core)

  add_executable(save_prompt_sequence_test
    tests/save_prompt_sequence_test.cpp)
  target_link_libraries(save_prompt_sequence_test PRIVATE caocao_core)
  target_compile_definitions(save_prompt_sequence_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME save_prompt_sequence
    COMMAND save_prompt_sequence_test)

  add_executable(save_prompt_sequence_probe
    tests/support/save_prompt_sequence_probe.cpp)
  target_link_libraries(save_prompt_sequence_probe PRIVATE caocao_core)

  add_executable(save_dialog_test
    tests/save_dialog_test.cpp)
  target_link_libraries(save_dialog_test PRIVATE caocao_core)
  target_compile_definitions(save_dialog_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME save_dialog COMMAND save_dialog_test)

  add_executable(save_dialog_probe
    tests/support/save_dialog_probe.cpp)
  target_link_libraries(save_dialog_probe PRIVATE caocao_core)

  add_executable(load_state_sequence_test
    tests/load_state_sequence_test.cpp)
  target_link_libraries(load_state_sequence_test PRIVATE caocao_core)
  target_compile_definitions(load_state_sequence_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME load_state_sequence COMMAND load_state_sequence_test)

  add_executable(load_state_sequence_probe
    tests/support/load_state_sequence_probe.cpp)
  target_link_libraries(load_state_sequence_probe PRIVATE caocao_core)

  add_executable(status_ui_toggle_test
    tests/status_ui_toggle_test.cpp)
  target_link_libraries(status_ui_toggle_test PRIVATE caocao_core)
  target_compile_definitions(status_ui_toggle_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME status_ui_toggle COMMAND status_ui_toggle_test)

  add_executable(status_ui_toggle_probe
    tests/support/status_ui_toggle_probe.cpp)
  target_link_libraries(status_ui_toggle_probe PRIVATE caocao_core)

  add_executable(popup_window_toggle_test
    tests/popup_window_toggle_test.cpp)
  target_link_libraries(popup_window_toggle_test PRIVATE caocao_core)
  target_compile_definitions(popup_window_toggle_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME popup_window_toggle COMMAND popup_window_toggle_test)

  add_executable(popup_window_toggle_probe
    tests/support/popup_window_toggle_probe.cpp)
  target_link_libraries(popup_window_toggle_probe PRIVATE caocao_core)

  add_executable(configuration_dialog_sequence_test
    tests/configuration_dialog_sequence_test.cpp)
  target_link_libraries(configuration_dialog_sequence_test PRIVATE caocao_core)
  target_compile_definitions(configuration_dialog_sequence_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME configuration_dialog_sequence
    COMMAND configuration_dialog_sequence_test)

  add_executable(configuration_dialog_sequence_probe
    tests/support/configuration_dialog_sequence_probe.cpp)
  target_link_libraries(configuration_dialog_sequence_probe PRIVATE caocao_core)

  add_executable(battle_phase_process_test
    tests/battle_phase_process_test.cpp)
  target_link_libraries(battle_phase_process_test PRIVATE caocao_core)
  target_compile_definitions(battle_phase_process_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME battle_phase_process COMMAND battle_phase_process_test)

  add_executable(battle_phase_process_probe
    tests/support/battle_phase_process_probe.cpp)
  target_link_libraries(battle_phase_process_probe PRIVATE caocao_core)

  add_executable(cursor_initialization_test
    tests/cursor_initialization_test.cpp)
  target_link_libraries(cursor_initialization_test PRIVATE caocao_core)
  target_compile_definitions(cursor_initialization_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME cursor_initialization COMMAND cursor_initialization_test)

  add_executable(cursor_initialization_probe
    tests/support/cursor_initialization_probe.cpp)
  target_link_libraries(cursor_initialization_probe PRIVATE caocao_core)

  add_executable(cursor_resource_loading_test
    tests/cursor_resource_loading_test.cpp)
  target_link_libraries(cursor_resource_loading_test PRIVATE caocao_core)
  target_compile_definitions(cursor_resource_loading_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME cursor_resource_loading COMMAND cursor_resource_loading_test)

  add_executable(cursor_resource_loading_probe
    tests/support/cursor_resource_loading_probe.cpp)
  target_link_libraries(cursor_resource_loading_probe PRIVATE caocao_core)

  add_executable(micro_wrappers_test
    tests/micro_wrappers_test.cpp)
  target_link_libraries(micro_wrappers_test PRIVATE caocao_core)
  target_compile_definitions(micro_wrappers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME micro_wrappers
    COMMAND micro_wrappers_test)

  add_executable(micro_wrappers_probe
    tests/support/micro_wrappers_probe.cpp)
  target_link_libraries(micro_wrappers_probe PRIVATE caocao_core)

  add_executable(resource_bridge_wrappers_test
    tests/resource_bridge_wrappers_test.cpp)
  target_link_libraries(resource_bridge_wrappers_test PRIVATE caocao_core)
  target_compile_definitions(resource_bridge_wrappers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME resource_bridge_wrappers
    COMMAND resource_bridge_wrappers_test)

  add_executable(resource_bridge_wrappers_probe
    tests/support/resource_bridge_wrappers_probe.cpp)
  target_link_libraries(resource_bridge_wrappers_probe PRIVATE caocao_core)

  add_executable(icon_image_list_test
    tests/icon_image_list_test.cpp)
  target_link_libraries(icon_image_list_test PRIVATE caocao_core)
  target_compile_definitions(icon_image_list_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME icon_image_list
    COMMAND icon_image_list_test)

  add_executable(icon_image_list_probe
    tests/support/icon_image_list_probe.cpp)
  target_link_libraries(icon_image_list_probe PRIVATE caocao_core)

  add_executable(resource_record_loaders_test
    tests/resource_record_loaders_test.cpp)
  target_link_libraries(resource_record_loaders_test PRIVATE caocao_core)
  target_compile_definitions(resource_record_loaders_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME resource_record_loaders
    COMMAND resource_record_loaders_test)

  add_executable(resource_record_loaders_probe
    tests/support/resource_record_loaders_probe.cpp)
  target_link_libraries(resource_record_loaders_probe PRIVATE caocao_core)

  add_executable(draw_state_wrappers_test
    tests/draw_state_wrappers_test.cpp)
  target_link_libraries(draw_state_wrappers_test PRIVATE caocao_core)
  target_compile_definitions(draw_state_wrappers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME draw_state_wrappers
    COMMAND draw_state_wrappers_test)

  add_executable(draw_state_wrappers_probe
    tests/support/draw_state_wrappers_probe.cpp)
  target_link_libraries(draw_state_wrappers_probe PRIVATE caocao_core)

  add_executable(tile_text_helpers_test
    tests/tile_text_helpers_test.cpp)
  target_link_libraries(tile_text_helpers_test PRIVATE caocao_core)
  target_compile_definitions(tile_text_helpers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME tile_text_helpers
    COMMAND tile_text_helpers_test)

  add_executable(tile_text_helpers_probe
    tests/support/tile_text_helpers_probe.cpp)
  target_link_libraries(tile_text_helpers_probe PRIVATE caocao_core)

  add_executable(text_formatting_probe
    tests/support/text_formatting_probe.cpp)
  target_link_libraries(text_formatting_probe PRIVATE caocao_core)

  add_executable(text_formatting_test
    tests/text_formatting_test.cpp)
  target_link_libraries(text_formatting_test PRIVATE caocao_core)
  target_compile_definitions(text_formatting_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME text_formatting
    COMMAND text_formatting_test)

  add_executable(text_window_lifecycle_test
    tests/text_window_lifecycle_test.cpp)
  target_link_libraries(text_window_lifecycle_test PRIVATE caocao_core)
  target_compile_definitions(text_window_lifecycle_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME text_window_lifecycle
    COMMAND text_window_lifecycle_test)

  add_executable(text_window_lifecycle_probe
    tests/support/text_window_lifecycle_probe.cpp)
  target_link_libraries(text_window_lifecycle_probe PRIVATE caocao_core)

  add_executable(object_table_lifecycles_test
    tests/object_table_lifecycles_test.cpp)
  target_link_libraries(object_table_lifecycles_test PRIVATE caocao_core)
  add_test(NAME object_table_lifecycles
    COMMAND object_table_lifecycles_test)

  add_executable(object_table_lifecycles_probe
    tests/support/object_table_lifecycles_probe.cpp)
  target_link_libraries(object_table_lifecycles_probe PRIVATE caocao_core)

  add_executable(native_forwarders_test
    tests/native_forwarders_test.cpp)
  target_link_libraries(native_forwarders_test PRIVATE caocao_core)
  add_test(NAME native_forwarders
    COMMAND native_forwarders_test)

  add_executable(cursor_lifecycle_test
    tests/cursor_lifecycle_test.cpp)
  target_link_libraries(cursor_lifecycle_test PRIVATE caocao_core)
  add_test(NAME cursor_lifecycle
    COMMAND cursor_lifecycle_test)

  add_executable(action_expand_candidates_probe
    tests/support/action_expand_candidates_probe.cpp)
  target_link_libraries(action_expand_candidates_probe PRIVATE caocao_core)

  add_executable(action_expand_candidates_test
    tests/action_expand_candidates_test.cpp)
  target_link_libraries(action_expand_candidates_test PRIVATE caocao_core)
  target_compile_definitions(action_expand_candidates_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_expand_candidates
    COMMAND action_expand_candidates_test)

  add_executable(action_candidate_filter_probe
    tests/support/action_candidate_filter_probe.cpp)
  target_link_libraries(action_candidate_filter_probe PRIVATE caocao_core)

  add_executable(action_candidate_filter_test
    tests/action_candidate_filter_test.cpp)
  target_link_libraries(action_candidate_filter_test PRIVATE caocao_core)
  target_compile_definitions(action_candidate_filter_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_candidate_filter
    COMMAND action_candidate_filter_test)

  add_executable(candidate_expansion_probe
    tests/support/candidate_expansion_probe.cpp)
  target_link_libraries(candidate_expansion_probe PRIVATE caocao_core)

  add_executable(candidate_expansion_test
    tests/candidate_expansion_test.cpp)
  target_link_libraries(candidate_expansion_test PRIVATE caocao_core)
  target_compile_definitions(candidate_expansion_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME candidate_expansion COMMAND candidate_expansion_test)

  add_executable(neighbor_coordinates_probe
    tests/support/neighbor_coordinates_probe.cpp)
  target_link_libraries(neighbor_coordinates_probe PRIVATE caocao_core)

  add_executable(neighbor_coordinates_test
    tests/neighbor_coordinates_test.cpp)
  target_link_libraries(neighbor_coordinates_test PRIVATE caocao_core)
  target_compile_definitions(neighbor_coordinates_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME neighbor_coordinates COMMAND neighbor_coordinates_test)

  add_executable(direction_candidate_probe
    tests/support/direction_candidate_probe.cpp)
  target_link_libraries(direction_candidate_probe PRIVATE caocao_core)

  add_executable(direction_candidate_test
    tests/direction_candidate_test.cpp)
  target_link_libraries(direction_candidate_test PRIVATE caocao_core)
  target_compile_definitions(direction_candidate_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME direction_candidate COMMAND direction_candidate_test)

  add_executable(action_range_probe tests/support/action_range_probe.cpp)
  target_link_libraries(action_range_probe PRIVATE caocao_core)

  add_executable(action_range_test tests/action_range_test.cpp)
  target_link_libraries(action_range_test PRIVATE caocao_core)
  target_compile_definitions(action_range_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_range COMMAND action_range_test)

  add_executable(action_records_probe
    tests/support/action_records_probe.cpp)
  target_link_libraries(action_records_probe PRIVATE caocao_core)

  add_executable(action_records_test tests/action_records_test.cpp)
  target_link_libraries(action_records_test PRIVATE caocao_core)
  target_compile_definitions(action_records_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_records COMMAND action_records_test)

  add_executable(action_stats_probe
    tests/support/action_stats_probe.cpp)
  target_link_libraries(action_stats_probe PRIVATE caocao_core)

  add_executable(action_stats_test tests/action_stats_test.cpp)
  target_link_libraries(action_stats_test PRIVATE caocao_core)
  target_compile_definitions(action_stats_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_stats COMMAND action_stats_test)

  add_executable(action_chance_probe
    tests/support/action_chance_probe.cpp)
  target_link_libraries(action_chance_probe PRIVATE caocao_core)

  add_executable(action_chance_test tests/action_chance_test.cpp)
  target_link_libraries(action_chance_test PRIVATE caocao_core)
  target_compile_definitions(action_chance_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_chance COMMAND action_chance_test)

  add_executable(action_scores_probe
    tests/support/action_scores_probe.cpp)
  target_link_libraries(action_scores_probe PRIVATE caocao_core)

  add_executable(action_scores_test tests/action_scores_test.cpp)
  target_link_libraries(action_scores_test PRIVATE caocao_core)
  target_compile_definitions(action_scores_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_scores COMMAND action_scores_test)

  add_executable(action_probability_probe
    tests/support/action_probability_probe.cpp)
  target_link_libraries(action_probability_probe PRIVATE caocao_core)

  add_executable(action_probability_test tests/action_probability_test.cpp)
  target_link_libraries(action_probability_test PRIVATE caocao_core)
  target_compile_definitions(action_probability_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_probability COMMAND action_probability_test)

  add_executable(combat_score_probe tests/support/combat_score_probe.cpp)
  target_link_libraries(combat_score_probe PRIVATE caocao_core)

  add_executable(combat_score_test tests/combat_score_test.cpp)
  target_link_libraries(combat_score_test PRIVATE caocao_core)
  target_compile_definitions(combat_score_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME combat_score COMMAND combat_score_test)

  add_executable(action_candidate_bonus_probe
    tests/support/action_candidate_bonus_probe.cpp)
  target_link_libraries(action_candidate_bonus_probe PRIVATE caocao_core)

  add_executable(action_candidate_bonus_test
    tests/action_candidate_bonus_test.cpp)
  target_link_libraries(action_candidate_bonus_test PRIVATE caocao_core)
  target_compile_definitions(action_candidate_bonus_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_candidate_bonus COMMAND action_candidate_bonus_test)

  add_executable(action_candidate_selection_probe
    tests/support/action_candidate_selection_probe.cpp)
  target_link_libraries(action_candidate_selection_probe PRIVATE caocao_core)

  add_executable(action_candidate_selection_test
    tests/action_candidate_selection_test.cpp)
  target_link_libraries(action_candidate_selection_test PRIVATE caocao_core)
  target_compile_definitions(action_candidate_selection_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_candidate_selection
    COMMAND action_candidate_selection_test)

  add_executable(action_priority_probe
    tests/support/action_priority_probe.cpp)
  target_link_libraries(action_priority_probe PRIVATE caocao_core)

  add_executable(action_priority_test tests/action_priority_test.cpp)
  target_link_libraries(action_priority_test PRIVATE caocao_core)
  target_compile_definitions(action_priority_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_priority COMMAND action_priority_test)

  add_executable(action_search_probe
    tests/support/action_search_probe.cpp)
  target_link_libraries(action_search_probe PRIVATE caocao_core)

  add_executable(action_search_test tests/action_search_test.cpp)
  target_link_libraries(action_search_test PRIVATE caocao_core)
  target_compile_definitions(action_search_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_search COMMAND action_search_test)

  add_executable(action_target_rectangle_probe
    tests/support/action_target_rectangle_probe.cpp)
  target_link_libraries(action_target_rectangle_probe PRIVATE caocao_core)
  add_test(NAME action_target_rectangle
    COMMAND action_target_rectangle_probe
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/action_target_rectangle.tsv")

  add_executable(action_search_leaf_probe
    tests/support/action_search_leaf_probe.cpp)
  target_link_libraries(action_search_leaf_probe PRIVATE caocao_core)
  add_executable(action_unit_record_probe
    tests/support/action_unit_record_probe.cpp)
  target_link_libraries(action_unit_record_probe PRIVATE caocao_core)
  add_test(NAME action_unit_record
    COMMAND action_unit_record_probe
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/action_unit_record.tsv")
  add_test(NAME action_search_leaf
    COMMAND action_search_leaf_probe
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/action_search_leaf.tsv")

  add_executable(action_command_handlers_test
    tests/action_command_handlers_test.cpp)
  target_link_libraries(action_command_handlers_test PRIVATE caocao_core)
  add_test(NAME action_command_handlers
    COMMAND action_command_handlers_test)

  add_executable(action_dialog_commands_test
    tests/action_dialog_commands_test.cpp)
  target_link_libraries(action_dialog_commands_test PRIVATE caocao_core)
  target_compile_definitions(action_dialog_commands_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_commands
    COMMAND action_dialog_commands_test)

  add_executable(action_availability_defaults_test
    tests/action_availability_defaults_test.cpp)
  target_link_libraries(action_availability_defaults_test PRIVATE caocao_core)
  add_test(NAME action_availability_defaults
    COMMAND action_availability_defaults_test)

  add_executable(action_dialog_runtime_test
    tests/action_dialog_runtime_test.cpp)
  target_link_libraries(action_dialog_runtime_test PRIVATE caocao_core)
  target_compile_definitions(action_dialog_runtime_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_runtime
    COMMAND action_dialog_runtime_test)

  add_executable(action_dialog_predicates_test
    tests/action_dialog_predicates_test.cpp)
  target_link_libraries(action_dialog_predicates_test PRIVATE caocao_core)
  target_compile_definitions(action_dialog_predicates_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_dialog_predicates
    COMMAND action_dialog_predicates_test)

  add_executable(action_dialog_commands_probe
    tests/support/action_dialog_commands_probe.cpp)
  target_link_libraries(action_dialog_commands_probe PRIVATE caocao_core)

  add_executable(action_dialog_runtime_probe
    tests/support/action_dialog_runtime_probe.cpp)
  target_link_libraries(action_dialog_runtime_probe PRIVATE caocao_core)

  add_executable(action_dialog_predicates_probe
    tests/support/action_dialog_predicates_probe.cpp)
  target_link_libraries(action_dialog_predicates_probe PRIVATE caocao_core)

  add_executable(window_child_handlers_test
    tests/window_child_handlers_test.cpp)
  target_link_libraries(window_child_handlers_test PRIVATE caocao_core)
  target_compile_definitions(window_child_handlers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_child_handlers
    COMMAND window_child_handlers_test)

  add_executable(window_child_handlers_probe
    tests/support/window_child_handlers_probe.cpp)
  target_link_libraries(window_child_handlers_probe PRIVATE caocao_core)

  add_executable(window_object_state_test
    tests/window_object_state_test.cpp)
  target_link_libraries(window_object_state_test PRIVATE caocao_core)
  target_compile_definitions(window_object_state_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_object_state
    COMMAND window_object_state_test)

  add_executable(window_object_state_probe
    tests/support/window_object_state_probe.cpp)
  target_link_libraries(window_object_state_probe PRIVATE caocao_core)

  add_executable(window_object_drag_test
    tests/window_object_drag_test.cpp)
  target_link_libraries(window_object_drag_test PRIVATE caocao_core)
  target_compile_definitions(window_object_drag_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_object_drag COMMAND window_object_drag_test)

  add_executable(window_object_drag_probe
    tests/support/window_object_drag_probe.cpp)
  target_link_libraries(window_object_drag_probe PRIVATE caocao_core)

  add_executable(native_window_procedures_test
    tests/native_window_procedures_test.cpp)
  target_link_libraries(native_window_procedures_test PRIVATE caocao_core)
  target_compile_definitions(native_window_procedures_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME native_window_procedures
    COMMAND native_window_procedures_test)

  add_executable(native_window_procedures_probe
    tests/support/native_window_procedures_probe.cpp)
  target_link_libraries(native_window_procedures_probe PRIVATE caocao_core)

  add_executable(window_class_registration_test
    tests/window_class_registration_test.cpp)
  target_link_libraries(window_class_registration_test PRIVATE caocao_core)
  target_compile_definitions(window_class_registration_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_class_registration
    COMMAND window_class_registration_test)

  add_executable(window_class_registration_probe
    tests/support/window_class_registration_probe.cpp)
  target_link_libraries(window_class_registration_probe PRIVATE caocao_core)

  add_executable(window_startup_forwarders_test
    tests/window_startup_forwarders_test.cpp)
  target_link_libraries(window_startup_forwarders_test PRIVATE caocao_core)
  target_compile_definitions(window_startup_forwarders_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_startup_forwarders
    COMMAND window_startup_forwarders_test)

  add_executable(window_startup_forwarders_probe
    tests/support/window_startup_forwarders_probe.cpp)
  target_link_libraries(window_startup_forwarders_probe PRIVATE caocao_core)

  add_executable(startup_lifecycle_wrappers_test
    tests/startup_lifecycle_wrappers_test.cpp)
  target_link_libraries(startup_lifecycle_wrappers_test PRIVATE caocao_core)
  target_compile_definitions(startup_lifecycle_wrappers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_lifecycle_wrappers
    COMMAND startup_lifecycle_wrappers_test)

  add_executable(startup_lifecycle_wrappers_probe
    tests/support/startup_lifecycle_wrappers_probe.cpp)
  target_link_libraries(startup_lifecycle_wrappers_probe PRIVATE caocao_core)

  add_executable(startup_object_initialization_test
    tests/startup_object_initialization_test.cpp)
  target_link_libraries(startup_object_initialization_test PRIVATE caocao_core)
  target_compile_definitions(startup_object_initialization_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_object_initialization
    COMMAND startup_object_initialization_test)

  add_executable(startup_object_initialization_probe
    tests/support/startup_object_initialization_probe.cpp)
  target_link_libraries(startup_object_initialization_probe PRIVATE caocao_core)

  add_executable(scene_resource_loading_test
    tests/scene_resource_loading_test.cpp)
  target_link_libraries(scene_resource_loading_test PRIVATE caocao_core)
  target_compile_definitions(scene_resource_loading_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME scene_resource_loading
    COMMAND scene_resource_loading_test)

  add_executable(scene_resource_loading_probe
    tests/support/scene_resource_loading_probe.cpp)
  target_link_libraries(scene_resource_loading_probe PRIVATE caocao_core)

  add_executable(scene_group_record_addition_test
    tests/scene_group_record_addition_test.cpp)
  target_link_libraries(scene_group_record_addition_test PRIVATE caocao_core)
  target_compile_definitions(scene_group_record_addition_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME scene_group_record_addition
    COMMAND scene_group_record_addition_test)

  add_executable(scene_group_record_addition_probe
    tests/support/scene_group_record_addition_probe.cpp)
  target_link_libraries(scene_group_record_addition_probe PRIVATE caocao_core)

  add_executable(scene_layer_presentation_test
    tests/scene_layer_presentation_test.cpp)
  target_link_libraries(scene_layer_presentation_test PRIVATE caocao_core)
  target_compile_definitions(scene_layer_presentation_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME scene_layer_presentation
    COMMAND scene_layer_presentation_test)

  add_executable(scene_layer_presentation_probe
    tests/support/scene_layer_presentation_probe.cpp)
  target_link_libraries(scene_layer_presentation_probe PRIVATE caocao_core)

  add_executable(scene_render_loop_test
    tests/scene_render_loop_test.cpp)
  target_link_libraries(scene_render_loop_test PRIVATE caocao_core)
  target_compile_definitions(scene_render_loop_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME scene_render_loop
    COMMAND scene_render_loop_test)

  add_executable(scene_render_loop_probe
    tests/support/scene_render_loop_probe.cpp)
  target_link_libraries(scene_render_loop_probe PRIVATE caocao_core)

  add_executable(scene_record_presentation_test
    tests/scene_record_presentation_test.cpp)
  target_link_libraries(scene_record_presentation_test PRIVATE caocao_core)
  target_compile_definitions(scene_record_presentation_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME scene_record_presentation
    COMMAND scene_record_presentation_test)

  add_executable(scene_record_presentation_probe
    tests/support/scene_record_presentation_probe.cpp)
  target_link_libraries(scene_record_presentation_probe PRIVATE caocao_core)

  add_executable(scene_object_table_lifecycle_test
    tests/scene_object_table_lifecycle_test.cpp)
  target_link_libraries(scene_object_table_lifecycle_test PRIVATE caocao_core)
  target_compile_definitions(scene_object_table_lifecycle_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME scene_object_table_lifecycle
    COMMAND scene_object_table_lifecycle_test)

  add_executable(scene_object_table_lifecycle_probe
    tests/support/scene_object_table_lifecycle_probe.cpp)
  target_link_libraries(scene_object_table_lifecycle_probe PRIVATE caocao_core)

  add_executable(scene_lifecycle_reset_test
    tests/scene_lifecycle_reset_test.cpp)
  target_link_libraries(scene_lifecycle_reset_test PRIVATE caocao_core)
  target_compile_definitions(scene_lifecycle_reset_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME scene_lifecycle_reset COMMAND scene_lifecycle_reset_test)

  add_executable(scene_lifecycle_reset_probe
    tests/support/scene_lifecycle_reset_probe.cpp)
  target_link_libraries(scene_lifecycle_reset_probe PRIVATE caocao_core)

  add_executable(scene_header_restore_test
    tests/scene_header_restore_test.cpp)
  target_link_libraries(scene_header_restore_test PRIVATE caocao_core)
  target_compile_definitions(scene_header_restore_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME scene_header_restore COMMAND scene_header_restore_test)

  add_executable(scene_header_restore_probe
    tests/support/scene_header_restore_probe.cpp)
  target_link_libraries(scene_header_restore_probe PRIVATE caocao_core)

  add_executable(scene_thread_start_test
    tests/scene_thread_start_test.cpp)
  target_link_libraries(scene_thread_start_test PRIVATE caocao_core)
  target_compile_definitions(scene_thread_start_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME scene_thread_start COMMAND scene_thread_start_test)

  add_executable(scene_thread_start_probe
    tests/support/scene_thread_start_probe.cpp)
  target_link_libraries(scene_thread_start_probe PRIVATE caocao_core)

  add_executable(scene_worker_start_test
    tests/scene_worker_start_test.cpp)
  target_link_libraries(scene_worker_start_test PRIVATE caocao_core)
  target_compile_definitions(scene_worker_start_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME scene_worker_start COMMAND scene_worker_start_test)

  add_executable(scene_worker_start_probe
    tests/support/scene_worker_start_probe.cpp)
  target_link_libraries(scene_worker_start_probe PRIVATE caocao_core)

  add_executable(scene_resource_table_test
    tests/scene_resource_table_test.cpp)
  target_link_libraries(scene_resource_table_test PRIVATE caocao_core)
  target_compile_definitions(scene_resource_table_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME scene_resource_table COMMAND scene_resource_table_test)

  add_executable(scene_resource_table_probe
    tests/support/scene_resource_table_probe.cpp)
  target_link_libraries(scene_resource_table_probe PRIVATE caocao_core)

  add_executable(scene_layer_load_test
    tests/scene_layer_load_test.cpp)
  target_link_libraries(scene_layer_load_test PRIVATE caocao_core)
  target_compile_definitions(scene_layer_load_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME scene_layer_load COMMAND scene_layer_load_test)

  add_executable(scene_layer_load_probe
    tests/support/scene_layer_load_probe.cpp)
  target_link_libraries(scene_layer_load_probe PRIVATE caocao_core)

  add_executable(scene_surface_composition_test
    tests/scene_surface_composition_test.cpp)
  target_link_libraries(scene_surface_composition_test PRIVATE caocao_core)
  target_compile_definitions(scene_surface_composition_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME scene_surface_composition
    COMMAND scene_surface_composition_test)

  add_executable(scene_surface_composition_probe
    tests/support/scene_surface_composition_probe.cpp)
  target_link_libraries(scene_surface_composition_probe PRIVATE caocao_core)

  add_executable(scene_composition_render_test
    tests/scene_composition_render_test.cpp)
  target_link_libraries(scene_composition_render_test PRIVATE caocao_core)
  target_compile_definitions(scene_composition_render_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME scene_composition_render
    COMMAND scene_composition_render_test)

  add_executable(scene_composition_render_probe
    tests/support/scene_composition_render_probe.cpp)
  target_link_libraries(scene_composition_render_probe PRIVATE caocao_core)

  add_executable(atl_destructor_wrappers_test
    tests/atl_destructor_wrappers_test.cpp)
  target_link_libraries(atl_destructor_wrappers_test PRIVATE caocao_core)
  target_compile_definitions(atl_destructor_wrappers_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME atl_destructor_wrappers
    COMMAND atl_destructor_wrappers_test)

  add_executable(atl_destructor_wrappers_probe
    tests/support/atl_destructor_wrappers_probe.cpp)
  target_link_libraries(atl_destructor_wrappers_probe PRIVATE caocao_core)

  add_executable(action_window_constructors_test
    tests/action_window_constructors_test.cpp)
  target_link_libraries(action_window_constructors_test PRIVATE caocao_core)
  target_compile_definitions(action_window_constructors_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_window_constructors
    COMMAND action_window_constructors_test)

  add_executable(action_window_constructors_probe
    tests/support/action_window_constructors_probe.cpp)
  target_link_libraries(action_window_constructors_probe PRIVATE caocao_core)

  add_executable(composite_constructors_test
    tests/composite_constructors_test.cpp)
  target_link_libraries(composite_constructors_test PRIVATE caocao_core)
  target_compile_definitions(composite_constructors_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME composite_constructors COMMAND composite_constructors_test)

  add_executable(composite_constructors_probe
    tests/support/composite_constructors_probe.cpp)
  target_link_libraries(composite_constructors_probe PRIVATE caocao_core)

  add_executable(startup_object_destruction_test
    tests/startup_object_destruction_test.cpp)
  target_link_libraries(startup_object_destruction_test PRIVATE caocao_core)
  target_compile_definitions(startup_object_destruction_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME startup_object_destruction
    COMMAND startup_object_destruction_test)

  add_executable(startup_object_destruction_probe
    tests/support/startup_object_destruction_probe.cpp)
  target_link_libraries(startup_object_destruction_probe PRIVATE caocao_core)

  add_executable(scene_lifecycle_members_test
    tests/scene_lifecycle_members_test.cpp)
  target_link_libraries(scene_lifecycle_members_test PRIVATE caocao_core)
  target_compile_definitions(scene_lifecycle_members_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME scene_lifecycle_members
    COMMAND scene_lifecycle_members_test)

  add_executable(scene_lifecycle_members_probe
    tests/support/scene_lifecycle_members_probe.cpp)
  target_link_libraries(scene_lifecycle_members_probe PRIVATE caocao_core)

  add_executable(action_list_test tests/action_list_test.cpp)
  target_link_libraries(action_list_test PRIVATE caocao_core)
  add_test(NAME action_list COMMAND action_list_test)

  add_executable(action_list_probe tests/support/action_list_probe.cpp)
  target_link_libraries(action_list_probe PRIVATE caocao_core)

  add_executable(native_action_initialization_probe
    tests/support/native_action_initialization_probe.cpp)
  target_link_libraries(native_action_initialization_probe PRIVATE caocao_core)

  add_executable(native_format_buffer_probe
    tests/support/native_format_buffer_probe.cpp)
  target_link_libraries(native_format_buffer_probe PRIVATE caocao_core)

  add_executable(native_action_lookup_probe
    tests/support/native_action_lookup_probe.cpp)
  target_link_libraries(native_action_lookup_probe PRIVATE caocao_core)

  add_executable(native_action_layout_probe
    tests/support/native_action_layout_probe.cpp)
  target_link_libraries(native_action_layout_probe PRIVATE caocao_core)

  add_executable(action_status_text_test tests/action_status_text_test.cpp)
  target_link_libraries(action_status_text_test PRIVATE caocao_core)
  add_test(NAME action_status_text COMMAND action_status_text_test)

  add_executable(action_status_text_probe
    tests/support/action_status_text_probe.cpp)
  target_link_libraries(action_status_text_probe PRIVATE caocao_core)

  add_executable(action_status_render_test tests/action_status_render_test.cpp)
  target_link_libraries(action_status_render_test PRIVATE caocao_core)
  add_test(NAME action_status_render COMMAND action_status_render_test)

  add_executable(action_status_render_probe
    tests/support/action_status_render_probe.cpp)
  target_link_libraries(action_status_render_probe PRIVATE caocao_core)

  add_executable(action_gauge_test tests/action_gauge_test.cpp)
  target_link_libraries(action_gauge_test PRIVATE caocao_core)
  add_test(NAME action_gauge COMMAND action_gauge_test)

  add_executable(action_gauge_probe tests/support/action_gauge_probe.cpp)
  target_link_libraries(action_gauge_probe PRIVATE caocao_core)

  add_executable(action_gauge_render_test tests/action_gauge_render_test.cpp)
  target_link_libraries(action_gauge_render_test PRIVATE caocao_core)
  add_test(NAME action_gauge_render COMMAND action_gauge_render_test)

  add_executable(action_gauge_render_probe
    tests/support/action_gauge_render_probe.cpp)
  target_link_libraries(action_gauge_render_probe PRIVATE caocao_core)

  add_executable(action_display_delta_test tests/action_display_delta_test.cpp)
  target_link_libraries(action_display_delta_test PRIVATE caocao_core)
  add_test(NAME action_display_delta COMMAND action_display_delta_test)

  add_executable(action_display_delta_probe
    tests/support/action_display_delta_probe.cpp)
  target_link_libraries(action_display_delta_probe PRIVATE caocao_core)

  add_executable(action_upgrade_requirement_test
    tests/action_upgrade_requirement_test.cpp)
  target_link_libraries(action_upgrade_requirement_test PRIVATE caocao_core)
  target_compile_definitions(action_upgrade_requirement_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_upgrade_requirement
    COMMAND action_upgrade_requirement_test)

  add_executable(action_upgrade_requirement_probe
    tests/support/action_upgrade_requirement_probe.cpp)
  target_link_libraries(action_upgrade_requirement_probe PRIVATE caocao_core)

  add_executable(action_panel_text_render_test
    tests/action_panel_text_render_test.cpp)
  target_link_libraries(action_panel_text_render_test PRIVATE caocao_core)
  target_compile_definitions(action_panel_text_render_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_panel_text_render
    COMMAND action_panel_text_render_test)

  add_executable(action_panel_text_render_probe
    tests/support/action_panel_text_render_probe.cpp)
  target_link_libraries(action_panel_text_render_probe PRIVATE caocao_core)

  add_executable(map_region_configure_test
    tests/map_region_configure_test.cpp)
  target_link_libraries(map_region_configure_test PRIVATE caocao_core)
  target_compile_definitions(map_region_configure_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_region_configure
    COMMAND map_region_configure_test)

  add_executable(map_region_configure_probe
    tests/support/map_region_configure_probe.cpp)
  target_link_libraries(map_region_configure_probe PRIVATE caocao_core)

  add_executable(action_panel_main_render_test
    tests/action_panel_main_render_test.cpp)
  target_link_libraries(action_panel_main_render_test PRIVATE caocao_core)
  target_compile_definitions(action_panel_main_render_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_panel_main_render
    COMMAND action_panel_main_render_test)

  add_executable(action_panel_main_render_probe
    tests/support/action_panel_main_render_probe.cpp)
  target_link_libraries(action_panel_main_render_probe PRIVATE caocao_core)

  add_executable(action_panel_refresh_test tests/action_panel_refresh_test.cpp)
  target_link_libraries(action_panel_refresh_test PRIVATE caocao_core)
  add_test(NAME action_panel_refresh COMMAND action_panel_refresh_test)

  add_executable(action_panel_refresh_probe
    tests/support/action_panel_refresh_probe.cpp)
  target_link_libraries(action_panel_refresh_probe PRIVATE caocao_core)

  add_executable(action_equipment_panel_test
    tests/action_equipment_panel_test.cpp)
  target_link_libraries(action_equipment_panel_test PRIVATE caocao_core)
  add_test(NAME action_equipment_panel COMMAND action_equipment_panel_test)

  add_executable(action_equipment_panel_probe
    tests/support/action_equipment_panel_probe.cpp)
  target_link_libraries(action_equipment_panel_probe PRIVATE caocao_core)

  add_executable(action_summary_panel_test
    tests/action_summary_panel_test.cpp)
  target_link_libraries(action_summary_panel_test PRIVATE caocao_core)
  add_test(NAME action_summary_panel COMMAND action_summary_panel_test)

  add_executable(action_summary_panel_probe
    tests/support/action_summary_panel_probe.cpp)
  target_link_libraries(action_summary_panel_probe PRIVATE caocao_core)

  add_executable(action_detail_panel_test
    tests/action_detail_panel_test.cpp)
  target_link_libraries(action_detail_panel_test PRIVATE caocao_core)
  add_test(NAME action_detail_panel COMMAND action_detail_panel_test)

  add_executable(action_detail_panel_probe
    tests/support/action_detail_panel_probe.cpp)
  target_link_libraries(action_detail_panel_probe PRIVATE caocao_core)

  add_executable(action_detail_hover_test
    tests/action_detail_hover_test.cpp)
  target_link_libraries(action_detail_hover_test PRIVATE caocao_core)
  target_compile_definitions(action_detail_hover_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_detail_hover COMMAND action_detail_hover_test)

  add_executable(action_detail_hover_probe
    tests/support/action_detail_hover_probe.cpp)
  target_link_libraries(action_detail_hover_probe PRIVATE caocao_core)

  add_executable(dialog_owner_chain_test
    tests/dialog_owner_chain_test.cpp)
  target_link_libraries(dialog_owner_chain_test PRIVATE caocao_core)
  target_compile_definitions(dialog_owner_chain_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_owner_chain COMMAND dialog_owner_chain_test)

  add_executable(dialog_owner_chain_probe
    tests/support/dialog_owner_chain_probe.cpp)
  target_link_libraries(dialog_owner_chain_probe PRIVATE caocao_core)

  add_executable(styled_text_renderer_test
    tests/styled_text_renderer_test.cpp)
  target_link_libraries(styled_text_renderer_test PRIVATE caocao_core)
  target_compile_definitions(styled_text_renderer_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME styled_text_renderer COMMAND styled_text_renderer_test)

  add_executable(styled_text_renderer_probe
    tests/support/styled_text_renderer_probe.cpp)
  target_link_libraries(styled_text_renderer_probe PRIVATE caocao_core)

  add_executable(window_hover_renderer_test
    tests/window_hover_renderer_test.cpp)
  target_link_libraries(window_hover_renderer_test PRIVATE caocao_core)
  target_compile_definitions(window_hover_renderer_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_hover_renderer COMMAND window_hover_renderer_test)

  add_executable(window_hover_renderer_probe
    tests/support/window_hover_renderer_probe.cpp)
  target_link_libraries(window_hover_renderer_probe PRIVATE caocao_core)

  add_executable(action_detail_window_procedure_test
    tests/action_detail_window_procedure_test.cpp)
  target_link_libraries(action_detail_window_procedure_test PRIVATE caocao_core)
  target_compile_definitions(action_detail_window_procedure_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_detail_window_procedure
    COMMAND action_detail_window_procedure_test)

  add_executable(action_detail_window_procedure_probe
    tests/support/action_detail_window_procedure_probe.cpp)
  target_link_libraries(action_detail_window_procedure_probe PRIVATE
    caocao_core)

  add_executable(action_window_procedures_test
    tests/action_window_procedures_test.cpp)
  target_link_libraries(action_window_procedures_test PRIVATE caocao_core)
  target_compile_definitions(action_window_procedures_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_window_procedures
    COMMAND action_window_procedures_test)

  add_executable(action_window_procedures_probe
    tests/support/action_window_procedures_probe.cpp)
  target_link_libraries(action_window_procedures_probe PRIVATE caocao_core)

  add_executable(settings_tab_switch_test
    tests/settings_tab_switch_test.cpp)
  target_link_libraries(settings_tab_switch_test PRIVATE caocao_core)
  target_compile_definitions(settings_tab_switch_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME settings_tab_switch COMMAND settings_tab_switch_test)

  add_executable(settings_tab_switch_probe
    tests/support/settings_tab_switch_probe.cpp)
  target_link_libraries(settings_tab_switch_probe PRIVATE caocao_core)

  add_executable(settings_window_initialization_test
    tests/settings_window_initialization_test.cpp)
  target_link_libraries(settings_window_initialization_test PRIVATE caocao_core)
  target_compile_definitions(settings_window_initialization_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME settings_window_initialization
    COMMAND settings_window_initialization_test)

  add_executable(settings_window_initialization_probe
    tests/support/settings_window_initialization_probe.cpp)
  target_link_libraries(settings_window_initialization_probe PRIVATE caocao_core)

  add_executable(settings_summary_window_test
    tests/settings_summary_window_test.cpp)
  target_link_libraries(settings_summary_window_test PRIVATE caocao_core)
  target_compile_definitions(settings_summary_window_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME settings_summary_window COMMAND settings_summary_window_test)

  add_executable(settings_summary_window_probe
    tests/support/settings_summary_window_probe.cpp)
  target_link_libraries(settings_summary_window_probe PRIVATE caocao_core)

  add_executable(settings_dialog_test
    tests/settings_dialog_test.cpp)
  target_link_libraries(settings_dialog_test PRIVATE caocao_core)
  target_compile_definitions(settings_dialog_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME settings_dialog COMMAND settings_dialog_test)

  add_executable(settings_dialog_probe
    tests/support/settings_dialog_probe.cpp)
  target_link_libraries(settings_dialog_probe PRIVATE caocao_core)

  add_executable(settings_mode_command_test
    tests/settings_mode_command_test.cpp)
  target_link_libraries(settings_mode_command_test PRIVATE caocao_core)
  target_include_directories(settings_mode_command_test
    PRIVATE tests/support)
  target_compile_definitions(settings_mode_command_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME settings_mode_command
    COMMAND settings_mode_command_test)

  add_executable(settings_mode_command_probe
    tests/support/settings_mode_command_probe.cpp)
  target_link_libraries(settings_mode_command_probe PRIVATE caocao_core)
  target_include_directories(settings_mode_command_probe
    PRIVATE tests/support)

  add_executable(settings_mode_button_draw_test
    tests/settings_mode_button_draw_test.cpp)
  target_link_libraries(settings_mode_button_draw_test PRIVATE caocao_core)
  target_include_directories(settings_mode_button_draw_test
    PRIVATE tests/support)
  target_compile_definitions(settings_mode_button_draw_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME settings_mode_button_draw
    COMMAND settings_mode_button_draw_test)

  add_executable(settings_mode_button_draw_probe
    tests/support/settings_mode_button_draw_probe.cpp)
  target_link_libraries(settings_mode_button_draw_probe PRIVATE caocao_core)
  target_include_directories(settings_mode_button_draw_probe
    PRIVATE tests/support)

  add_executable(action_unit_configuration_test
    tests/action_unit_configuration_test.cpp)
  target_link_libraries(action_unit_configuration_test PRIVATE caocao_core)
  target_include_directories(action_unit_configuration_test
    PRIVATE tests/support)
  target_compile_definitions(action_unit_configuration_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_configuration
    COMMAND action_unit_configuration_test)

  add_executable(action_unit_configuration_probe
    tests/support/action_unit_configuration_probe.cpp)
  target_link_libraries(action_unit_configuration_probe PRIVATE caocao_core)
  target_include_directories(action_unit_configuration_probe
    PRIVATE tests/support)

  add_executable(action_unit_region_reset_test
    tests/action_unit_region_reset_test.cpp)
  target_link_libraries(action_unit_region_reset_test PRIVATE caocao_core)
  target_include_directories(action_unit_region_reset_test
    PRIVATE tests/support)
  target_compile_definitions(action_unit_region_reset_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_region_reset
    COMMAND action_unit_region_reset_test)

  add_executable(action_unit_region_reset_probe
    tests/support/action_unit_region_reset_probe.cpp)
  target_link_libraries(action_unit_region_reset_probe PRIVATE caocao_core)
  target_include_directories(action_unit_region_reset_probe
    PRIVATE tests/support)

  add_executable(action_unit_region_commit_test
    tests/action_unit_region_commit_test.cpp)
  target_link_libraries(action_unit_region_commit_test PRIVATE caocao_core)
  target_include_directories(action_unit_region_commit_test
    PRIVATE tests/support)
  target_compile_definitions(action_unit_region_commit_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_region_commit
    COMMAND action_unit_region_commit_test)

  add_executable(action_unit_region_commit_probe
    tests/support/action_unit_region_commit_probe.cpp)
  target_link_libraries(action_unit_region_commit_probe PRIVATE caocao_core)
  target_include_directories(action_unit_region_commit_probe
    PRIVATE tests/support)

  add_executable(action_unit_group_assignment_test
    tests/action_unit_group_assignment_test.cpp)
  target_link_libraries(action_unit_group_assignment_test PRIVATE caocao_core)
  target_include_directories(action_unit_group_assignment_test
    PRIVATE tests/support)
  target_compile_definitions(action_unit_group_assignment_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_group_assignment
    COMMAND action_unit_group_assignment_test)

  add_executable(action_unit_group_assignment_probe
    tests/support/action_unit_group_assignment_probe.cpp)
  target_link_libraries(action_unit_group_assignment_probe PRIVATE caocao_core)
  target_include_directories(action_unit_group_assignment_probe
    PRIVATE tests/support)

  add_executable(action_unit_selection_commit_test
    tests/action_unit_selection_commit_test.cpp)
  target_link_libraries(action_unit_selection_commit_test PRIVATE caocao_core)
  target_include_directories(action_unit_selection_commit_test
    PRIVATE tests/support)
  target_compile_definitions(action_unit_selection_commit_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_unit_selection_commit
    COMMAND action_unit_selection_commit_test)

  add_executable(action_unit_selection_commit_probe
    tests/support/action_unit_selection_commit_probe.cpp)
  target_link_libraries(action_unit_selection_commit_probe PRIVATE caocao_core)
  target_include_directories(action_unit_selection_commit_probe
    PRIVATE tests/support)

  add_executable(settings_window_position_test
    tests/settings_window_position_test.cpp)
  target_link_libraries(settings_window_position_test PRIVATE caocao_core)
  target_include_directories(settings_window_position_test
    PRIVATE tests/support)
  target_compile_definitions(settings_window_position_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME settings_window_position
    COMMAND settings_window_position_test)

  add_executable(settings_window_position_probe
    tests/support/settings_window_position_probe.cpp)
  target_link_libraries(settings_window_position_probe PRIVATE caocao_core)
  target_include_directories(settings_window_position_probe
    PRIVATE tests/support)

  add_executable(settings_mode_selection_test
    tests/settings_mode_selection_test.cpp)
  target_link_libraries(settings_mode_selection_test PRIVATE caocao_core)
  target_include_directories(settings_mode_selection_test
    PRIVATE tests/support)
  target_compile_definitions(settings_mode_selection_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME settings_mode_selection
    COMMAND settings_mode_selection_test)

  add_executable(settings_mode_selection_probe
    tests/support/settings_mode_selection_probe.cpp)
  target_link_libraries(settings_mode_selection_probe PRIVATE caocao_core)
  target_include_directories(settings_mode_selection_probe
    PRIVATE tests/support)

  add_executable(settings_embedding_test
    tests/settings_embedding_test.cpp)
  target_link_libraries(settings_embedding_test PRIVATE caocao_core)
  target_include_directories(settings_embedding_test PRIVATE tests/support)
  target_compile_definitions(settings_embedding_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME settings_embedding COMMAND settings_embedding_test)

  add_executable(settings_embedding_probe
    tests/support/settings_embedding_probe.cpp)
  target_link_libraries(settings_embedding_probe PRIVATE caocao_core)
  target_include_directories(settings_embedding_probe PRIVATE tests/support)

  add_executable(settings_sort_test
    tests/settings_sort_test.cpp)
  target_link_libraries(settings_sort_test PRIVATE caocao_core)
  target_compile_definitions(settings_sort_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME settings_sort COMMAND settings_sort_test)

  add_executable(settings_sort_probe
    tests/support/settings_sort_probe.cpp)
  target_link_libraries(settings_sort_probe PRIVATE caocao_core)

  add_executable(suspend_resume_test
    tests/suspend_resume_test.cpp)
  target_link_libraries(suspend_resume_test PRIVATE caocao_core)
  target_include_directories(suspend_resume_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/tests)
  add_test(NAME suspend_resume COMMAND suspend_resume_test)

  add_executable(suspend_resume_probe
    tests/support/suspend_resume_probe.cpp)
  target_link_libraries(suspend_resume_probe PRIVATE caocao_core)
  target_include_directories(suspend_resume_probe PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/support)

  add_executable(action_unit_panel_test
    tests/action_unit_panel_test.cpp)
  target_link_libraries(action_unit_panel_test PRIVATE caocao_core)
  add_test(NAME action_unit_panel COMMAND action_unit_panel_test)

  add_executable(action_unit_panel_probe
    tests/support/action_unit_panel_probe.cpp)
  target_link_libraries(action_unit_panel_probe PRIVATE caocao_core)

  add_executable(action_terrain_panel_test
    tests/action_terrain_panel_test.cpp)
  target_link_libraries(action_terrain_panel_test PRIVATE caocao_core)
  add_test(NAME action_terrain_panel COMMAND action_terrain_panel_test)

  add_executable(action_terrain_panel_probe
    tests/support/action_terrain_panel_probe.cpp)
  target_link_libraries(action_terrain_panel_probe PRIVATE caocao_core)

  add_executable(complete_action_layout_test
    tests/complete_action_layout_test.cpp)
  target_link_libraries(complete_action_layout_test PRIVATE caocao_core)
  add_test(NAME complete_action_layout COMMAND complete_action_layout_test)

  add_executable(complete_action_layout_probe
    tests/support/complete_action_layout_probe.cpp)
  target_link_libraries(complete_action_layout_probe PRIVATE caocao_core)

  add_executable(action_panel_redraw_test
    tests/action_panel_redraw_test.cpp)
  target_link_libraries(action_panel_redraw_test PRIVATE caocao_core)
  add_test(NAME action_panel_redraw COMMAND action_panel_redraw_test)

  add_executable(action_panel_redraw_probe
    tests/support/action_panel_redraw_probe.cpp)
  target_link_libraries(action_panel_redraw_probe PRIVATE caocao_core)

  add_executable(action_dialog_lifecycle_test
    tests/action_dialog_lifecycle_test.cpp)
  target_link_libraries(action_dialog_lifecycle_test PRIVATE caocao_core)
  add_test(NAME action_dialog_lifecycle
    COMMAND action_dialog_lifecycle_test)

  add_executable(action_dialog_lifecycle_probe
    tests/support/action_dialog_lifecycle_probe.cpp)
  target_link_libraries(action_dialog_lifecycle_probe PRIVATE caocao_core)

  add_executable(native_object_lifecycle_test
    tests/native_object_lifecycle_test.cpp)
  target_link_libraries(native_object_lifecycle_test PRIVATE caocao_core)
  add_test(NAME native_object_lifecycle
    COMMAND native_object_lifecycle_test)

  add_executable(native_object_lifecycle_probe
    tests/support/native_object_lifecycle_probe.cpp)
  target_link_libraries(native_object_lifecycle_probe PRIVATE caocao_core)

  add_executable(native_object_wrappers_test
    tests/native_object_wrappers_test.cpp)
  target_link_libraries(native_object_wrappers_test PRIVATE caocao_core)
  add_test(NAME native_object_wrappers
    COMMAND native_object_wrappers_test)

  add_executable(native_object_wrappers_probe
    tests/support/native_object_wrappers_probe.cpp)
  target_link_libraries(native_object_wrappers_probe PRIVATE caocao_core)

  add_executable(action_window_exit_test tests/action_window_exit_test.cpp)
  target_link_libraries(action_window_exit_test PRIVATE caocao_core)
  add_test(NAME action_window_exit COMMAND action_window_exit_test)

  add_executable(action_window_exit_probe
    tests/support/action_window_exit_probe.cpp)
  target_link_libraries(action_window_exit_probe PRIVATE caocao_core)

  add_executable(dialog_value_sync_test tests/dialog_value_sync_test.cpp)
  target_link_libraries(dialog_value_sync_test PRIVATE caocao_core)
  add_test(NAME dialog_value_sync COMMAND dialog_value_sync_test)

  add_executable(dialog_value_sync_probe
    tests/support/dialog_value_sync_probe.cpp)
  target_link_libraries(dialog_value_sync_probe PRIVATE caocao_core)

  add_executable(action_record_count_test tests/action_record_count_test.cpp)
  target_link_libraries(action_record_count_test PRIVATE caocao_core)
  add_test(NAME action_record_count COMMAND action_record_count_test)

  add_executable(action_record_count_probe
    tests/support/action_record_count_probe.cpp)
  target_link_libraries(action_record_count_probe PRIVATE caocao_core)

  add_executable(bitmap_surface_cleanup_wrappers_test
    tests/bitmap_surface_cleanup_wrappers_test.cpp)
  target_link_libraries(bitmap_surface_cleanup_wrappers_test PRIVATE caocao_core)
  add_test(NAME bitmap_surface_cleanup_wrappers
    COMMAND bitmap_surface_cleanup_wrappers_test)

  add_executable(bitmap_surface_cleanup_wrappers_probe
    tests/support/bitmap_surface_cleanup_wrappers_probe.cpp)
  target_link_libraries(bitmap_surface_cleanup_wrappers_probe PRIVATE caocao_core)

  add_executable(rich_edit_message_helpers_test
    tests/rich_edit_message_helpers_test.cpp)
  target_link_libraries(rich_edit_message_helpers_test PRIVATE caocao_core)
  add_test(NAME rich_edit_message_helpers
    COMMAND rich_edit_message_helpers_test)

  add_executable(rich_edit_message_helpers_probe
    tests/support/rich_edit_message_helpers_probe.cpp)
  target_link_libraries(rich_edit_message_helpers_probe PRIVATE caocao_core)

  add_executable(direct_sound_test tests/direct_sound_test.cpp)
  target_link_libraries(direct_sound_test PRIVATE caocao_core)
  target_compile_definitions(direct_sound_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME direct_sound COMMAND direct_sound_test)

  add_executable(direct_sound_probe tests/support/direct_sound_probe.cpp)
  target_link_libraries(direct_sound_probe PRIVATE caocao_core)

  add_executable(tile_lookup_probe tests/support/tile_lookup_probe.cpp)
  target_link_libraries(tile_lookup_probe PRIVATE caocao_core)

  add_executable(tile_lookup_test tests/tile_lookup_test.cpp)
  target_link_libraries(tile_lookup_test PRIVATE caocao_core)
  target_compile_definitions(tile_lookup_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME tile_lookup COMMAND tile_lookup_test)

  add_executable(trivial_calls_probe tests/support/trivial_calls_probe.cpp)
  target_link_libraries(trivial_calls_probe PRIVATE caocao_core)

  add_executable(sequence_word_reader_test
    tests/sequence_word_reader_test.cpp)
  target_link_libraries(sequence_word_reader_test PRIVATE caocao_core)
  add_test(NAME sequence_word_reader COMMAND sequence_word_reader_test)

  add_executable(sequence_storage_test tests/sequence_storage_test.cpp)
  target_link_libraries(sequence_storage_test PRIVATE caocao_core)
  add_test(NAME sequence_storage COMMAND sequence_storage_test)

  add_executable(sequence_storage_probe
    tests/support/sequence_storage_probe.cpp)
  target_link_libraries(sequence_storage_probe PRIVATE caocao_core)

  add_executable(sequence_runtime_test tests/sequence_runtime_test.cpp)
  target_link_libraries(sequence_runtime_test PRIVATE caocao_core)
  add_test(NAME sequence_runtime COMMAND sequence_runtime_test)

  add_executable(sequence_runtime_probe
    tests/support/sequence_runtime_probe.cpp)
  target_link_libraries(sequence_runtime_probe PRIVATE caocao_core)

  add_executable(sequence_status_handler_test
    tests/sequence_status_handler_test.cpp)
  target_link_libraries(sequence_status_handler_test PRIVATE caocao_core)
  target_compile_definitions(sequence_status_handler_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME sequence_status_handler
    COMMAND sequence_status_handler_test)

  add_executable(sequence_status_handler_probe
    tests/support/sequence_status_handler_probe.cpp)
  target_link_libraries(sequence_status_handler_probe PRIVATE caocao_core)

  add_executable(exact_helpers_test tests/exact_helpers_test.cpp)
  target_link_libraries(exact_helpers_test PRIVATE caocao_core)
  add_test(NAME exact_helpers COMMAND exact_helpers_test)

  if(WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 4)
    add_executable(startup_heap_test tests/startup_heap_test.cpp)
    target_link_libraries(startup_heap_test PRIVATE caocao_core)
    add_test(NAME startup_heap COMMAND startup_heap_test)

    add_executable(startup_heap_probe tests/support/startup_heap_probe.cpp)
    target_link_libraries(startup_heap_probe PRIVATE caocao_core)

    add_executable(exception_raise_probe
      tests/support/exception_raise_probe.cpp)
    target_link_libraries(exception_raise_probe PRIVATE caocao_core)

    add_executable(status_word_table_probe
      tests/support/status_word_table_probe.cpp)
    target_link_libraries(status_word_table_probe PRIVATE caocao_core)

    add_executable(vtable_dispatch_probe
      tests/support/vtable_dispatch_probe.cpp)
    target_link_libraries(vtable_dispatch_probe PRIVATE caocao_core)

    add_executable(grid_tables_probe
      tests/support/grid_tables_probe.cpp)
    target_link_libraries(grid_tables_probe PRIVATE caocao_core)

    add_executable(map_queries_probe
      tests/support/map_queries_probe.cpp)
    target_link_libraries(map_queries_probe PRIVATE caocao_core)

    add_executable(map_resource_loading_probe
      tests/support/map_resource_loading_probe.cpp)
    target_link_libraries(map_resource_loading_probe PRIVATE caocao_core)

    add_executable(dialog_entry_probe
      tests/support/dialog_entry_probe.cpp)
    target_link_libraries(dialog_entry_probe PRIVATE caocao_core)

    add_executable(dialog_flow_probe
      tests/support/dialog_flow_probe.cpp)
    target_include_directories(dialog_flow_probe PRIVATE tests)
    target_link_libraries(dialog_flow_probe PRIVATE caocao_core)

    add_executable(dialog_session_probe
      tests/support/dialog_session_probe.cpp)
    target_include_directories(dialog_session_probe PRIVATE tests)
    target_link_libraries(dialog_session_probe PRIVATE caocao_core)

    add_executable(dialog_session_constructor_probe
      tests/support/dialog_session_constructor_probe.cpp)
    target_include_directories(dialog_session_constructor_probe PRIVATE tests)
    target_link_libraries(dialog_session_constructor_probe PRIVATE caocao_core)

    add_executable(import_thunks_probe
      tests/support/import_thunks_probe.cpp)
    target_link_libraries(import_thunks_probe PRIVATE caocao_core)

    add_executable(exception_record_probe
      tests/support/exception_record_probe.cpp)
    target_link_libraries(exception_record_probe PRIVATE caocao_core)

    add_executable(abnormal_termination_probe
      tests/support/abnormal_termination_probe.cpp)
    target_link_libraries(abnormal_termination_probe PRIVATE caocao_core)

    add_executable(tick_count_probe
      tests/support/tick_count_probe.cpp)
    target_link_libraries(tick_count_probe PRIVATE caocao_core)

    add_executable(win32_image_wrappers_probe
      tests/support/win32_image_wrappers_probe.cpp)
    target_link_libraries(win32_image_wrappers_probe PRIVATE caocao_core)
  endif()

  add_executable(game_lookup_tables_test tests/game_lookup_tables_test.cpp)
  target_link_libraries(game_lookup_tables_test PRIVATE caocao_core)
  add_test(NAME game_lookup_tables COMMAND game_lookup_tables_test)

  add_executable(grid_tables_test tests/grid_tables_test.cpp)
  target_link_libraries(grid_tables_test PRIVATE caocao_core)
  add_test(NAME grid_tables COMMAND grid_tables_test)

  add_executable(map_resource_loading_test
    tests/map_resource_loading_test.cpp)
  target_link_libraries(map_resource_loading_test PRIVATE caocao_core)
  add_test(NAME map_resource_loading COMMAND map_resource_loading_test)

  add_executable(map_configuration_command_test
    tests/map_configuration_command_test.cpp)
  target_link_libraries(map_configuration_command_test PRIVATE caocao_core)
  target_include_directories(map_configuration_command_test PRIVATE tests)
  target_compile_definitions(map_configuration_command_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME map_configuration_command
    COMMAND map_configuration_command_test)

  add_executable(map_configuration_command_probe
    tests/support/map_configuration_command_probe.cpp)
  target_link_libraries(map_configuration_command_probe PRIVATE caocao_core)
  target_include_directories(map_configuration_command_probe PRIVATE
    tests/support)

  add_executable(map_queries_test tests/map_queries_test.cpp)
  target_link_libraries(map_queries_test PRIVATE caocao_core)
  add_test(NAME map_queries COMMAND map_queries_test)

  add_executable(game_status_test tests/game_status_test.cpp)
  target_link_libraries(game_status_test PRIVATE caocao_core)
  add_test(NAME game_status COMMAND game_status_test)

  add_executable(status_render_test tests/status_render_test.cpp)
  target_link_libraries(status_render_test PRIVATE caocao_core)
  add_test(NAME status_render COMMAND status_render_test)

  add_executable(status_render_probe tests/support/status_render_probe.cpp)
  target_link_libraries(status_render_probe PRIVATE caocao_core)

  add_executable(status_window_setup_probe
    tests/support/status_window_setup_probe.cpp)
  target_link_libraries(status_window_setup_probe PRIVATE caocao_core)
  add_executable(status_list_initialization_probe
    tests/support/status_list_initialization_probe.cpp)
  target_link_libraries(status_list_initialization_probe PRIVATE caocao_core)

  add_executable(unit_property_action_probe
    tests/support/unit_property_action_probe.cpp)
  target_link_libraries(unit_property_action_probe PRIVATE caocao_core)

  add_executable(unit_slot_action_probe
    tests/support/unit_slot_action_probe.cpp)
  target_link_libraries(unit_slot_action_probe PRIVATE caocao_core)

  add_executable(unit_class_change_action_probe
    tests/support/unit_class_change_action_probe.cpp)
  target_link_libraries(unit_class_change_action_probe PRIVATE caocao_core)

  add_executable(unit_item_action_probe
    tests/support/unit_item_action_probe.cpp)
  target_link_libraries(unit_item_action_probe PRIVATE caocao_core)

  add_executable(status_window_command_probe
    tests/support/status_window_command_probe.cpp)
  target_link_libraries(status_window_command_probe PRIVATE caocao_core)

  add_executable(status_window_procedure_probe
    tests/support/status_window_procedure_probe.cpp)
  target_include_directories(status_window_procedure_probe PRIVATE tests/support)
  target_link_libraries(status_window_procedure_probe PRIVATE caocao_core)

  add_executable(runtime_world_reset_probe
    tests/support/runtime_world_reset_probe.cpp)
  target_link_libraries(runtime_world_reset_probe PRIVATE caocao_core)

  add_executable(status_world_transition_probe
    tests/support/status_world_transition_probe.cpp)
  target_link_libraries(status_world_transition_probe PRIVATE caocao_core)

  add_executable(status_battle_layout_probe
    tests/support/status_battle_layout_probe.cpp)
  target_link_libraries(status_battle_layout_probe PRIVATE caocao_core)

  add_executable(status_map_frames_probe
    tests/support/status_map_frames_probe.cpp)
  target_link_libraries(status_map_frames_probe PRIVATE caocao_core)

  add_executable(status_records_test tests/status_records_test.cpp)
  target_link_libraries(status_records_test PRIVATE caocao_core)
  add_test(NAME status_records COMMAND status_records_test)

  add_executable(status_records_probe tests/support/status_records_probe.cpp)
  target_link_libraries(status_records_probe PRIVATE caocao_core)

  add_executable(status_record_step_test tests/status_record_step_test.cpp)
  target_link_libraries(status_record_step_test PRIVATE caocao_core)
  target_compile_definitions(status_record_step_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME status_record_step COMMAND status_record_step_test)

  add_executable(status_record_step_probe
    tests/support/status_record_step_probe.cpp)
  target_link_libraries(status_record_step_probe PRIVATE caocao_core)

  add_executable(status_record_stream_test tests/status_record_stream_test.cpp)
  target_link_libraries(status_record_stream_test PRIVATE caocao_core)
  target_compile_definitions(status_record_stream_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME status_record_stream COMMAND status_record_stream_test)

  add_executable(status_record_stream_probe
    tests/support/status_record_stream_probe.cpp)
  target_link_libraries(status_record_stream_probe PRIVATE caocao_core)

  add_executable(status_record_finish_probe
    tests/support/status_record_finish_probe.cpp)
  target_link_libraries(status_record_finish_probe PRIVATE caocao_core)

  add_executable(status_record_maintenance_probe
    tests/support/status_record_maintenance_probe.cpp)
  target_link_libraries(status_record_maintenance_probe PRIVATE caocao_core)

  add_executable(status_occupancy_probe
    tests/support/status_occupancy_probe.cpp)
  target_link_libraries(status_occupancy_probe PRIVATE caocao_core)

  add_executable(status_direction_selection_test
    tests/status_direction_selection_test.cpp)
  target_link_libraries(status_direction_selection_test PRIVATE caocao_core)
  add_test(NAME status_direction_selection
    COMMAND status_direction_selection_test)

  add_executable(status_direction_selection_probe
    tests/support/status_direction_selection_probe.cpp)
  target_link_libraries(status_direction_selection_probe PRIVATE caocao_core)

  add_executable(status_path_test tests/status_path_test.cpp)
  target_link_libraries(status_path_test PRIVATE caocao_core)
  target_compile_definitions(status_path_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME status_path COMMAND status_path_test)

  add_executable(status_path_probe tests/support/status_path_probe.cpp)
  target_link_libraries(status_path_probe PRIVATE caocao_core)

  add_executable(status_pair_direction_probe
    tests/support/status_pair_direction_probe.cpp)
  target_link_libraries(status_pair_direction_probe PRIVATE caocao_core)

  add_executable(status_record_lifecycle_probe
    tests/support/status_record_lifecycle_probe.cpp)
  target_link_libraries(status_record_lifecycle_probe PRIVATE caocao_core)

  add_executable(selector_lifecycle_probe
    tests/support/selector_lifecycle_probe.cpp)
  target_link_libraries(selector_lifecycle_probe PRIVATE caocao_core)

  add_executable(status_record_creation_probe
    tests/support/status_record_creation_probe.cpp)
  target_link_libraries(status_record_creation_probe PRIVATE caocao_core)

  add_executable(status_record_resource_probe
    tests/support/status_record_resource_probe.cpp)
  target_link_libraries(status_record_resource_probe PRIVATE caocao_core)

  add_executable(menu_state_probe tests/support/menu_state_probe.cpp)
  target_link_libraries(menu_state_probe PRIVATE caocao_core)

  add_executable(status_source_probe tests/support/status_source_probe.cpp)
  target_link_libraries(status_source_probe PRIVATE caocao_core)

    add_executable(position_records_test tests/position_records_test.cpp)
    target_link_libraries(position_records_test PRIVATE caocao_core)
    add_test(NAME position_records COMMAND position_records_test)

    add_executable(position_records_probe
      tests/support/position_records_probe.cpp)
    target_link_libraries(position_records_probe PRIVATE caocao_core)

  add_executable(game_time_test tests/game_time_test.cpp)
  target_link_libraries(game_time_test PRIVATE caocao_core)
  add_test(NAME game_time COMMAND game_time_test)

  add_executable(application_menu_extensions_test
    tests/application_menu_extensions_test.cpp)
  target_link_libraries(application_menu_extensions_test PRIVATE caocao_core)
  add_test(NAME application_menu_extensions
    COMMAND application_menu_extensions_test)

  add_executable(unit_class_attack_editor_test
    tests/unit_class_attack_editor_test.cpp)
  target_link_libraries(unit_class_attack_editor_test PRIVATE caocao_core)
  add_test(NAME unit_class_attack_editor
    COMMAND unit_class_attack_editor_test)

  add_executable(win32_image_wrappers_test tests/win32_image_wrappers_test.cpp)
  target_link_libraries(win32_image_wrappers_test PRIVATE caocao_core)
  add_test(NAME win32_image_wrappers COMMAND win32_image_wrappers_test)

  add_executable(native_object_test tests/native_object_test.cpp)
  target_link_libraries(native_object_test PRIVATE caocao_core)
  add_test(NAME native_object COMMAND native_object_test)

  add_executable(dialog_entry_test tests/dialog_entry_test.cpp)
  target_link_libraries(dialog_entry_test PRIVATE caocao_core)
  add_test(NAME dialog_entry COMMAND dialog_entry_test)

  add_executable(dialog_flow_test tests/dialog_flow_test.cpp)
  target_include_directories(dialog_flow_test PRIVATE tests)
  target_link_libraries(dialog_flow_test PRIVATE caocao_core)
  add_test(NAME dialog_flow COMMAND dialog_flow_test)

  add_executable(session_dialog_paint_test
    tests/session_dialog_paint_test.cpp)
  target_link_libraries(session_dialog_paint_test PRIVATE caocao_core)
  add_test(NAME session_dialog_paint COMMAND session_dialog_paint_test)

  add_executable(dialog_session_test tests/dialog_session_test.cpp)
  target_include_directories(dialog_session_test PRIVATE tests)
  target_link_libraries(dialog_session_test PRIVATE caocao_core)
  add_test(NAME dialog_session COMMAND dialog_session_test)

  add_executable(dialog_session_constructor_test
    tests/dialog_session_constructor_test.cpp)
  target_include_directories(dialog_session_constructor_test PRIVATE tests)
  target_link_libraries(dialog_session_constructor_test PRIVATE caocao_core)
  add_test(NAME dialog_session_constructor
    COMMAND dialog_session_constructor_test)

  add_executable(session_dialog_layout_test
    tests/session_dialog_layout_test.cpp)
  target_link_libraries(session_dialog_layout_test PRIVATE caocao_core)
  add_test(NAME session_dialog_layout COMMAND session_dialog_layout_test)

  add_executable(session_dialog_ui_test tests/session_dialog_ui_test.cpp)
  target_link_libraries(session_dialog_ui_test PRIVATE caocao_core)
  add_test(NAME session_dialog_ui COMMAND session_dialog_ui_test)

  add_executable(session_status_panel_test
    tests/session_status_panel_test.cpp)
  target_link_libraries(session_status_panel_test PRIVATE caocao_core)
  add_test(NAME session_status_panel COMMAND session_status_panel_test)

  add_executable(session_detail_background_test
    tests/session_detail_background_test.cpp)
  target_link_libraries(session_detail_background_test PRIVATE caocao_core)
  add_test(NAME session_detail_background COMMAND session_detail_background_test)

  add_executable(session_dialog_surfaces_test
    tests/session_dialog_surfaces_test.cpp)
  target_link_libraries(session_dialog_surfaces_test PRIVATE caocao_core)
  add_test(NAME session_dialog_surfaces COMMAND session_dialog_surfaces_test)

  add_executable(session_dialog_ui_probe
    tests/support/session_dialog_ui_probe.cpp)
  target_link_libraries(session_dialog_ui_probe PRIVATE caocao_core)

  add_executable(session_detail_background_probe
    tests/support/session_detail_background_probe.cpp)
  target_link_libraries(session_detail_background_probe PRIVATE caocao_core)

  add_executable(session_dialog_surfaces_probe
    tests/support/session_dialog_surfaces_probe.cpp)
  target_link_libraries(session_dialog_surfaces_probe PRIVATE caocao_core)

  add_executable(palette_blend_test tests/palette_blend_test.cpp)
  target_link_libraries(palette_blend_test PRIVATE caocao_core)
  target_compile_definitions(palette_blend_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME palette_blend COMMAND palette_blend_test)

  add_executable(palette_blend_probe
    tests/support/palette_blend_probe.cpp)
  target_link_libraries(palette_blend_probe PRIVATE caocao_core)

  add_executable(palette_reverse_test tests/palette_reverse_test.cpp)
  target_link_libraries(palette_reverse_test PRIVATE caocao_core)
  target_compile_definitions(palette_reverse_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME palette_reverse COMMAND palette_reverse_test)

  add_executable(palette_reverse_probe
    tests/support/palette_reverse_probe.cpp)
  target_link_libraries(palette_reverse_probe PRIVATE caocao_core)

  add_executable(palette_loading_test tests/palette_loading_test.cpp)
  target_link_libraries(palette_loading_test PRIVATE caocao_core)
  target_compile_definitions(palette_loading_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME palette_loading COMMAND palette_loading_test)

  add_executable(palette_loading_probe
    tests/support/palette_loading_probe.cpp)
  target_link_libraries(palette_loading_probe PRIVATE caocao_core)

  add_executable(palette_transition_test tests/palette_transition_test.cpp)
  target_link_libraries(palette_transition_test PRIVATE caocao_core)
  target_compile_definitions(palette_transition_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME palette_transition COMMAND palette_transition_test)

  add_executable(palette_transition_probe
    tests/support/palette_transition_probe.cpp)
  target_link_libraries(palette_transition_probe PRIVATE caocao_core)

  add_executable(window_transition_test tests/window_transition_test.cpp)
  target_link_libraries(window_transition_test PRIVATE caocao_core)
  target_compile_definitions(window_transition_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_transition COMMAND window_transition_test)

  add_executable(window_transition_probe
    tests/support/window_transition_probe.cpp)
  target_link_libraries(window_transition_probe PRIVATE caocao_core)

  add_executable(window_runtime_test tests/window_runtime_test.cpp)
  target_link_libraries(window_runtime_test PRIVATE caocao_core)
  target_compile_definitions(window_runtime_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_runtime COMMAND window_runtime_test)

  add_executable(window_runtime_probe
    tests/support/window_runtime_probe.cpp)
  target_link_libraries(window_runtime_probe PRIVATE caocao_core)

  add_executable(window_dialog_content_test
    tests/window_dialog_content_test.cpp)
  target_link_libraries(window_dialog_content_test PRIVATE caocao_core)
  target_compile_definitions(window_dialog_content_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_dialog_content COMMAND window_dialog_content_test)

  add_executable(window_dialog_content_probe
    tests/support/window_dialog_content_probe.cpp)
  target_link_libraries(window_dialog_content_probe PRIVATE caocao_core)

  add_executable(window_paint_forwarders_test
    tests/window_paint_forwarders_test.cpp)
  target_link_libraries(window_paint_forwarders_test PRIVATE caocao_core)
  target_compile_definitions(window_paint_forwarders_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_paint_forwarders
    COMMAND window_paint_forwarders_test)

  add_executable(window_paint_forwarders_probe
    tests/support/window_paint_forwarders_probe.cpp)
  target_link_libraries(window_paint_forwarders_probe PRIVATE caocao_core)

  add_executable(window_paint_runtime_test
    tests/window_paint_runtime_test.cpp)
  target_link_libraries(window_paint_runtime_test PRIVATE caocao_core)
  target_compile_definitions(window_paint_runtime_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_paint_runtime COMMAND window_paint_runtime_test)

  add_executable(window_paint_runtime_probe
    tests/support/window_paint_runtime_probe.cpp)
  target_link_libraries(window_paint_runtime_probe PRIVATE caocao_core)

  add_executable(window_control_text_test
    tests/window_control_text_test.cpp)
  target_link_libraries(window_control_text_test PRIVATE caocao_core)
  target_compile_definitions(window_control_text_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_control_text COMMAND window_control_text_test)

  add_executable(window_control_text_probe
    tests/support/window_control_text_probe.cpp)
  target_link_libraries(window_control_text_probe PRIVATE caocao_core)

  add_executable(window_static_control_test
    tests/window_static_control_test.cpp)
  target_link_libraries(window_static_control_test PRIVATE caocao_core)
  target_compile_definitions(window_static_control_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_static_control COMMAND window_static_control_test)

  add_executable(window_static_control_probe
    tests/support/window_static_control_probe.cpp)
  target_link_libraries(window_static_control_probe PRIVATE caocao_core)

  add_executable(window_button_paint_test
    tests/window_button_paint_test.cpp)
  target_link_libraries(window_button_paint_test PRIVATE caocao_core)
  target_compile_definitions(window_button_paint_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_button_paint COMMAND window_button_paint_test)

  add_executable(window_button_paint_probe
    tests/support/window_button_paint_probe.cpp)
  target_link_libraries(window_button_paint_probe PRIVATE caocao_core)

  add_executable(window_paint_methods_test
    tests/window_paint_methods_test.cpp)
  target_link_libraries(window_paint_methods_test PRIVATE caocao_core)
  target_compile_definitions(window_paint_methods_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_paint_methods COMMAND window_paint_methods_test)

  add_executable(window_paint_methods_probe
    tests/support/window_paint_methods_probe.cpp)
  target_link_libraries(window_paint_methods_probe PRIVATE caocao_core)

  add_executable(window_item_layout_test
    tests/window_item_layout_test.cpp)
  target_link_libraries(window_item_layout_test PRIVATE caocao_core)
  target_compile_definitions(window_item_layout_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_item_layout COMMAND window_item_layout_test)

  add_executable(window_item_layout_probe
    tests/support/window_item_layout_probe.cpp)
  target_link_libraries(window_item_layout_probe PRIVATE caocao_core)

  add_executable(window_scroll_layout_test
    tests/window_scroll_layout_test.cpp)
  target_link_libraries(window_scroll_layout_test PRIVATE caocao_core)
  target_compile_definitions(window_scroll_layout_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_scroll_layout COMMAND window_scroll_layout_test)

  add_executable(window_scroll_layout_probe
    tests/support/window_scroll_layout_probe.cpp)
  target_link_libraries(window_scroll_layout_probe PRIVATE caocao_core)

  add_executable(window_dialog_resize_test
    tests/window_dialog_resize_test.cpp)
  target_link_libraries(window_dialog_resize_test PRIVATE caocao_core)
  target_compile_definitions(window_dialog_resize_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_dialog_resize COMMAND window_dialog_resize_test)

  add_executable(window_dialog_resize_probe
    tests/support/window_dialog_resize_probe.cpp)
  target_link_libraries(window_dialog_resize_probe PRIVATE caocao_core)

  add_executable(window_teardown_chain_test
    tests/window_teardown_chain_test.cpp)
  target_link_libraries(window_teardown_chain_test PRIVATE caocao_core)
  target_compile_definitions(window_teardown_chain_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_teardown_chain COMMAND window_teardown_chain_test)

  add_executable(window_teardown_chain_probe
    tests/support/window_teardown_chain_probe.cpp)
  target_link_libraries(window_teardown_chain_probe PRIVATE caocao_core)

  add_executable(window_paint_tiled_test
    tests/window_paint_tiled_test.cpp)
  target_link_libraries(window_paint_tiled_test PRIVATE caocao_core)
  target_compile_definitions(window_paint_tiled_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_paint_tiled COMMAND window_paint_tiled_test)

  add_executable(window_paint_tiled_probe
    tests/support/window_paint_tiled_probe.cpp)
  target_link_libraries(window_paint_tiled_probe PRIVATE caocao_core)

  add_executable(window_paint_tile_resource_test
    tests/window_paint_tile_resource_test.cpp)
  target_link_libraries(window_paint_tile_resource_test PRIVATE caocao_core)
  target_compile_definitions(window_paint_tile_resource_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_paint_tile_resource
    COMMAND window_paint_tile_resource_test)

  add_executable(window_paint_tile_resource_probe
    tests/support/window_paint_tile_resource_probe.cpp)
  target_link_libraries(window_paint_tile_resource_probe PRIVATE caocao_core)

  add_executable(window_palette_test tests/window_palette_test.cpp)
  target_link_libraries(window_palette_test PRIVATE caocao_core)
  target_compile_definitions(window_palette_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_palette COMMAND window_palette_test)

  add_executable(window_palette_probe
    tests/support/window_palette_probe.cpp)
  target_link_libraries(window_palette_probe PRIVATE caocao_core)

  add_executable(window_message_dispatch_test
    tests/window_message_dispatch_test.cpp)
  target_link_libraries(window_message_dispatch_test PRIVATE caocao_core)
  target_include_directories(window_message_dispatch_test PRIVATE tests)
  target_compile_definitions(window_message_dispatch_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_message_dispatch
    COMMAND window_message_dispatch_test)

  add_executable(window_message_dispatch_probe
    tests/support/window_message_dispatch_probe.cpp)
  target_link_libraries(window_message_dispatch_probe PRIVATE caocao_core)
  target_include_directories(window_message_dispatch_probe PRIVATE tests/support)

  add_executable(bitmap_surface_test tests/bitmap_surface_test.cpp)
  target_link_libraries(bitmap_surface_test PRIVATE caocao_core)
  target_compile_definitions(bitmap_surface_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME bitmap_surface COMMAND bitmap_surface_test)

  add_executable(bitmap_surface_probe
    tests/support/bitmap_surface_probe.cpp)
  target_link_libraries(bitmap_surface_probe PRIVATE caocao_core)

  add_executable(render_frame_counter_test tests/render_frame_counter_test.cpp)
  target_link_libraries(render_frame_counter_test PRIVATE caocao_core)
  target_compile_definitions(render_frame_counter_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME render_frame_counter COMMAND render_frame_counter_test)

  add_executable(render_frame_counter_probe
    tests/support/render_frame_counter_probe.cpp)
  target_link_libraries(render_frame_counter_probe PRIVATE caocao_core)

  add_executable(timing_wait_test tests/timing_wait_test.cpp)
  target_link_libraries(timing_wait_test PRIVATE caocao_core)
  target_compile_definitions(timing_wait_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME timing_wait COMMAND timing_wait_test)

  add_executable(timing_wait_probe tests/support/timing_wait_probe.cpp)
  target_link_libraries(timing_wait_probe PRIVATE caocao_core)

  add_executable(dialog_text_test tests/dialog_text_test.cpp)
  target_link_libraries(dialog_text_test PRIVATE caocao_core)
  target_compile_definitions(dialog_text_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_text COMMAND dialog_text_test)

  add_executable(dialog_text_probe tests/support/dialog_text_probe.cpp)
  target_link_libraries(dialog_text_probe PRIVATE caocao_core)

  add_executable(dialog_support_test tests/dialog_support_test.cpp)
  target_link_libraries(dialog_support_test PRIVATE caocao_core)
  target_compile_definitions(dialog_support_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_support COMMAND dialog_support_test)

  add_executable(dialog_support_probe tests/support/dialog_support_probe.cpp)
  target_link_libraries(dialog_support_probe PRIVATE caocao_core)

  add_executable(dialog_window_test tests/dialog_window_test.cpp)
  target_link_libraries(dialog_window_test PRIVATE caocao_core)
  target_compile_definitions(dialog_window_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME dialog_window COMMAND dialog_window_test)

  add_executable(dialog_window_probe tests/support/dialog_window_probe.cpp)
  target_link_libraries(dialog_window_probe PRIVATE caocao_core)

  add_executable(window_frame_test tests/window_frame_test.cpp)
  target_link_libraries(window_frame_test PRIVATE caocao_core)
  target_compile_definitions(window_frame_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_frame COMMAND window_frame_test)

  add_executable(window_frame_probe tests/support/window_frame_probe.cpp)
  target_link_libraries(window_frame_probe PRIVATE caocao_core)

  add_executable(window_scrollbar_test tests/window_scrollbar_test.cpp)
  target_link_libraries(window_scrollbar_test PRIVATE caocao_core)
  target_compile_definitions(window_scrollbar_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_scrollbar COMMAND window_scrollbar_test)

  add_executable(window_scrollbar_probe tests/support/window_scrollbar_probe.cpp)
  target_link_libraries(window_scrollbar_probe PRIVATE caocao_core)

  add_executable(window_scrollbar_primitive_test
    tests/window_scrollbar_primitive_test.cpp)
  target_link_libraries(window_scrollbar_primitive_test PRIVATE caocao_core)
  target_compile_definitions(window_scrollbar_primitive_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME window_scrollbar_primitive
    COMMAND window_scrollbar_primitive_test)

  add_executable(window_scrollbar_primitive_probe
    tests/support/window_scrollbar_primitive_probe.cpp)
  target_link_libraries(window_scrollbar_primitive_probe PRIVATE caocao_core)

  add_executable(import_thunks_test tests/import_thunks_test.cpp)
  target_link_libraries(import_thunks_test PRIVATE caocao_core)
  add_test(NAME import_thunks COMMAND import_thunks_test)

  add_executable(exception_record_test tests/exception_record_test.cpp)
  target_link_libraries(exception_record_test PRIVATE caocao_core)
  add_test(NAME exception_record COMMAND exception_record_test)

  if(CMAKE_SIZEOF_VOID_P EQUAL 4)
    add_executable(abnormal_termination_test
      tests/abnormal_termination_test.cpp)
    target_link_libraries(abnormal_termination_test PRIVATE caocao_core)
    add_test(NAME abnormal_termination COMMAND abnormal_termination_test)
  endif()

  if(CMAKE_SIZEOF_VOID_P EQUAL 4)
    # These cases exercise native 32-bit object-pointer layouts directly.
    add_executable(scalar_fields_test tests/scalar_fields_test.cpp)
    target_link_libraries(scalar_fields_test PRIVATE caocao_core)
    add_test(NAME scalar_fields COMMAND scalar_fields_test)
  endif()

  add_executable(wrapper_helpers_test tests/wrapper_helpers_test.cpp)
  target_link_libraries(wrapper_helpers_test PRIVATE caocao_core)
  add_test(NAME wrapper_helpers COMMAND wrapper_helpers_test)

  add_executable(action_panel_runtime_abi_test
    tests/action_panel_runtime_abi_test.cpp)
  target_link_libraries(action_panel_runtime_abi_test PRIVATE caocao_core)
  add_test(NAME action_panel_runtime_abi
    COMMAND action_panel_runtime_abi_test)

  add_executable(finalize_dialog_message_abi_test
    tests/finalize_dialog_message_abi_test.cpp)
  target_link_libraries(finalize_dialog_message_abi_test PRIVATE caocao_core)
  add_test(NAME finalize_dialog_message_abi
    COMMAND finalize_dialog_message_abi_test)

  add_executable(pixel_operations_test tests/pixel_operations_test.cpp)
  target_link_libraries(pixel_operations_test PRIVATE caocao_core)
  add_test(NAME pixel_operations COMMAND pixel_operations_test)

  add_executable(input_queue_test tests/input_queue_test.cpp)
  target_link_libraries(input_queue_test PRIVATE caocao_core)
  add_test(NAME input_queue COMMAND input_queue_test)

  add_executable(input_pump_test tests/input_pump_test.cpp)
  target_link_libraries(input_pump_test PRIVATE caocao_core)
  target_compile_definitions(input_pump_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME input_pump COMMAND input_pump_test)

  add_executable(input_pump_probe tests/support/input_pump_probe.cpp)
  target_link_libraries(input_pump_probe PRIVATE caocao_core)

  add_executable(text_scanning_test tests/text_scanning_test.cpp)
  target_link_libraries(text_scanning_test PRIVATE caocao_core)
  add_test(NAME text_scanning COMMAND text_scanning_test)

  add_executable(memory_copy_test tests/memory_copy_test.cpp)
  target_link_libraries(memory_copy_test PRIVATE caocao_core)
  add_test(NAME memory_copy COMMAND memory_copy_test)

  add_executable(image_memory_test tests/image_memory_test.cpp)
  target_link_libraries(image_memory_test PRIVATE caocao_core)
  add_test(NAME image_memory COMMAND image_memory_test)

  add_executable(runtime_primitives_test tests/runtime_primitives_test.cpp)
  target_link_libraries(runtime_primitives_test PRIVATE caocao_core)
  add_test(NAME runtime_primitives COMMAND runtime_primitives_test)

  add_executable(runtime_stack_probe_test tests/runtime_stack_probe_test.cpp)
  target_link_libraries(runtime_stack_probe_test PRIVATE caocao_core)
  target_compile_definitions(runtime_stack_probe_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME runtime_stack_probe
    COMMAND runtime_stack_probe_test
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/runtime_stack_probe.tsv")

  add_executable(runtime_stack_probe_probe
    tests/support/runtime_stack_probe_probe.cpp)
  target_link_libraries(runtime_stack_probe_probe PRIVATE caocao_core)

  add_executable(runtime_exception_resume_test
    tests/runtime_exception_resume_test.cpp)
  target_link_libraries(runtime_exception_resume_test PRIVATE caocao_core)
  target_compile_definitions(runtime_exception_resume_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME runtime_exception_resume
    COMMAND runtime_exception_resume_test)

  add_executable(runtime_exception_resume_probe
    tests/support/runtime_exception_resume_probe.cpp)
  target_link_libraries(runtime_exception_resume_probe PRIVATE caocao_core)

  add_executable(runtime_exception_cleanup_test
    tests/runtime_exception_cleanup_test.cpp)
  target_link_libraries(runtime_exception_cleanup_test PRIVATE caocao_core)
  target_compile_definitions(runtime_exception_cleanup_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME runtime_exception_cleanup
    COMMAND runtime_exception_cleanup_test
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/runtime_exception_cleanup.tsv")

  add_executable(runtime_exception_cleanup_probe
    tests/support/runtime_exception_cleanup_probe.cpp)
  target_link_libraries(runtime_exception_cleanup_probe PRIVATE caocao_core)

  add_executable(runtime_registered_termination_test
    tests/runtime_registered_termination_test.cpp)
  target_link_libraries(runtime_registered_termination_test PRIVATE caocao_core)
  target_compile_definitions(runtime_registered_termination_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME runtime_registered_termination
    COMMAND runtime_registered_termination_test
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/runtime_registered_termination.tsv")

  add_executable(runtime_registered_termination_probe
    tests/support/runtime_registered_termination_probe.cpp)
  target_link_libraries(runtime_registered_termination_probe PRIVATE caocao_core)

  add_executable(runtime_call_setting_frame_test
    tests/runtime_call_setting_frame_test.cpp)
  target_link_libraries(runtime_call_setting_frame_test PRIVATE caocao_core)
  target_include_directories(runtime_call_setting_frame_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/support)
  add_test(NAME runtime_call_setting_frame
    COMMAND runtime_call_setting_frame_test
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/runtime_call_setting_frame.tsv")

  add_executable(runtime_call_setting_frame_probe
    tests/support/runtime_call_setting_frame_probe.cpp)
  target_link_libraries(runtime_call_setting_frame_probe PRIVATE caocao_core)
  target_include_directories(runtime_call_setting_frame_probe PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/support)

  add_executable(exception_frame_chain_cleanup_test
    tests/exception_frame_chain_cleanup_test.cpp)
  target_link_libraries(exception_frame_chain_cleanup_test PRIVATE caocao_core)
  target_include_directories(exception_frame_chain_cleanup_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/support)
  add_test(NAME exception_frame_chain_cleanup
    COMMAND exception_frame_chain_cleanup_test
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/exception_frame_chain_cleanup.tsv")

  add_executable(exception_frame_chain_cleanup_probe
    tests/support/exception_frame_chain_cleanup_probe.cpp)
  target_link_libraries(exception_frame_chain_cleanup_probe PRIVATE caocao_core)
  target_include_directories(exception_frame_chain_cleanup_probe PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/support)

  add_executable(exception_handler_cleanup_test
    tests/exception_handler_cleanup_test.cpp)
  target_link_libraries(exception_handler_cleanup_test PRIVATE caocao_core)
  target_include_directories(exception_handler_cleanup_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/support)
  add_test(NAME exception_handler_cleanup
    COMMAND exception_handler_cleanup_test
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/exception_handler_cleanup.tsv")

  add_executable(exception_handler_cleanup_probe
    tests/support/exception_handler_cleanup_probe.cpp)
  target_link_libraries(exception_handler_cleanup_probe PRIVATE caocao_core)
  target_include_directories(exception_handler_cleanup_probe PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/support)

  add_executable(exception_catch_copy_test tests/exception_catch_copy_test.cpp)
  target_link_libraries(exception_catch_copy_test PRIVATE caocao_core)
  target_include_directories(exception_catch_copy_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/support)
  add_test(NAME exception_catch_copy
    COMMAND exception_catch_copy_test
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/exception_catch_copy.tsv")

  add_executable(exception_catch_copy_probe
    tests/support/exception_catch_copy_probe.cpp)
  target_link_libraries(exception_catch_copy_probe PRIVATE caocao_core)
  target_include_directories(exception_catch_copy_probe PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/support)

  add_executable(exception_catch_dispatch_test
    tests/exception_catch_dispatch_test.cpp)
  target_link_libraries(exception_catch_dispatch_test PRIVATE caocao_core)
  target_include_directories(exception_catch_dispatch_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/support)
  add_test(NAME exception_catch_dispatch
    COMMAND exception_catch_dispatch_test
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/exception_catch_dispatch.tsv")

  add_executable(exception_catch_dispatch_probe
    tests/support/exception_catch_dispatch_probe.cpp)
  target_link_libraries(exception_catch_dispatch_probe PRIVATE caocao_core)
  target_include_directories(exception_catch_dispatch_probe PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/support)

  add_executable(exception_dispatch_entry_test
    tests/exception_dispatch_entry_test.cpp)
  target_link_libraries(exception_dispatch_entry_test PRIVATE caocao_core)
  target_include_directories(exception_dispatch_entry_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/support)
  add_test(NAME exception_dispatch_entry
    COMMAND exception_dispatch_entry_test
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/exception_dispatch_entry.tsv")

  add_executable(exception_dispatch_entry_probe
    tests/support/exception_dispatch_entry_probe.cpp)
  target_link_libraries(exception_dispatch_entry_probe PRIVATE caocao_core)
  target_include_directories(exception_dispatch_entry_probe PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/support)

  add_executable(exception_catch_search_test
    tests/exception_catch_search_test.cpp)
  target_link_libraries(exception_catch_search_test PRIVATE caocao_core)
  target_include_directories(exception_catch_search_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/support)
  add_test(NAME exception_catch_search
    COMMAND exception_catch_search_test
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/exception_catch_search.tsv")

  add_executable(exception_catch_search_probe
    tests/support/exception_catch_search_probe.cpp)
  target_link_libraries(exception_catch_search_probe PRIVATE caocao_core)
  target_include_directories(exception_catch_search_probe PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/support)

  add_executable(exception_translation_test
    tests/exception_translation_test.cpp)
  target_link_libraries(exception_translation_test PRIVATE caocao_core)
  target_include_directories(exception_translation_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/support)
  add_test(NAME exception_translation
    COMMAND exception_translation_test
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/vectors/exception_translation.tsv")

  add_executable(exception_translation_probe
    tests/support/exception_translation_probe.cpp)
  target_link_libraries(exception_translation_probe PRIVATE caocao_core)
  target_include_directories(exception_translation_probe PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/support)

  add_executable(destruct_cpp_exception_object_test
    tests/destruct_cpp_exception_object_test.cpp)
  target_link_libraries(destruct_cpp_exception_object_test PRIVATE caocao_core)
  add_test(NAME destruct_cpp_exception_object
    COMMAND destruct_cpp_exception_object_test)

  add_executable(destruct_cpp_exception_object_probe
    tests/support/destruct_cpp_exception_object_probe.cpp)
  target_link_libraries(destruct_cpp_exception_object_probe PRIVATE caocao_core)
  target_include_directories(destruct_cpp_exception_object_probe
    PRIVATE tests/support)

  add_executable(adjust_cpp_exception_object_pointer_test
    tests/adjust_cpp_exception_object_pointer_test.cpp)
  target_link_libraries(adjust_cpp_exception_object_pointer_test
    PRIVATE caocao_core)
  add_test(NAME adjust_cpp_exception_object_pointer
    COMMAND adjust_cpp_exception_object_pointer_test)

  add_executable(adjust_cpp_exception_object_pointer_probe
    tests/support/adjust_cpp_exception_object_pointer_probe.cpp)
  target_link_libraries(adjust_cpp_exception_object_pointer_probe
    PRIVATE caocao_core)
  target_include_directories(adjust_cpp_exception_object_pointer_probe
    PRIVATE tests/support)

  add_executable(configuration_record_loading_test
    tests/configuration_record_loading_test.cpp)
  target_link_libraries(configuration_record_loading_test PRIVATE caocao_core)
  target_include_directories(configuration_record_loading_test
    PRIVATE tests/support)
  add_test(NAME configuration_record_loading
    COMMAND configuration_record_loading_test)

  add_executable(configuration_record_loading_probe
    tests/support/configuration_record_loading_probe.cpp)
  target_link_libraries(configuration_record_loading_probe PRIVATE caocao_core)
  target_include_directories(configuration_record_loading_probe
    PRIVATE tests/support)

  add_executable(configuration_stream_loading_test
    tests/configuration_stream_loading_test.cpp)
  target_link_libraries(configuration_stream_loading_test PRIVATE caocao_core)
  target_include_directories(configuration_stream_loading_test
    PRIVATE tests/support)
  add_test(NAME configuration_stream_loading
    COMMAND configuration_stream_loading_test)

  add_executable(configuration_stream_loading_probe
    tests/support/configuration_stream_loading_probe.cpp)
  target_link_libraries(configuration_stream_loading_probe PRIVATE caocao_core)
  target_include_directories(configuration_stream_loading_probe
    PRIVATE tests/support)

  add_executable(runtime_adjustor_thunk_probe
    tests/support/runtime_adjustor_thunk_probe.cpp)
  target_link_libraries(runtime_adjustor_thunk_probe PRIVATE caocao_core)

  add_executable(runtime_abort_bridge_test
    tests/runtime_abort_bridge_test.cpp)
  target_link_libraries(runtime_abort_bridge_test PRIVATE caocao_core)
  target_include_directories(runtime_abort_bridge_test PRIVATE tests)
  target_compile_definitions(runtime_abort_bridge_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME runtime_abort_bridge COMMAND runtime_abort_bridge_test)

  add_executable(runtime_abort_bridge_probe
    tests/support/runtime_abort_bridge_probe.cpp)
  target_link_libraries(runtime_abort_bridge_probe PRIVATE caocao_core)
  target_include_directories(runtime_abort_bridge_probe PRIVATE tests/support)

  add_executable(runtime_termination_test
    tests/runtime_termination_test.cpp)
  target_link_libraries(runtime_termination_test PRIVATE caocao_core)
  target_include_directories(runtime_termination_test PRIVATE tests)
  target_compile_definitions(runtime_termination_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME runtime_termination COMMAND runtime_termination_test)

  add_executable(runtime_termination_probe
    tests/support/runtime_termination_probe.cpp)
  target_link_libraries(runtime_termination_probe PRIVATE caocao_core)
  target_include_directories(runtime_termination_probe PRIVATE tests/support)

  add_executable(signal_dispatch_test tests/signal_dispatch_test.cpp)
  target_link_libraries(signal_dispatch_test PRIVATE caocao_core)
  target_include_directories(signal_dispatch_test PRIVATE tests)
  target_compile_definitions(signal_dispatch_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME signal_dispatch COMMAND signal_dispatch_test)

  add_executable(signal_dispatch_probe
    tests/support/signal_dispatch_probe.cpp)
  target_link_libraries(signal_dispatch_probe PRIVATE caocao_core)
  target_include_directories(signal_dispatch_probe PRIVATE tests/support)

  add_executable(exit_dispatch_test tests/exit_dispatch_test.cpp)
  target_link_libraries(exit_dispatch_test PRIVATE caocao_core)
  target_include_directories(exit_dispatch_test PRIVATE tests)
  target_compile_definitions(exit_dispatch_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME exit_dispatch COMMAND exit_dispatch_test)

  add_executable(exit_dispatch_probe
    tests/support/exit_dispatch_probe.cpp)
  target_link_libraries(exit_dispatch_probe PRIVATE caocao_core)
  target_include_directories(exit_dispatch_probe PRIVATE tests/support)

  add_executable(unit_status_transfer_test
    tests/unit_status_transfer_test.cpp)
  target_link_libraries(unit_status_transfer_test PRIVATE caocao_core)
  target_include_directories(unit_status_transfer_test PRIVATE tests)
  target_compile_definitions(unit_status_transfer_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME unit_status_transfer COMMAND unit_status_transfer_test)

  add_executable(unit_status_transfer_probe
    tests/support/unit_status_transfer_probe.cpp)
  target_link_libraries(unit_status_transfer_probe PRIVATE caocao_core)
  target_include_directories(unit_status_transfer_probe PRIVATE tests/support)

  add_executable(unit_frame_rendering_test
    tests/unit_frame_rendering_test.cpp)
  target_link_libraries(unit_frame_rendering_test PRIVATE caocao_core)
  target_include_directories(unit_frame_rendering_test PRIVATE tests)
  target_compile_definitions(unit_frame_rendering_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME unit_frame_rendering COMMAND unit_frame_rendering_test)

  add_executable(unit_frame_rendering_probe
    tests/support/unit_frame_rendering_probe.cpp)
  target_link_libraries(unit_frame_rendering_probe PRIVATE caocao_core)
  target_include_directories(unit_frame_rendering_probe PRIVATE tests/support)

  add_executable(unit_frame_movement_test
    tests/unit_frame_movement_test.cpp)
  target_link_libraries(unit_frame_movement_test PRIVATE caocao_core)
  target_include_directories(unit_frame_movement_test PRIVATE tests)
  target_compile_definitions(unit_frame_movement_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME unit_frame_movement COMMAND unit_frame_movement_test)

  add_executable(unit_frame_movement_probe
    tests/support/unit_frame_movement_probe.cpp)
  target_link_libraries(unit_frame_movement_probe PRIVATE caocao_core)
  target_include_directories(unit_frame_movement_probe PRIVATE tests/support)

  add_executable(unit_move_animation_test
    tests/unit_move_animation_test.cpp)
  target_link_libraries(unit_move_animation_test PRIVATE caocao_core)
  target_include_directories(unit_move_animation_test PRIVATE tests)
  target_compile_definitions(unit_move_animation_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME unit_move_animation COMMAND unit_move_animation_test)

  add_executable(unit_move_animation_probe
    tests/support/unit_move_animation_probe.cpp)
  target_link_libraries(unit_move_animation_probe PRIVATE caocao_core)
  target_include_directories(unit_move_animation_probe PRIVATE tests/support)

  add_executable(action_record_order_test
    tests/action_record_order_test.cpp)
  target_link_libraries(action_record_order_test PRIVATE caocao_core)
  target_include_directories(action_record_order_test PRIVATE tests)
  target_compile_definitions(action_record_order_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME action_record_order COMMAND action_record_order_test)

  add_executable(action_record_order_probe
    tests/support/action_record_order_probe.cpp)
  target_link_libraries(action_record_order_probe PRIVATE caocao_core)
  target_include_directories(action_record_order_probe PRIVATE tests/support)

  add_executable(campaign_transition_messages_test
    tests/campaign_transition_messages_test.cpp)
  target_link_libraries(campaign_transition_messages_test PRIVATE caocao_core)
  target_include_directories(campaign_transition_messages_test PRIVATE tests)
  target_compile_definitions(campaign_transition_messages_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME campaign_transition_messages
    COMMAND campaign_transition_messages_test)

  add_executable(campaign_transition_messages_probe
    tests/support/campaign_transition_messages_probe.cpp)
  target_link_libraries(campaign_transition_messages_probe PRIVATE caocao_core)
  target_include_directories(campaign_transition_messages_probe
    PRIVATE tests/support)

  add_executable(campaign_transition_tiles_test
    tests/campaign_transition_tiles_test.cpp)
  target_link_libraries(campaign_transition_tiles_test PRIVATE caocao_core)
  target_include_directories(campaign_transition_tiles_test PRIVATE tests)
  target_compile_definitions(campaign_transition_tiles_test PRIVATE
    CAOCAO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
  add_test(NAME campaign_transition_tiles
    COMMAND campaign_transition_tiles_test)

  add_executable(campaign_transition_tiles_probe
    tests/support/campaign_transition_tiles_probe.cpp)
  target_link_libraries(campaign_transition_tiles_probe PRIVATE caocao_core)
  target_include_directories(campaign_transition_tiles_probe
    PRIVATE tests/support)

  # Millisecond-to-low-seconds regression set for ordinary translation work.
  # End-to-end playthroughs remain separate fixture/integration gates.
  set_tests_properties(
    action_path_search
    unit_occupancy_marker
    active_battle_round
    battle_side_round
    action_neighbor_occupancy
    battle_phase_process
    settings_mode_command
    dialog_tracking_procedures
    action_dialog_commands
    small_forwarder_variants
    PROPERTIES LABELS core-fast)

  if(CMAKE_SIZEOF_VOID_P EQUAL 4)
    # Formatted string arguments are native 32-bit addresses.
    add_executable(character_output_test tests/character_output_test.cpp)
    target_link_libraries(character_output_test PRIVATE caocao_core)
    add_test(NAME character_output COMMAND character_output_test)
  endif()
endif()
