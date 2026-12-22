#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogWindowDispatchEntry = std::uint32_t(__fastcall*)(
    void* subobject, void* unused_edx, void* window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept;
using ActionDialogWindowColorEntry = std::uint32_t(__fastcall*)(
    void* subobject, void* unused_edx, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;
using ActionDialogWindowSelectionEntry = void(__fastcall*)(
    void* subobject, void* unused_edx, std::uint8_t selection) noexcept;
using ActionDialogWindowReceiverEntry = void(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionDialogWindowCloseEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint8_t visible_mode) noexcept;
using ActionDialogWindowStoreEntry = void(__fastcall*)(
    void* subobject, void* unused_edx, std::uint32_t value) noexcept;
using ActionDialogWindowAttachEntry = void(__fastcall*)(
    void* subobject, void* unused_edx, void* value) noexcept;
using ActionDialogWindowCommandEntry = void(__fastcall*)(
    void* subobject, void* unused_edx, std::int32_t delta) noexcept;
using ActionDialogWindowNotifyEntry = void(__fastcall*)(
    void* subobject, void* unused_edx, std::uint32_t code,
    void* window) noexcept;
using ActionDialogWindowMouseEntry = std::uint32_t(__fastcall*)(
    void* subobject, void* unused_edx, std::uint32_t argument,
    std::uint32_t low_parameter, std::uint32_t high_parameter) noexcept;
using ActionDialogWindowHitTestEntry = std::uint8_t(__fastcall*)(
    void* subobject, void* unused_edx) noexcept;
using ActionDialogWindowPaintEntry = std::uint32_t(__fastcall*)(
    void* subobject, void* unused_edx, std::uint32_t lparam) noexcept;
using ActionDialogWindowSizingEntry = std::uint32_t(__fastcall*)(
    void* subobject, void* unused_edx, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;
using ActionDialogWindowResetEntry = void(__cdecl*)() noexcept;
using ActionDialogWindowGetCaptureEntry = void*(__stdcall*)() noexcept;
using ActionDialogWindowSendMessageEntry = std::uintptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using ActionDialogWindowEndDialogEntry = std::intptr_t(__stdcall*)(
    void* window, std::intptr_t result) noexcept;

struct ActionDialogWindowProcedureDependencies {
  ActionDialogWindowReceiverEntry initialize_46aeb8;
  ActionDialogWindowDispatchEntry dispatch_window;
  ActionDialogWindowAttachEntry prepare_44f960;
  ActionDialogWindowStoreEntry store_44f960;
  ActionDialogWindowReceiverEntry finish_469c60;
  ActionDialogWindowCloseEntry close_46af6e;
  ActionDialogWindowMouseEntry begin_mouse_46a7e8;
  ActionDialogWindowResetEntry reset_469e77;
  ActionDialogWindowPaintEntry paint_46a1a3;
  ActionDialogWindowSizingEntry sizing_46a118;
  ActionDialogWindowCommandEntry step_469adc;
  ActionDialogWindowNotifyEntry notify_469ecb;
  ActionDialogWindowMouseEntry update_mouse_46a852;
  ActionDialogWindowGetCaptureEntry get_capture;
  ActionDialogWindowReceiverEntry increment_release_46a72e;
  ActionDialogWindowHitTestEntry hit_test_469b7e;
  ActionDialogWindowReceiverEntry decrement_46a75c;
  ActionDialogWindowColorEntry dispatch_color;
  ActionDialogWindowSelectionEntry dispatch_left_up;
  ActionDialogWindowSelectionEntry dispatch_right_up;
  ActionDialogWindowSendMessageEntry send_message;
  ActionDialogWindowEndDialogEntry end_dialog;
};

ActionDialogWindowProcedureDependencies&
action_dialog_window_procedure_dependencies() noexcept;
void reset_action_dialog_window_procedure_dependencies() noexcept;

// Native function 0x0046AA02. Window procedure for the complete action dialog.
// Preserve the two child-window dispatch gates, initialization/destruction
// sequence, exact message cases, capture ownership checks and native returns.
std::uint32_t __fastcall action_dialog_window_procedure_46aa02(
    void* receiver, void* unused_edx, void* window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept;

}  // namespace caocao::native
