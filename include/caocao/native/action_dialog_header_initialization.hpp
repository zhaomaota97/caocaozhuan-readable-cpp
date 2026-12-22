#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogHeaderCenterEntry = void(__cdecl*)(void* window, void* anchor) noexcept;
using ActionDialogHeaderAttachEntry =
    void(__fastcall*)(void* holder, void* unused_edx, void* window) noexcept;
using ActionDialogHeaderGetItemEntry =
    void*(__stdcall*)(void* dialog, std::int32_t identifier) noexcept;
using ActionDialogHeaderLayoutEntry = void(__cdecl*)(
    void* window, const void* texts, const void* const* child_windows) noexcept;
using ActionDialogHeaderSendEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;

struct ActionDialogHeaderDependencies {
  ActionDialogHeaderCenterEntry center_window;
  ActionDialogHeaderAttachEntry attach_tracker;
  ActionDialogHeaderGetItemEntry get_dialog_item;
  ActionDialogHeaderLayoutEntry layout_columns;
  ActionDialogHeaderSendEntry send_message;
};

ActionDialogHeaderDependencies& action_dialog_header_dependencies() noexcept;
void reset_action_dialog_header_dependencies() noexcept;

// Center the dialog over its anchor, install the
// tracker on child 0x405, resolve handles 0x5B1 and 0x3EB, lay out the fixed
// two-column header through table 0x486CA0, and request message 0x130C.
void __fastcall initialize_action_dialog_header(void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
