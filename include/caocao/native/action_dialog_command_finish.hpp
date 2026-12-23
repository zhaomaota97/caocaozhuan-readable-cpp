#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogFinishSendMessageEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::intptr_t lparam) noexcept;
using ActionDialogFinishInitializeListEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t count,
    const std::uint32_t* values) noexcept;
using ActionDialogFinishMenuEntry = void(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionDialogFinishCommandsEntry = std::int32_t(__fastcall*)(
    void* receiver, void* unused_edx, void* records) noexcept;
using ActionDialogFinishCurrentEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::int32_t value,
    std::int32_t condition) noexcept;
using ActionDialogFinishLayoutEntry = void(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionDialogFinishLineLayoutEntry = void(__cdecl*)(
    std::uint32_t image, void* owner_window, void* action_window) noexcept;

struct ActionDialogCommandFinishDependencies {
  ActionDialogFinishSendMessageEntry send_message;
  ActionDialogFinishInitializeListEntry initialize_list;
  ActionDialogFinishMenuEntry reset_menu;
  ActionDialogFinishCommandsEntry fill_commands;
  ActionDialogFinishCommandsEntry fill_current_class_commands;
  ActionDialogFinishCurrentEntry set_current;
  ActionDialogFinishLayoutEntry layout;
  ActionDialogFinishLineLayoutEntry finish_line_layout;
};

ActionDialogCommandFinishDependencies&
action_dialog_command_finish_dependencies() noexcept;
void reset_action_dialog_command_finish_dependencies() noexcept;

using ActionDialogCommandVisibilityQueryEntry = std::int32_t(__stdcall*)(
    void* window) noexcept;
using ActionDialogCommandWindowLookupEntry = void*(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using ActionDialogCommandVisibilityShowEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t command) noexcept;
using ActionDialogCommandVisibilitySoundEntry = void(__fastcall*)(
    void* sound_state, void* unused_edx, std::int32_t sound) noexcept;

struct ActionDialogCommandVisibilityDependencies {
  ActionDialogCommandVisibilityQueryEntry is_window_visible;
  ActionDialogCommandWindowLookupEntry look_up_window;
  ActionDialogCommandVisibilityShowEntry show_window;
  ActionDialogCommandVisibilitySoundEntry play_sound;
};

ActionDialogCommandVisibilityDependencies&
action_dialog_command_visibility_dependencies() noexcept;
void reset_action_dialog_command_visibility_dependencies() noexcept;

using CurrentClassIndexEntry = std::uint32_t(__fastcall*)(
    const void* game_record, void* unused_edx) noexcept;
using CurrentClassRecordByteEntry = std::uint8_t(__fastcall*)(
    const void* row, void* unused_edx, std::uint32_t index) noexcept;
using CurrentCommandActionEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using CurrentCommandInsertEntry = bool(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t action,
    const void* record) noexcept;

struct CurrentClassCommandDependencies {
  CurrentClassIndexEntry read_class_index;
  CurrentClassRecordByteEntry read_action_name;
  CurrentCommandActionEntry notify_window;
  CurrentCommandInsertEntry insert_record;
};

CurrentClassCommandDependencies& current_class_command_dependencies() noexcept;
void reset_current_class_command_dependencies() noexcept;

// Initialize the three-entry order 0/4/11/3 when mode byte +0x14 is zero,
// otherwise request the 0x1009 rebuild. Fill the command records at +0x54,
// clear +0x1C and finish the native three-argument line layout.
void __fastcall finish_action_dialog_with_three_commands(
    void* receiver, void* unused_edx) noexcept;

// Initialize the four-entry order 0/11/4/5 when mode byte +0x14 is zero,
// otherwise request the 0x1009 rebuild. Fill the command records at +0x50,
// clear +0x1C and relayout the action panel.
void __fastcall finish_action_dialog_with_four_commands(
    void* receiver, void* unused_edx) noexcept;

// Initialize the five-entry order 0/4/5/11/6 when mode byte +0x14 is zero,
// otherwise request the 0x1009 rebuild. Populate the current-class command
// records at +0x50, clear the selected command through the verified dispatch
// wrapper and relayout the action panel.
void __fastcall finish_action_dialog_with_five_commands(
    void* receiver, void* unused_edx) noexcept;

// Read the current class through fixed game record 0x004B0770, select the
// 0x28-byte row at 0x004AEB68 plus class-times-0x28, and initialize sixteen
// eight-byte command records. Every record whose action name is not 0xFF asks
// the action window for an index and submits the record; return the wrapped
// inserted count.
std::int32_t __fastcall populate_current_class_command_records(
    void* receiver, void* unused_edx, void* records) noexcept;

// Compare only the low byte of the requested mode with +0x58. When it changes
// while owner window +0x50 is visible, play fixed direct sound zero. Mode zero
// hides subobject +0xDB4 and shows +0x5C; mode one reverses those operations.
// Every other value only stores the byte.
void __fastcall switch_action_dialog_visibility(
    void* receiver, void* unused_edx, std::uint32_t mode) noexcept;

}  // namespace caocao::native
