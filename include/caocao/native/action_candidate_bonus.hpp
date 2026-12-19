#pragma once

#include <cstdint>

namespace caocao::native {

using ActionCandidateEligibilityEntry = std::uint32_t(__cdecl*)(
    std::uint8_t unit, std::uint8_t target, std::uint8_t action) noexcept;
using ActionCandidateUnitActionEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionCandidateCombatScoreEntry = std::uint32_t(__fastcall*)(
    const void* source_record, void* unused_edx, const void* action_record,
    std::int32_t probability_enabled, std::int32_t reduce_score) noexcept;
using ActionCandidateUnitCapacityEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionCandidateActionLimitEntry = std::uint32_t(__fastcall*)(
    const void* action_record, void* unused_edx) noexcept;
using ActionCandidateUnitByteEntry = std::uint8_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;

struct ActionCandidateBonusDependencies {
  ActionCandidateEligibilityEntry is_eligible;
  ActionCandidateUnitActionEntry unit_action_index;
  ActionCandidateCombatScoreEntry combat_score;
  ActionCandidateUnitCapacityEntry unit_capacity;
  ActionCandidateActionLimitEntry action_limit;
  ActionCandidateUnitByteEntry source_target_index;
  ActionCandidateUnitByteEntry candidate_field_18;
  ActionCandidateUnitByteEntry candidate_field_19;
  ActionCandidateUnitByteEntry candidate_field_1e;
};

ActionCandidateBonusDependencies&
action_candidate_bonus_dependencies() noexcept;
void reset_action_candidate_bonus_dependencies() noexcept;

// Native function 0x00438D96. Walk a 0xFF-terminated candidate list and add
// the mode-specific native preference bonus, then apply the sentinel-list
// adjustment and signed floor at zero.
std::int32_t __cdecl action_candidate_bonus_438d96(
    const std::uint8_t* candidates, std::int32_t base_score,
    std::uint8_t mode, std::uint8_t source_unit_index,
    std::uint8_t action) noexcept;

}  // namespace caocao::native
