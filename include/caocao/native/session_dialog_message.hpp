#pragma once

#include <cstdint>

namespace caocao::native {

using SessionDialogHitTestEntry = std::uint8_t(__fastcall*)(
    void* dialog, void*, std::uint32_t x, std::uint32_t y);
using SessionDialogSelectionEntry = void(__fastcall*)(
    void* dialog, void*, std::uint32_t selection);
using SessionDialogActionEntry = void(__fastcall*)(void* dialog, void*);
using SessionDialogReadIndexEntry = std::uint8_t(__fastcall*)(void* dialog, void*);
using SessionDialogWindowProcEntry = std::uint32_t(__stdcall*)(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam);

struct SessionDialogMessageDependencies {
  void** session_dialog;
  SessionDialogWindowProcEntry call_def_window_proc;
  SessionDialogWindowProcEntry call_default_window_proc;
  SessionDialogHitTestEntry hit_test;
  SessionDialogSelectionEntry apply_selection;
  SessionDialogActionEntry prepare_selection;
  SessionDialogReadIndexEntry read_selected_index;
  SessionDialogSelectionEntry toggle_selection;
  SessionDialogActionEntry finalize_selection;
};

SessionDialogMessageDependencies&
session_dialog_message_dependencies() noexcept;
void reset_session_dialog_message_dependencies() noexcept;

// Dispatch the session dialog's command, mouse-move, left-button and
// right-button messages, forwarding every other message to the default window
// procedure while preserving the complete return value.
std::uint32_t __stdcall dispatch_session_dialog_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;

}  // namespace caocao::native
