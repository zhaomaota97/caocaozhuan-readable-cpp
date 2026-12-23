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
using ActionDialogSetupSelectionRecordsEntry = std::int32_t(__fastcall*)(
    void* receiver, void* unused_edx, void* records, std::uint32_t filter,
    const void* predicate, std::int32_t fill_values) noexcept;
using ActionDialogSetupClassRecordsEntry = std::int32_t(__fastcall*)(
    void* receiver, void* unused_edx, void* records, std::uint32_t filter,
    const void* predicate) noexcept;
using ActionDialogCommandBindingEntry = std::uint8_t(__fastcall*)(
    void* record_table, void* unused_edx, std::uint32_t command) noexcept;
using ActionDialogCommandNotifyEntry = std::intptr_t(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionDialogCommandInsertEntry = bool(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t action_index,
    const void* action_record) noexcept;
using ActionDialogRecordByteEntry = std::uint8_t(__fastcall*)(
    void* table, void* unused_edx, std::uint32_t index) noexcept;
using ActionDialogRecordConditionEntry = std::uint32_t(__fastcall*)(
    void* owner, void* unused_edx, std::uint8_t action) noexcept;
using ActionDialogRecordConditionBandEntry = std::uint8_t(__fastcall*)(
    const void* condition, void* unused_edx) noexcept;
using ActionDialogRecordClassIndexEntry = std::uint32_t(__fastcall*)(
    const void* game_record, void* unused_edx) noexcept;

struct ActionDialogCommandFillDependencies {
  ActionDialogCommandBindingEntry read_binding;
  ActionDialogCommandNotifyEntry notify_window;
  ActionDialogCommandInsertEntry insert_record;
};

struct ActionDialogRecordFillDependencies {
  ActionDialogRecordByteEntry read_action_name;
  ActionDialogRecordByteEntry read_action_kind;
  ActionDialogRecordByteEntry read_action_extra;
  ActionDialogRecordByteEntry read_action_index;
  ActionDialogRecordClassIndexEntry read_class_index;
  ActionDialogRecordConditionEntry evaluate_condition;
  ActionDialogRecordConditionBandEntry condition_band;
  ActionDialogCommandNotifyEntry notify_window;
  ActionDialogCommandInsertEntry insert_record;
};

using ActionDialogAvailabilityEntry = bool(__cdecl*)(std::uint32_t index) noexcept;
using ActionDialogTripleByteEntry = std::uint8_t(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t filter) noexcept;

struct ActionDialogClassSelectionFillDependencies {
  ActionDialogAvailabilityEntry is_available;
  ActionDialogTripleByteEntry read_name;
  ActionDialogTripleByteEntry read_kind;
  ActionDialogTripleByteEntry read_extra;
  ActionDialogRecordConditionEntry evaluate_condition;
  ActionDialogCommandNotifyEntry notify_window;
  ActionDialogCommandInsertEntry insert_record;
};

ActionDialogCommandFillDependencies&
action_dialog_command_fill_dependencies() noexcept;
void reset_action_dialog_command_fill_dependencies() noexcept;

ActionDialogRecordFillDependencies&
action_dialog_record_fill_dependencies() noexcept;
void reset_action_dialog_record_fill_dependencies() noexcept;

ActionDialogClassSelectionFillDependencies&
action_dialog_class_selection_fill_dependencies() noexcept;
void reset_action_dialog_class_selection_fill_dependencies() noexcept;

struct ActionDialogSetupDependencies {
  ActionDialogSetupSendMessageEntry send_message;
  ActionDialogSetupSetFocusEntry set_focus;
  ActionDialogSetupListEntry initialize_list_action_dialog_setup_dependencies;
  ActionDialogSetupMenuEntry reset_menu;
  ActionDialogSetupRecordsEntry fill_records;
  ActionDialogSetupCurrentEntry set_current;
  ActionDialogSetupCommandListEntry fill_commands;
  ActionDialogSetupLayoutEntry layout;
  ActionDialogSetupActionRecordsEntry populate_action_records;
  ActionDialogSetupSelectionRecordsEntry fill_selection_records;
  ActionDialogSetupClassRecordsEntry fill_class_selection_records;
};

ActionDialogSetupDependencies& action_dialog_setup_dependencies() noexcept;
void reset_action_dialog_setup_dependencies() noexcept;

// For mode byte zero initialize the six-entry
// action order 0/3/1/2/5/9 and reset the action menu; otherwise ask the action
// window to rebuild role 0x1009. Fill all records at +0x54, clear the current
// role, lay out the list and focus the action window.
void __fastcall reset_action_dialog_records(
    void* receiver, void* unused_edx) noexcept;

// For mode byte zero initialize the five-entry
// action order 0/4/5/11/9 and reset the action menu; otherwise request the
// 0x1009 rebuild. Fill command records at +0x50, clear +0x1C, then lay out.
void __fastcall reset_action_dialog_commands(
    void* receiver, void* unused_edx) noexcept;

// For mode byte zero initialize the six-entry
// action order 0/3/1/2/5/8 with terminal value 6 and reset the action menu;
// otherwise ask the action window to rebuild role 0x1009. Fill all action
// records with filter 0xFF, clear the current role, and lay out the list.
void __fastcall finish_action_dialog_setup(
    void* receiver, void* unused_edx) noexcept;

// Initialize the seven-entry action order 0/3/8/5/11/7/6 and reset the menu
// when mode is zero, otherwise request the 0x1009 rebuild. Populate the action
// records at +0x54, clear the current role, and lay out the list.
void __fastcall initialize_action_dialog_record_order(
    void* receiver, void* unused_edx) noexcept;

// For mode zero install the seven-entry class-selection order and reset the
// action menu; otherwise request a rebuild. Fill 200 general selection records,
// clear the current role, append three filter-specific record groups using the
// shared 32-bit insertion count, then relayout the panel.
void __fastcall initialize_class_action_dialog_records(
    void* receiver, void* unused_edx) noexcept;

// Initialize all 0x11 eight-byte command records, preserving their command
// letters and indices, and insert each command whose binding in the fixed key
// table is nonzero. Return the number of inserted commands.
std::int32_t __fastcall fill_action_command_records(
    void* receiver, void* unused_edx, void* records) noexcept;

// Fill 200 eight-byte general action records from the fixed game-record table
// when requested, evaluate their availability, then insert every matching
// record and return the inserted count.
std::int32_t __fastcall fill_action_dialog_records(
    void* receiver, void* unused_edx, void* records, std::uint32_t filter,
    const void* predicate, std::int32_t fill_values) noexcept;

// Fill 200 twelve-byte selection records from the fixed game-record table
// when requested, preserve the native invalid-selection marker, evaluate each
// availability value, then insert every matching record and return the count.
std::int32_t __fastcall fill_action_dialog_selection_records(
    void* receiver, void* unused_edx, void* records, std::uint32_t filter,
    const void* predicate, std::int32_t fill_values) noexcept;

// Scan all 174 fixed 0x48-byte action records in ascending order. For every
// available source record, fill one packed twelve-byte target at the current
// output index, evaluate the optional predicate with the original source-slot
// lookup, retain the source index at +8, and notify/insert every non-0xFF
// action. Return the inserted count.
std::int32_t __fastcall fill_action_class_selection_records(
    void* receiver, void* unused_edx, void* records, std::uint32_t filter,
    const void* predicate) noexcept;

// Fill 16 eight-byte action records from the fixed current-class table when
// requested, evaluate their availability, then insert every matching record
// and return the inserted count.
std::int32_t __fastcall populate_current_class_action_records(
    void* receiver, void* unused_edx, void* records, std::uint32_t filter,
    const void* predicate, std::int32_t fill_values) noexcept;

}  // namespace caocao::native
