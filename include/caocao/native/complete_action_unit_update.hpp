#pragma once

#include <caocao/native/action_range_scoring.hpp>
#include <caocao/native/field_action_start.hpp>

#include <cstdint>

namespace caocao::native {

using CompleteActionPointerEntry = void* (__fastcall*)(void*, void*) noexcept;
using CompleteActionRecordByteEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using CompleteActionMaskEntry = std::uint32_t (__fastcall*)(
    const void* object, void* unused_edx, std::uint32_t mask) noexcept;
using CompleteActionScoreEntry = std::uint8_t (__fastcall*)(
    const std::uint32_t* unit) noexcept;
using CompleteActionIdentityEntry = void (__cdecl*)(
    std::uint32_t identity) noexcept;
using CompleteActionStoreByteEntry = void (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value) noexcept;
using CompleteActionRecordIndexEntry = const std::uint8_t* (__cdecl*)(
    std::uint32_t index) noexcept;
using CompleteActionRecordEntry = const std::uint8_t* (__cdecl*)() noexcept;
using CompleteActionFriendlyEntry = std::uint32_t (__fastcall*)(
    const void* unit, void* unused_edx) noexcept;
using CompleteActionCoordinateEntry = const std::uint8_t* (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using CompleteActionPairCopyEntry = std::uint8_t* (__cdecl*)(
    std::uint8_t* destination, const std::uint8_t* source) noexcept;
using CompleteActionWordCopyEntry = std::uint16_t* (__cdecl*)(
    const void* record, std::uint16_t* output) noexcept;
using CompleteActionRebuildEntry = void (__fastcall*)(
    void* unit, void* unused_edx, std::uint32_t ignored_stack_word) noexcept;
using CompleteActionFillEntry = void (__cdecl*)(
    const std::uint8_t* coordinate, std::int32_t amount,
    std::uint8_t unit_index) noexcept;
using CompleteActionRangeEntry = std::uint8_t (__fastcall*)(
    void* unit, void* unused_edx, const std::uint8_t* coordinate,
    std::uint32_t budget, std::uint32_t flags, std::uint8_t reference_x,
    std::uint8_t reference_y, std::int32_t adjacency_mode) noexcept;
using CompleteActionPathEntry = std::uint8_t* (__fastcall*)(
    const void* unit, void* unused_edx, const std::uint8_t* target,
    const std::uint8_t* start, std::uint8_t budget,
    std::uint8_t finalize_mode) noexcept;
using CompleteActionRouteEntry = void (__fastcall*)(
    void* unit, void* unused_edx, std::uint8_t budget) noexcept;
using CompleteActionMethodEntry = void (__fastcall*)(void*, void*) noexcept;
using CompleteActionNeighborEntry = std::uint32_t (__fastcall*)(void*, void*) noexcept;
using CompleteActionPanelEntry = void (__fastcall*)(
    void* unit, void* unused_edx, std::uint8_t mode,
    std::uint8_t unit_index, std::uint8_t selected_index) noexcept;
using CompleteActionFieldEntry = void (__fastcall*)(
    FieldActionState* state, void* unused_edx, std::uint8_t action) noexcept;
using CompleteActionBitsEntry = void (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t bits) noexcept;
using CompleteActionGlobalEntry = void (__cdecl*)() noexcept;

struct CompleteActionUnitDependencies {
  CompleteActionPointerEntry pointer_self;
  CompleteActionMaskEntry mask_is_set;
  CompleteActionScoreEntry adjusted_score;
  CompleteActionIdentityEntry store_identity;
  CompleteActionRecordIndexEntry unit_record;
  CompleteActionRecordEntry alternate_record;
  CompleteActionRecordByteEntry configuration;
  CompleteActionRecordByteEntry read_status;
  CompleteActionStoreByteEntry store_status;
  CompleteActionMaskEntry test_status_mask;
  CompleteActionFriendlyEntry is_friendly;
  CompleteActionCoordinateEntry coordinates;
  CompleteActionPairCopyEntry copy_pair;
  CompleteActionWordCopyEntry copy_word;
  CompleteActionRebuildEntry rebuild_scope;
  CompleteActionFillEntry fill_area;
  CompleteActionRangeEntry propagate_range;
  CompleteActionPathEntry search_path;
  CompleteActionRouteEntry restore_route;
  CompleteActionMethodEntry commit_move;
  CompleteActionNeighborEntry neighbor_decision;
  CompleteActionMethodEntry select_neighbor_action;
  CompleteActionPanelEntry update_panel;
  CompleteActionFieldEntry start_field;
  CompleteActionBitsEntry set_bits;
  CompleteActionGlobalEntry clear_route_marker;
  CompleteActionGlobalEntry mark_special_action;
  ActionRangeSelectionState& (*selection_state)() noexcept;
};

CompleteActionUnitDependencies& complete_action_unit_dependencies() noexcept;
void reset_complete_action_unit_dependencies() noexcept;

// Complete the selected action for one configured unit. The routine rebuilds
// the action scope, routes each native status class through its exact range,
// path and coordinate sequence, commits movement and adjacency, then launches
// either the neighbour action or the chosen field action.
void __fastcall complete_action_unit_update(void* unit, void* unused_edx) noexcept;

}  // namespace caocao::native
