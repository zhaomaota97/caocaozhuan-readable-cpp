#pragma once

#include <caocao/native/initialize_probabilistic_action_candidate_values.hpp>

#include <cstdint>

namespace caocao::native {

using NegativeCandidateValueEntry = std::uint32_t(__fastcall*)(
    void* unit_record, void* unused_edx, std::uint8_t action_class,
    std::uint32_t source, std::int32_t final_adjustment) noexcept;

struct NegativeActionCandidateDependencies {
  ProbabilisticCandidateSelectionEntry select_action;
  ProbabilisticCandidateValidationEntry validate_action;
  ProbabilisticCandidateFilterEntry filter_candidates;
  NegativeCandidateValueEntry candidate_value;
  ProbabilisticCandidateEffectEntry effect_score;
  ProbabilisticCandidateConditionEntry condition_weight;
  ProbabilisticCandidateWeightEntry selection_weight;
  ProbabilisticCandidatePrepareEntry prepare_visual;
  ProbabilisticCandidatePrepareEntry prepare_presentation;
};

NegativeActionCandidateDependencies&
negative_action_candidate_dependencies() noexcept;
void reset_negative_action_candidate_dependencies() noexcept;

// Select mode three, validate and filter with mode one. For each candidate,
// calculate the native action value from the candidate unit, action class,
// source and zero final adjustment, publish its 32-bit negation at +0x84 plus
// index times four, and mark every candidate available with byte +0x254.
// Apply the repeated-query maxima and selection weights, prepare visual and
// presentation states, then write dword one at +0x4AC which also clears bytes
// +0x4AD through +0x4AF.
void __fastcall initialize_negative_action_candidate_values(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
