#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogModeVisibleEntry = std::int32_t(__stdcall*)(
    void* window) noexcept;
using ActionDialogModeSoundEntry = void(__cdecl*)() noexcept;
using ActionDialogModeFieldEntry = std::uint32_t(__fastcall*)(
    const void* subobject, void* unused_edx) noexcept;
using ActionDialogModeShowEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t command) noexcept;

struct ActionDialogModeDependencies {
  ActionDialogModeVisibleEntry is_window_visible;
  ActionDialogModeSoundEntry sound_action_dialog_mode_dependencies;
  ActionDialogModeFieldEntry field_window_at;
  ActionDialogModeShowEntry show_window;
};

ActionDialogModeDependencies& action_dialog_mode_dependencies() noexcept;
void reset_action_dialog_mode_dependencies() noexcept;

// Native function 0x0046B9DC. For mode zero hide the +0x6B0 window and show the
// +0x1C window; for mode one reverse that order. A changed mode on a visible
// owner first plays fixed sound zero, and every call stores the wrapped mode.
void __fastcall toggle_action_dialog_mode(
    void* receiver, void* unused_edx, std::uint32_t mode) noexcept;

}  // namespace caocao::native
