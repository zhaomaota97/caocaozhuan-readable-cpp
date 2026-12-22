#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogListWindowDispatchEntry = std::uint32_t(__fastcall*)(
    void* subobject, void* unused_edx, void* window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept;
using ActionDialogListWindowFinalizeEntry = void(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionDialogListWindowMouseEntry = std::uint32_t(__fastcall*)(
    void* subobject, void* unused_edx, std::uint32_t argument,
    std::uint32_t low_parameter, std::uint32_t high_parameter) noexcept;
using ActionDialogListWindowResetEntry = void(__cdecl*)() noexcept;
using ActionDialogListWindowStoreEntry = void(__fastcall*)(
    void* subobject, void* unused_edx, std::uint32_t value) noexcept;
using ActionDialogListWindowStepEntry = void(__fastcall*)(
    void* subobject, void* unused_edx, std::int32_t delta) noexcept;
using ActionDialogListWindowEndEntry = std::intptr_t(__stdcall*)(
    void* window, std::intptr_t result) noexcept;
using ActionDialogListWindowNotifyEntry = void(__fastcall*)(
    void* subobject, void* unused_edx, std::uint32_t code,
    void* window) noexcept;
using ActionDialogListWindowPaintEntry = std::uint32_t(__fastcall*)(
    void* subobject, void* unused_edx, std::uint32_t lparam) noexcept;
using ActionDialogListWindowSizingEntry = std::uint32_t(__fastcall*)(
    void* subobject, void* unused_edx, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;
using ActionDialogListWindowUpdateEntry = std::uint32_t(__fastcall*)(
    void* subobject, void* unused_edx, std::uint32_t argument,
    std::uint32_t low_parameter, std::uint32_t high_parameter) noexcept;
using ActionDialogListWindowCaptureEntry = void*(__stdcall*)() noexcept;
using ActionDialogListWindowReceiverEntry = void(__fastcall*)(
    void* subobject, void* unused_edx) noexcept;
using ActionDialogListWindowHitEntry = std::uint8_t(__fastcall*)(
    void* subobject, void* unused_edx) noexcept;
using ActionDialogListWindowSelectionEntry = void(__fastcall*)(
    void* subobject, void* unused_edx, std::uint8_t selection) noexcept;

struct ActionDialogListWindowDependencies {
  ActionDialogListWindowDispatchEntry dispatch_primary;
  ActionDialogListWindowFinalizeEntry finalize_list;
  ActionDialogListWindowMouseEntry begin_mouse;
  ActionDialogListWindowResetEntry reset_overlay;
  ActionDialogListWindowStoreEntry store_parent;
  ActionDialogListWindowStepEntry scroll_selection;
  ActionDialogListWindowEndEntry end_dialog;
  ActionDialogListWindowNotifyEntry notify_selection;
  ActionDialogListWindowPaintEntry paint_item;
  ActionDialogListWindowSizingEntry size_list;
  ActionDialogListWindowUpdateEntry update_mouse;
  ActionDialogListWindowCaptureEntry get_capture;
  ActionDialogListWindowReceiverEntry increment_and_release;
  ActionDialogListWindowHitEntry hit_test;
  ActionDialogListWindowSelectionEntry dispatch_left_up;
  ActionDialogListWindowSelectionEntry dispatch_right_up;
  ActionDialogListWindowReceiverEntry decrement;
  ActionDialogListWindowSizingEntry dispatch_color;
};

ActionDialogListWindowDependencies&
action_dialog_list_window_dependencies() noexcept;
void reset_action_dialog_list_window_dependencies() noexcept;

// Window procedure for the action-list frame. Preserve the primary/subobject
// dispatch gates, WM_CTLCOLOR exception, initialization and finalization order,
// command handling, capture checks and virtual selection slots while exposing
// every external behaviour as a named dependency.
std::uint32_t __fastcall handle_action_dialog_list_message(
    void* receiver, void* unused_edx, void* window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept;

}  // namespace caocao::native
