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

struct ActionCommandHandlerDependencies {
  ActionCommandParserEntry parse;
  ActionCommandModeEntry mode_is_three;
  ActionCommandByteStoreEntry store_condition_byte_01;
  ActionCommandByteStoreEntry store_condition_byte_04;
  ActionCommandByteStoreEntry store_condition_byte_11;
  ActionCommandDelayEntry wait_delay;
  ActionCommandIndexedStoreEntry store_indexed_dword;
  ActionCommandStatusResetEntry reset_status_objects;
};

ActionCommandHandlerDependencies&
action_command_handler_dependencies() noexcept;
void reset_action_command_handler_dependencies() noexcept;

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
