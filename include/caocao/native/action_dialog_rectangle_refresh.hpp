#pragma once

#include <caocao/native/window_client_rectangle.hpp>

#include <cstdint>

namespace caocao::native {

using ActionDialogRectangleGetItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t control) noexcept;
using ActionDialogRectangleQueryEntry = std::int32_t(__cdecl*)(
    void* window, NativeClientRectangle* rectangle) noexcept;
using ActionDialogRectangleInvalidateEntry = std::int32_t(__stdcall*)(
    void* window, const NativeClientRectangle* rectangle,
    std::int32_t erase) noexcept;
using ActionDialogRectangleUpdateEntry = std::int32_t(__stdcall*)(
    void* window) noexcept;

struct ActionDialogRectangleRefreshDependencies {
  ActionDialogRectangleGetItemEntry get_dialog_item;
  ActionDialogRectangleQueryEntry get_client_rectangle_in_parent_461b6a;
  ActionDialogRectangleInvalidateEntry invalidate_rect;
  ActionDialogRectangleUpdateEntry update_window;
};

ActionDialogRectangleRefreshDependencies&
action_dialog_rectangle_refresh_dependencies() noexcept;
void reset_action_dialog_rectangle_refresh_dependencies() noexcept;

// Native function 0x00469A5E. Query controls 0x58E and 0x58F into the same
// stack rectangle through 0x00461B6A, invalidate each rectangle on the dialog
// with erase false, then update the dialog. Native return values are ignored.
void __fastcall refresh_action_dialog_control_rectangles_469a5e(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
