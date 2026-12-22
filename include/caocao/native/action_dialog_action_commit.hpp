#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogCommitLookupEntry = std::uint8_t(__fastcall*)(
    void* controller, void* unused_edx, std::uint32_t action) noexcept;
using ActionDialogCommitCountEntry = std::uint8_t(__cdecl*)() noexcept;
using ActionDialogCommitSoundEntry = void(__cdecl*)(std::int32_t sound) noexcept;
using ActionDialogCommitRemoveEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t action) noexcept;
using ActionDialogCommitNotifyEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t action) noexcept;
using ActionDialogCommitOverviewEntry = void(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionDialogCommitWordEntry = std::uint32_t(__fastcall*)(
    const void* controller, void* unused_edx) noexcept;
using ActionDialogCommitToggleEntry = void(__cdecl*)(
    std::uint32_t action_index) noexcept;
using ActionDialogCommitLayoutEntry = void(__fastcall*)(
    void* secondary, void* unused_edx) noexcept;

struct ActionDialogActionCommitDependencies {
  ActionDialogCommitLookupEntry lookup_4065f0;
  ActionDialogCommitCountEntry count_40d6e0;
  ActionDialogCommitSoundEntry sound_4746ad;
  ActionDialogCommitRemoveEntry remove_468cdc;
  ActionDialogCommitNotifyEntry notify_46942a;
  ActionDialogCommitOverviewEntry overview_4698af;
  ActionDialogCommitWordEntry word_409500;
  ActionDialogCommitToggleEntry toggle_479a01;
  ActionDialogCommitLayoutEntry layout_4640cd;
};

ActionDialogActionCommitDependencies&
action_dialog_action_commit_dependencies() noexcept;
void reset_action_dialog_action_commit_dependencies() noexcept;

// Native function 0x0046BEFB. For the low action byte below three, require a
// non-0xFF controller lookup. At the 200-record limit play sound zero, remove
// the selected action, and on success play sound one before updating the
// overview, toggling the controller word's low 12 bits and relaying out the
// receiver's secondary panel.
void __fastcall commit_action_dialog_action_46befb(
    void* receiver, void* unused_edx, std::uint32_t action) noexcept;

}  // namespace caocao::native
