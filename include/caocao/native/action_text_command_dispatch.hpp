#pragma once

#include <cstdint>

namespace caocao::native {

using ActionTextSelectorEntry = std::uint32_t(__fastcall*)(
    void* command, void* unused_edx, std::uint32_t selector) noexcept;
using ActionTextModeEntry = std::uint32_t(__cdecl*)() noexcept;
using ActionTextIdentityEntry = std::uint32_t(__fastcall*)(
    const void* identity_holder, void* unused_edx) noexcept;
using ActionTextParseEntry = std::uint32_t(__cdecl*)(
    const char* text) noexcept;
using ActionTextClassEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionTextActionEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionTextNameIndexEntry = std::uint32_t(__cdecl*)(
    const std::uint8_t* text) noexcept;
using ActionTextCopyEntry = std::uint8_t*(__fastcall*)(
    const void* receiver, void* unused_edx, std::uint8_t* output,
    const std::uint8_t* source) noexcept;
using ActionTextDisplayEntry = std::uint32_t(__cdecl*)(
    const std::uint8_t* text, std::uint32_t identity,
    std::uint32_t flags) noexcept;
using ActionTextApplyEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, const std::uint8_t* text,
    std::uint32_t identity) noexcept;

struct ActionTextCommandDependencies {
  ActionTextSelectorEntry read_selector;
  ActionTextModeEntry mode_is_three;
  ActionTextIdentityEntry validate_identity;
  ActionTextParseEntry parse_number;
  ActionTextClassEntry record_class;
  ActionTextActionEntry record_identity;
  ActionTextNameIndexEntry find_action_name;
  ActionTextCopyEntry copy_text;
  ActionTextDisplayEntry display_text;
  ActionTextApplyEntry apply_action;
};

ActionTextCommandDependencies&
action_text_command_dependencies() noexcept;
void reset_action_text_command_dependencies() noexcept;

// Read selector five once and process every native line-marker command. In
// mode three, an ampersand followed by a line feed resolves the fixed unit
// identity, a leading decimal tag selects one of the fixed unit records, and
// any other tag resolves an action name. Every command then copies its text
// up to the next line-marker pair and displays it as narrator text when the
// identity is unresolved or dispatches the resolved action through the fixed
// receiver. The source sentinel returns five; every completed command returns
// one.
std::uint32_t __cdecl dispatch_action_text_commands(
    void* command) noexcept;

}  // namespace caocao::native
