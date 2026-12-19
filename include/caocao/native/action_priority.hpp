#pragma once

#include <caocao/native/action_scores.hpp>

#include <cstdint>

namespace caocao::native {

using ActionPriorityPredicateEntry = std::uint8_t(__cdecl*)(
    std::uint8_t action) noexcept;
using ActionPriorityRelationEntry = std::uint8_t(__fastcall*)(
    const void* acting_record, void* unused_edx, const void* target_record,
    std::uint8_t mode, std::uint8_t action) noexcept;
using ActionPriorityUnitValueEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionPriorityRecordByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionPriorityRandomEntry = std::uint32_t(__cdecl*)(
    std::uint32_t limit) noexcept;

struct ActionPriorityDependencies {
  ActionPriorityPredicateEntry is_direct_action;
  ActionPriorityPredicateEntry is_action_16;
  ActionPriorityRelationEntry relation_gate;
  ActionScoreValidationEntry validate_target;
  ActionScoreUnitByteEntry unit_is_friendly;
  ActionScoreUnitStatEntry unit_stat_2;
  ActionPriorityUnitValueEntry unit_condition;
  ActionPriorityRecordByteEntry target_action_type;
  ActionScoreActionClassEntry action_class;
  ActionScoreActionStateEntry action_state;
  ActionScoreRecordMarkerEntry record_has_marker;
  ActionScoreRecordValueEntry record_marker_value;
  ActionPriorityRandomEntry random_below;
  ActionPriorityUnitValueEntry unit_field_10;
  ActionPriorityUnitValueEntry unit_field_14;
};

ActionPriorityDependencies& action_priority_dependencies() noexcept;
void reset_action_priority_dependencies() noexcept;

// Native function 0x0043BFAA. Compute the complete stochastic action priority
// from action eligibility, relation gating, unit stat comparison, action
// multipliers, record markers, random jitter and the target action-point cap.
std::uint32_t __fastcall action_priority_43bfaa(
    const void* acting_record, void* unused_edx, const void* target_record,
    const void* target_action_record, std::uint8_t action,
    std::int32_t deterministic) noexcept;

}  // namespace caocao::native
