#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRangeGridAllocation =
    std::uint16_t*(__cdecl*)(std::uint32_t, std::uint32_t,
                             std::uint32_t) noexcept;
using ActionRangeGridFill =
    void(__cdecl*)(std::uint16_t*, std::uint32_t, std::uint16_t) noexcept;
using ActionRangeGridDimension = std::uint32_t(__cdecl*)(std::uint32_t) noexcept;
using ActionRangeNeighborStep = std::uint32_t(__cdecl*)(
    std::uint16_t*, std::uint16_t*, std::uint16_t, std::uint16_t,
    std::uint32_t) noexcept;
using ActionRangeOccupancyProbe = std::uint32_t(__cdecl*)(
    std::uint16_t, std::uint16_t, std::uint16_t, std::uint16_t,
    std::uint32_t) noexcept;

struct ActionRangeCostMapDependencies {
  ActionRangeGridAllocation allocate_grid;
  ActionRangeGridFill fill_grid;
  ActionRangeGridDimension grid_dimension;
  ActionRangeNeighborStep neighbor_step;
  ActionRangeOccupancyProbe probe_occupancy;
  volatile std::uint16_t* start_x;
  volatile std::uint16_t* start_y;
};

ActionRangeCostMapDependencies&
action_range_cost_map_dependencies() noexcept;
void reset_action_range_cost_map_dependencies() noexcept;

// Build the fixed 20,000-word action-range cost grid and its 10,000-word circular
// priority queue. The function seeds the start cell at zero, expands four
// direction callbacks per queued cell, stores FEFE cells with occupancy cost or
// increments them on a 0xFFFF rejection, and inserts newly reachable cells by
// ascending cost. A direct-target bit returns one before expansion; exhausting
// the queue returns zero. Both start coordinates are published as words.
std::uint32_t __cdecl build_action_range_cost_map(
    std::uint32_t target_x, std::uint32_t target_y, std::uint16_t range_x,
    std::uint16_t range_y, std::uint16_t start_x, std::uint16_t start_y,
    std::uint32_t direct_target, std::uint32_t occupancy_context) noexcept;

}  // namespace caocao::native
