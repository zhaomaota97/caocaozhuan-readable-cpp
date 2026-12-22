#pragma once

#include <cstdint>

namespace caocao::native {

struct SettingsWindowPoint {
  std::int32_t x;
  std::int32_t y;
};

struct SettingsWindowRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

using SettingsViewportWidthEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using SettingsViewportHeightEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using SettingsWindowRectEntry = std::int32_t (__stdcall*)(
    void* window, SettingsWindowRectangle* rectangle) noexcept;
using SettingsWindowParentEntry = void* (__stdcall*)(void* window) noexcept;
using SettingsWindowClientToScreenEntry = std::int32_t (__stdcall*)(
    void* window, SettingsWindowPoint* point) noexcept;
using SettingsWindowPlacementEntry = std::int32_t (__stdcall*)(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept;

struct SettingsWindowPositionDependencies {
  SettingsViewportWidthEntry read_viewport_width;
  SettingsViewportHeightEntry read_viewport_height;
  SettingsWindowRectEntry get_window_rectangle;
  SettingsWindowParentEntry get_parent;
  SettingsWindowClientToScreenEntry client_to_screen;
  SettingsWindowPlacementEntry set_window_position;
};

using SettingsModeControlEntry = void* (__stdcall*)(
    void* dialog, std::int32_t identifier) noexcept;
using SettingsModeEnableEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t enabled) noexcept;

struct SettingsModeSelectionDependencies {
  SettingsModeControlEntry get_dialog_item;
  SettingsModeEnableEntry enable_window;
};

SettingsWindowPositionDependencies&
settings_window_position_dependencies() noexcept;
void reset_settings_window_position_dependencies() noexcept;
SettingsModeSelectionDependencies&
settings_mode_selection_dependencies() noexcept;
void reset_settings_mode_selection_dependencies() noexcept;

// Native function 0x0045B9BB. Position the dialog from receiver fields +8/+0C
// with the native horizontal half-screen rule and the vertical 0x30 inset,
// convert the result from the parent client area to screen coordinates, and
// move without resizing or changing Z-order.
void __fastcall position_settings_window(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0045BADB. Bind the supplied dialog handle to the embedded
// object at receiver +0x24, reposition it, force the fourth mode choice enabled,
// then apply receiver +0x34/+0x38/+0x3C/+0x40 to controls 0x507/0x508/0x509/50B.
void __fastcall bind_settings_window_controls(
    void* receiver, void* unused_edx, void* dialog) noexcept;

// Native function 0x0045B930. For low-byte X 0xFF use (0x30,0x30); otherwise
// derive the embedded origin from camera fields +0x3C/+0x40 minus viewport
// fields +4/+8 and the wrapped tile coordinates multiplied by 0x30.
void __fastcall position_embedded_settings_dialog(
    void* receiver, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept;

// Native function 0x0045BBA0. Clear all four mode-enable flags, clear the
// embedded dialog handle and byte +4, set byte +4 to 0xFF, then derive the
// embedded origin from the received low coordinate bytes.
void __fastcall reset_settings_mode_controls(
    void* receiver, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept;

}  // namespace caocao::native
