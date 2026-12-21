#pragma once

#include <cstdint>

namespace caocao::native {

using MapRegionCenterOriginEntry = void(__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t) noexcept;
using MapRegionCenterCameraEntry = std::uint32_t(__fastcall*)(
    const void*, void*) noexcept;
using MapRegionCenterInitializeEntry = void(__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using MapRegionCenterRenderEntry = void(__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept;
using MapRegionCenterDeadlineEntry = void(__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using MapRegionCenterNoArgEntry = void(__cdecl*)() noexcept;
using MapRegionCenterClearEntry = void(__fastcall*)(void*, void*) noexcept;

struct MapRegionCenterDependencies {
  MapRegionCenterOriginEntry set_fixed_origin;
  MapRegionCenterCameraEntry read_camera_x;
  MapRegionCenterCameraEntry read_camera_y;
  MapRegionCenterInitializeEntry initialize_checkerboard;
  MapRegionCenterRenderEntry render_region;
  MapRegionCenterDeadlineEntry set_deadline;
  MapRegionCenterNoArgEntry wait;
  MapRegionCenterClearEntry clear_checkerboard;
};

MapRegionCenterDependencies& map_region_center_dependencies() noexcept;
void reset_map_region_center_dependencies() noexcept;

// Native function 0x0045A0CE. Center the fixed map region, clamp all four byte
// coordinates to the map dimensions, reject inverted regions, convert the
// centered origin to row/column coordinates with signed division by 0x30, then
// perform three checkerboard/region refresh pairs with two ten-tick waits each.
void __cdecl center_fixed_map_region_45a0ce(
    std::uint32_t force) noexcept;

}  // namespace caocao::native
