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

}  // namespace caocao::native
