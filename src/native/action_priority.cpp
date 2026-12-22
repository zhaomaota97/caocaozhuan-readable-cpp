#include <caocao/native/action_priority.hpp>

#include <caocao/native/action_range.hpp>
#include <caocao/native/action_stats.hpp>
#include <caocao/native/action_validation.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/record_validation.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kActionStateBase = 0x004AF4C0U;
constexpr std::uint32_t kActionStateStride = 0x46U;

const void* address_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address));
}

const void* action_record(std::uint32_t index) noexcept {
  return address_pointer(kActionRecordBase + index * kActionRecordStride);
}

std::uint8_t __cdecl default_is_direct_action(
    std::uint8_t action) noexcept {
  switch (action) {
    case 0x00U: case 0x01U: case 0x02U: case 0x03U:
    case 0x04U: case 0x05U: case 0x06U: case 0x07U:
    case 0x08U: case 0x09U: case 0x0AU: case 0x0BU:
    case 0x0CU: case 0x0DU: case 0x0EU: case 0x0FU:
    case 0x10U: case 0x11U: case 0x12U: case 0x13U:
    case 0x14U: case 0x15U: case 0x21U: case 0x22U:
    case 0x23U: case 0x24U: case 0x26U: case 0x40U:
    case 0x41U:
      return 1;
    default:
      return 0;
  }
}

std::uint8_t __cdecl default_is_action_16(std::uint8_t action) noexcept {
  return action == 0x16U ? 1U : 0U;
}

std::uint8_t __fastcall default_relation_gate(
    const void* acting_record, void*, const void* target_record,
    std::uint8_t, std::uint8_t action) noexcept {
  return random_less_than(
      action_score_default_action_score(
          acting_record, nullptr, 0, target_record, action));
}

std::uint32_t __cdecl default_validate_target(
    std::uint8_t action, std::uint8_t unit, std::uint8_t target,
    std::int32_t show_message) noexcept {
  return validate_action_target(
      action, unit, target, show_message);
}

std::uint8_t __fastcall default_unit_is_friendly(
    const void* unit_record, void*) noexcept {
  return field_u8_default_unit_is_friendly(unit_record);
}

std::uint32_t __fastcall default_unit_stat_2(
    const void* unit_record, void*) noexcept {
  return unit_stat_default_unit_stat_2(unit_record, nullptr);
}

std::uint32_t __fastcall default_unit_condition(
    const void* unit_record, void*) noexcept {
  const auto index = field_u32_add_available_actions(unit_record);
  return record_byte_2c(
      static_cast<const std::uint8_t*>(action_record(index)));
}

