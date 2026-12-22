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

SettingsWindowPositionDependencies&
settings_window_position_dependencies() noexcept;
void reset_settings_window_position_dependencies() noexcept;

// Native function 0x0045B9BB. Position the dialog from receiver fields +8/+0C
// with the native horizontal half-screen rule and the vertical 0x30 inset,
// convert the result from the parent client area to screen coordinates, and
// move without resizing or changing Z-order.
void __fastcall position_settings_window(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
