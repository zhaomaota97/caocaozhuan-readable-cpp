#pragma once

#include <cstdint>

namespace caocao::native {

using WindowPaintSystemColorEntry = std::uint32_t (__stdcall*)(
    std::int32_t index) noexcept;
using WindowPaintBackgroundEntry = std::uint32_t (__cdecl*)(
    void* device_context, void* window, std::uint32_t color,
    const std::int32_t* rectangle, std::int32_t mode,
    std::int32_t* point) noexcept;
using WindowPaintBorderEntry = void (__cdecl*)(
    void* device_context, void* window, std::uint32_t color,
    std::int32_t mode, std::int32_t* rectangle) noexcept;

struct WindowPaintForwarderDependencies {
  WindowPaintSystemColorEntry get_system_color;
  WindowPaintBackgroundEntry draw_background;
  WindowPaintBorderEntry draw_border;
};

WindowPaintForwarderDependencies&
window_paint_forwarder_dependencies() noexcept;
void reset_window_paint_forwarder_dependencies() noexcept;

// Native function 0x0047109E. Supply system color 0x0F to the native
// background renderer and discard its return value.
void __cdecl draw_window_background_default_47109e(
    void* device_context, void* window, const std::int32_t* rectangle,
    std::int32_t mode, std::int32_t* point) noexcept;

// Native function 0x0047128B. Supply system color 0x0F to the native border
// renderer and discard its return value.
void __cdecl draw_window_border_default_47128b(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept;

}  // namespace caocao::native
