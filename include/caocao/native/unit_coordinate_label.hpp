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
  UnitCoordinateRecordEntry record_coordinates;
  UnitCoordinateStringLengthEntry string_length;
  UnitCoordinateCameraEntry camera_x_animate_action_unit_frames;
  UnitCoordinateCameraEntry camera_y_animate_action_unit_frames;
  UnitCoordinateCameraEntry extent_x;
  UnitCoordinateCameraEntry extent_y;
  UnitCoordinateFullwidthEntry format_fullwidth;
  UnitCoordinateCursorEntry set_surface_state;
  UnitCoordinateCursorEntry set_color;
  UnitCoordinateCursorEntry set_tail_color;
  UnitCoordinateCursorEntry set_shadow_enabled;
  UnitCoordinateCursorEntry set_shadow_index;
  UnitCoordinateMoveEntry move_to;
  UnitCoordinateFrameEntry retain_frame;
  UnitCoordinateDrawEntry draw_formatted;
  UnitCoordinateFrameEntry release_frame;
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
void __cdecl draw_unit_coordinate_label(
    std::uint32_t unit_index, std::uint32_t value, std::uint8_t color,
    std::uint8_t shadow_index) noexcept;

}  // namespace caocao::native
