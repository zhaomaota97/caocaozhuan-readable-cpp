#include <caocao/native/action_effect_score.hpp>

#include <caocao/native/action_records.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <algorithm>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kClassRecords = 0x004AF4C0U;
constexpr std::uintptr_t kActionRecords = 0x004A1B68U;
constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uintptr_t kSpecialState = 0x00492F90U;

const void* fixed_pointer(std::uintptr_t address) noexcept {
  return reinterpret_cast<const void*>(address);
}

std::uint32_t load_u32(const std::uint8_t* address) noexcept {
  return static_cast<std::uint32_t>(address[0]) |
         (static_cast<std::uint32_t>(address[1]) << 8U) |
         (static_cast<std::uint32_t>(address[2]) << 16U) |
         (static_cast<std::uint32_t>(address[3]) << 24U);
}

std::uint32_t default_unit_identity(const void* unit_record) noexcept {
  return load_u32(static_cast<const std::uint8_t*>(unit_record));
}

std::uint8_t default_record_byte(const void* record) noexcept {
  return record_byte_2c(static_cast<const std::uint8_t*>(record));
}

std::uint16_t default_state_word(const void* state) noexcept {
  return record_word_3d06(static_cast<const std::uint8_t*>(state));
}

constexpr ActionEffectScoreDependencies kDefaults = {
    &field_u8_default_action_state,
    &default_record_byte,
    &default_unit_identity,
    &third_range_is_enabled,
    &field_u32_invoke_slot_5,
    &action_score_with_floor,
    &default_state_word,
    &unsigned_saturating_subtract,
};

ActionEffectScoreDependencies dependencies = kDefaults;

std::uint32_t ordinary_delta_rate(
    std::uint32_t acting, std::uint32_t selected,
    const ActionEffectScoreDependencies& hooks) noexcept {
  if (acting < selected) {
    return std::min((selected - acting) * 4U + 10U, 100U);
  }
  const auto reduced = hooks.saturating_subtract(10U, (acting - selected) >> 1U);
  if (reduced < 5U) return 5U;
  return hooks.saturating_subtract(10U, (acting - selected) >> 1U);
}

std::uint32_t attack_delta_rate(
    std::uint32_t acting, std::uint32_t selected,
    const ActionEffectScoreDependencies& hooks) noexcept {
  if (acting < selected) {
    return std::min((selected - acting) * 8U + 0x20U, 200U);
  }
  const auto reduced = hooks.saturating_subtract(0x20U, (acting - selected) * 4U);
  if (reduced < 10U) return 10U;
  return hooks.saturating_subtract(0x20U, (acting - selected) * 4U);
}

}  // namespace

ActionEffectScoreDependencies& action_effect_score_dependencies() noexcept {
  return dependencies;
}

void reset_action_effect_score_dependencies() noexcept {
  dependencies = kDefaults;
}

std::uint32_t __fastcall calculate_action_effect_score(
    const std::uint8_t* object, void*, std::uint32_t selector) noexcept {
  auto& hooks = action_effect_score_dependencies();
  const auto action_type = object[0];
  const auto class_code = hooks.class_byte(fixed_pointer(
      kClassRecords + static_cast<std::uintptr_t>(action_type) * 0x46U));
  if (load_u32(object + 0x4A8U) == 0U) return 0U;

  const auto action_record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(load_u32(object + 4U)));
  const auto selected_unit_record = fixed_pointer(
      kUnitRecords + static_cast<std::uintptr_t>(object[0x0CU]) * 0x24U);
  std::uint32_t multiplier = 0U;

  if (class_code == 0U) {
    const auto acting = static_cast<std::uint32_t>(
        hooks.record_byte(action_record));
    const auto unit_identity = hooks.unit_identity(selected_unit_record);
    const auto selected_action_record = fixed_pointer(
        kActionRecords + static_cast<std::uintptr_t>(unit_identity) * 0x48U);
    const auto selected = static_cast<std::uint32_t>(
        hooks.record_byte(selected_action_record));
    const bool attack_path =
        hooks.action_kind(action_type) != 0U && action_type != 0x16U;
    if (attack_path) {
      const auto attack =
          hooks.unit_attack(selected_unit_record);
      const auto available = load_u32(
          object + 0x84U + static_cast<std::uintptr_t>(selector & 0xFFU) * 4U);
      if (available >= attack) {
        multiplier = attack_delta_rate(acting, selected, hooks);
        if (unit_identity ==
            hooks.special_state_word(fixed_pointer(kSpecialState))) {
          multiplier <<= 1U;
        }
      } else {
        multiplier = ordinary_delta_rate(acting, selected, hooks);
      }
    } else {
      multiplier = ordinary_delta_rate(acting, selected, hooks);
    }
  } else if (class_code == 1U) {
    const auto acting = static_cast<std::uint32_t>(
        hooks.record_byte(action_record));
    const auto unit_identity = hooks.unit_identity(selected_unit_record);
    const auto selected_action_record = fixed_pointer(
        kActionRecords + static_cast<std::uintptr_t>(unit_identity) * 0x48U);
    const auto selected = static_cast<std::uint32_t>(
        hooks.record_byte(selected_action_record));
    multiplier = ordinary_delta_rate(acting, selected, hooks);
  } else if (class_code == 2U) {
    multiplier = 20U;
  }

  const auto score = static_cast<std::uint32_t>(
      hooks.action_score(action_record, const_cast<std::uint8_t*>(object)));
  return ((score & 0xFFU) * multiplier) / 10U;
}

}  // namespace caocao::native
