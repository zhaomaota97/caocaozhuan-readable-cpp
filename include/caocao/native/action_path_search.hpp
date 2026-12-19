#pragma once

#include <cstdint>

namespace caocao::native {

using PathMaskEntry = std::uint32_t (__fastcall*)(
    const void* object, void* unused_edx, std::uint32_t mask) noexcept;
using PathGroupEntry = bool (__cdecl*)(const void* record) noexcept;
using PathBufferEntry = std::uint8_t* (__cdecl*)() noexcept;
using PathOccupantEntry = std::uint8_t (__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using PathCopyEntry = std::uint8_t* (__cdecl*)(
    std::uint8_t* destination, const std::uint8_t* source) noexcept;
using PathEqualEntry = std::uint32_t (__cdecl*)(
    const std::uint8_t* left, const std::uint8_t* right) noexcept;
using PathNeighborEntry = const std::uint8_t* (__cdecl*)(
    const std::uint8_t* coordinates, std::uint32_t direction) noexcept;
using PathOpponentEntry = std::uint32_t (__fastcall*)(
    const void* object, void* unused_edx,
    const std::uint8_t* coordinates) noexcept;
using PathTileValueEntry = std::uint8_t (__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using PathActionCodeEntry = std::uint8_t (__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using PathActionCostEntry = std::uint8_t (__fastcall*)(
    const void* object, void* unused_edx, std::uint8_t action) noexcept;
using PathFinalizeEntry = void (__cdecl*)(
    const std::uint8_t* coordinates, std::uint32_t amount,
    std::uint8_t unit) noexcept;

struct ActionPathSearchDependencies {
  PathMaskEntry mask_is_set;
  PathGroupEntry group_is_first;
  PathBufferEntry path_buffer;
  PathOccupantEntry tile_occupant;
  PathCopyEntry copy_pair;
  PathEqualEntry coordinates_equal;
  PathNeighborEntry neighbor_coordinates;
  PathOpponentEntry has_adjacent_opponent;
  PathTileValueEntry tile_value;
  PathActionCodeEntry action_code;
  PathActionCostEntry action_cost;
  PathFinalizeEntry finalize_area;
};

ActionPathSearchDependencies& action_path_search_dependencies() noexcept;
void reset_action_path_search_dependencies() noexcept;

// Native function 0x00437E2E. Greedily build a cardinal path from the second
// coordinate toward the first coordinate, spending the caller-supplied byte
// budget. The returned bytes are native direction codes, reversed after the
// search so that callers can execute the path from the starting tile.
std::uint8_t* __fastcall action_search_path_437e2e(
    const void* object, void* unused_edx,
    const std::uint8_t* target, const std::uint8_t* start,
    std::uint8_t budget, std::uint8_t finalize_mode) noexcept;

}  // namespace caocao::native
