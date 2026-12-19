#pragma once

#include <cstdint>

namespace caocao::native {

using AreaActionCodeEntry = std::uint8_t (__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using AreaBlockBufferEntry = std::uint8_t* (__cdecl*)() noexcept;
using AreaWidthEntry = std::uint8_t (__cdecl*)() noexcept;
using AreaUnitEntry = const void* (__cdecl*)(std::uint8_t unit) noexcept;
using AreaUnitStatEntry = std::uint32_t (__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using AreaOccupantEntry = std::uint8_t (__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using AreaUnitCoordinatesEntry = std::uintptr_t (__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using AreaEqualEntry = std::uint32_t (__cdecl*)(
    const std::uint8_t* left, const std::uint8_t* right) noexcept;
using AreaClassEntry = std::uint8_t (__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using AreaNeighborEntry = const std::uint8_t* (__cdecl*)(
    const std::uint8_t* coordinates, std::uint32_t direction) noexcept;

struct ActionAreaFillDependencies;
using AreaRecursiveEntry = void (__cdecl*)(
    const std::uint8_t* coordinates, std::int32_t amount,
    std::uint8_t unit) noexcept;

struct ActionAreaFillDependencies {
  AreaActionCodeEntry action_code;
  AreaBlockBufferEntry block_buffer;
  AreaWidthEntry map_width;
  AreaUnitEntry unit_record;
  AreaUnitStatEntry unit_stat;
  AreaOccupantEntry tile_occupant;
  AreaUnitCoordinatesEntry unit_coordinates;
  AreaEqualEntry coordinates_equal;
  AreaClassEntry action_class;
  AreaNeighborEntry neighbor_coordinates;
  AreaRecursiveEntry recurse;
};

ActionAreaFillDependencies& action_area_fill_dependencies() noexcept;
void reset_action_area_fill_dependencies() noexcept;

// Native function 0x00438178. Recursively add a byte weight to empty block-map
// cells, stopping at existing weights, unsuitable units, classes 0x0F/0x10 and
// the native amount thresholds.
void __cdecl action_fill_block_area_438178(
    const std::uint8_t* coordinates, std::int32_t amount,
    std::uint8_t unit) noexcept;

}  // namespace caocao::native
