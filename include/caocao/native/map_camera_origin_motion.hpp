#pragma once

#include <cstdint>

namespace caocao::native {

using MapCameraMotionPrepareEntry = void(__fastcall*)(void*, void*) noexcept;
using MapCameraMotionMoveEntry = void(__fastcall*)(
    void*, void*, std::int32_t, std::int32_t, std::uint8_t) noexcept;
using MapCameraMotionRefreshEntry = void(__fastcall*)(
    void*, void*, std::uint8_t, std::uint8_t,
    std::uint8_t, std::uint8_t) noexcept;
using MapCameraMotionWaitEntry = std::uint32_t(__cdecl*)() noexcept;
using MapCameraMotionAnimateEntry = void(__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t) noexcept;

struct MapCameraOriginMotionDependencies {
  MapCameraMotionPrepareEntry prepare_map_camera_origin_motion_dependencies;
  MapCameraMotionMoveEntry move;
  MapCameraMotionRefreshEntry refresh_campaign_transition_tile_dependencies;
  MapCameraMotionWaitEntry wait_map_camera_origin_motion_dependencies;
  MapCameraMotionAnimateEntry animate_map_camera_origin_motion_dependencies;
};

MapCameraOriginMotionDependencies&
map_camera_origin_motion_dependencies() noexcept;
void reset_map_camera_origin_motion_dependencies() noexcept;

// Native function 0x0045461C. Save the previous two-byte visible-region origin,
// invalidate it, derive the native one/two-pixel inset and one/three/five-cell
// refresh extent from object byte +0x61, conditionally refresh that subregion,
// then invoke 0x00476882.
void __fastcall prepare_map_origin_motion(
    void* object, void* unused_edx) noexcept;

// Native function 0x00454CEF. Capture the signed pixel origin as byte cells,
// prepare the previous region, then move toward the requested cells in steps of
// one through four until both byte origins match.
void __fastcall animate_map_origin(
    void* object, void* unused_edx, std::uint32_t target_x,
    std::uint32_t target_y) noexcept;

// Native function 0x0045573C. Divide the signed pixel origin at +0x48/+0x4C
// by 0x30 toward zero, then animate the map to those native byte cells.
void __fastcall recenter_map_origin(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
