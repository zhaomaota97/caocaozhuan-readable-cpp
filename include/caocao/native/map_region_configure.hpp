#pragma once

#include <cstdint>

namespace caocao::native {

using MapRegionConfigureFrameEntry = void(__cdecl*)() noexcept;
using MapRegionConfigureSurfaceEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using MapRegionConfigureLookupEntry = std::uint32_t(__cdecl*)(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using MapRegionConfigureCaptureEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept;
using MapRegionConfigureTintEntry = void(__cdecl*)(
    std::uint8_t* pixels, std::int32_t width, std::int32_t height,
    std::uint8_t shade) noexcept;
using MapRegionConfigureBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using MapRegionConfigureLineEntry = void(__cdecl*)(
    std::int32_t x1, std::int32_t y1, std::int32_t x2,
    std::int32_t y2, std::uint32_t pattern_bits) noexcept;

struct MapRegionConfigureDependencies {
  MapRegionConfigureFrameEntry retain_frame;
  MapRegionConfigureSurfaceEntry configure_surface_render_title_list_row;
  MapRegionConfigureLookupEntry lookup_container_render_map_region;
  MapRegionConfigureCaptureEntry capture_bitmap;
  MapRegionConfigureTintEntry tint_image;
  MapRegionConfigureBitmapEntry draw_bitmap_draw_map_viewport_border;
  MapRegionConfigureLineEntry draw_line;
  MapRegionConfigureFrameEntry release_frame;
};

MapRegionConfigureDependencies&
map_region_configure_dependencies() noexcept;
void reset_map_region_configure_dependencies() noexcept;

// Native function 0x00453C17. Store the four byte-sized map-region fields,
// capture and tint the corresponding 48-pixel cell rectangle from the fixed
// texture container, redraw it, then add the three inner and outer border
// passes in their native color order.
void __fastcall configure_map_region(
    void* camera, void* unused_edx, std::uint32_t x,
    std::uint32_t y, std::uint32_t width,
    std::uint32_t height) noexcept;

}  // namespace caocao::native
