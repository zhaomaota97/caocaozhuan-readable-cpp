#pragma once

#include <cstdint>

namespace caocao::native {

using UnitTargetAvailabilityEntry = std::uint32_t (__fastcall*)(
    const void*, void*, const std::uint8_t*) noexcept;

struct UnitCoordinatePlacementDependencies {
  UnitTargetAvailabilityEntry target_availability;
};

UnitCoordinatePlacementDependencies&
unit_coordinate_placement_dependencies() noexcept;
void reset_unit_coordinate_placement_dependencies() noexcept;

// Native function 0x0044268C. Query target availability with the packed byte
// coordinate. Write X to receiver +9, Y to +10 and 0xFF to +8 when the target is
// available or the coordinate lies inside the map bounds. Availability runs on
// every call, including out-of-bounds coordinates.
void __fastcall place_unit_coordinate_if_available(
    void* receiver, void*, std::uint8_t x, std::uint8_t y) noexcept;

}  // namespace caocao::native
