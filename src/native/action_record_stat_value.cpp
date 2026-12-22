#include <caocao/native/action_record_stat_value.hpp>

#include <caocao/native/action_records.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kConditionTableBase = 0x004A1140U;
constexpr std::uint32_t kConditionStride = 0x19U;

const void* condition_entry(std::int32_t action) noexcept {
  const auto index = static_cast<std::uint32_t>(action);
  return reinterpret_cast<const void*>(
      kConditionTableBase + index * kConditionStride);
}

std::uint32_t __fastcall default_band_below_two(
    const void* entry, void*) noexcept {
  return nested_state_band_is_below_two_40c74c(entry) ? 1U : 0U;
}

std::uint8_t __fastcall default_value_15(
    const void* entry, void*) noexcept {
  return field_u8_41dd70(entry);
}

std::uint8_t __fastcall default_scaled_value(
    const void* entry, void*, std::uint32_t unit) noexcept {
  return scaled_state_value_40c674(
      const_cast<void*>(entry), nullptr, unit);
}

std::uint32_t __fastcall default_early_flag(
    const void* entry, void*) noexcept {
  return nested_early_state_flag_40c76e(entry) ? 1U : 0U;
}

std::uint8_t __fastcall default_value_16(
    const void* entry, void*) noexcept {
  return field_u8_41ddb0(entry);
}

constexpr ActionRecordStatValueDependencies kDefaultDependencies = {
    &action_condition_class_40681a,
    &default_band_below_two,
    &default_value_15,
    &default_scaled_value,
    &default_early_flag,
    &action_branch_class_40678e,
    &default_value_16,
};

ActionRecordStatValueDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionRecordStatValueDependencies&
action_record_stat_value_dependencies() noexcept {
  return dependencies;
}

void reset_action_record_stat_value_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl action_record_stat_value_461e1b(
    std::int32_t action, std::uint8_t unit,
    std::uint32_t class_code) noexcept {
  if (action == 0xFF) return 0U;

  auto& hooks = action_record_stat_value_dependencies();
  const auto* const entry = condition_entry(action);
  std::uint32_t total = 0U;

  if ((hooks.condition_class_40681a(
           static_cast<std::uint32_t>(action)) & 0xFFU) == class_code) {
    if (hooks.band_below_two_40c74c(entry, nullptr) == 0U) {
      total += hooks.value_15_41dd70(entry, nullptr);
    } else {
      total += hooks.scaled_value_40c674(entry, nullptr, unit);
    }
  }

  if (hooks.early_state_flag_40c76e(entry, nullptr) != 0U &&
      (hooks.branch_class_40678e(
           static_cast<std::uint32_t>(action)) & 0xFFU) == class_code) {
    total += hooks.value_16_41ddb0(entry, nullptr);
  }
  return total;
}

}  // namespace caocao::native
