#pragma once

#include <cstdint>

namespace caocao::native {

using WindowPaintTileTripletsDifferEntry = std::int32_t (*)(void* object);
using WindowPaintTileLookupResourceEntry = std::uint32_t (*)(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count);
using WindowPaintTileInitializeSurfaceEntry = std::int32_t (*)(
    void* surface, const void* source, std::uint32_t width,
    std::uint32_t height);
using WindowPaintTileShadePaletteEntry = std::int32_t (*)(
    void* surface, std::uint32_t color, std::int32_t mode);
using WindowPaintTileDestroySurfaceEntry = void (*)(void* surface);
using WindowPaintTileReadPaletteEntry = void (*)(
    std::int32_t first, std::int32_t count, std::uint8_t* output);
using WindowPaintTileCreateCompatibleBitmapEntry = void* (__stdcall*)(
    void* device_context, std::int32_t width, std::int32_t height);
using WindowPaintTileSelectObjectEntry = void* (__stdcall*)(
    void* device_context, void* object);
using WindowPaintTileCreateSolidBrushEntry = void* (__stdcall*)(
    std::uint32_t color);
using WindowPaintTileFillRectEntry = std::int32_t (__stdcall*)(
    void* device_context, const std::int32_t* rectangle, void* brush);
using WindowPaintTileRenderImageListEntry = std::int32_t (*)(
    void* surface, void* device_context, std::int32_t x, std::int32_t y,
    std::uint32_t mask_flag, std::uint32_t draw_flags);
using WindowPaintTileDeleteObjectEntry = std::int32_t (__stdcall*)(
    void* object);

struct WindowPaintTileResourceDependencies {
  WindowPaintTileTripletsDifferEntry triplets_differ;
  WindowPaintTileLookupResourceEntry lookup_resource;
  WindowPaintTileInitializeSurfaceEntry initialize_surface;
  WindowPaintTileShadePaletteEntry shade_palette;
  WindowPaintTileDestroySurfaceEntry destroy_surface;
  WindowPaintTileReadPaletteEntry read_palette;
  WindowPaintTileCreateCompatibleBitmapEntry create_compatible_bitmap;
  WindowPaintTileSelectObjectEntry select_object;
  WindowPaintTileCreateSolidBrushEntry create_solid_brush;
  WindowPaintTileFillRectEntry fill_rect;
  WindowPaintTileRenderImageListEntry render_image_list;
  WindowPaintTileDeleteObjectEntry delete_object;
};

WindowPaintTileResourceDependencies&
window_paint_tile_resource_dependencies() noexcept;
void reset_window_paint_tile_resource_state() noexcept;

// Native function 0x0040A83B. Reuse a matching cached tile surface or rebuild
// its 0x30-by-0x30 eight-bit image, palette cache and compatible bitmap, fill
// the background colour, then render every 0x30-aligned tile and clean up.
std::int32_t __cdecl prepare_tile_resource_40a83b(
    void* resource, void* device_context, std::uint32_t color,
    std::int32_t mode) noexcept;

}  // namespace caocao::native
