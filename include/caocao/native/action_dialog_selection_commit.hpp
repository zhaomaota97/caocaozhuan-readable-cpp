#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogSelectionCommitSelectEntry = void*(__fastcall*)(
    void* receiver, void* unused_edx, std::int32_t index) noexcept;
using ActionDialogSelectionCommitFieldEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionDialogSelectionCommitValidateEntry = std::uint32_t(__fastcall*)(
    const void* source, void* unused_edx, std::uint32_t action) noexcept;
using ActionDialogSelectionCommitFillEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t index) noexcept;
using ActionDialogSelectionCommitSoundEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept;
using ActionDialogSelectionCommitReceiverEntry = void(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionDialogSelectionCommitSendEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using ActionDialogSelectionCommitCountEntry = std::intptr_t(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionDialogSelectionCommitRecordEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, const std::uint8_t* record) noexcept;
using ActionDialogSelectionCommitDeleteEntry = bool(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t value) noexcept;
using ActionDialogSelectionCommitVirtualEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionDialogSelectionCommitVirtualArgumentEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t value) noexcept;

struct ActionDialogSelectionCommitDependencies {
  ActionDialogSelectionCommitSelectEntry select_action_dialog_entry_dependencies;
  ActionDialogSelectionCommitFieldEntry field_action_dialog_record_refresh_dependencies;
  ActionDialogSelectionCommitValidateEntry validate_action_dialog_selection_commit_dependencies;
  ActionDialogSelectionCommitFillEntry fill_action_dialog_selection_commit_dependencies;
  ActionDialogSelectionCommitSoundEntry sound_render_campaign_transition_third_page;
  ActionDialogSelectionCommitReceiverEntry begin_update;
  ActionDialogSelectionCommitSendEntry send_message;
  ActionDialogSelectionCommitCountEntry count_action_dialog_selection_commit_dependencies;
  ActionDialogSelectionCommitRecordEntry commit_commit_action_dialog_selection;
  ActionDialogSelectionCommitDeleteEntry delete_entry;
  ActionDialogSelectionCommitReceiverEntry end_update;
  ActionDialogSelectionCommitReceiverEntry layout;
  ActionDialogSelectionCommitVirtualEntry virtual_10;
  ActionDialogSelectionCommitVirtualArgumentEntry virtual_30;
};

ActionDialogSelectionCommitDependencies&
action_dialog_selection_commit_dependencies() noexcept;
void reset_action_dialog_selection_commit_dependencies() noexcept;

// Native function 0x0046BC8D. Resolve the selected action record, validate its
// action against the controller source, clear the fixed condition triplet,
// remove the selected list value and commit the copied record in the order
// selected by the signed 0x1028/0x1004 counts, then notify virtual slots +0x10
// and +0x30.
void __fastcall commit_action_dialog_selection(
    void* receiver, void* unused_edx, std::int32_t index) noexcept;

}  // namespace caocao::native
