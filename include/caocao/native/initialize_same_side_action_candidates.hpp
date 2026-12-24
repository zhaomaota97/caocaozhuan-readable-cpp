#pragma once

#include <caocao/native/initialize_probabilistic_action_candidate_values.hpp>
#include <caocao/native/initialize_randomized_action_candidate_values.hpp>

#include <cstdint>

namespace caocao::native {

using SameSideCandidateClassEntry = std::uint8_t(__cdecl*)(
    const void* unit_record) noexcept;
using SameSideCandidateSideEntry = std::uint8_t(__cdecl*)(
    const void* unit_record) noexcept;
using SameSideCandidateConditionEntry = std::uint32_t(__cdecl*)(
    std::uint32_t action, std::uint32_t selector) noexcept;
using SameSideCandidateFieldEntry = std::uint32_t(__cdecl*)(
    const void* unit_record) noexcept;
using SameSideCandidateScoreCapEntry = void(__fastcall*)(
    std::uint32_t* unit_record, std::uint32_t candidate,
    std::uint32_t limit) noexcept;
using SameSideCandidatePropertiesEntry = void(__cdecl*)(
    std::uint32_t action, std::uint32_t unit) noexcept;

struct SameSideActionCandidateDependencies {
  SameSideCandidateClassEntry configuration_class;
  SameSideCandidateSideEntry unit_side;
  SameSideCandidateConditionEntry condition_matches;
  RandomizedCandidateValueEntry candidate_value;
  ProbabilisticCandidateProbabilityEntry candidate_probability;
  ProbabilisticCandidateEffectEntry effect_score;
  ProbabilisticCandidateConditionEntry condition_weight;
  ProbabilisticCandidateWeightEntry selection_weight;
  SameSideCandidateFieldEntry unit_field_10;
  SameSideCandidateScoreCapEntry apply_score_cap_500;
  SameSideCandidatePropertiesEntry apply_action_properties;
  ProbabilisticCandidatePrepareEntry prepare_visual;
};

SameSideActionCandidateDependencies&
same_side_action_candidate_dependencies() noexcept;
void reset_same_side_action_candidate_dependencies() noexcept;

// Scan unit indices zero through 0x72. Retain a unit when configuration byte
// +0x0C is two, its side predicate equals the record pointed to by object +8,
// and the action-condition predicate accepts the pointer/byte-composed action
// and the caller's selected byte +0x0C. For each retained unit publish its
// negated action value and availability probability, then update effect,
// condition and selection weights. After visual preparation, apply score cap
// 500 to every available candidate using its field +0x10 minus the stored
// score, and apply its action properties. Finally write dword one at +0x4AC.
void __fastcall initialize_same_side_action_candidates(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
