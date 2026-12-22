#pragma once

#include <cstdint>

namespace caocao::native {

struct ActionDialogPoint {
  std::int32_t x;
  std::int32_t y;
};

struct ActionDialogRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

using ActionDialogHitCursorEntry = std::int32_t(__stdcall*)(
    ActionDialogPoint* point) noexcept;
using ActionDialogHitWindowAtPointEntry = void*(__stdcall*)(
    std::int32_t x, std::int32_t y) noexcept;
using ActionDialogHitWindowLongEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t index) noexcept;
using ActionDialogHitParentEntry = void*(__stdcall*)(void* window) noexcept;
using ActionDialogHitGetItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t control) noexcept;
using ActionDialogHitEnabledEntry = std::int32_t(__stdcall*)(
    void* window) noexcept;
using ActionDialogHitRectangleEntry = std::int32_t(__stdcall*)(
    void* window, ActionDialogRectangle* rectangle) noexcept;
using ActionDialogHitContainsEntry = std::int32_t(__stdcall*)(
    const ActionDialogRectangle* rectangle, std::int32_t x,
    std::int32_t y) noexcept;

struct ActionDialogHitTestDependencies {
  ActionDialogHitCursorEntry get_cursor_position;
  ActionDialogHitWindowAtPointEntry window_from_point;
  ActionDialogHitWindowLongEntry get_window_long;
  ActionDialogHitParentEntry get_parent;
  ActionDialogHitGetItemEntry get_dialog_item;
  ActionDialogHitEnabledEntry is_window_enabled;
  ActionDialogHitRectangleEntry get_window_rectangle;
  ActionDialogHitContainsEntry point_in_rectangle;
};

ActionDialogHitTestDependencies& action_dialog_hit_test_dependencies() noexcept;
void reset_action_dialog_hit_test_dependencies() noexcept;

// Native function 0x00469B7E. Resolve the cursor's top-level parent window,
// require control 0x590 to be enabled and the top-level window to be the dialog,
// then return 0/1/2 for controls 0x590/0x591/0x592 or 3 when no control hits.
std::uint8_t __fastcall hit_test_action_dialog_controls_469b7e(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
