#pragma once

#include <cstdint>

namespace caocao::native {

using ActionCandidateSelectionUnitActionEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionCandidateSelectionCoordinatesEntry = std::uintptr_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionCandidateSelectionTileEntry = std::uint8_t(__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using ActionCandidateSelectionByteEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionCandidateSelectionValueEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionCandidateSelectionPredicateEntry = std::uint8_t(__cdecl*)(
    std::uint8_t action) noexcept;
using ActionCandidateSelectionEligibilityEntry = std::uint32_t(__cdecl*)(
    std::uint8_t unit, std::uint8_t target, std::uint8_t action) noexcept;
using ActionCandidateSelectionSeedEntry = std::uint8_t*(__fastcall*)(
    const void* object, void* unused_edx, std::uint8_t unit,
    std::uint8_t branch, std::uint8_t flag, std::uint8_t* output,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept;
using ActionCandidateSelectionPriorityEntry = std::uint32_t(__fastcall*)(
    const void* source_record, void* unused_edx, const void* target_record,
    const void* target_action_record, std::uint8_t action,
    std::int32_t deterministic) noexcept;
using ActionCandidateSelectionSearchEntry = std::uint32_t(__cdecl*)(
    std::uint32_t first_action_index,
    std::uint32_t second_action_index,
    std::int32_t direct_match) noexcept;
using ActionCandidateSelectionBonusEntry = std::int32_t(__cdecl*)(
    const std::uint8_t* candidates, std::int32_t base_score,
    std::uint8_t mode, std::uint8_t source_unit_index,
    std::uint8_t action) noexcept;
using ActionCandidateSelectionAffordabilityEntry = std::uint8_t(__fastcall*)(
    const std::uint32_t* unit_record, void* unused_edx) noexcept;
using ActionCandidateSelectionClassFromStateEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionCandidateSelectionScoreEntry = std::uint32_t(__fastcall*)(
    const void* source_record, void* unused_edx,
    std::int32_t swapped, const void* target_record,
    std::uint8_t action) noexcept;
using ActionCandidateSelectionMarkerEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint8_t marker) noexcept;
using ActionCandidateSelectionRandomEntry = std::uint32_t(__cdecl*)(
    std::uint32_t limit) noexcept;

struct ActionCandidateSelectionDependencies {
  ActionCandidateSelectionUnitActionEntry unit_action_index;
  ActionCandidateSelectionCoordinatesEntry unit_coordinates;
  ActionCandidateSelectionTileEntry tile_at_coordinates;
  ActionCandidateSelectionByteEntry action_field_0c;
  ActionCandidateSelectionByteEntry action_field_0d;
  ActionCandidateSelectionPredicateEntry initial_branch;
  ActionCandidateSelectionValueEntry unit_capacity;
  ActionCandidateSelectionValueEntry action_limit_500;
  ActionCandidateSelectionSeedEntry seed_candidates;
  ActionCandidateSelectionEligibilityEntry can_execute;
  ActionCandidateSelectionPriorityEntry action_priority;
  ActionCandidateSelectionValueEntry unit_value_14;
  ActionCandidateSelectionValueEntry action_limit_250;
  ActionCandidateSelectionSearchEntry action_search;
  ActionCandidateSelectionBonusEntry candidate_bonus;
  ActionCandidateSelectionValueEntry action_class;
  ActionCandidateSelectionAffordabilityEntry is_affordable;
  ActionCandidateSelectionClassFromStateEntry class_from_state;
  ActionCandidateSelectionScoreEntry action_score;
  ActionCandidateSelectionValueEntry range_branch;
  ActionCandidateSelectionMarkerEntry record_has_marker;
  ActionCandidateSelectionByteEntry action_field_0e;
  ActionCandidateSelectionByteEntry unit_field_1e;
  ActionCandidateSelectionRandomEntry random_below;
};

ActionCandidateSelectionDependencies&
action_candidate_selection_dependencies() noexcept;
void reset_action_candidate_selection_dependencies() noexcept;

// Native function 0x004395AE. Select an action score from the acting unit,
// candidate unit and action-state tables. The final two native stack arguments
// are ignored by the original routine but remain in the signature because the
// callee cleans all four external arguments.
std::uint32_t __fastcall action_candidate_selection_4395ae(
    const std::uint32_t* source_record, void* unused_edx,
    std::uint8_t target_unit_index, std::uint8_t action,
    std::uint32_t ignored_coordinate, std::uint32_t ignored_tile) noexcept;

}  // namespace caocao::native
