#pragma once

#include <cstdint>

namespace caocao::native {

using ProbabilisticCandidateSelectionEntry = std::uint8_t(__fastcall*)(
    void* map, void* unused_edx, std::uint8_t unit,
    std::uint8_t range_mode, std::uint8_t interaction_mode,
    std::uint8_t action_class) noexcept;
using ProbabilisticCandidateValidationEntry = std::uint32_t(__cdecl*)(
    std::uint8_t action_class, std::uint8_t source,
    std::uint8_t candidate, std::int32_t selector) noexcept;
using ProbabilisticCandidateFilterEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint8_t mode) noexcept;
using ProbabilisticCandidateProbabilityEntry = std::uint32_t(__fastcall*)(
    const void* acting_record, void* unused_edx, const void* enemy_record,
    std::uint8_t mode, std::uint8_t action) noexcept;
using ProbabilisticCandidateEffectEntry = std::uint32_t(__fastcall*)(
    const std::uint8_t* object, void* unused_edx,
    std::uint32_t candidate) noexcept;
using ProbabilisticCandidateConditionEntry = std::uint32_t(__fastcall*)(
    const std::uint8_t* object, void* unused_edx) noexcept;
using ProbabilisticCandidateWeightEntry = std::uint32_t(__fastcall*)(
    const std::uint8_t* object, void* unused_edx,
    std::uint32_t candidate) noexcept;
using ProbabilisticCandidatePrepareEntry = void(__fastcall*)(
    void* object, void* unused_edx) noexcept;

struct ProbabilisticActionCandidateDependencies {
  ProbabilisticCandidateSelectionEntry select_action;
  ProbabilisticCandidateValidationEntry validate_action;
  ProbabilisticCandidateFilterEntry filter_candidates;
  ProbabilisticCandidateProbabilityEntry candidate_probability;
  ProbabilisticCandidateEffectEntry effect_score;
  ProbabilisticCandidateConditionEntry condition_weight;
  ProbabilisticCandidateWeightEntry selection_weight;
  ProbabilisticCandidatePrepareEntry prepare_visual;
  ProbabilisticCandidatePrepareEntry prepare_presentation;
};

ProbabilisticActionCandidateDependencies&
probabilistic_action_candidate_dependencies() noexcept;
void reset_probabilistic_action_candidate_dependencies() noexcept;

// The native function is thiscall with one stack dword and returns with ret 4.
// The unused EDX parameter models the register pair while parameter remains a
// stack argument in the readable call.
//
// Select an action with the object's range byte +0x2C9 and interaction mode two
// plus one when the full parameter dword is nonzero, then filter with that same
// zero/nonzero value. Validate the action but do not score candidates. For each
// byte candidate until FF, query
// action_probability with mode two and publish +0x254 on success or zero on
// failure. Update effect and condition maxima with the native repeated-query
// rule, publish each selection weight, then prepare visual and presentation
// states and enable the action panel.
void __fastcall initialize_probabilistic_action_candidate_values(
    void* object, void* unused_edx, std::int32_t parameter) noexcept;

}  // namespace caocao::native
