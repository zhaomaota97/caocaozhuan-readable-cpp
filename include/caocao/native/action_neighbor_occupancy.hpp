#pragma once

#include <cstdint>

namespace caocao::native {

using NeighborClassPositionEntry = std::uint8_t*(__fastcall*)(
    const void* class_record, void* unused_edx) noexcept;
using NeighborCoordinatesEntry = std::uint8_t*(__cdecl*)(
    const std::uint8_t* coordinates, std::uint32_t direction) noexcept;
using NeighborPairCopyEntry = std::uint8_t*(__cdecl*)(
    std::uint8_t* destination, const std::uint8_t* source) noexcept;
using NeighborOccupantEntry = std::uint32_t(__cdecl*)(
    const std::uint8_t* coordinates) noexcept;

struct ActionNeighborOccupancyDependencies {
  NeighborClassPositionEntry class_position;
  NeighborCoordinatesEntry neighbor_coordinates;
  NeighborPairCopyEntry copy_pair;
  NeighborOccupantEntry occupant;
};

ActionNeighborOccupancyDependencies&
action_neighbor_occupancy_dependencies() noexcept;
void reset_action_neighbor_occupancy_dependencies() noexcept;

// Native function 0x004402FC. Starting from the two-byte position at class
// record +6, scan directions 0 through 3. A target byte of 0xFF returns zero
// without scanning; otherwise return one for the first valid neighbor whose
// occupant equals the target low byte.
std::uint32_t __cdecl target_in_neighbor_occupancy_4402fc(
    std::uint32_t unit_index, std::uint32_t target_occupant) noexcept;

}  // namespace caocao::native
