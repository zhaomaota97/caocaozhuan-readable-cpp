#pragma once

#include <cstdint>

namespace caocao::native {

using CandidateSelectionEntry = std::uint8_t(__fastcall*)(
    void* map, void* unused_edx, std::uint8_t unit,
    std::uint8_t range_mode, std::uint8_t interaction_mode,
    std::uint8_t action_class) noexcept;
using CandidateValidationEntry = std::uint32_t(__cdecl*)(
    std::uint8_t action_class, std::uint8_t source,
    std::uint8_t candidate, std::int32_t selector) noexcept;
using CandidateFilterEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint8_t mode) noexcept;
using CandidateUnitActionEntry = std::uint32_t(__fastcall*)(
    const void* unit, void* unused_edx) noexcept;
using CandidateScoreEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, const void* unit,
    const void* action_record, std::uint32_t action_class,
    std::int32_t flag) noexcept;
using CandidateEffectScoreEntry = std::uint32_t(__fastcall*)(
    const std::uint8_t* object, void* unused_edx,
    std::uint32_t candidate) noexcept;
using CandidateConditionWeightEntry = std::uint32_t(__fastcall*)(
    const std::uint8_t* object, void* unused_edx) noexcept;
using CandidateSelectionWeightEntry = std::uint32_t(__fastcall*)(
    const std::uint8_t* object, void* unused_edx,
    std::uint32_t candidate) noexcept;
using CandidatePrepareVisualEntry = void(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using CandidatePreparePresentationEntry = void(__fastcall*)(
    void* object, void* unused_edx) noexcept;

struct ActionCandidateValueDependencies {
  CandidateSelectionEntry select_action;
  CandidateValidationEntry validate_action;
  CandidateFilterEntry filter_candidates;
  CandidateUnitActionEntry unit_action;
  CandidateScoreEntry candidate_score;
  CandidateEffectScoreEntry effect_score;
  CandidateConditionWeightEntry condition_weight;
  CandidateSelectionWeightEntry selection_weight;
  CandidatePrepareVisualEntry prepare_visual;
  CandidatePreparePresentationEntry prepare_presentation;
};

ActionCandidateValueDependencies&
action_candidate_value_dependencies() noexcept;
void reset_action_candidate_value_dependencies() noexcept;

// Select one unit action with range mode two, validate it, filter the candidate
// list and publish each candidate's score, availability byte, effect maximum,
// condition maximum and selection weight. Effect and condition queries are
// repeated only when their first result is strictly greater than the current
// stored unsigned dword. After the FF terminator prepare the visual and
// presentation states and enable the action panel dword.
void __fastcall initialize_action_candidate_values(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
