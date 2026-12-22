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
  ActionCommandSequenceCallEntry call_fixed_4b3d08_44c658;
  ActionCommandSequenceCallEntry call_fixed_4b3d08_44c74d;
  ActionCommandSequenceCallEntry clear_fixed_4b3d08_44bac2;
  ActionCommandSequenceTextCallEntry apply_fixed_4b3d08_text_44bd27;
  ActionCommandSequenceWordCallEntry set_scenario_mode_42f754;
  ActionCommandSequenceWordCallEntry release_fixed_4b2b98_433070;
  ActionCommandSequenceWordCallEntry release_fixed_4b3c80_4490da;
  ActionCommandSequenceCallEntry finalize_fixed_4b3c80_4498e0;
  ActionCommandSequenceCallEntry restore_fixed_4b3c80_448ff5;
  ActionCommandFixedSequenceTextEntry copy_text_to_fixed_496ca0;
  ActionCommandSequenceCallEntry cleanup_inactive_units_44cc03;
  ActionCommandSequenceCallEntry render_status_428b11;
  ActionCommandSequenceCallEntry fade_palette_41e405;
  ActionCommandSequenceTwoWordCallEntry configure_fixed_4b4250_45503f;
  ActionCommandSequenceTwoWordCallEntry apply_fixed_window_value_41a1b0;
  ActionCommandSequenceWordCallEntry select_runtime_mode_42b7c6;
  ActionCommandSequenceTwoWordCallEntry select_fixed_direct_sound_474a07;
  ActionCommandSequenceTwoWordCallEntry apply_fixed_4b3c80_pair_448524;
  ActionCommandSequenceTwoWordCallEntry build_pause_pair;
  ActionCommandSequenceTwoWordCallEntry apply_action_record_byte_418c50;
};

ActionCommandHandlerDependencies&
action_command_handler_dependencies() noexcept;
void reset_action_command_handler_dependencies() noexcept;

// Native function 0x004116EE.
std::uint32_t __cdecl sequence_command_mode_byte_match_4116ee(
    void* packed_command) noexcept;

// Native function 0x004117A1.
std::uint32_t __cdecl sequence_command_index_predicate_pairs_4117a1(
    void* packed_command) noexcept;

// Native function 0x004118D4.
std::uint32_t __cdecl compare_sequence_global_value_4118d4(
    void* packed_command) noexcept;

// Native function 0x004119E7.
std::uint32_t __cdecl compare_sequence_indexed_value_4119e7(
    void* packed_command) noexcept;

// Native function 0x00411A54.
std::uint32_t __cdecl sequence_action_search_411a54(
    void* packed_command) noexcept;

// Native function 0x00411B50.
std::uint32_t __cdecl sequence_action_target_match_411b50(
    void* packed_command) noexcept;

// Native function 0x00411C36.
std::uint32_t __cdecl sequence_action_rectangle_match_411c36(
    void* packed_command) noexcept;

// Native functions 0x00411D63 and 0x00411D8E.
std::uint32_t __cdecl call_fixed_state_and_compare_five_411d63(
    void* packed_command) noexcept;
std::uint32_t __cdecl call_fixed_state_and_compare_six_411d8e(
    void* packed_command) noexcept;

// Native function 0x00413BD1.
std::uint32_t __cdecl copy_sequence_text_to_fixed_413bd1(
    void* packed_command) noexcept;

// Native function 0x00413C0E.
std::uint32_t __cdecl apply_fixed_state_text_in_mode_three_413c0e(
    void* packed_command) noexcept;

// Native function 0x004121ED.
std::uint32_t __cdecl set_scenario_mode_4121ed(
    void* packed_command) noexcept;

// Native function 0x004172BB.
std::uint32_t __cdecl release_indexed_fixed_entries_4172bb(
    void* packed_command) noexcept;

// Native function 0x004176BC.
std::uint32_t __cdecl release_fixed_entry_4176bc(
    void* packed_command) noexcept;

// Native functions 0x004175E8 and 0x004176A8.
std::uint32_t __cdecl finalize_fixed_command_state_4175e8() noexcept;
std::uint32_t __cdecl restore_fixed_command_state_4176a8() noexcept;

