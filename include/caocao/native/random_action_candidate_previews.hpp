#pragma once

#include <cstdint>

namespace caocao::native {

using RandomPreviewSelectEntry = std::uint8_t(__fastcall*)(
    void*, void*, std::uint8_t, std::uint8_t, std::uint8_t,
    std::uint8_t) noexcept;
using RandomPreviewFilterEntry = void(__fastcall*)(void*, void*,
                                                    std::uint8_t) noexcept;
using RandomPreviewRandomEntry = std::uint32_t(__cdecl*)(std::uint32_t) noexcept;
using RandomPreviewRecordValueEntry = std::uint32_t(__fastcall*)(const void*,
                                                                  void*) noexcept;
using RandomPreviewRecordIndexEntry = std::uint32_t(__fastcall*)(const void*,
                                                                  void*) noexcept;
using RandomPreviewPriorityEntry = std::uint32_t(__fastcall*)(
    const void*, void*, const void*, const void*, std::uint8_t,
    std::int32_t) noexcept;
using RandomPreviewScoreEntry = std::uint32_t(__fastcall*)(void*, void*,
                                                            std::uint8_t) noexcept;
using RandomPreviewConditionEntry = std::uint32_t(__fastcall*)(void*,
                                                                void*) noexcept;
using RandomPreviewWeightEntry = std::uint32_t(__fastcall*)(void*, void*,
                                                             std::uint8_t) noexcept;
using RandomPreviewMethodEntry = void(__fastcall*)(void*, void*) noexcept;
using RandomPreviewCoordinatesEntry = const std::uint8_t*(__fastcall*)(
    const void*, void*) noexcept;
using RandomPreviewOriginEntry = std::uint64_t(__cdecl*)(std::uint32_t) noexcept;
using RandomPreviewSceneEntry = void(__fastcall*)(void*, void*, std::int32_t,
                                                   std::int32_t) noexcept;

struct RandomActionCandidatePreviewDependencies {
  RandomPreviewSelectEntry select_action;
  RandomPreviewFilterEntry filter_candidates;
  RandomPreviewRandomEntry random_modulo;
  RandomPreviewRecordValueEntry record_value;
  RandomPreviewRecordIndexEntry action_record_index;
  RandomPreviewPriorityEntry action_priority;
  RandomPreviewScoreEntry effect_score;
  RandomPreviewConditionEntry condition_weight;
  RandomPreviewWeightEntry selection_weight;
  RandomPreviewMethodEntry present_attack_effect;
  RandomPreviewCoordinatesEntry coordinates;
  RandomPreviewOriginEntry tile_origin;
  RandomPreviewSceneEntry present_scene;
  RandomPreviewMethodEntry prepare_visual;
  RandomPreviewMethodEntry prepare_choice;
  void* unit_record_table;
  void* action_record_table;
};

RandomActionCandidatePreviewDependencies&
random_action_candidate_preview_dependencies() noexcept;
void reset_random_action_candidate_preview_dependencies() noexcept;

// Select the current action, filter candidate units, exclude the source,
// then sample at most five nonempty candidates. Unavailable candidates are
// removed without consuming an attempt; every accepted candidate replaces
// the singleton score/class lanes and prepares the action presentations.
void __fastcall initialize_random_action_candidate_previews(
    void* state, void* unused_edx) noexcept;

} // namespace caocao::native
