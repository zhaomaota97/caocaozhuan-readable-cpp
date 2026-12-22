#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogSetupSendMessageEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::intptr_t lparam) noexcept;
using ActionDialogSetupSetFocusEntry = void* (__stdcall*)(void* window) noexcept;
using ActionDialogSetupListEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t count,
    const void* values) noexcept;
using ActionDialogSetupMenuEntry = void(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionDialogSetupRecordsEntry = std::int32_t(__fastcall*)(
    void* receiver, void* unused_edx, void* records, std::uint32_t filter,
    const void* predicate, std::int32_t fill_values) noexcept;
using ActionDialogSetupCurrentEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::int32_t value,
    std::int32_t condition) noexcept;
using ActionDialogSetupCommandListEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, void* records) noexcept;
using ActionDialogSetupLayoutEntry = void(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionDialogSetupActionRecordsEntry = std::int32_t(__fastcall*)(
    void* receiver, void* unused_edx, void* records, std::uint32_t filter,
    const void* predicate, std::int32_t fill_values) noexcept;

struct ActionDialogSetupDependencies {
  ActionDialogSetupSendMessageEntry send_message;
  ActionDialogSetupSetFocusEntry set_focus;
  ActionDialogSetupListEntry initialize_list_463cfb;
  ActionDialogSetupMenuEntry reset_menu_4676ef;
  ActionDialogSetupRecordsEntry fill_records_46677d;
  ActionDialogSetupCurrentEntry set_current_464d2b;
  ActionDialogSetupCommandListEntry fill_commands_466a73;
  ActionDialogSetupLayoutEntry layout_4640cd;
  ActionDialogSetupActionRecordsEntry populate_action_records;
};

ActionDialogSetupDependencies& action_dialog_setup_dependencies() noexcept;
void reset_action_dialog_setup_dependencies() noexcept;

// Native function 0x0046B32A. For mode byte zero initialize the six-entry
// action order 0/3/1/2/5/9 and reset the action menu; otherwise ask the action
// window to rebuild role 0x1009. Fill all records at +0x54, clear the current
// role, lay out the list and focus the action window.
void __fastcall reset_action_dialog_records_46b32a(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0046B5E0. For mode byte zero initialize the five-entry
// action order 0/4/5/11/9 and reset the action menu; otherwise request the
// 0x1009 rebuild. Fill command records at +0x50, clear +0x1C, then lay out.
void __fastcall reset_action_dialog_commands_46b5e0(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0046BBE0. For mode byte zero initialize the six-entry
// action order 0/3/1/2/5/8 with terminal value 6 and reset the action menu;
// otherwise ask the action window to rebuild role 0x1009. Fill all action
// records with filter 0xFF, clear the current role, and lay out the list.
void __fastcall finish_action_dialog_setup_46bbe0(
    void* receiver, void* unused_edx) noexcept;

// Initialize the seven-entry action order 0/3/8/5/11/7/6 and reset the menu
// when mode is zero, otherwise request the 0x1009 rebuild. Populate the action
// records at +0x54, clear the current role, and lay out the list.
void __fastcall initialize_action_dialog_record_order(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
