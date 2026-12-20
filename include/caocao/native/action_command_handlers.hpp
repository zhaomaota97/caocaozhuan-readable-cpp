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
