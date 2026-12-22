#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogSelectionLookupEntry = std::uint32_t(__fastcall*)(
    void* controller, void* unused_edx, std::uint32_t selection) noexcept;
using ActionDialogSelectionStateEntry = std::uint32_t(__fastcall*)(
    void* controller, void* unused_edx, std::uint32_t selection) noexcept;
using ActionDialogSelectionCommitEntry = void(__cdecl*)(
    void* window, std::uint32_t lookup, std::uint32_t value_2f,
    std::uint32_t value_30) noexcept;

struct ActionDialogActionSelectionDependencies {
  ActionDialogSelectionLookupEntry lookup_commit_action_dialog_action_selection;
  ActionDialogSelectionStateEntry read_action_dialog_action_selection_dependencies_slot_1;
  ActionDialogSelectionStateEntry read_action_dialog_action_selection_dependencies_slot_2;
  ActionDialogSelectionCommitEntry commit_action_dialog_action_selection_dependencies;
};

ActionDialogActionSelectionDependencies&
action_dialog_action_selection_dependencies() noexcept;
void reset_action_dialog_action_selection_dependencies() noexcept;

// Native function 0x0046A89E. Accept only a low-byte selection below three,
// reject a controller lookup whose low byte is 0xFF, then read the controller's
// 0x2F/0x30 triple-stride states, repeat the lookup and open the row dialog.
// The lookup result is read again rather than reusing the first result.
void __fastcall commit_action_dialog_action_selection(
    void* receiver, void* unused_edx, std::uint32_t selection) noexcept;

}  // namespace caocao::native
