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
using WindowPaintStyledBorderEntry = void (__cdecl*)(
    void* device_context, void* window, std::uint32_t primary_color,
    std::uint32_t secondary_color, std::int32_t mode,
    std::int32_t* rectangle) noexcept;
using WindowPaintOwnerDrawBorderEntry = void (__cdecl*)(
    void* device_context, void* window, std::uint32_t primary_color,
    std::uint32_t secondary_color, std::int32_t mode, void* parameters,
    std::int32_t* rectangle) noexcept;

struct WindowPaintForwarderDependencies {
  WindowPaintSystemColorEntry get_system_color;
  WindowPaintBackgroundEntry draw_background;
  WindowPaintBorderEntry draw_border;
  WindowPaintStyledBorderEntry draw_styled_border;
  WindowPaintOwnerDrawBorderEntry draw_owner_draw_border;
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

// Native function 0x0047158B. Read system colors 8 and 15 in native order,
// then forward the managed controls to 0x004715BA and discard its result.
void __cdecl draw_window_styled_border_default_47158b(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept;

// Native function 0x00471981. Read system colors 8 and 15 in native order,
// then forward the owner-drawn button to 0x004719B4 and discard its result.
void __cdecl draw_window_owner_draw_default_471981(
    void* device_context, void* window, std::int32_t mode, void* parameters,
    std::int32_t* rectangle) noexcept;

}  // namespace caocao::native
