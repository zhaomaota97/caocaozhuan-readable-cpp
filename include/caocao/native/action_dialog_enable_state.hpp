#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogEnableGetItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t control) noexcept;
using ActionDialogEnableWindowEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t enabled) noexcept;
using ActionDialogEnableShowEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t command) noexcept;
using ActionDialogEnableRefreshEntry = void(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionDialogEnableMessageEntry = std::int32_t(__stdcall*)(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::int32_t lparam) noexcept;
using ActionDialogEnableFixedWindowEntry = void*(__cdecl*)() noexcept;

struct ActionDialogEnableStateDependencies {
  ActionDialogEnableGetItemEntry get_dialog_item;
  ActionDialogEnableWindowEntry enable_window;
  ActionDialogEnableShowEntry show_window;
  ActionDialogEnableRefreshEntry refresh_rectangles_469a5e;
  ActionDialogEnableMessageEntry send_message;
  ActionDialogEnableFixedWindowEntry fixed_window;
};

ActionDialogEnableStateDependencies&
action_dialog_enable_state_dependencies() noexcept;
void reset_action_dialog_enable_state_dependencies() noexcept;

// Native function 0x004698DD. Apply the enabled argument to the fixed 50-control
// table. Disabled state hides fixed window 004B600C and disables controls 403 and
// 404. Enabled state shows that window, refreshes both rectangles, queries
// list-view counts through messages 147/146 and enables the navigation controls
// from the signed count boundaries.
void __fastcall set_action_dialog_enabled_4698dd(
    void* receiver, void* unused_edx, std::int32_t enabled) noexcept;

}  // namespace caocao::native
