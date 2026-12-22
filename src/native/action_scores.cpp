#include <caocao/native/action_scores.hpp>

#include <caocao/native/action_range.hpp>
#include <caocao/native/action_stats.hpp>
#include <caocao/native/action_validation.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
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
constexpr std::uint32_t kActionStateBase = 0x004AF4C0U;
constexpr std::uint32_t kActionStateStride = 0x46U;
constexpr std::uint32_t kGlobalWordObject = 0x00492F90U;

const void* address_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address));
}

std::uint8_t __fastcall default_unit_is_friendly(
    const void* unit_record, void*) noexcept {
  return field_u8_default_unit_is_friendly(unit_record);
}

std::uint32_t __fastcall default_unit_action_index(
    const void* unit_record, void*) noexcept {
  return field_u32_add_available_actions(unit_record);
}

std::uint8_t __fastcall default_unit_mask(
    const void* unit_record, void*, std::uint32_t mask) noexcept {
  return test_record_bits_1e(
      static_cast<const std::uint8_t*>(unit_record), mask);
}

std::uint32_t __fastcall default_unit_stat_2(
    const void* unit_record, void*) noexcept {
  return unit_stat_default_unit_stat_2(unit_record, nullptr);
}

std::uint32_t __fastcall default_unit_stat_4(
    const void* unit_record, void*) noexcept {
  return unit_stat_default_unit_stat_4(unit_record, nullptr);
}

std::uint32_t __cdecl default_validate_target(
    std::uint8_t action, std::uint8_t unit, std::uint8_t target,
    std::int32_t show_message) noexcept {
  return validate_action_target(
      action, unit, target, show_message);
}

std::uint8_t __cdecl default_action_state(std::uint8_t action) noexcept {
  const auto* const state = address_pointer(
      kActionStateBase + static_cast<std::uint32_t>(action) *
                             kActionStateStride);
  return field_u8_default_state(state);
}

std::uint32_t __fastcall default_record_has_marker(
    const void* record, void*, std::uint8_t marker) noexcept {
  return record_has_marker(
      const_cast<void*>(record), nullptr, marker);
}

std::uint8_t __fastcall default_record_marker_value(
    const void* record, void*, std::uint8_t marker) noexcept {
  return record_marker_value(
      const_cast<void*>(record), nullptr, marker);
}

std::uint8_t __fastcall default_action_class(
    const void* unit_record, void*) noexcept {
  return static_cast<std::uint8_t>(
      action_class_default_action_class(unit_record, nullptr));
}

std::uint8_t __fastcall default_special_unit_flag(
    const void* unit_record, void*) noexcept {
  return field_u8_default_field_1e(unit_record);
}

std::uint16_t __cdecl default_global_word() noexcept {
  return record_word_3d06(
      static_cast<const std::uint8_t*>(
          address_pointer(kGlobalWordObject)));
}

std::uint32_t __fastcall default_unit_stat_3(
    const void* unit_record, void*) noexcept {
  return unit_stat_default_unit_stat_3(unit_record, nullptr);
}

std::uint8_t __cdecl default_random_less_than(
    std::uint32_t threshold) noexcept {
  return random_less_than(threshold);
}

constexpr ActionScoreDependencies kDefaultDependencies = {
    &default_unit_is_friendly,
    &default_unit_action_index,
    &default_unit_mask,
    &default_unit_stat_2,
    &default_unit_stat_4,
    &default_validate_target,
    &default_action_state,
    &default_record_has_marker,
    &default_record_marker_value,
    &default_action_class,
    &default_special_unit_flag,
    &default_global_word,
    &default_unit_stat_3,
    &source_class_gate,
    &action_score_default_action_score,
    &default_random_less_than,
};

ActionScoreDependencies dependencies = kDefaultDependencies;

const void* unit_record(std::uint8_t index) noexcept {
  return address_pointer(
      kUnitRecordBase + static_cast<std::uint32_t>(index) *
                            kUnitRecordStride);
}

const void* action_record(std::uint32_t index) noexcept {
  return address_pointer(kActionRecordBase + index * kActionRecordStride);
}

