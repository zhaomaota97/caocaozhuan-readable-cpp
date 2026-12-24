#pragma once

#include <cstdint>

namespace caocao::native {

using OpposingActionRecordByteEntry = std::uint8_t(__fastcall*)(const void*, void*);
using OpposingActionConditionEntry = std::uint32_t(__cdecl*)(std::uint8_t,
                                                              std::uint8_t);
using OpposingActionRecordIndexEntry = std::uint32_t(__fastcall*)(const void*,
                                                                   void*);
using OpposingActionPriorityEntry = std::uint32_t(__fastcall*)(
    const void*, void*, const void*, const void*, std::uint8_t, std::int32_t);
using OpposingActionEffectEntry = std::uint32_t(__fastcall*)(void*, void*,
                                                              std::uint8_t);
using OpposingActionScoreEntry = std::uint32_t(__fastcall*)(void*, void*);
using OpposingActionWeightEntry = std::uint32_t(__fastcall*)(void*, void*,
                                                              std::uint8_t);
using OpposingActionMethodEntry = void(__fastcall*)(void*, void*);

struct OpposingActionCandidateDependencies {
  OpposingActionRecordByteEntry configuration_class;
  OpposingActionRecordByteEntry unit_side;
  OpposingActionConditionEntry condition_matches;
  OpposingActionRecordIndexEntry action_record_index;
  OpposingActionPriorityEntry action_priority;
  OpposingActionEffectEntry effect_score;
  OpposingActionScoreEntry condition_weight;
  OpposingActionWeightEntry selection_weight;
  OpposingActionMethodEntry present_attack_effect;
  OpposingActionMethodEntry prepare_visual;
  OpposingActionMethodEntry prepare_choice;
  void* unit_record_table;
  void* action_record_table;
};

OpposingActionCandidateDependencies&
opposing_action_candidate_dependencies() noexcept;
void reset_opposing_action_candidate_dependencies() noexcept;

// Scan all 115 unit records for configuration class two units on the side
// opposite the record at +8. When none qualify, initialize a synthetic
// source candidate and present its attack effect. Otherwise score every
// opposing candidate with action priority and the native effect, condition
// and selection weights before preparing both action presentations.
void __fastcall initialize_opposing_action_candidates(
    void* state, void* unused_edx) noexcept;

} // namespace caocao::native