std::uint8_t __fastcall default_target_action_type(
    const void* record, void*) noexcept {
  return record_byte_2b(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_action_class(
    const void* unit_record, void*) noexcept {
  return static_cast<std::uint8_t>(
      action_class_default_action_class(unit_record, nullptr));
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

std::uint32_t __cdecl default_random_below(
    std::uint32_t limit) noexcept {
  return random_modulo(limit);
}

std::uint32_t __fastcall default_unit_field_10(
    const void* unit_record, void*) noexcept {
  return field_u32_default_attack_value(unit_record);
}

std::uint32_t __fastcall default_unit_field_14(
    const void* unit_record, void*) noexcept {
  return field_u32_default_movement_value(unit_record);
}

constexpr ActionPriorityDependencies kDefaultDependencies = {
    &default_is_direct_action,
    &default_is_action_16,
    &default_relation_gate,
    &default_validate_target,
    &default_unit_is_friendly,
    &default_unit_stat_2,
    &default_unit_condition,
    &default_target_action_type,
    &default_action_class,
    &default_action_state,
    &default_record_has_marker,
    &default_record_marker_value,
    &default_random_below,
    &default_unit_field_10,
    &default_unit_field_14,
};

ActionPriorityDependencies dependencies = kDefaultDependencies;

std::uint32_t action_factor(std::uint8_t action) noexcept {
  switch (action) {
    case 0x00U: case 0x03U: case 0x05U: case 0x08U:
    case 0x0BU: case 0x0FU: case 0x11U: case 0x14U:
    case 0x21U: case 0x40U:
      return 7;
    case 0x01U: case 0x04U: case 0x06U: case 0x10U: case 0x12U:
      return 9;
    case 0x02U: case 0x07U: case 0x0AU: case 0x0DU:
    case 0x16U: case 0x23U:
      return 5;
    case 0x0CU: case 0x22U:
      return 4;
    case 0x0EU: case 0x24U:
      return 2;
    case 0x13U: case 0x26U:
      return 12;
    case 0x41U:
      return 10;
    default:
      return 0;
  }
}

std::uint32_t marker_percentage(
    std::uint32_t value, std::uint8_t marker) noexcept {
  return (static_cast<std::uint32_t>(marker) * value) / 100U;
}

}  // namespace

ActionPriorityDependencies& action_priority_dependencies() noexcept {
  return dependencies;
}

void reset_action_priority_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall action_priority(
    const void* acting_record, void*, const void* target_record,
    const void* target_action_record, std::uint8_t action,
    std::int32_t deterministic) noexcept {
  auto& hooks = action_priority_dependencies();
  if (hooks.is_direct_action(action) == 0U &&
      hooks.is_action_16(action) == 0U) {
    return 0U;
  }
  if (deterministic == 0 &&
      hooks.relation_gate(
          acting_record, nullptr, target_record, 2U, action) == 0U) {
    return 0U;
  }

  const auto target_friendly = hooks.unit_is_friendly(target_record, nullptr);
  const auto acting_index =
      static_cast<const std::uint8_t*>(acting_record)[4];
  if (hooks.validate_target(
          action, acting_index, target_friendly, 0) == 0U) {
    return 0U;
  }
  if (action == 0x15U || action == 0x09U) {
    return hooks.unit_field_10(target_record, nullptr);
  }

  const auto acting_strength = hooks.unit_stat_2(acting_record, nullptr);
  const auto target_strength = hooks.unit_stat_2(target_record, nullptr);
  const auto condition =
      static_cast<std::uint8_t>(hooks.unit_condition(acting_record, nullptr));
  std::uint32_t score = static_cast<std::uint32_t>(condition) + 0x19U;

  const auto factor = action_factor(action);
  if (acting_strength < target_strength) {
    score = unsigned_saturating_subtract(
        score, (target_strength - acting_strength) / 3U);
  } else {
    score += (acting_strength - target_strength) / 3U;
  }
  score = score * factor / 10U;

  switch (hooks.target_action_type(target_action_record, nullptr)) {
    case 0x27U:
    case 0x2AU:
    case 0x2BU:
      score = score * 11U / 10U;
      break;
    case 0x31U:
    case 0x32U:
      score = score * 13U / 10U;
      break;
    default:
      break;
  }

  if (action == 0x14U &&
      hooks.action_class(acting_record, nullptr) == 0x0CU) {
    score <<= 1U;
  }

  const auto* const acting_action_record =
      action_record(field_u32_add_available_actions(acting_record));
  if (hooks.action_state(action) == 0U &&
      hooks.record_has_marker(
          acting_action_record, nullptr, 0x2FU) != 0U) {
    score += marker_percentage(
        score, hooks.record_marker_value(
                   acting_action_record, nullptr, 0x2FU));
  }
  if (hooks.action_state(action) == 2U &&
      hooks.record_has_marker(
          acting_action_record, nullptr, 0x30U) != 0U) {
    score += marker_percentage(
        score, hooks.record_marker_value(
                   acting_action_record, nullptr, 0x30U));
  }
  if (hooks.record_has_marker(
          target_action_record, nullptr, 0x3BU) != 0U) {
    score -= marker_percentage(
        score, hooks.record_marker_value(
                   target_action_record, nullptr, 0x3BU));
  }

  if (deterministic == 0) {
    const auto jitter = hooks.random_below(7U);
    if (jitter < 3U) {
      score = unsigned_saturating_subtract(score, jitter);
    } else {
      score = (score - 2U) + jitter;
    }
  }
  if (score == 0U) score = 1U;

  if (action == 0x16U) {
    const auto limit = hooks.unit_field_14(target_record, nullptr);
    if (limit < score) {
      score = hooks.unit_field_14(target_record, nullptr);
    }
  } else {
    const auto limit = hooks.unit_field_10(target_record, nullptr);
    if (limit < score) {
      score = hooks.unit_field_10(target_record, nullptr);
    }
  }
  return score;
}

}  // namespace caocao::native
