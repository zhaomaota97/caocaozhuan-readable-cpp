#pragma once

#include <cstdint>

namespace caocao::native {

using StatusOccupancyMapProbe = std::uint16_t (__cdecl*)(
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t) noexcept;

struct StatusOccupancyDependencies {
  StatusOccupancyMapProbe probe_map_rectangle_4271c7;
};

StatusOccupancyDependencies& status_occupancy_dependencies() noexcept;
void reset_status_occupancy_dependencies() noexcept;

// Native function 0x004295A6. Probe a map rectangle and, when requested,
// reject a 3x3 target area occupied by a marked status record other than the
// two selected record indices.
std::uint16_t __cdecl check_status_occupancy_4295a6(
    std::uint16_t x, std::uint16_t y, std::uint16_t width,
    std::uint16_t height, std::uint32_t check_units) noexcept;

}  // namespace caocao::native
