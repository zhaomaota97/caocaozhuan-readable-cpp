#pragma once

#include <cstdint>

namespace caocao::native {

using StartupFrameSelectSurfaceEntry = void(__cdecl*)(
    std::int32_t surface_index) noexcept;
using StartupFrameDrawBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using StartupFrameSetSurfaceModeEntry = void(__cdecl*)(
    std::uint32_t mode) noexcept;
using StartupFrameCaptureBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept;
using StartupFrameConfigureSurfaceEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using StartupFrameDecodeResourceEntry = void(__cdecl*)(
    std::uint32_t index, std::uint8_t* destination) noexcept;

struct StartupFrameRenderDependencies {
  StartupFrameSelectSurfaceEntry select_surface;
  StartupFrameDrawBitmapEntry draw_bitmap_draw_map_viewport_border;
  StartupFrameSetSurfaceModeEntry set_surface_mode;
  StartupFrameCaptureBitmapEntry capture_bitmap;
  StartupFrameConfigureSurfaceEntry configure_primary_surface;
  StartupFrameDecodeResourceEntry decode_resource_startup_frame_render_dependencies;
};

StartupFrameRenderDependencies& startup_frame_render_dependencies() noexcept;
void reset_startup_frame_render_dependencies() noexcept;

std::uint32_t& startup_image_cache_a() noexcept;
std::uint32_t& startup_image_cache_b() noexcept;
std::uint32_t& startup_image_side() noexcept;

// Native function 0x0041E8BA. Select surface zero and blit one fixed 0x40 by
// 0x50 startup bitmap.
void __cdecl draw_fixed_startup_image(
    std::int32_t x, std::int32_t y, const std::uint8_t* bitmap) noexcept;

// Native function 0x0041E8E1. Reduce the selector modulo 0xE4, update the
// alternating A/B resource cache and draw that page through 0x0041E8BA.
void __cdecl draw_cached_startup_image(
    std::int32_t x, std::int32_t y, std::uint32_t selector) noexcept;

// Native function 0x0041E61F. Select surface mode seven and capture an
// arbitrary bitmap rectangle from the current surface.
void __cdecl capture_mode_seven_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept;

// Native function 0x0041E64A. Select surface zero and mode seven, configure
// the primary surface from the supplied color and draw one bitmap rectangle.
void __cdecl draw_configured_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint32_t color,
    const std::uint8_t* bitmap) noexcept;

}  // namespace caocao::native
