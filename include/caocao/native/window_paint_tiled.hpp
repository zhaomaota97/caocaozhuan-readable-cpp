#pragma once

#include <cstdint>

namespace caocao::native {

using WindowPaintPrepareTileResourceEntry = std::int32_t (__cdecl*)(
    void* resource, void* device_context, std::uint32_t color,
    std::int32_t mode) noexcept;
using WindowPaintCreateCompatibleDCEntry = void* (__stdcall*)(
    void* device_context) noexcept;
using WindowPaintSelectObjectEntry = void* (__stdcall*)(
    void* device_context, void* object) noexcept;
using WindowPaintBitBltEntry = std::int32_t (__stdcall*)(
    void* destination, std::int32_t destination_x,
    std::int32_t destination_y, std::int32_t width, std::int32_t height,
    void* source, std::int32_t source_x, std::int32_t source_y,
    std::uint32_t raster_operation) noexcept;

struct WindowPaintTiledDependencies {
  WindowPaintPrepareTileResourceEntry prepare_resource;
  WindowPaintCreateCompatibleDCEntry create_compatible_dc;
  WindowPaintSelectObjectEntry select_object;
  WindowPaintBitBltEntry bit_blt;
};

WindowPaintTiledDependencies& window_paint_tiled_dependencies() noexcept;
void reset_window_paint_tiled_state() noexcept;
void set_window_paint_compatible_dc(void* device_context) noexcept;
void* window_paint_compatible_dc() noexcept;
void set_window_paint_selector_state(std::uint32_t value) noexcept;
std::uint32_t window_paint_selector_state() noexcept;

// Native function 0x0040AD27. Reuse or create the fixed compatible DC, prepare
// the selected 0x30-aligned tile resource, then tile the requested rectangle
// with alpha-free SRCCOPY blits while preserving negative modulo semantics.
std::uint32_t __cdecl draw_tiled_background_40ad27(
    void* resource, void* device_context, std::uint32_t color,
    const std::int32_t* rectangle, const std::int32_t* point,
    std::int32_t mode) noexcept;

}  // namespace caocao::native
