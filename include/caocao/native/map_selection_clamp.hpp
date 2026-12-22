#pragma once

#include <cstdint>

namespace caocao::native {

using MapSelectionCameraEntry = std::uint32_t(__fastcall*)(
    const void* camera, void* unused_edx) noexcept;
using MapSelectionRecordEntry = std::uint8_t*(__fastcall*)(
    void* record, void* unused_edx) noexcept;

struct MapSelectionClampDependencies {
  MapSelectionCameraEntry camera_x_animate_action_unit_frames;
  MapSelectionCameraEntry camera_y_animate_action_unit_frames;
  MapSelectionCameraEntry extent_x;
  MapSelectionCameraEntry extent_y;
  MapSelectionRecordEntry record_coordinates;
};

MapSelectionClampDependencies& map_selection_clamp_dependencies() noexcept;
void reset_map_selection_clamp_dependencies() noexcept;

// Native function 0x0044FC4B. Clamp a packed map coordinate to the visible
// camera rectangle. For selected record 0xFF, only the initial edge adjustment
// is applied. Other selectors use the record's +6 coordinate pair and walk the
// normalized rectangle until the selected record is outside it or a vertical
// camera boundary is reached.
std::uint16_t* __cdecl clamp_map_selection(
    std::uint16_t* output, std::uint32_t packed_coordinate,
    std::uint32_t width, std::uint8_t height,
    std::uint8_t selected_record) noexcept;

}  // namespace caocao::native
