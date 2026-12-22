#pragma once

#include <cstdint>

namespace caocao::native {

using StatusOccupancyMapProbe = std::uint16_t (__cdecl*)(
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t) noexcept;
using StatusOccupancyWordRead = std::uint16_t (__fastcall*)(
    void*, void*) noexcept;
using StatusOccupancyDirectionClassify = std::uint16_t (__cdecl*)(
    std::uint16_t, std::uint16_t, std::uint16_t,
    std::uint16_t) noexcept;
using StatusOccupancyContainerQuery = std::uint32_t (__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept;
using StatusOccupancyMapWordRead = std::uint16_t (__cdecl*)(
    std::uint32_t) noexcept;
using StatusOccupancyFootprintValidate = std::uint16_t (__cdecl*)(
    std::uint16_t*, std::uint16_t*, std::uint32_t,
    std::uint32_t, std::uint32_t) noexcept;
using StatusOccupancyFootprintPlace = std::uint32_t (__cdecl*)(
    std::uint16_t*, std::uint16_t*, std::uint32_t,
    std::uint32_t, std::uint32_t) noexcept;
using StatusOccupancyObjectWordStore = void (__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using StatusOccupancyBitAllocate = std::uint16_t (__cdecl*)() noexcept;
using StatusOccupancyDirectionSelect = std::uint16_t (__cdecl*)(
    std::uint16_t, std::uint16_t, std::uint16_t,
    std::uint16_t) noexcept;

struct StatusOccupancyDependencies {
  StatusOccupancyMapProbe probe_map_rectangle;
  StatusOccupancyWordRead read_word_status_occupancy_dependencies;
  StatusOccupancyDirectionClassify classify_direction;
  StatusOccupancyContainerQuery query_container;
  StatusOccupancyMapWordRead read_map_word;
  StatusOccupancyFootprintValidate validate_footprint;
  StatusOccupancyFootprintPlace place_footprint;
  StatusOccupancyWordRead read_x;
  StatusOccupancyWordRead read_y;
  StatusOccupancyWordRead read_width_status_occupancy_dependencies;
  StatusOccupancyWordRead read_height_status_occupancy_dependencies;
  StatusOccupancyObjectWordStore store_slot;
  StatusOccupancyObjectWordStore store_offset;
  StatusOccupancyBitAllocate allocate_bit;
  StatusOccupancyDirectionSelect select_direction;
};

StatusOccupancyDependencies& status_occupancy_dependencies() noexcept;
void reset_status_occupancy_dependencies() noexcept;

// Native function 0x004295A6. Probe a map rectangle and, when requested,
// reject a 3x3 target area occupied by a marked status record other than the
// two selected record indices.
std::uint16_t __cdecl check_status_occupancy(
    std::uint16_t x, std::uint16_t y, std::uint16_t width,
    std::uint16_t height, std::uint32_t check_units) noexcept;

// Native function 0x00429AF7. Compare two record coordinates; equal
// coordinates read object +0x2E, while unequal coordinates invoke the native
// direction classifier and intentionally discard its return value.
void __cdecl classify_status_pair_direction(
    void* first, void* second) noexcept;

// Native function 0x0042836E. Consider the four directions relative to the
// wheel word at 0x00498058 and return the direction whose validated
// destination has the smallest map cost. Ties keep the first.
std::uint16_t __cdecl select_status_direction(
    std::uint16_t x, std::uint16_t y, std::uint16_t width,
    std::uint16_t height) noexcept;

// Native function 0x0042869C. Allocate a status action bit, reserve the
// matching 0x400-byte path stream, walk the cheapest directions until no
// footprint validates, and terminate or truncate the native direction bytes.
std::uint32_t __cdecl build_status_path(
    void* object, std::uint16_t terminal, std::uint32_t keep) noexcept;

}  // namespace caocao::native
