#include <caocao/native/combat_score.hpp>

#include <caocao/native/action_chance.hpp>
#include <caocao/native/action_range.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/action_scores.hpp>
#include <caocao/native/action_stats.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/record_validation.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

const void* unit_record(std::uint8_t index) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
      kUnitRecordBase + static_cast<std::uint32_t>(index) * kUnitRecordStride));
}

const void* action_record(std::uint32_t index) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
      kActionRecordBase + index * kActionRecordStride));
}

std::uint32_t __cdecl default_action_index_from_record(
    std::uint32_t record_address) noexcept {
  return record_divisor(record_address);
}

std::uint32_t __cdecl default_unit_index_by_action(
    std::uint32_t action_index) noexcept {
  return unit_index_by_field(action_index);
}

std::uint32_t __fastcall default_unit_chance(
    const void* record, void*) noexcept {
  return unit_chance_stat(record, nullptr);
}

std::uint32_t __fastcall default_unit_class(
    const void* record, void*) noexcept {
  return action_class_default_action_class(record, nullptr);
}

std::uint32_t __fastcall default_unit_attack(
    const void* record, void*) noexcept {
  return unit_stat_default_unit_stat_slot_1(record, nullptr);
}

std::uint32_t __fastcall default_unit_defense(
    const void* record, void*) noexcept {
  return unit_stat_default_unit_stat_slot_2(record, nullptr);
}

std::uint32_t __fastcall default_source_record_byte(
    const void* record, void*) noexcept {
  return selected_action_record_byte(
      static_cast<const std::int32_t*>(record));
}

std::uint32_t __fastcall default_probability(
    const void* source_record, void*, const void* target_unit,
    std::uint8_t mode, std::uint8_t action) noexcept {
  return action_probability(
      source_record, nullptr, target_unit, mode, action);
}

std::uint32_t __fastcall default_has_marker(
    const void* record, void*, std::uint8_t marker) noexcept {
  return record_has_marker(
      const_cast<void*>(record), nullptr, marker);
}

std::uint8_t __fastcall default_marker_value(
    const void* record, void*, std::uint8_t marker) noexcept {
  return record_marker_value(
      const_cast<void*>(record), nullptr, marker);
}

std::uint32_t __fastcall default_unit_action_index(
    const void* record, void*) noexcept {
  return field_u32_add_available_actions(record);
}

std::uint32_t __fastcall default_unit_capacity(
    const void* record, void*) noexcept {
  return field_u32_default_attack_value(record);
}

std::uint32_t __cdecl default_random_below(std::uint32_t limit) noexcept {
  return random_modulo(limit);
}

constexpr CombatScoreDependencies kDefaultDependencies = {
    &default_action_index_from_record,
    &default_unit_index_by_action,
    &default_unit_chance,
    &default_unit_class,
    &default_unit_attack,
    &default_unit_defense,
    &default_source_record_byte,
    &default_probability,
    &default_has_marker,
    &default_marker_value,
    &default_unit_action_index,
    &default_unit_capacity,
    &default_random_below,
};

CombatScoreDependencies dependencies = kDefaultDependencies;

std::uint32_t subtract_with_floor(
    std::uint32_t value, std::uint32_t amount) noexcept {
  const auto result = unsigned_saturating_subtract(value, amount);
  return result == 0U ? 1U : result;
}

std::uint32_t multiply_divide(
    std::uint32_t value, std::uint32_t numerator,
    std::uint32_t denominator) noexcept {
  return value * numerator / denominator;
}

}  // namespace

CombatScoreDependencies& combat_score_dependencies() noexcept {
  return dependencies;
}

void reset_combat_score_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall combat_score(
    const void* source_record, void*, const void* target_record,
    std::int32_t probability_enabled, std::int32_t reduce_score) noexcept {
  auto& hooks = combat_score_dependencies();
  const auto target_action = hooks.action_index_from_record(
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(target_record)));
  const auto target_index = static_cast<std::uint8_t>(
      hooks.unit_index_by_action(target_action));
  if (target_index == 0xFFU) return 0U;

  const void* const target_unit = unit_record(target_index);
  const auto source_chance = static_cast<std::uint8_t>(
      hooks.unit_chance(source_record, nullptr));
  const auto target_chance = static_cast<std::uint8_t>(
      hooks.unit_chance(target_unit, nullptr));
  const auto target_class = static_cast<std::uint8_t>(
      hooks.unit_class(target_unit, nullptr));
  const auto source_power = hooks.unit_attack(source_record, nullptr) *
      source_chance / 10U;
  const auto target_power = hooks.unit_defense(target_unit, nullptr) *
      target_chance / 10U;

  if (probability_enabled != 0 &&
      hooks.probability(source_record, nullptr, target_unit, 1U, 0xFFU) == 0U) {
    return 0U;
  }

  std::uint32_t score = (hooks.source_record_byte(source_record, nullptr) & 0xFFU) + 25U;
  if (source_power >= target_power) {
    score += (source_power - target_power) >> 1U;
  } else {
    score = subtract_with_floor(score, (target_power - source_power) >> 1U);
  }

  const auto source_class = static_cast<std::uint8_t>(
      hooks.unit_class(source_record, nullptr));
  if (source_class == 1U) {
    if (target_class == 3U) {
      score = multiply_divide(score, 3U, 5U);
      if (score == 0U) score = 1U;
    } else if (target_class == 2U || target_class == 5U) {
      score = score * 3U >> 1U;
    }
  } else if (source_class == 2U || source_class == 4U || source_class == 5U) {
    if (target_class == 3U || target_class == 0x11U || target_class == 0x10U) {
      score = score * 3U >> 1U;
    }
    const auto target_action_index = hooks.unit_action_index(target_unit, nullptr);
    const auto* const target_action_record = action_record(target_action_index);
    if (hooks.record_has_marker(target_action_record, nullptr, 0x3DU) != 0U) {
      const auto value_action_index = hooks.unit_action_index(target_unit, nullptr);
      const void* const value_action_record = action_record(value_action_index);
      score = unsigned_saturating_subtract(score,
          multiply_divide(score,
              hooks.record_marker_value(value_action_record, nullptr, 0x3DU),
              100U));
    }
  }

  const auto source_marker_index = *static_cast<const std::uint32_t*>(source_record);
  const void* const source_marker_record = action_record(source_marker_index);
  if (target_class == 3U &&
      hooks.record_has_marker(source_marker_record, nullptr, 0x2DU) != 0U) {
    score += multiply_divide(score,
        hooks.record_marker_value(source_marker_record, nullptr, 0x2DU), 100U);
  }
  if (reduce_score != 0) {
    score = score * 3U >> 2U;
    if (score == 0U) score = 1U;
  }
  if (probability_enabled != 0) {
    const auto jitter = hooks.random_below(7U);
    if (jitter <= 2U) {
      score = subtract_with_floor(score, jitter);
    } else {
      score = score + jitter - 2U;
    }
  }
  const auto capacity = hooks.unit_capacity(target_unit, nullptr);
  return score > capacity
      ? hooks.unit_capacity(target_unit, nullptr) : score;
}

}  // namespace caocao::native
