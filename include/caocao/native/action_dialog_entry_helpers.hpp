#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogSelectEntry = void*(__fastcall*)(void* receiver,
    void* unused_edx, std::int32_t index) noexcept;
using ActionDialogConditionEntry = std::uint32_t(__cdecl*)(
    const std::uint8_t* entry, std::uint32_t modifier) noexcept;
using ActionDialogDispatchEntry = void(__fastcall*)(void* receiver,
    void* unused_edx, std::uint32_t action_record) noexcept;

struct ActionDialogEntryDependencies {
  ActionDialogSelectEntry select_action_dialog_entry_dependencies;
  ActionDialogConditionEntry condition;
  ActionDialogDispatchEntry dispatch_action_dialog_entry_dependencies;
};

ActionDialogEntryDependencies& action_dialog_entry_dependencies() noexcept;
void reset_action_dialog_entry_dependencies() noexcept;

// Native function 0x0046B41F. Resolve the selected dialog entry and, for a
// nonnegative index, test the fixed unit-table condition value using entry byte
// two as the modifier; return one unless the value is 0xFFFF.
std::uint32_t __fastcall action_dialog_modified_entry_available(
    void* receiver, void* unused_edx, std::int32_t index) noexcept;

// Native function 0x0046B742. Resolve the selected dialog entry and, for a
// nonnegative index, test the fixed unit-table condition value with modifier
// zero; return one unless the value is 0xFFFF.
std::uint32_t __fastcall action_dialog_entry_available(
    void* receiver, void* unused_edx, std::int32_t index) noexcept;

// Native function 0x0046B6B6. Byte-wrap the command by subtracting 0x57, fill
// one stride-eight action slot at receiver +0x50 and dispatch its address to the
// verified action-window insertion path.
void __fastcall register_action_dialog_command(
    void* receiver, void* unused_edx, std::uint32_t command) noexcept;

}  // namespace caocao::native