std::uint32_t strength_ratio(
    std::uint32_t attacker, std::uint32_t target) noexcept {
  if (attacker >= target * 2U) return 100U;
  if (attacker >= target) {
    return unsigned_saturating_subtract(attacker, target) * 10U /
        target + 90U;
  }
  if (attacker >= target / 2U) {
    return unsigned_saturating_subtract(attacker, target / 2U) * 30U /
        (target / 2U) + 60U;
  }
  return unsigned_saturating_subtract(attacker, target / 3U) * 30U /
      (target / 3U) + 30U;
}

}  // namespace

ActionScoreDependencies& action_score_dependencies() noexcept {
  return dependencies;
}

void reset_action_score_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall source_class_gate(
    const void* unit_record, void*) noexcept {
  const auto action_class = static_cast<std::uint8_t>(
      action_score_dependencies().action_class(unit_record, nullptr));
  return action_class == 2U || (action_class > 3U && action_class < 6U)
      ? 1U : 0U;
}

std::uint32_t __fastcall relation_probability(
    const void* acting_record, void*, std::int32_t swapped,
    const void* enemy_record, std::uint8_t action) noexcept {
  auto& hooks = action_score_dependencies();
  const auto acting_index = static_cast<std::uint8_t>(
      static_cast<const std::uint8_t*>(acting_record)[4]);
  std::uint8_t source_index = 0;
  std::uint8_t target_index = 0;
  if (swapped != 0) {
    source_index = hooks.unit_is_friendly(enemy_record, nullptr);
    target_index = acting_index;
  } else {
    source_index = acting_index;
    target_index = hooks.unit_is_friendly(enemy_record, nullptr);
  }

  const void* const source = unit_record(source_index);
  const void* const target = unit_record(target_index);
  const auto source_action = hooks.unit_action_index(source, nullptr);
  const auto target_action = hooks.unit_action_index(target, nullptr);
  const void* const source_record = action_record(source_action);
  const void* const target_record = action_record(target_action);

  if (hooks.source_class_gate(source, nullptr) != 0U &&
      hooks.record_has_marker(target_record, nullptr, 0x38U) != 0U) {
    return 0U;
  }
  if (hooks.unit_mask(target, nullptr, 8U) != 0U) return 100U;

  const auto source_strength = hooks.unit_stat_3(source, nullptr);
  const auto target_strength = hooks.unit_stat_3(target, nullptr);
  std::uint32_t score = strength_ratio(source_strength, target_strength);

  if (hooks.record_has_marker(source_record, nullptr, 0x27U) != 0U) {
    score = signed_saturating_sum(
        score, hooks.record_marker_value(
                   source_record, nullptr, 0x27U), 100U);
  }
  if (hooks.record_has_marker(target_record, nullptr, 0x35U) != 0U) {
    score = unsigned_saturating_subtract(
        score, hooks.record_marker_value(
                   target_record, nullptr, 0x35U));
  }
  if (hooks.record_has_marker(target_record, nullptr, 0x37U) != 0U) {
    score = unsigned_saturating_subtract(
        score, hooks.record_marker_value(
                   target_record, nullptr, 0x37U));
  }

  (void)action;
  return score;
}

std::uint32_t __fastcall action_probability(
    const void* acting_record, void*, const void* enemy_record,
    std::uint8_t mode, std::uint8_t action) noexcept {
  auto& hooks = action_score_dependencies();
  const auto probability = static_cast<std::uint8_t>(mode) == 1U
      ? relation_probability(
            acting_record, nullptr, 0, enemy_record, action)
      : hooks.score_action(
            acting_record, nullptr, 0, enemy_record, action);
  return hooks.random_less_than(probability);
}

