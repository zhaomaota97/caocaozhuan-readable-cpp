#pragma once

#include <cstdint>

namespace caocao::native {

struct TextLayoutCursor;

using UnitCoordinateRecordEntry = std::uint8_t* (__fastcall*)(
    void* record, void* unused_edx) noexcept;
using UnitCoordinateStringLengthEntry = std::uint32_t (__cdecl*)(
    const char* text) noexcept;
using UnitCoordinateCameraEntry = std::uint32_t (__fastcall*)(
    const void* camera, void* unused_edx) noexcept;
using UnitCoordinateFullwidthEntry = void (__cdecl*)(
    char* output, std::uint32_t value) noexcept;
using UnitCoordinateCursorEntry = void (__cdecl*)(
    TextLayoutCursor* cursor, std::uint32_t value) noexcept;
using UnitCoordinateMoveEntry = void (__cdecl*)(
    TextLayoutCursor* cursor, std::uint32_t x, std::uint32_t y) noexcept;
using UnitCoordinateFrameEntry = void (__cdecl*)() noexcept;
using UnitCoordinateDrawEntry = void (__cdecl*)(
    const void* ignored, const char* format, std::uint32_t value) noexcept;

struct UnitCoordinateLabelDependencies {
  UnitCoordinateRecordEntry record_coordinates_403360;
  UnitCoordinateStringLengthEntry string_length_47fc5a;
  UnitCoordinateCameraEntry camera_x_451a93;
  UnitCoordinateCameraEntry camera_y_451aa4;
  UnitCoordinateCameraEntry extent_x_455e44;
  UnitCoordinateCameraEntry extent_y_455e6b;
  UnitCoordinateFullwidthEntry format_fullwidth_42f114;
  UnitCoordinateCursorEntry set_surface_state_40ed36;
  UnitCoordinateCursorEntry set_color_40ec84;
  UnitCoordinateCursorEntry set_tail_color_40ecbc;
  UnitCoordinateCursorEntry set_shadow_enabled_40ed0a;
  UnitCoordinateCursorEntry set_shadow_index_40ecf4;
  UnitCoordinateMoveEntry move_to_40ebd7;
  UnitCoordinateFrameEntry retain_frame_41e5db;
  UnitCoordinateDrawEntry draw_formatted_40faa0;
  UnitCoordinateFrameEntry release_frame_41e5f6;
};

UnitCoordinateLabelDependencies&
unit_coordinate_label_dependencies() noexcept;
void reset_unit_coordinate_label_dependencies() noexcept;

// Native function 0x0044FAF1. Read the low byte of the unit index, obtain the
// packed coordinate pair from record byte +6, and draw its unsigned value in
// the native full-width digit encoding when the pixel coordinate is inside the
// map viewport. The viewport comparison happens before the native +0x38 text
// offset. A zero value still performs the otherwise unused string-length call
// and then returns without touching camera or text state.
void __cdecl draw_unit_coordinate_label_44faf1(
    std::uint32_t unit_index, std::uint32_t value, std::uint8_t color,
    std::uint8_t shadow_index) noexcept;

}  // namespace caocao::native
