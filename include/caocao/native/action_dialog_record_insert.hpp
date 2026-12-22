#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogInsertLocateEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, const std::uint8_t* source) noexcept;
using ActionDialogInsertCurrentEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionDialogInsertSubmitEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t current,
    void* record) noexcept;

struct ActionDialogRecordInsertDependencies {
  ActionDialogInsertLocateEntry locate_468448;
  ActionDialogInsertCurrentEntry current_41c3c0;
  ActionDialogInsertSubmitEntry submit_463d83;
};

ActionDialogRecordInsertDependencies&
action_dialog_record_insert_dependencies() noexcept;
void reset_action_dialog_record_insert_dependencies() noexcept;

// Native function 0x0046BA91. Locate an action-slot index, and when it is below
// 200 write the four-byte candidate record with index/state fields and submit
// it with the receiver's current value. A current value of -1 is initialized
// through 0x0041C3C0 first. Every submitted path restores current to -1 and
// returns the located index byte.
std::uint8_t __fastcall insert_action_dialog_record_46ba91(
    void* receiver, void* unused_edx, const std::uint8_t* source) noexcept;

}  // namespace caocao::native
