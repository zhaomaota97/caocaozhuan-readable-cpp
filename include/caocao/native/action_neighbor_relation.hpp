#pragma once

#include <cstdint>

namespace caocao::native {

using RelationActionIndexEntry = std::uint32_t (__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using RelationActionRecordEntry = const void* (__cdecl*)(
    std::uint32_t action_index) noexcept;
using RelationMarkerEntry = std::uint32_t (__fastcall*)(
    void* record, void* unused_edx, std::int32_t marker) noexcept;
using RelationNeighborEntry = std::uint8_t* (__cdecl*)(
    const std::uint8_t* position, std::uint32_t direction) noexcept;
using RelationPairCopyEntry = std::uint8_t* (__cdecl*)(
    std::uint8_t* destination, const std::uint8_t* source) noexcept;
using RelationOccupantEntry = std::uint8_t (__cdecl*)(
    const std::uint8_t* position) noexcept;
using RelationGroupEntry = bool (__cdecl*)(const void* record) noexcept;

struct ActionNeighborRelationDependencies {
  RelationActionIndexEntry action_index;
  RelationActionRecordEntry action_record;
  RelationMarkerEntry has_marker;
  RelationNeighborEntry neighbor_coordinates;
  RelationPairCopyEntry copy_pair;
  RelationOccupantEntry tile_occupant;
  RelationGroupEntry is_first_group;
};

ActionNeighborRelationDependencies&
action_neighbor_relation_dependencies() noexcept;
void reset_action_neighbor_relation_dependencies() noexcept;

// Native function 0x00437D59. Return one when a cardinal neighbor contains an
// occupant from the opposite group, unless the selected action record already
// carries marker 0x21.
std::uint32_t __fastcall action_has_adjacent_opponent_437d59(
    const void* object, void* unused_edx,
    const std::uint8_t* position) noexcept;

}  // namespace caocao::native
