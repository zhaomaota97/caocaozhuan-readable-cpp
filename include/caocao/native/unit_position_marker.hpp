#pragma once

#include <cstdint>

namespace caocao::native {

using UnitPositionMarkerWriteEntry = void(__cdecl*)(
    const std::uint8_t* coordinate, std::uint8_t unit_index) noexcept;
using UnitPositionMarkerRefreshEntry = void(__fastcall*)(
    void* record, void* unused_edx) noexcept;

struct UnitPositionMarkerDependencies {
  UnitPositionMarkerWriteEntry write_occupancy;
  UnitPositionMarkerRefreshEntry refresh_action_map;
};

UnitPositionMarkerDependencies&
unit_position_marker_dependencies() noexcept;
void reset_unit_position_marker_dependencies() noexcept;

// Rebuild the occupancy byte for the marker coordinates at record +6 using the
// unit index at record +4, then refresh the affected action-map cell.
void __fastcall refresh_unit_position_marker(
    void* record, void* unused_edx) noexcept;

// Remove the unit from the occupancy layer at the same marker coordinates
// without refreshing the action map.
void __fastcall clear_unit_position_marker(
    void* record, void* unused_edx) noexcept;

}  // namespace caocao::native
