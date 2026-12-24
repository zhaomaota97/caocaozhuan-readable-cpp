#pragma once

#include <caocao/native/initialize_probabilistic_action_candidate_values.hpp>

#include <cstdint>

namespace caocao::native {

using ScoredProbabilisticCandidateUnitActionEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ScoredProbabilisticCandidatePriorityEntry = std::uint32_t(__fastcall*)(
    const void* acting_record, void* unused_edx, const void* target_unit,
    const void* target_action_record, std::uint8_t action_class,
    std::int32_t deterministic) noexcept;

struct ScoredProbabilisticActionCandidateDependencies {
  ProbabilisticCandidateSelectionEntry select_action;
  ProbabilisticCandidateValidationEntry validate_action;
  ProbabilisticCandidateFilterEntry filter_candidates;
  ProbabilisticCandidateProbabilityEntry candidate_probability;
  ScoredProbabilisticCandidateUnitActionEntry unit_action;
  ScoredProbabilisticCandidatePriorityEntry candidate_score;
  ProbabilisticCandidateEffectEntry effect_score;
  ProbabilisticCandidateConditionEntry condition_weight;
  ProbabilisticCandidateWeightEntry selection_weight;
  ProbabilisticCandidatePrepareEntry prepare_visual;
  ProbabilisticCandidatePrepareEntry prepare_presentation;
};

ScoredProbabilisticActionCandidateDependencies&
scored_probabilistic_action_candidate_dependencies() noexcept;
void reset_scored_probabilistic_action_candidate_dependencies() noexcept;

// The native function is thiscall with one stack dword and returns with ret 4.
// Run the same range and interaction modes as the probabilistic initializer,
// validate and filter the selected action, then publish action probability for
// each candidate. Resolve the candidate's unit action and 0x48-byte action
// record, score it through action_priority with deterministic jitter disabled,
// store that score at +0x84 plus four times the wrapped byte index, and apply
// the native repeated-query maxima and selection weights. Finally prepare the
// visual and presentation states and enable the action panel.
void __fastcall initialize_scored_probabilistic_action_candidate_values(
    void* object, void* unused_edx, std::int32_t parameter) noexcept;

}  // namespace caocao::native
