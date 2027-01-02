#include <caocao/native/sequence_command_dispatch.hpp>

#include <caocao/native/action_candidate_choice_command.hpp>
#include <caocao/native/action_candidate_state.hpp>
#include <caocao/native/action_candidate_update.hpp>
#include <caocao/native/action_command_dispatch.hpp>
#include <caocao/native/action_command_handlers.hpp>
#include <caocao/native/action_parameter_edit.hpp>
#include <caocao/native/action_region_reset_command.hpp>
#include <caocao/native/action_status_dispatch.hpp>
#include <caocao/native/action_status_placement.hpp>
#include <caocao/native/action_status_selection.hpp>
#include <caocao/native/action_terrain_edit_command.hpp>
#include <caocao/native/action_text_command_dispatch.hpp>
#include <caocao/native/action_three_slot_update_command.hpp>
#include <caocao/native/action_unit_blink_command.hpp>
#include <caocao/native/action_unit_commit_command.hpp>
#include <caocao/native/action_unit_condition_command.hpp>
#include <caocao/native/action_unit_identity_update.hpp>
#include <caocao/native/action_unit_map_entry_command.hpp>
#include <caocao/native/action_unit_placement_command.hpp>
#include <caocao/native/action_unit_progress_command.hpp>
#include <caocao/native/action_unit_reset_command.hpp>
#include <caocao/native/configuration_record_loading.hpp>
#include <caocao/native/configuration_stream_loading.hpp>
#include <caocao/native/dialog_configuration_value.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/formatted_option_selection.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_configuration_command.hpp>
#include <caocao/native/packed_configuration_override.hpp>
#include <caocao/native/packed_effect_event.hpp>
#include <caocao/native/packed_map_region_event.hpp>
#include <caocao/native/packed_scene_effect.hpp>
#include <caocao/native/packed_transition_event.hpp>
#include <caocao/native/palette_transition.hpp>
#include <caocao/native/positioned_sequence_text.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scene_control_flags.hpp>
#include <caocao/native/sequence_candidate_tables.hpp>
#include <caocao/native/sequence_effect_command.hpp>
#include <caocao/native/sequence_runtime.hpp>
#include <caocao/native/sequence_status_handler.hpp>
#include <caocao/native/sequence_text_panel_dispatch.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>
#include <caocao/native/startup_action_text.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/unit_action_refresh.hpp>
#include <caocao/native/unit_frame_command_dispatch.hpp>
#include <caocao/native/unit_record_commands.hpp>

#include <algorithm>
#include <cstdio>
#include <cstring>