std::uint32_t __fastcall action_score_default_action_score(
    const void* acting_record, void*, std::int32_t swapped,
    const void* enemy_record, std::uint8_t action) noexcept {
  auto& hooks = action_score_dependencies();
  const auto acting_index = static_cast<std::uint8_t>(
      static_cast<const std::uint8_t*>(acting_record)[4]);
  std::uint8_t source_index = 0;
  std::uint8_t target_index = 0;
  if (swapped != 0) {
    source_index = hooks.unit_is_friendly(enemy_record, nullptr);
    target_index = acting_index;
  } else {
    source_index = acting_index;
    target_index = hooks.unit_is_friendly(enemy_record, nullptr);
  }

  const void* const source = unit_record(source_index);
  const void* const target = unit_record(target_index);
  const auto source_action = hooks.unit_action_index(source, nullptr);
  const auto target_action = hooks.unit_action_index(target, nullptr);
  (void)hooks.action_state(action);

  if (hooks.validate_target(action, source_index, target_index, 0) == 0U) {
    return 0U;
  }
  if (hooks.unit_mask(target, nullptr, 8U) != 0U &&
      action != 9U && action != 0x15U) {
    return 100U;
  }

  const auto attacker_stat_2 = hooks.unit_stat_2(source, nullptr);
  const auto attacker_stat_4 = hooks.unit_stat_4(source, nullptr);
  const auto attacker_strength = attacker_stat_2 + attacker_stat_4;
  const auto target_stat_2 = hooks.unit_stat_2(target, nullptr);
  const auto target_stat_4 = hooks.unit_stat_4(target, nullptr);
  const auto target_strength = target_stat_2 + target_stat_4;
  std::uint32_t score = strength_ratio(attacker_strength, target_strength);

  const void* const source_record = action_record(source_action);
  const void* const target_record = action_record(target_action);
  if (hooks.record_has_marker(source_record, nullptr, 0x34U) != 0U) {
    score = signed_saturating_sum(
        score, hooks.record_marker_value(
                   source_record, nullptr, 0x34U), 100U);
  }
  if (hooks.record_has_marker(target_record, nullptr, 0x36U) != 0U) {
    score = unsigned_saturating_subtract(
        score, hooks.record_marker_value(
                   target_record, nullptr, 0x36U));
  }
  if (hooks.record_has_marker(target_record, nullptr, 0x37U) != 0U) {
    score = unsigned_saturating_subtract(
        score, hooks.record_marker_value(
                   target_record, nullptr, 0x37U));
  }

  switch (action) {
    case 0x00U:
      break;
    case 0x01U:
    case 0x02U:
    case 0x06U:
    case 0x07U:
    case 0x0BU:
    case 0x0DU:
    case 0x0EU:
    case 0x10U:
    case 0x16U:
    case 0x17U:
    case 0x19U:
    case 0x21U:
    case 0x32U:
    case 0x34U:
      score = score * 9U / 10U;
      break;
    case 0x03U:
    case 0x08U:
    case 0x12U:
    case 0x18U:
    case 0x1AU:
    case 0x1BU:
    case 0x1DU:
    case 0x1FU:
    case 0x22U:
    case 0x23U:
    case 0x25U:
    case 0x36U:
    case 0x38U:
      score = score * 4U / 5U;
      break;
    case 0x04U:
    case 0x14U:
    case 0x1CU:
    case 0x1EU:
    case 0x24U:
      score = score * 3U / 5U;
      break;
    case 0x09U:
    case 0x15U:
      if (hooks.unit_is_friendly(target, nullptr) == 0U) {
        score = 0U;
      } else {
        const auto target_action_index =
            hooks.unit_action_index(target, nullptr);
        if (target_action_index == hooks.global_word()) {
          score = 0U;
        } else if (action == 9U) {
          score /= 3U;
        } else {
          score /= 2U;
        }
      }
      break;
    case 0x20U:
      score /= 2U;
      break;
    case 0x26U:
    case 0x27U:
    case 0x28U:
    case 0x29U:
    case 0x2AU:
    case 0x2BU:
    case 0x2CU:
    case 0x2DU:
    case 0x30U:
    case 0x35U:
    case 0x37U:
    case 0x39U:
    case 0x43U:
      score = 100U;
      break;
    case 0x2EU:
      score = swapped == 0 || hooks.special_unit_flag(target, nullptr) != 0U
          ? 100U : 0U;
      break;
    case 0x2FU:
      score = swapped == 0 || hooks.special_unit_flag(target, nullptr) != 0U
          ? score * 9U / 10U : 0U;
      break;
    default:
      break;
  }

  if (action == 0x14U && hooks.action_class(source, nullptr) == 0x0CU) {
    score = score * 3U / 2U;
  }
  return score > 100U ? 100U : score;
}

}  // namespace caocao::native
