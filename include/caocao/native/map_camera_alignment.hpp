#pragma once

#include <cstdint>

namespace caocao::native {

using MapCameraOriginEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept;
using MapCameraRecordCoordinatesEntry = std::uint8_t*(__fastcall*)(
    void* record, void* unused_edx) noexcept;
using MapCameraAlignmentSubtractEntry = std::uint8_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;

struct MapCameraAlignmentDependencies {
  MapCameraOriginEntry set_origin_454cef;
  MapCameraRecordCoordinatesEntry record_coordinates_403360;
  MapCameraAlignmentSubtractEntry subtract_47fad0;
};

MapCameraAlignmentDependencies&
map_camera_alignment_dependencies() noexcept;
void reset_map_camera_alignment_dependencies() noexcept;

// Native function 0x00454F10. Convert the signed pixel origin to byte cells,
// expand or contract the current cell origin until the selected unit's packed
// coordinate lies inside the viewport, then either set that cell origin or
// center the unit through 0x0045503F. The mode is tested as a full dword.
void __fastcall align_camera_to_unit_454f10(
    void* object, void* unused_edx, std::uint32_t unit_index,
    std::uint32_t mode) noexcept;

// Native function 0x0045503F. Center the requested packed coordinate using the
// low byte of the signed pixel extent divided by 0x30, then clamp the resulting
// byte origin with the native fixed map width and height.
void __fastcall set_map_origin_45503f(
    void* object, void* unused_edx, std::uint8_t x,
    std::uint8_t y) noexcept;

// Native function 0x00455123. Convert the signed viewport pixel extents to
// byte cell counts, center the requested pixel position with zero saturation,
// clamp the resulting origin against the fixed map dimensions, then walk each
// axis until the selected record's signed packed coordinate is inside the
// viewport before setting the origin through 0x00454CEF.
void __fastcall follow_map_unit_455123(
    void* object, void* unused_edx, std::uint8_t pixel_x,
    std::uint8_t pixel_y, std::uint32_t unit_index) noexcept;

}  // namespace caocao::native
