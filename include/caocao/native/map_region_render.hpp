#pragma once

#include <cstdint>

namespace caocao::native {

using MapRegionLookupEntry = std::uintptr_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using MapRegionWidthEntry = std::uint8_t(__cdecl*)() noexcept;
using MapRegionPumpEntry = void(__cdecl*)() noexcept;
using MapRegionOccupyEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::int32_t x,
    std::int32_t y) noexcept;
using MapRegionBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t surface_state) noexcept;
using MapRegionMarkerEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint8_t marker) noexcept;
using MapRegionSelectionEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept;
using MapRegionOverlayEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint8_t overlay) noexcept;
using MapRegionUnitEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t unit_index) noexcept;

struct MapRegionRenderDependencies {
  MapRegionLookupEntry lookup_container_47fa40;
  MapRegionWidthEntry map_width;
  MapRegionPumpEntry retain_frame_41e5db;
  MapRegionPumpEntry pump_message_47eac4;
  MapRegionOccupyEntry occupied_453b6d;
  MapRegionBitmapEntry draw_bitmap_451913;
  MapRegionMarkerEntry draw_marker_451dbd;
  MapRegionSelectionEntry selection_451ecd;
  MapRegionOverlayEntry draw_overlay_452744;
  MapRegionUnitEntry draw_unit_43eb1f;
  MapRegionPumpEntry release_frame_41e5f6;
};

MapRegionRenderDependencies& map_region_render_dependencies() noexcept;
void reset_map_region_render_dependencies() noexcept;

// Native function 0x0045218F. Render a byte-sized grid region from the five
// fixed map containers, preserving the native per-cell message pumps, signed
// camera-relative origin, occupied-cell suppression, selection and marker
// overlays, unit lookup and row-stride advancement.
void __fastcall render_map_region_45218f(
    void* object, void* unused_edx, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept;

}  // namespace caocao::native
