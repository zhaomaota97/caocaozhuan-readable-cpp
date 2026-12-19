#pragma once

#include <cstdint>

namespace caocao::native {

using ActionAggregateFieldEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionAggregateActionEntry = std::uint8_t(__cdecl*)(
    std::uint8_t action) noexcept;
using ActionAggregateListEntry = const std::uint8_t* (__cdecl*)() noexcept;
using ActionAggregateBuildEntry = std::uint8_t* (__fastcall*)(
    const void* object, void* unused_edx, std::uint16_t position,
    std::uint32_t mode, std::uint8_t flag, std::uint8_t* output,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept;
using ActionAggregateTileEntry = std::uint8_t(__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using ActionAggregateSelectionEntry = std::uint32_t(__fastcall*)(
    const std::uint32_t* source_record, void* unused_edx,
    std::uint8_t candidate, std::uint8_t action,
    std::uint32_t coordinates, std::uint32_t tile_code) noexcept;
using ActionAggregateExpandEntry = std::uint8_t(__fastcall*)(
    void* object, void* unused_edx, const std::uint8_t* coordinates,
    std::uint32_t first, std::uint8_t second, std::uint32_t third) noexcept;
using ActionAggregateStoreEntry = void(__cdecl*)(std::uint8_t value) noexcept;

struct ActionCandidateAggregateDependencies {
  ActionAggregateFieldEntry field_0c;
  ActionAggregateFieldEntry branch;
  ActionAggregateActionEntry candidate_group;
  ActionAggregateActionEntry initial_branch;
  ActionAggregateListEntry primary_actions;
  ActionAggregateListEntry secondary_candidates;
  ActionAggregateBuildEntry build_candidates;
  ActionAggregateTileEntry tile_code;
  ActionAggregateSelectionEntry select_candidate;
  ActionAggregateExpandEntry expand_ranges;
  ActionAggregateStoreEntry store_candidate;
  ActionAggregateStoreEntry store_action;
};

ActionCandidateAggregateDependencies&
action_candidate_aggregate_dependencies() noexcept;
void reset_action_candidate_aggregate_dependencies() noexcept;

std::uint8_t __fastcall action_candidate_aggregate_4391dc(
    void* context, void* unused_edx, const std::uint8_t* coordinates) noexcept;

}  // namespace caocao::native