// Native functions 0x00415771 and 0x00416C97.
std::uint32_t __cdecl cleanup_inactive_units_in_mode_three_415771() noexcept;
std::uint32_t __cdecl clear_fixed_command_state_416c97() noexcept;

// Native function 0x00413EBD.
std::uint32_t __cdecl render_status_in_mode_two_413ebd() noexcept;

// Native functions 0x00414257, 0x004158AF, 0x004157B4,
// 0x004177B6 and 0x004135DE.
std::uint32_t __cdecl configure_fixed_pair_414257(
    void* packed_command) noexcept;
std::uint32_t __cdecl apply_runtime_mode_value_4158af(
    void* packed_command) noexcept;
std::uint32_t __cdecl select_fixed_direct_sound_4157b4(
    void* packed_command) noexcept;
std::uint32_t __cdecl apply_fixed_command_pair_4177b6(
    void* packed_command) noexcept;

// Native function 0x00417535. Parse two selector-2 words, reject either
// 0x8000 sentinel, require both values below 0x200 and distinct, then request
// the fixed 0x004B3C80 dialog pause pair.
std::uint32_t __cdecl request_dialog_pause_actions(
    void* packed_command) noexcept;

std::uint32_t __cdecl apply_action_record_byte_4135de(
    void* packed_command) noexcept;

// Native function 0x00411748.
std::uint32_t __cdecl compare_sequence_runtime_word_411748(
    void* packed_command) noexcept;

// Native function 0x00411FA5.
std::uint32_t __cdecl compare_sequence_command_dword_411fa5(
    void* packed_command) noexcept;

// Native function 0x00411FDC.
std::uint32_t __cdecl validate_sequence_text_operand_411fdc(
    void* packed_command) noexcept;

// Native function 0x004142B2.
std::uint32_t __cdecl store_sequence_command_predicate_4142b2(
    void* packed_command) noexcept;
// Native function 0x0041431E.
std::uint32_t __cdecl apply_sequence_dialog_word_41431e(
    void* packed_command) noexcept;

// Native function 0x00414361.
std::uint32_t __cdecl store_sequence_command_dword_414361(
    void* packed_command) noexcept;

// Native functions 0x00413A05, 0x00413A5A, 0x00413AB4 and 0x00413B07.
std::uint32_t __cdecl present_sequence_text_413a05(
    void* packed_command) noexcept;
std::uint32_t __cdecl present_sequence_wrapped_text_413a5a(
    void* packed_command) noexcept;
std::uint32_t __cdecl present_sequence_notice_text_413ab4(
    void* packed_command) noexcept;
std::uint32_t __cdecl present_sequence_dialog_text_413b07(
    void* packed_command) noexcept;

// Native function 0x004134C9.
std::uint32_t __cdecl configure_status_position_4134c9(
    void* packed_command) noexcept;

// Native function 0x00413567.
std::uint32_t __cdecl configure_status_position_without_y_413567(
    void* packed_command) noexcept;

// Native function 0x00413652.
std::uint32_t __cdecl reset_status_objects_command_413652() noexcept;

// Native function 0x00415CBF.
std::uint32_t __cdecl compare_unit_configuration_byte_415cbf(
    void* packed_command) noexcept;

// Native function 0x00414EC4.
std::uint32_t __cdecl parse_condition_byte_04_414ec4(
    void* packed_command) noexcept;

// Native function 0x00414F03.
std::uint32_t __cdecl parse_condition_byte_11_414f03(
    void* packed_command) noexcept;

// Native function 0x00455FFD.
std::uint32_t __cdecl store_mode_gated_condition_byte_455ffd(
    std::uint8_t value) noexcept;

// Native functions 0x00415795 and 0x00415890.
std::uint32_t __cdecl store_condition_byte_two_415795() noexcept;
std::uint32_t __cdecl store_condition_byte_three_415890() noexcept;

// Native function 0x00415AD7.
std::uint32_t __cdecl clear_indexed_command_dwords_415ad7(
    void* object) noexcept;

// Native function 0x00415B0F.
std::uint32_t __cdecl parse_delay_dword_415b0f(
    void* packed_command) noexcept;

// Native function 0x00415C67.
std::uint32_t __cdecl parse_status_reset_word_415c67(
    void* packed_command) noexcept;

}  // namespace caocao::native
