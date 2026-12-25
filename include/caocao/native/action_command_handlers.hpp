#pragma once

#include <cstdint>

namespace caocao::native {

using ActionCommandParserEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t selector) noexcept;
using ActionCommandModeEntry = std::uint8_t(__cdecl*)() noexcept;
using ActionCommandByteStoreEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value) noexcept;
using ActionCommandDelayEntry = void(__cdecl*)(std::uint32_t amount) noexcept;
using ActionCommandIndexedStoreEntry = void(*)(
    void* object, std::uint32_t index, std::uint32_t value) noexcept;
using ActionCommandStatusResetEntry = void(__cdecl*)() noexcept;
using ActionCommandActionSearchEntry = std::uint32_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second,
    std::int32_t direct) noexcept;
using ActionCommandTargetMatchEntry = std::uint8_t(__cdecl*)(
    std::uint32_t selector, std::uint8_t x, std::uint8_t y) noexcept;
using ActionCommandStatusConfigureEntry = std::uint32_t(__cdecl*)(
    std::uint16_t identifier, std::uint16_t first,
    std::uint16_t second) noexcept;
using ActionCommandTextCopyEntry = std::uint8_t*(__cdecl*)(
    std::uint8_t* output, const std::uint8_t* source) noexcept;
using ActionCommandRuntimeTextEntry = std::uint32_t(__cdecl*)(
    std::uint32_t level, const char* text) noexcept;
using ActionCommandTextDisplayEntry = std::uint32_t(__cdecl*)(
    const std::uint8_t* text, std::uint32_t first,
    std::uint32_t second) noexcept;
using ActionCommandTextTransformEntry = void(__cdecl*)(const char* text) noexcept;
using ActionCommandTargetRectangleEntry = std::uint32_t(__cdecl*)(
    std::uint32_t selector, std::uint8_t first_x, std::uint8_t first_y,
    std::uint8_t second_x, std::uint8_t second_y) noexcept;
using ActionCommandSequenceCallEntry = void(__cdecl*)() noexcept;
using ActionCommandSequenceWordCallEntry = void(__cdecl*)(
    std::uint32_t value) noexcept;
