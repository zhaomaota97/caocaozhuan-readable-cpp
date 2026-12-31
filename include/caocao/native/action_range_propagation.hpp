#pragma once

#include <caocao/native/action_range_scoring.hpp>

#include <cstdint>

namespace caocao::native {

using RangePropagationBufferEntry = std::uint8_t*(__cdecl*)() noexcept;
using RangePropagationDimensionEntry = std::uint8_t(__cdecl*)() noexcept;
using RangePropagationGroupEntry = bool(__cdecl*)(const void* record) noexcept;
using RangePropagationMaskEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx, std::uint32_t mask) noexcept;
using RangePropagationEqualEntry = std::uint32_t(__cdecl*)(
    const std::uint8_t* left, const std::uint8_t* right) noexcept;
using RangePropagationFillEntry = void(__cdecl*)(
    std::uint8_t* output, std::uint32_t count, std::uint32_t value) noexcept;
using RangePropagationRecordEntry = void*(__cdecl*)(
    std::uint32_t index) noexcept;
using RangePropagationByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using RangePropagationIndexedEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t index) noexcept;
using RangePropagationWordEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using RangePropagationListEntry = std::uint8_t*(__cdecl*)() noexcept;
using RangePropagationTileEntry = std::uint8_t(__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using RangePropagationCostEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx, std::uint32_t action) noexcept;
using RangePropagationNeighborEntry = const std::uint8_t*(__cdecl*)(
    const std::uint8_t* coordinates, std::uint32_t direction) noexcept;
using RangePropagationClassEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using RangePropagationOpponentEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx,
    const std::uint8_t* coordinates) noexcept;
using RangePropagationBonusEntry = void(__fastcall*)(
    void* object, void* unused_edx,
    const std::uint8_t* coordinates) noexcept;

struct ActionRangePropagationDependencies {
  RangePropagationBufferEntry range_buffer;
  RangePropagationBufferEntry range_origin_marker;
  RangePropagationBufferEntry occupant_buffer;
  RangePropagationBufferEntry action_map_buffer;
  RangePropagationDimensionEntry map_width;
  RangePropagationDimensionEntry map_height;
  RangePropagationGroupEntry group;
  RangePropagationMaskEntry mask;
  RangePropagationEqualEntry equal;
  RangePropagationFillEntry fill;
  RangePropagationRecordEntry unit_record;
  RangePropagationRecordEntry action_record;
  RangePropagationRecordEntry action_state;
  RangePropagationByteEntry record_byte_2b;
  RangePropagationIndexedEntry state_indexed_byte;
  RangePropagationByteEntry record_byte_2c;
  RangePropagationByteEntry initial_status;
  RangePropagationWordEntry movement_limit;
  RangePropagationListEntry primary_actions;
  RangePropagationTileEntry tile_code;
  RangePropagationCostEntry movement_cost;
  RangePropagationNeighborEntry neighbor;
  RangePropagationClassEntry configuration_class;
  RangePropagationOpponentEntry adjacent_opponent;
  RangePropagationBonusEntry tile_bonus;
  ActionRangeSelectionState* state;
};

ActionRangePropagationDependencies&
action_range_propagation_dependencies() noexcept;
void reset_action_range_propagation_dependencies() noexcept;

// Perform the iterative, byte-distance range expansion used by movement and
// action selection. All coordinates, costs and distances retain the native
// unsigned-byte comparisons; the returned best occupant preserves 0xFF as the
// no-result sentinel.
std::uint8_t __fastcall propagate_action_range(
    void* object, void* unused_edx, const std::uint8_t* start,
    std::uint32_t budget, std::uint32_t flags, std::uint8_t reference_x,
    std::uint8_t reference_y, std::int32_t adjacency_mode) noexcept;

}  // namespace caocao::native
