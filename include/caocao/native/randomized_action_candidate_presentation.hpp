#pragma once

#include <cstdint>

namespace caocao::native {

using RandomizedActionRecordByteEntry = std::uint8_t(__cdecl *)(const void *);
using RandomizedActionConditionEntry = std::uint32_t(__cdecl *)(std::uint32_t,
                                                                std::uint32_t);
using RandomizedActionRandomEntry = std::uint32_t(__cdecl *)(std::uint32_t);
using RandomizedActionValueEntry = std::uint32_t(__cdecl *)(void *, void *,
                                                            std::uint8_t,
                                                            std::uint32_t,
                                                            std::int32_t);
using RandomizedActionEffectEntry = std::uint32_t(__cdecl *)(void *, void *,
                                                             std::uint32_t);
using RandomizedActionScoreEntry = std::uint32_t(__cdecl *)(void *, void *);
using RandomizedActionWeightEntry = std::uint32_t(__cdecl *)(const void *,
                                                             void *,
                                                             std::uint32_t);
using RandomizedActionVisualEntry = void(__cdecl *)(void *, void *);
using RandomizedActionGlobalByteEntry = std::uint8_t(__cdecl *)(void *, void *);
using RandomizedActionApplyEntry = void(__cdecl *)(std::uint32_t,
                                                   std::uint32_t);
using RandomizedActionRecordValueEntry = std::uint32_t(__cdecl *)(const void *,
                                                                  void *);
using RandomizedActionCapEntry = void(__cdecl *)(void *, void *, std::uint32_t);
using RandomizedActionWaitEntry = void(__cdecl *)();
using RandomizedActionSoundEntry = void(__cdecl *)(void *, std::int32_t,
                                                   std::int32_t);
using RandomizedActionDeadlineEntry = void(__cdecl *)(void *, void *,
                                                      std::uint32_t);
using RandomizedActionCoordinatesEntry = std::uint8_t *(__cdecl *)(void *,
                                                                   void *);
using RandomizedActionCopyCoordinatesEntry =
    std::uint8_t *(__cdecl *)(std::uint8_t *, const std::uint8_t *);
using RandomizedActionSetMapOriginEntry = void(__cdecl *)(void *, void *,
                                                          std::uint32_t,
                                                          std::uint32_t);
using RandomizedActionMapCursorEntry = void(__cdecl *)(void *, void *,
                                                       const std::uint8_t *);
using RandomizedActionTileOriginEntry = std::uint64_t(__cdecl *)(std::uint16_t);
using RandomizedActionDrawUnitEntry = void(__cdecl *)(std::int32_t,
                                                      std::int32_t,
                                                      std::uint32_t);

struct RandomizedActionPresentationDependencies {
  RandomizedActionRecordByteEntry configuration_byte;
  RandomizedActionConditionEntry condition_matches;
  RandomizedActionRandomEntry random_modulo;
  RandomizedActionValueEntry action_value;
  RandomizedActionEffectEntry effect_score;
  RandomizedActionScoreEntry condition_weight;
  RandomizedActionWeightEntry selection_weight;
  RandomizedActionVisualEntry prepare_visual;
  RandomizedActionVisualEntry sort_units;
  RandomizedActionGlobalByteEntry condition_byte;
  RandomizedActionVisualEntry advance_condition;
  RandomizedActionVisualEntry refresh_map;
  RandomizedActionApplyEntry apply_direction;
  RandomizedActionApplyEntry apply_properties;
  RandomizedActionRecordValueEntry record_value;
  RandomizedActionCapEntry apply_record_cap;
  RandomizedActionWaitEntry wait_for_timing;
  RandomizedActionSoundEntry play_sound;
  RandomizedActionDeadlineEntry set_deadline;
  RandomizedActionCoordinatesEntry coordinates;
  RandomizedActionCopyCoordinatesEntry copy_coordinates;
  RandomizedActionSetMapOriginEntry set_map_origin;
  RandomizedActionMapCursorEntry resolve_map_cursor;
  RandomizedActionTileOriginEntry tile_origin;
  RandomizedActionDrawUnitEntry draw_unit;
  void *record_table;
  void *condition_object;
  void *camera_object;
  void *sound_state;
  void *timing_object;
};

RandomizedActionPresentationDependencies &
randomized_action_presentation_dependencies() noexcept;
void reset_randomized_action_presentation_dependencies() noexcept;

// Build the action-0x42 candidate list from configured unit records, assign
// each candidate its random action class, accumulate native scores, apply the
// matching direction/property/record-limit operation, and present every live
// candidate with the native sound, timing, camera and sprite ordering. The
// final dword at +0x4AC is replaced by one.
void __fastcall initialize_randomized_action_presentation(
    void *state, void *unused_edx) noexcept;

} // namespace caocao::native
