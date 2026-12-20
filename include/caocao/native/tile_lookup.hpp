#pragma once

#include <cstdint>

namespace caocao::native {

using TileDimensionEntry = std::uint8_t(__cdecl*)() noexcept;
using TileMapBaseEntry = std::uintptr_t(__cdecl*)() noexcept;

struct TileLookupDependencies {
  TileDimensionEntry width;
  TileDimensionEntry height;
  TileMapBaseEntry map_base;
  TileMapBaseEntry occupant_map_base;
};

TileLookupDependencies& tile_lookup_dependencies() noexcept;
void reset_tile_lookup_dependencies() noexcept;

std::uint8_t __cdecl action_code_at_tile_435991(
    const std::uint8_t* coordinates) noexcept;

std::uint8_t __cdecl action_occupant_at_tile_435884(
    const std::uint8_t* coordinates) noexcept;

// Native function 0x0044FA7E. Convert a packed byte-pair tile coordinate to
// its 48-pixel origin relative to the fixed camera object. The native return
// uses EAX for X and EDX for Y, represented here as one little-endian pair.
std::uint64_t __cdecl tile_origin_pixels_44fa7e(
    std::uint16_t coordinates) noexcept;

// Native function 0x0044FA1F. Subtract the fixed camera's tile quotient from
// both packed coordinates, write the wrapped byte pair through the supplied
// output pointer and return that pointer.
std::uint16_t* __cdecl camera_relative_tile_44fa1f(
    std::uint16_t* output, std::uint32_t packed_coordinates) noexcept;

}  // namespace caocao::native