using ActionCommandSequenceTwoWordCallEntry = void(__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;
using ActionCommandSequenceTextCallEntry = void(__cdecl*)(
    const char* text) noexcept;
using ActionCommandFixedSequenceTextEntry = std::uint8_t*(__cdecl*)(
    const std::uint8_t* source) noexcept;

struct ActionCommandHandlerDependencies {
  ActionCommandParserEntry parse;
  ActionCommandModeEntry mode_is_three;
  ActionCommandByteStoreEntry store_condition_byte_01;
  ActionCommandByteStoreEntry store_condition_byte_04;
  ActionCommandByteStoreEntry store_condition_byte_11;
  ActionCommandDelayEntry wait_delay;
  ActionCommandIndexedStoreEntry store_indexed_dword;
  ActionCommandStatusResetEntry reset_status_objects;
  ActionCommandActionSearchEntry search_actions;
  ActionCommandTargetMatchEntry target_matches;
  ActionCommandStatusConfigureEntry configure_status;
  ActionCommandTextCopyEntry copy_text;
  ActionCommandRuntimeTextEntry runtime_text;
  ActionCommandTextDisplayEntry display_text;
  ActionCommandTextTransformEntry transform_notice_text;
  ActionCommandTextTransformEntry transform_dialog_text;
  ActionCommandTargetRectangleEntry target_rectangle_matches;
  ActionCommandSequenceCallEntry call_fixed_action_command_handler_dependencies_slot_1;
  ActionCommandSequenceCallEntry call_fixed_action_command_handler_dependencies_slot_2;
  ActionCommandSequenceCallEntry clear_fixed_action_command_handler_dependencies;
  ActionCommandSequenceTextCallEntry apply_status_text;
  ActionCommandSequenceWordCallEntry set_scenario_mode_action_command_handler_dependencies;
  ActionCommandSequenceWordCallEntry release_fixed_action_command_handler_dependencies_slot_1;
  ActionCommandSequenceWordCallEntry release_fixed_action_command_handler_dependencies_slot_2;
  ActionCommandSequenceCallEntry finalize_fixed_action_command_handler_dependencies;
  ActionCommandSequenceCallEntry restore_fixed;
  ActionCommandFixedSequenceTextEntry copy_text_to_fixed;
  ActionCommandSequenceCallEntry cleanup_inactive_units;
  ActionCommandSequenceCallEntry render_status_action_command_handler_dependencies;
  ActionCommandSequenceCallEntry fade_palette;
  ActionCommandSequenceTwoWordCallEntry configure_fixed;
  ActionCommandSequenceTwoWordCallEntry apply_fixed_window_value;
  ActionCommandSequenceWordCallEntry select_runtime_mode;
  ActionCommandSequenceTwoWordCallEntry select_fixed_direct_sound_action_command_handler_dependencies;
  ActionCommandSequenceTwoWordCallEntry apply_status_pair;
  ActionCommandSequenceTwoWordCallEntry build_pause_pair;
  ActionCommandSequenceTwoWordCallEntry apply_action_record_byte_action_command_handler_dependencies;
};

ActionCommandHandlerDependencies&
action_command_handler_dependencies() noexcept;
void reset_action_command_handler_dependencies() noexcept;

std::uint32_t __cdecl sequence_command_mode_byte_match(
    void* packed_command) noexcept;

std::uint32_t __cdecl sequence_command_index_predicate_pairs(
    void* packed_command) noexcept;

std::uint32_t __cdecl compare_sequence_global_value(
    void* packed_command) noexcept;

std::uint32_t __cdecl compare_sequence_indexed_value(
    void* packed_command) noexcept;

std::uint32_t __cdecl sequence_action_search(
    void* packed_command) noexcept;

std::uint32_t __cdecl sequence_action_target_match(
    void* packed_command) noexcept;

std::uint32_t __cdecl sequence_action_rectangle_match(
    void* packed_command) noexcept;

// Compare two fixed-state values and return five or six respectively.
std::uint32_t __cdecl call_fixed_state_and_compare_five(
    void* packed_command) noexcept;
std::uint32_t __cdecl call_fixed_state_and_compare_six(
    void* packed_command) noexcept;

std::uint32_t __cdecl copy_sequence_text_to_fixed(
    void* packed_command) noexcept;

std::uint32_t __cdecl apply_fixed_state_text_in_mode_three(
    void* packed_command) noexcept;

std::uint32_t __cdecl set_scenario_mode_main(
    void* packed_command) noexcept;

std::uint32_t __cdecl release_indexed_fixed_entries(
    void* packed_command) noexcept;

std::uint32_t __cdecl release_fixed_entry(
    void* packed_command) noexcept;

// Finalize or restore the fixed command state.
std::uint32_t __cdecl finalize_fixed_command_state() noexcept;
std::uint32_t __cdecl restore_fixed_command_state() noexcept;

// Clean inactive units or clear the fixed command state in mode three.
std::uint32_t __cdecl cleanup_inactive_units_in_mode_three() noexcept;
std::uint32_t __cdecl clear_fixed_command_state() noexcept;

std::uint32_t __cdecl render_status_in_mode_two() noexcept;

// Configure the fixed pair and apply the runtime mode value.
std::uint32_t __cdecl configure_fixed_pair(
    void* packed_command) noexcept;
std::uint32_t __cdecl apply_runtime_mode_value(
    void* packed_command) noexcept;
std::uint32_t __cdecl select_fixed_direct_sound_main(
    void* packed_command) noexcept;
std::uint32_t __cdecl apply_fixed_command_pair(
    void* packed_command) noexcept;

// Parse two selector-2 words, reject either
// 0x8000 sentinel, require both values below 0x200 and distinct, then request
// the fixed 0x004B3C80 dialog pause pair.
std::uint32_t __cdecl request_dialog_pause_actions(
    void* packed_command) noexcept;

std::uint32_t __cdecl apply_action_record_byte_main(
    void* packed_command) noexcept;

std::uint32_t __cdecl compare_sequence_runtime_word(
    void* packed_command) noexcept;

std::uint32_t __cdecl compare_sequence_command_dword(
    void* packed_command) noexcept;

std::uint32_t __cdecl validate_sequence_text_operand(
    void* packed_command) noexcept;

// Sequence command 3 has no operands and requests continuation result six.
std::uint32_t __cdecl sequence_command_continue_without_operand() noexcept;

std::uint32_t __cdecl store_sequence_command_predicate(
    void* packed_command) noexcept;
std::uint32_t __cdecl apply_sequence_dialog_word(
    void* packed_command) noexcept;

// Apply sequence command 9's optional selector-4 delay.
std::uint32_t __cdecl apply_sequence_delay(
    void* packed_command) noexcept;

// Clear the native command object's 0x100 indexed dwords at offset 0x38.
std::uint32_t __cdecl clear_sequence_indexed_values(
    void* packed_command) noexcept;

std::uint32_t __cdecl store_sequence_command_dword(
    void* packed_command) noexcept;

// Present plain, wrapped, notice or dialog sequence text.
std::uint32_t __cdecl present_sequence_text(
    void* packed_command) noexcept;
std::uint32_t __cdecl present_sequence_wrapped_text(
    void* packed_command) noexcept;
std::uint32_t __cdecl present_sequence_notice_text(
    void* packed_command) noexcept;
std::uint32_t __cdecl present_sequence_dialog_text(
    void* packed_command) noexcept;

std::uint32_t __cdecl configure_status_position(
    void* packed_command) noexcept;

std::uint32_t __cdecl configure_status_position_without_y(
    void* packed_command) noexcept;

std::uint32_t __cdecl reset_status_objects_command() noexcept;

std::uint32_t __cdecl compare_unit_configuration_byte(
    void* packed_command) noexcept;

std::uint32_t __cdecl parse_condition_byte_04(
    void* packed_command) noexcept;

std::uint32_t __cdecl parse_condition_byte_11(
    void* packed_command) noexcept;

std::uint32_t __cdecl store_mode_gated_condition_byte(
    std::uint8_t value) noexcept;

// Store condition bytes two and three.
std::uint32_t __cdecl store_condition_byte_two() noexcept;
std::uint32_t __cdecl store_condition_byte_three() noexcept;

std::uint32_t __cdecl clear_indexed_command_dwords(
    void* object) noexcept;

std::uint32_t __cdecl parse_delay_dword(
    void* packed_command) noexcept;

std::uint32_t __cdecl parse_status_reset_word(
    void* packed_command) noexcept;

}  // namespace caocao::native
