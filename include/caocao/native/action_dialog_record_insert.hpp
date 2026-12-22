#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogInsertLocateEntry = std::uint8_t(__fastcall*)(
    void* receiver, void* unused_edx, const std::uint8_t* source) noexcept;
using ActionDialogInsertCurrentEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionDialogInsertSubmitEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t current,
    void* record) noexcept;
using ActionDialogSlotCountEntry = std::uint8_t(__fastcall*)(
    const void* table, void* unused_edx) noexcept;
using ActionDialogSlotInsertEntry = std::uint8_t(__fastcall*)(
    void* table, void* unused_edx, std::uint8_t class_index,
    std::uint8_t selection_x, std::uint8_t selection_y) noexcept;
using ActionDialogSlotHalfEntry = std::uint32_t(__fastcall*)(
    const void* table, void* unused_edx) noexcept;
using ActionDialogSlotIdentityEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionDialogSlotDispatchEntry = std::uint32_t(__cdecl*)(
    void* window, std::uint32_t identity, const std::uint16_t* text,
    std::int32_t mode) noexcept;

struct ActionDialogRecordInsertDependencies {
  ActionDialogInsertLocateEntry locate_action_record_slot;
  ActionDialogInsertCurrentEntry current_action_dialog_record_insert_dependencies;
  ActionDialogInsertSubmitEntry submit;
};

struct ActionDialogSlotLocateDependencies {
  ActionDialogSlotCountEntry count_entries;
  ActionDialogSlotInsertEntry insert_request;
  ActionDialogSlotHalfEntry state_half;
  ActionDialogSlotIdentityEntry record_identity;
  ActionDialogSlotDispatchEntry dispatch_dialog;
};

ActionDialogRecordInsertDependencies&
action_dialog_record_insert_dependencies() noexcept;
void reset_action_dialog_record_insert_dependencies() noexcept;
ActionDialogSlotLocateDependencies&
action_dialog_slot_locate_dependencies() noexcept;
void reset_action_dialog_slot_locate_dependencies() noexcept;

// Native function 0x00468448. When the fixed action-request table has fewer
// than 200 active entries, insert the source bytes zero/two/three and return
// their slot index. A full table selects unit record 0x4AEB68 +
// (state_half & 0xFF) * 0x28, opens the fixed 0x48E708 notice through its
// identity, and returns 200.
std::uint8_t __fastcall locate_action_record_slot(
    void* receiver, void* unused_edx, const std::uint8_t* source) noexcept;

// Native function 0x0046BA91. Locate an action-slot index, and when it is below
// 200 write the four-byte candidate record with index/state fields and submit
// it with the receiver's current value. A current value of -1 is initialized
// through 0x0041C3C0 first. Every submitted path restores current to -1 and
// returns the located index byte.
std::uint8_t __fastcall insert_action_dialog_record(
    void* receiver, void* unused_edx, const std::uint8_t* source) noexcept;

}  // namespace caocao::native