namespace caocao::native {
namespace {

std::uint32_t __cdecl unimplemented_sequence_command(void*) noexcept {
  return 5U;
}

template <auto Handler>
std::uint32_t __cdecl call_sequence_command_without_argument(
    void*) noexcept {
  return Handler();
}

void install_default_sequence_handlers(
    SequenceCommandDispatchDependencies& target) noexcept {
  target.handlers.fill(&unimplemented_sequence_command);

  target.handlers[0x02U - 2U] = &validate_sequence_text_operand;
  target.handlers[0x03U - 2U] =
      &call_sequence_command_without_argument<
          &sequence_command_continue_without_operand>;
  target.handlers[0x04U - 2U] = &compare_sequence_runtime_word;
  target.handlers[0x05U - 2U] = &sequence_command_index_predicate_pairs;
  target.handlers[0x06U - 2U] = &load_sequence_candidate_preferences;
  target.handlers[0x07U - 2U] =
      &call_sequence_command_without_argument<&consume_global>;
  target.handlers[0x08U - 2U] = &apply_sequence_dialog_word;
  target.handlers[0x09U - 2U] = &apply_sequence_delay;
  target.handlers[0x0aU - 2U] = &clear_sequence_indexed_values;
  target.handlers[0x0bU - 2U] = &store_sequence_command_predicate;
  target.handlers[0x0cU - 2U] =
      &call_sequence_command_without_argument<&constant_invoke_slot_6>;
  target.handlers[0x0dU - 2U] =
      &call_sequence_command_without_argument<
          &select_zero_action_and_return_seven>;
  target.handlers[0x0eU - 2U] =
      &call_sequence_command_without_argument<&store_condition_byte_three>;
  target.handlers[0x0fU - 2U] = &apply_runtime_mode_value;
  target.handlers[0x10U - 2U] =
      &call_sequence_command_without_argument<
          &render_campaign_transition_flow_and_return_one>;
  target.handlers[0x11U - 2U] = &parse_status_reset_word;
  target.handlers[0x12U - 2U] = &choose_formatted_option_from_three_lines;
  target.handlers[0x13U - 2U] = &compare_sequence_command_dword;
  target.handlers[0x14U - 2U] = &dispatch_action_text_commands;
  target.handlers[0x15U - 2U] = &dispatch_action_status_text;
  target.handlers[0x16U - 2U] = &present_sequence_wrapped_text;
  target.handlers[0x17U - 2U] = &present_sequence_notice_text;
  target.handlers[0x18U - 2U] = &present_sequence_dialog_text;
  target.handlers[0x19U - 2U] = &copy_sequence_text_to_fixed;
  target.handlers[0x1aU - 2U] = &apply_fixed_state_text_in_mode_three;
  target.handlers[0x1bU - 2U] = &update_unit_identity_from_action;
  target.handlers[0x1cU - 2U] =
      &call_sequence_command_without_argument<&render_status_in_mode_two>;
  target.handlers[0x1dU - 2U] =
      &call_sequence_command_without_argument<
          &release_and_fade_and_return_one>;
  target.handlers[0x1eU - 2U] =
      &call_sequence_command_without_argument<&constant_invoke_slot_5>;
  target.handlers[0x1fU - 2U] = &configure_fixed_pair;
  target.handlers[0x20U - 2U] = &update_scene_control_flags;
  target.handlers[0x21U - 2U] = &dispatch_action_status_placement;
  target.handlers[0x22U - 2U] = &set_scenario_mode_main;
  target.handlers[0x23U - 2U] = &select_fixed_direct_sound_main;
  target.handlers[0x24U - 2U] = &select_sequence_status;
  target.handlers[0x25U - 2U] = &sequence_action_target_match;
  target.handlers[0x26U - 2U] = &sequence_action_rectangle_match;
  target.handlers[0x27U - 2U] = &update_action_status_selection;
  target.handlers[0x28U - 2U] = &store_sequence_command_dword;
  target.handlers[0x29U - 2U] = &show_selected_unit_frame;
  target.handlers[0x2aU - 2U] = &move_selected_unit_frame;
  target.handlers[0x2bU - 2U] = &release_indexed_fixed_entries;
  target.handlers[0x2cU - 2U] = &dispatch_positioned_sequence_text;
  target.handlers[0x2dU - 2U] = &compare_sequence_indexed_value;
  target.handlers[0x2eU - 2U] = &sequence_action_search;
  target.handlers[0x2fU - 2U] =
      &call_sequence_command_without_argument<&reset_status_objects_command>;
  target.handlers[0x30U - 2U] = &configure_map_from_selector_stream;
  target.handlers[0x31U - 2U] = &dispatch_action_unit_reset_command;
  target.handlers[0x32U - 2U] = &dispatch_action_unit_placement_command;
  target.handlers[0x33U - 2U] = &configure_status_position;
  target.handlers[0x34U - 2U] = &configure_status_position_without_y;
  target.handlers[0x35U - 2U] = &apply_action_record_byte_main;
  target.handlers[0x36U - 2U] = &compare_sequence_unit_attribute;
  target.handlers[0x37U - 2U] = &compare_sequence_global_value;
  target.handlers[0x38U - 2U] = &apply_selected_action_parameter;
  target.handlers[0x39U - 2U] = &dispatch_action_unit_progress_command;
  target.handlers[0x3aU - 2U] = &apply_unit_value_command;
  target.handlers[0x3bU - 2U] = &apply_unit_effect_command;
  target.handlers[0x3cU - 2U] = &compare_unit_configuration_byte;
  target.handlers[0x3dU - 2U] = &configure_single_unit_from_stream;
  target.handlers[0x3eU - 2U] = &dispatch_action_three_slot_update_command;
  target.handlers[0x3fU - 2U] = &compare_sequence_dword;
  target.handlers[0x40U - 2U] = &sequence_command_mode_byte_match;
  target.handlers[0x41U - 2U] = &compare_sequence_area_count;
  target.handlers[0x42U - 2U] = &call_fixed_state_and_compare_five;
  target.handlers[0x43U - 2U] = &call_fixed_state_and_compare_six;
  target.handlers[0x44U - 2U] = &initialize_action_candidate_state;
  target.handlers[0x45U - 2U] = &apply_campaign_configuration;
  target.handlers[0x46U - 2U] = &load_class_configuration_records;
  target.handlers[0x47U - 2U] = &load_unit_configuration_records;
  target.handlers[0x48U - 2U] = &apply_packed_configuration_override;
  target.handlers[0x49U - 2U] =
      &call_sequence_command_without_argument<&store_condition_byte_two>;
  target.handlers[0x4aU - 2U] = &load_sequence_candidate_tables;
  target.handlers[0x4bU - 2U] = &update_action_candidate_record;
  target.handlers[0x4cU - 2U] = &dispatch_action_unit_map_entry_command;
  target.handlers[0x4dU - 2U] = &dispatch_action_command;
  target.handlers[0x4eU - 2U] = &dispatch_action_unit_commit_command;
  target.handlers[0x4fU - 2U] = &dispatch_packed_effect_event;
  target.handlers[0x50U - 2U] = &dispatch_packed_transition_event;
  target.handlers[0x51U - 2U] =
      &call_sequence_command_without_argument<
          &refresh_configured_unit_actions_and_map>;
  target.handlers[0x52U - 2U] = &dispatch_action_unit_condition_command;
  target.handlers[0x53U - 2U] = &dispatch_action_region_reset_command;
  target.handlers[0x54U - 2U] =
      &call_sequence_command_without_argument<
          &cleanup_inactive_units_in_mode_three>;
  target.handlers[0x55U - 2U] = &dispatch_action_candidate_choice_command;
  target.handlers[0x56U - 2U] = &parse_condition_byte_11;
  target.handlers[0x57U - 2U] = &parse_condition_byte_04;
  target.handlers[0x58U - 2U] = &dispatch_action_terrain_edit_command;
  target.handlers[0x59U - 2U] = &configure_unit_group_from_stream;
  target.handlers[0x5aU - 2U] =
      &call_sequence_command_without_argument<&clear_fixed_command_state>;
  target.handlers[0x5bU - 2U] = &dispatch_packed_map_region_event;
  target.handlers[0x5cU - 2U] = &dispatch_action_unit_blink_command;
  target.handlers[0x5dU - 2U] = &update_dialog_configuration_value;
  target.handlers[0x5eU - 2U] = &classify_packed_identity;
  target.handlers[0x5fU - 2U] =
      &call_sequence_command_without_argument<&finalize_fixed_command_state>;
  target.handlers[0x60U - 2U] = &reveal_selected_sequence_text;
  target.handlers[0x61U - 2U] =
      &call_sequence_command_without_argument<&restore_fixed_command_state>;
  target.handlers[0x62U - 2U] = &release_fixed_entry;
  target.handlers[0x63U - 2U] = &draw_selected_sequence_text;
  target.handlers[0x64U - 2U] = &apply_fixed_command_pair;
  target.handlers[0x65U - 2U] = &dispatch_sequence_effect_command;
  target.handlers[0x66U - 2U] = &dispatch_sequence_effect_clear_command;
  target.handlers[0x67U - 2U] = &show_selected_startup_action_text;
  target.handlers[0x68U - 2U] = &request_dialog_pause_actions;
  target.handlers[0x69U - 2U] = &present_sequence_text;
  target.handlers[0x6aU - 2U] =
      &call_sequence_command_without_argument<
          &clear_flag_in_mode_three_and_return_one>;
  target.handlers[0x6bU - 2U] = &dispatch_packed_scene_effect;
}

SequenceCommandDispatchDependencies dependencies = [] {
  SequenceCommandDispatchDependencies result;
  install_default_sequence_handlers(result);
  return result;
}();

}  // namespace

SequenceCommandDispatchDependencies&
sequence_command_dispatch_dependencies() noexcept {
  return dependencies;
}

void reset_sequence_command_dispatch_dependencies() noexcept {
  install_default_sequence_handlers(dependencies);
}

std::uint32_t __cdecl dispatch_sequence_command(
    void* const packed_command) noexcept {
  const auto command = static_cast<std::uint32_t>(
      consume_packed_word(packed_command, nullptr));
  static unsigned long trace_count = 0UL;
  if (readable_runtime_trace_enabled() ||
      readable_native_diagnostic_enabled()) {
    constexpr unsigned long kTraceLimit = 16384UL;
    if (trace_count < kTraceLimit) {
      std::fprintf(stderr,
                   "sequence-command code=%02lx decimal=%lu object=%08lx\n",
                   static_cast<unsigned long>(command),
                   static_cast<unsigned long>(command),
                   static_cast<unsigned long>(
                       reinterpret_cast<std::uintptr_t>(packed_command)));
      if (trace_count < 32UL) {
        std::uint32_t stream = 0;
        std::memcpy(&stream,
                    static_cast<const std::uint8_t*>(packed_command) + 0x0cU,
                    sizeof(stream));
        const auto* const bytes = reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(stream));
        std::fprintf(stderr, "sequence-command-bytes code=%02lx",
                     static_cast<unsigned long>(command));
        for (std::size_t index = 0; index < 24U; ++index) {
          std::fprintf(stderr, " %02x", static_cast<unsigned>(bytes[index]));
        }
        std::fputc('\n', stderr);
      }
    }
    ++trace_count;
  }
  if ((readable_runtime_trace_enabled() ||
       readable_native_diagnostic_enabled()) &&
      command >= 0x44U && command <= 0x50U) {
    std::uint32_t stream = 0;
    std::memcpy(&stream, static_cast<const std::uint8_t*>(packed_command) +
                            0x0cU, sizeof(stream));
    const auto* const bytes =
        reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(stream));
    std::fprintf(stderr, "sequence-command-bytes code=%02lx",
                 static_cast<unsigned long>(command));
    for (std::size_t index = 0; index < 32U; ++index) {
      std::fprintf(stderr, " %02x", static_cast<unsigned>(bytes[index]));
    }
    std::fputc('\n', stderr);
    std::fflush(stderr);
  }
  if (command == 0U) return 3U;
  if (command == 1U) return 4U;
  if (command > 0x6bU) return 5U;
  const auto result = sequence_command_dispatch_dependencies()
                          .handlers[command - 2U](packed_command);
  static unsigned long result_trace_count = 0UL;
  const auto trace_result = result_trace_count++ < 16384UL;
  if ((readable_runtime_trace_enabled() ||
       readable_native_diagnostic_enabled()) &&
      (command == 0x10U || trace_result)) {
    std::fprintf(stderr, "sequence-result code=%02lx result=%lu\n",
                 static_cast<unsigned long>(command),
                 static_cast<unsigned long>(result));
    std::fflush(stderr);
  }
  return result;
}

}  // namespace caocao::native
