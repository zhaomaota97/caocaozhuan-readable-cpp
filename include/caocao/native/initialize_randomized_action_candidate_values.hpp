#pragma once

#include <caocao/native/initialize_probabilistic_action_candidate_values.hpp>

#include <cstdint>

namespace caocao::native {

using RandomizedCandidateRandomEntry = std::uint32_t(__cdecl*)(
    std::uint32_t limit) noexcept;
using RandomizedCandidateUnitActionEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using RandomizedCandidateScoreEntry = std::uint32_t(__fastcall*)(
    const void* acting_record, void* unused_edx, const void* target_unit,
    const void* target_action_record, std::uint8_t action_class,
    std::int32_t deterministic) noexcept;
using RandomizedCandidateValueEntry = std::uint32_t(__fastcall*)(
    void* unit_record, void* unused_edx, std::uint8_t action_class,
    std::uint32_t source, std::int32_t final_adjustment) noexcept;

struct RandomizedActionCandidateDependencies {
  ProbabilisticCandidateSelectionEntry select_action;
  ProbabilisticCandidateValidationEntry validate_action;
  ProbabilisticCandidateFilterEntry filter_candidates;
  RandomizedCandidateRandomEntry random_below;
  RandomizedCandidateUnitActionEntry unit_action;
  RandomizedCandidateScoreEntry candidate_score;
  RandomizedCandidateValueEntry candidate_value;
  ProbabilisticCandidateEffectEntry effect_score;
  ProbabilisticCandidateConditionEntry condition_weight;
  ProbabilisticCandidateWeightEntry selection_weight;
  ProbabilisticCandidatePrepareEntry prepare_visual;
  ProbabilisticCandidatePrepareEntry prepare_presentation;
};

RandomizedActionCandidateDependencies&
randomized_action_candidate_dependencies() noexcept;
void reset_randomized_action_candidate_dependencies() noexcept;

// Select mode two, validate the selected action and filter candidates with
// mode zero. For each candidate choose a random value from zero through seven:
// branches zero and four score through action priority, with branch four using
// fixed class 0x21; branch seven stores the negated native action value using
// source byte +0x01 with a zero high dword; the other branches publish one of
// five fixed display classes. Every branch writes a byte at +0x255 plus the
// wrapped candidate index. Apply the native repeated effect and condition
// maxima and selection weights, prepare visual and presentation state, then
// write dword one at +0x4AC.
void __fastcall initialize_randomized_action_candidate_values(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
