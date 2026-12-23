#include <caocao/native/action_range_candidate_score.hpp>

#include <caocao/native/action_candidate_bonus.hpp>
#include <caocao/native/action_candidates.hpp>
#include <caocao/native/action_range.hpp>
#include <caocao/native/action_record_state.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/action_tile_walk.hpp>
#include <caocao/native/combat_score.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uintptr_t kFixedScene = 0x00492F90U;
constexpr std::uintptr_t kBlockContainer = 0x004AAB68U;
constexpr std::uint32_t kBlockOffset = 0x0C80U;
constexpr std::uint32_t kBlockSize = 0x0640U;
constexpr std::uint8_t kEmpty = 0xFFU;

const void* __cdecl default_unit_record(std::uint32_t unit) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
      kUnitRecordBase + unit * kUnitRecordStride));
}

std::uint32_t __fastcall default_unit_action_index(
    const void* record, void*) noexcept {
  return field_u32_add_available_actions(record);
}

bool __cdecl default_group(const void* record) noexcept {
  return record_byte_04_is_below_23(
      static_cast<const std::uint8_t*>(record));
}

std::uint32_t __fastcall default_combat_score(
    const void* source, void*, const void* target,
    std::int32_t probability_enabled, std::int32_t reduce_score) noexcept {
  return combat_score(
      source, nullptr, target, probability_enabled, reduce_score);
}

std::uint32_t __fastcall default_unit_capacity(
    const void* record, void*) noexcept {
  return field_u32_default_attack_value(record);
}

std::uint32_t __fastcall default_action_limit(
    const void* record, void*) noexcept {
  return action_score_limit_500(record, nullptr);
}

std::uint32_t __fastcall default_branch(
    const void* record, void*) noexcept {
  return field_u8_default_branch(record);
}

std::uint8_t default_test_bits_1e(
    const void* record, std::uint32_t mask) noexcept {
  return test_record_bits_1e(
      static_cast<const std::uint8_t*>(record), mask);
}

std::uint16_t default_fixed_scene_word() noexcept {
  return record_word_3d06(
      reinterpret_cast<const std::uint8_t*>(kFixedScene));
}

std::uint32_t __fastcall default_range_branch(
    const void* object, void* unused_edx) noexcept {
  return range_branch(object, unused_edx);
}

std::uint8_t __fastcall default_special_class(
    const void* record, void* unused_edx) noexcept {
  return action_record_special_class(record, unused_edx);
}

std::uint8_t* __fastcall default_seed_candidates(
    const void* object, void* unused_edx, std::uint8_t unit,
    std::uint8_t branch, std::uint8_t flag, std::uint8_t* output,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept {
  return action_seed_candidates(
      object, unused_edx, unit, branch, flag, output,
      first_limit, second_limit);
}

std::int32_t __cdecl default_candidate_bonus(
    const std::uint8_t* candidates, std::int32_t score, std::uint8_t mode,
    std::uint8_t source_unit, std::uint8_t action) noexcept {
  return action_candidate_bonus(
      candidates, score, mode, source_unit, action);
}

const std::uint8_t* __fastcall default_unit_coordinates(
    const void* record, void*) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      pointer_offset_default_coordinates(record));
}

std::uint8_t __fastcall default_action_variant(
    const std::uint32_t* record, void*) noexcept {
  return action_record_variant(record, nullptr);
}

std::uint8_t* __cdecl default_block_buffer() noexcept {
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      container_extent_pointer(
          reinterpret_cast<void*>(kBlockContainer), kBlockOffset, 0, 4)));
}

void __cdecl default_fill(
    std::uint8_t* output, std::uint32_t count,
    std::uint32_t value) noexcept {
  fill_byte(output, count, value);
}

std::uint8_t __fastcall default_expand(
    const void* object, void*, const std::uint8_t* coordinates,
    std::uint32_t mode, std::uint8_t flags,
    std::uint8_t blocked) noexcept {
  return action_expand_range_shape(
      object, nullptr, coordinates, mode, flags, blocked);
}

std::uint8_t default_map_width() noexcept {
  return global_state_snapshot().value_default_map_width;
}

