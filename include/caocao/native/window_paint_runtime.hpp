#pragma once

#include <cstdint>

namespace caocao::native {

using WindowPaintPaletteEntry = void (__cdecl*)(
    void* palette, void* device_context, std::int32_t foreground) noexcept;
using WindowPaintGetWindowLongEntry = std::uint32_t (__stdcall*)(
    void* window, std::int32_t index) noexcept;
using WindowPaintGetParentEntry = void* (__stdcall*)(void* window) noexcept;
using WindowPaintPointConversionEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t* point) noexcept;
using WindowPaintGetClientRectEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t* rectangle) noexcept;
using WindowPaintResourceInitializerEntry = void (__cdecl*)(
    void* resource, std::int32_t width, std::int32_t height) noexcept;
using WindowPaintExitRegistrationEntry = std::int32_t (__cdecl*)(
    std::uint32_t callback) noexcept;
using WindowPaintTiledBackgroundEntry = std::uint32_t (__cdecl*)(
    void* resource, void* device_context, std::uint32_t color,
    const std::int32_t* rectangle, const std::int32_t* point,
    std::int32_t mode) noexcept;
using WindowPaintGetSystemColorEntry = std::uint32_t (__stdcall*)(
    std::int32_t index) noexcept;
using WindowPaintCreateSolidBrushEntry = void* (__stdcall*)(
    std::uint32_t color) noexcept;
using WindowPaintFillRectangleEntry = std::int32_t (__stdcall*)(
    void* device_context, const std::int32_t* rectangle,
    void* brush) noexcept;
using WindowPaintDeleteObjectEntry = std::int32_t (__stdcall*)(
    void* object) noexcept;
using WindowPaintCreateRectangleRegionEntry = void* (__stdcall*)(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom) noexcept;
using WindowPaintSelectClipRegionEntry = std::int32_t (__stdcall*)(
    void* device_context, void* region) noexcept;

struct WindowPaintRuntimeDependencies {
  WindowPaintPaletteEntry select_palette;
  WindowPaintGetWindowLongEntry get_window_long;
  WindowPaintGetParentEntry get_parent;
  WindowPaintPointConversionEntry client_to_screen;
  WindowPaintPointConversionEntry screen_to_client;
  WindowPaintGetClientRectEntry get_client_rect;
  WindowPaintResourceInitializerEntry initialize_resource;
  WindowPaintExitRegistrationEntry register_exit;
  WindowPaintTiledBackgroundEntry draw_tiled_background;
  WindowPaintGetSystemColorEntry get_system_color;
  WindowPaintCreateSolidBrushEntry create_solid_brush;
  WindowPaintFillRectangleEntry fill_rectangle;
  WindowPaintDeleteObjectEntry delete_object;
  WindowPaintCreateRectangleRegionEntry create_rectangle_region;
  WindowPaintSelectClipRegionEntry select_clip_region;
};

WindowPaintRuntimeDependencies& window_paint_runtime_dependencies() noexcept;
void reset_window_paint_runtime_dependencies() noexcept;

std::uint8_t window_paint_initialization_flags() noexcept;
void set_window_paint_initialization_flags(std::uint8_t flags) noexcept;

void* window_paint_palette_object() noexcept;
void* window_paint_background_resource() noexcept;
void* window_paint_border_resource() noexcept;

// Native function 0x004710C8. Resolve the root window and client origin,
// initialize the two tiled native resources once, then render either the
// system-color tile or the custom-color tile with its solid-fill fallback.
std::uint32_t __cdecl draw_window_background_4710c8(
    void* device_context, void* window, std::uint32_t color,
    const std::int32_t* rectangle, std::int32_t mode,
    std::int32_t* point) noexcept;

// Native function 0x004712B1. Render a full client background and, when that
// succeeds, clear the current DC clip region through a temporary rectangle.
void __cdecl draw_window_border_4712b1(
    void* device_context, void* window, std::uint32_t color,
    std::int32_t mode, std::int32_t* point) noexcept;

}  // namespace caocao::native
