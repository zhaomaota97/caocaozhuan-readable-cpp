#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogVisibilityVisibleEntry = std::int32_t(__stdcall*)(
    void* window) noexcept;
using ActionDialogVisibilitySoundEntry = void(__cdecl*)() noexcept;
using ActionDialogVisibilitySetEnabledEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::int32_t enabled) noexcept;
using ActionDialogVisibilityFieldEntry = std::uint32_t(__fastcall*)(
    const void* subobject, void* unused_edx) noexcept;
using ActionDialogVisibilityShowEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t command) noexcept;

struct ActionDialogVisibilityDependencies {
  ActionDialogVisibilityVisibleEntry is_window_visible;
  ActionDialogVisibilitySoundEntry sound_4746ad;
  ActionDialogVisibilitySetEnabledEntry set_enabled_4698dd;
  ActionDialogVisibilityFieldEntry field_472c90;
  ActionDialogVisibilityShowEntry show_window;
};

ActionDialogVisibilityDependencies&
action_dialog_visibility_dependencies() noexcept;
void reset_action_dialog_visibility_dependencies() noexcept;

// Native function 0x0046AF6E. A changed mode on a visible owner first plays
// fixed sound zero. Mode zero enables the action panel, hides the +0xE0 child
// and shows the +0x0C child; mode one disables it and reverses that order.
// Other modes only update the wrapped mode byte.
void __fastcall set_action_dialog_visibility_mode_46af6e(
    void* receiver, void* unused_edx, std::uint32_t mode) noexcept;

}  // namespace caocao::native