const ActionRangeCandidateScoreDependencies kDefaultDependencies = {
    &default_unit_record,
    &default_unit_action_index,
    &default_group,
    &default_combat_score,
    &default_unit_capacity,
    &default_action_limit,
    &default_branch,
    &default_test_bits_1e,
    &default_fixed_scene_word,
    &default_range_branch,
    &default_special_class,
    &default_seed_candidates,
    &default_candidate_bonus,
    &default_unit_coordinates,
    &default_action_variant,
    &default_block_buffer,
    &default_fill,
    &default_expand,
    &default_map_width,
    reinterpret_cast<std::uint8_t*>(
        static_cast<std::uintptr_t>(kActionRecordBase)),
    reinterpret_cast<std::uint8_t*>(
        static_cast<std::uintptr_t>(0x004AF4C0U)),
};

ActionRangeCandidateScoreDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionRangeCandidateScoreDependencies&
action_range_candidate_score_dependencies() noexcept {
  return dependencies;
}

void reset_action_range_candidate_score_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall action_range_candidate_score(
    void* object, void*, std::uint8_t candidate,
    std::uint32_t packed_coordinate) noexcept {
  auto& hooks = action_range_candidate_score_dependencies();
  const auto* const candidate_record = hooks.unit_record(candidate);
  const auto action_index =
      hooks.unit_action_index(candidate_record, nullptr);
  std::uint32_t score = 0;

  if (candidate != kEmpty && candidate < 0x73U) {
    const auto candidate_group = hooks.group(candidate_record);
    const auto object_group = hooks.group(object);
    if (candidate_group != object_group) {
      auto* const target = hooks.action_records +
          action_index * kActionRecordStride;
      const auto combat = hooks.combat_score(
          object, nullptr, target, 0, 0);
      const auto capacity =
          hooks.unit_capacity(candidate_record, nullptr);
      if (combat < capacity) {
        const auto scaled_combat = combat * 10U;
        const auto limit = hooks.action_limit(target, nullptr);
        if (scaled_combat / limit == 0U) {
          const auto second_capacity =
              hooks.unit_capacity(candidate_record, nullptr);
          const auto second_limit = hooks.action_limit(target, nullptr);
          if ((second_capacity * 100U) / second_limit < 0x29U) {
            score = 0x10U;
          } else if (hooks.branch(object, nullptr) == 1U) {
            score = 10U;
          } else {
            score = 2U;
          }
        } else {
          score = 0x10U;
        }
      } else {
        score = 0x50U;
      }
    }
  }

  if (hooks.test_bits_1e(candidate_record, 8U) != 0U) {
    score += 8U;
  }
  if (score != 0U && action_index < 0xAEU) {
    const auto current_action_index =
        hooks.unit_action_index(candidate_record, nullptr);
    if (current_action_index == hooks.fixed_scene_word() ||
        candidate == 0x23U) {
      score += 8U;
    } else {
      score += 4U;
    }
  }

  if (score < 0x4BU && hooks.range_branch(object, nullptr) != 0U) {
    return 0;
  }

  const auto selected_index = *static_cast<const std::uint32_t*>(object);
  auto* const selected_record = hooks.action_records +
      selected_index * kActionRecordStride;
  const auto special = hooks.special_class(selected_record, nullptr);
  if (special != kEmpty && special != 0U) {
    std::array<std::uint8_t, 0x74> candidates;
    auto* const cursor = hooks.seed_candidates(
        object, nullptr, candidate, 1U, special, candidates.data(),
        kEmpty, kEmpty);
    score = static_cast<std::uint32_t>(hooks.candidate_bonus(
        cursor, static_cast<std::int32_t>(score), 0U,
        static_cast<const std::uint8_t*>(object)[4], kEmpty));
  }

  if (score != 0U) {
    const auto* const coordinates =
        hooks.unit_coordinates(candidate_record, nullptr);
    const auto variant = hooks.action_variant(
        reinterpret_cast<const std::uint32_t*>(candidate_record), nullptr);
    auto* const block = hooks.block_buffer();
    hooks.fill(block, kBlockSize, 0U);
    (void)hooks.expand(
        candidate_record, nullptr, coordinates, variant, 0x80U, 1U);
    const auto x = packed_coordinate & 0xFFU;
    const auto y = (packed_coordinate >> 8U) & 0xFFU;
    const auto index = x + y * hooks.map_width();
    const auto* const resolved_block = hooks.block_buffer();
    if (resolved_block[index] == 1U && score > 1U) {
      --score;
    }
  }

  return score;
}

}  // namespace caocao::native
