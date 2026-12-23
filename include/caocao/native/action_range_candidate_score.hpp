#pragma once

#include <cstdint>

namespace caocao::native {

using RangeCandidateUnitFieldEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using RangeCandidateUnitRecordEntry = const void*(__cdecl*)(
    std::uint32_t index) noexcept;
using RangeCandidateGroupEntry = bool(__cdecl*)(const void* record) noexcept;
using RangeCandidateCombatEntry = std::uint32_t(__fastcall*)(
    const void* source, void* unused_edx, const void* target,
    std::int32_t probability_enabled, std::int32_t reduce_score) noexcept;
using RangeCandidateBitEntry = std::uint8_t(__cdecl*)(
    const void* record, std::uint32_t mask) noexcept;
using RangeCandidateFixedWordEntry = std::uint16_t(__cdecl*)() noexcept;
using RangeCandidateRangeEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using RangeCandidateSpecialEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using RangeCandidateSeedEntry = std::uint8_t*(__fastcall*)(
    const void* object, void* unused_edx, std::uint8_t unit,
    std::uint8_t branch, std::uint8_t flag, std::uint8_t* output,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept;
using RangeCandidateBonusEntry = std::int32_t(__cdecl*)(
    const std::uint8_t* candidates, std::int32_t base_score,
    std::uint8_t mode, std::uint8_t source_unit_index,
    std::uint8_t action) noexcept;
using RangeCandidateCoordinatesEntry = const std::uint8_t*(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using RangeCandidateVariantEntry = std::uint8_t(__fastcall*)(
    const std::uint32_t* record, void* unused_edx) noexcept;
using RangeCandidateBlockEntry = std::uint8_t*(__cdecl*)() noexcept;
using RangeCandidateFillEntry = void(__cdecl*)(
    std::uint8_t* output, std::uint32_t count, std::uint32_t value) noexcept;
using RangeCandidateExpandEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx, const std::uint8_t* coordinates,
    std::uint32_t mode, std::uint8_t flags, std::uint8_t blocked) noexcept;
using RangeCandidateDimensionEntry = std::uint8_t(__cdecl*)() noexcept;

struct ActionRangeCandidateScoreDependencies {
  RangeCandidateUnitRecordEntry unit_record;
  RangeCandidateUnitFieldEntry unit_action_index;
  RangeCandidateGroupEntry group;
  RangeCandidateCombatEntry combat_score;
  RangeCandidateUnitFieldEntry unit_capacity;
  RangeCandidateUnitFieldEntry action_limit;
  RangeCandidateUnitFieldEntry branch;
  RangeCandidateBitEntry test_bits_1e;
  RangeCandidateFixedWordEntry fixed_scene_word;
  RangeCandidateRangeEntry range_branch;
  RangeCandidateSpecialEntry special_class;
  RangeCandidateSeedEntry seed_candidates;
  RangeCandidateBonusEntry candidate_bonus;
  RangeCandidateCoordinatesEntry unit_coordinates;
  RangeCandidateVariantEntry action_variant;
  RangeCandidateBlockEntry block_buffer;
  RangeCandidateFillEntry fill;
  RangeCandidateExpandEntry expand;
  RangeCandidateDimensionEntry map_width;
  std::uint8_t* action_records;
  std::uint8_t* action_states;
};

ActionRangeCandidateScoreDependencies&
action_range_candidate_score_dependencies() noexcept;
void reset_action_range_candidate_score_dependencies() noexcept;

// Score one possible target unit for the currently selected action, including
// both saturation paths, the fixed-scene bonus, candidate-mode bonus and the
// one-point blocked-target adjustment.
std::uint32_t __fastcall action_range_candidate_score(
    void* object, void* unused_edx, std::uint8_t candidate,
    std::uint32_t packed_coordinate) noexcept;

}  // namespace caocao::native
