#pragma once

#include <cstdint>

namespace caocao::native {

using ActionTileDimensionEntry = std::uint8_t (*)() noexcept;
using ActionTileWriteEntry = std::uintptr_t (*)(
    std::uint32_t linear_index, std::uint8_t value) noexcept;
using ActionTileOccupantEntry = std::uint8_t (__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using ActionTileGroupEntry = bool (__cdecl*)(const void* unit_record) noexcept;
using ActionTileUnitValueEntry = std::uint32_t (__cdecl*)(
    const void* unit_record) noexcept;
using ActionTileAppendCandidateEntry = std::uintptr_t (__cdecl*)(
    std::uint8_t candidate) noexcept;
using ActionTileNeighborEntry = const std::uint8_t* (__cdecl*)(
    const std::uint8_t* position, std::uint32_t direction) noexcept;
using ActionTileDirectionEntry = void (__cdecl*)(
    const std::uint8_t* position, std::uint8_t flags,
    std::uint8_t blocked, std::uint8_t marker) noexcept;
using ActionTilePairCopyEntry = std::uint8_t* (__cdecl*)(
    std::uint8_t* destination, const std::uint8_t* source) noexcept;
using ActionTileRangeEntry = std::uint8_t (__cdecl*)(
    std::uint8_t x, std::uint8_t y, std::uint8_t marker,
    std::uint32_t flags, std::uint8_t blocked) noexcept;
using ActionTileEntireMapEntry = void (__cdecl*)(
    std::uint8_t marker, std::uint32_t flags,
    std::uint32_t blocked) noexcept;
using ActionTileCandidateResetEntry = void (__cdecl*)(bool reset) noexcept;
using ActionTileCandidateListEntry = const std::uint8_t* (__cdecl*)() noexcept;
using ActionTileSelectedCandidateEntry = std::uint8_t (__cdecl*)() noexcept;

struct ActionTileWalkDependencies {
  ActionTileDimensionEntry map_width;
  ActionTileDimensionEntry map_height;
  ActionTileWriteEntry write_range_cell;
  ActionTileWriteEntry write_visibility_cell;
  ActionTileWriteEntry write_blocked_cell;
  ActionTileOccupantEntry tile_occupant;
  ActionTileGroupEntry unit_is_first_group;
  ActionTileUnitValueEntry unit_value;
  ActionTileAppendCandidateEntry append_candidate;
  ActionTileNeighborEntry neighbor_coordinates;
  ActionTilePairCopyEntry copy_pair;
  ActionTileRangeEntry write_range_tile;
  ActionTileDirectionEntry write_direct_neighbors;
  ActionTileDirectionEntry write_diagonal_neighbors;
  ActionTileEntireMapEntry write_entire_map;
  ActionTileCandidateResetEntry reset_candidates;
  ActionTileCandidateListEntry secondary_candidates;
  ActionTileSelectedCandidateEntry selected_candidate;
};

ActionTileWalkDependencies& action_tile_walk_dependencies() noexcept;
void reset_action_tile_walk_dependencies() noexcept;

// Native function 0x00437A04. Mark one in-bounds tile and conditionally append
// its occupant as a candidate. The C++ return value models the native low AL.
std::uint8_t __cdecl action_write_range_tile_437a04(
    std::uint8_t x, std::uint8_t y, std::uint8_t marker,
    std::uint32_t flags, std::uint8_t blocked) noexcept;

// Native function 0x00437BFA. Walk the four cardinal directions through the
// native neighbor scratch record.
void __cdecl action_write_direct_neighbors_437bfa(
    const std::uint8_t* position, std::uint8_t flags,
    std::uint8_t blocked, std::uint8_t marker) noexcept;

// Native function 0x00437C7A. Walk the four diagonal directions through the
// native direction-offset table.
void __cdecl action_write_diagonal_neighbors_437c7a(
    const std::uint8_t* position, std::uint8_t flags,
    std::uint8_t blocked, std::uint8_t marker) noexcept;

// Native function 0x00437CE9. Sweep the complete map in native y-major and
// x-minor order, forwarding only the low byte of each argument.
void __cdecl action_write_entire_map_437ce9(
    std::uint8_t marker, std::uint32_t flags,
    std::uint32_t blocked) noexcept;

// Native function 0x00436586. Expand one of the sixteen native range shapes,
// initialize or append to the secondary candidate list, and return the first
// candidate matching the selected candidate byte.
std::uint8_t __fastcall action_expand_range_shape_436586(
    const void* object, void* unused_edx, const std::uint8_t* position,
    std::uint32_t mode, std::uint8_t flags, std::uint8_t blocked) noexcept;

}  // namespace caocao::native
