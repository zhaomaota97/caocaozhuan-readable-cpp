#pragma once

#include <cstdint>

namespace caocao::native {

using MapHelperLookupEntry = std::uintptr_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using MapHelperModeEntry = std::uint8_t(__cdecl*)() noexcept;
using MapHelperBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t surface_state) noexcept;
using MapHelperConfigureEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using MapHelperSurfaceBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;

struct MapMarkerDependencies {
  MapHelperConfigureEntry configure_surface_render_title_list_row;
  MapHelperSurfaceBitmapEntry draw_bitmap_draw_map_viewport_border;
};

struct MapOverlayDependencies {
  MapHelperLookupEntry lookup_container_render_map_region;
  MapHelperModeEntry condition_mode;
  MapHelperBitmapEntry draw_bitmap_render_map_region;
};

MapMarkerDependencies& map_marker_dependencies() noexcept;
void reset_map_marker_dependencies() noexcept;
MapOverlayDependencies& map_overlay_dependencies() noexcept;
void reset_map_overlay_dependencies() noexcept;

// Native function 0x00451DBD. Rebuild the fixed checkerboard buffer whenever
// the marker color changes, then draw it over one 48-by-48 cell.
void __fastcall draw_map_marker(
    void* object, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint8_t marker) noexcept;

// Native function 0x00451ECD. Return whether a cell belongs to the fixed
// cursor shape selected by receiver byte 0x61. Modes one and three combine
// orthogonal arms with a filled center, mode two is a full square, and every
// other mode selects one cell.
std::uint32_t __fastcall select_map_cursor(
    void* object, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept;

// Native function 0x00452744. Dispatch overlay bytes zero through three to the
// native texture-table offsets and draw the selected 48-by-48 bitmap.
void __cdecl draw_map_overlay(
    std::int32_t x, std::int32_t y, std::uint8_t overlay) noexcept;

}  // namespace caocao::native
