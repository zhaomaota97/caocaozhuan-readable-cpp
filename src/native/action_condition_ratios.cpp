#include <caocao/native/action_condition_ratios.hpp>

#include <caocao/native/action_stats.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/record_validation.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

const void* __cdecl default_unit_record(
    std::uint32_t unit_index) noexcept {
  return differential_unit_record(unit_index);
}

const ActionConditionRatioDependencies kDefaultDependencies = {
    &default_unit_record,
    &unit_stat_default_unit_stat_3,
    &unit_stat_default_unit_stat_4,
    &record_has_marker,
};

ActionConditionRatioDependencies dependencies = kDefaultDependencies;

std::uint8_t unit_index_from_receiver(const void* receiver) noexcept {
  return static_cast<const std::uint8_t*>(receiver)[1];
}

const void* pointer_at_receiver_0c(const void* receiver) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(receiver);
  const auto value = static_cast<std::uint32_t>(bytes[0x0C]) |
      (static_cast<std::uint32_t>(bytes[0x0D]) << 8U) |
      (static_cast<std::uint32_t>(bytes[0x0E]) << 16U) |
      (static_cast<std::uint32_t>(bytes[0x0F]) << 24U);
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(value));
}

const void* pointer_at_receiver_08(const void* receiver) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(receiver);
  const auto value = static_cast<std::uint32_t>(bytes[0x08]) |
      (static_cast<std::uint32_t>(bytes[0x09]) << 8U) |
      (static_cast<std::uint32_t>(bytes[0x0A]) << 16U) |
      (static_cast<std::uint32_t>(bytes[0x0B]) << 24U);
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(value));
}

std::uint32_t ratio_bands(
    std::uint32_t value, std::uint32_t unit_value,
    std::uint32_t low_band_eax,
    std::uint32_t high_band_eax) noexcept {
  const auto triple = unit_value * 3U;
  if (value >= triple) {
    return (high_band_eax & 0xFFFFFF00U) | 100U;
  }
  const auto twice = unit_value << 1U;
  if (value >= twice) {
    return ((value - twice) * 0x50U) / unit_value + 0x14U;
  }
  if (value >= unit_value) {
    return ((value - unit_value) * 0x12U) / unit_value + 2U;
  }
  return (low_band_eax & 0xFFFFFF00U) | 1U;
}

}  // namespace

ActionConditionRatioDependencies&
action_condition_ratio_dependencies() noexcept {
  return dependencies;
}

void reset_action_condition_ratio_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall action_condition_ratio(
    const void* receiver, void* unused_edx) noexcept {
  return action_condition_ratio_405ce6_with_dependencies(
      receiver, unused_edx, dependencies);
}

std::uint32_t __fastcall action_condition_marker_ratio(
    const void* receiver, void* unused_edx) noexcept {
  return action_condition_marker_ratio_405d69_with_dependencies(
      receiver, unused_edx, dependencies);
}

std::uint32_t __fastcall action_condition_ratio_405ce6_with_dependencies(
    const void* receiver, void*,
    ActionConditionRatioDependencies& hooks) noexcept {
  const auto value = hooks.value_action_condition_ratio_405ce6_with_dependencies(
      pointer_at_receiver_0c(receiver), nullptr);
  const auto unit_record = hooks.unit_record(
      unit_index_from_receiver(receiver));
  const auto unit_value = hooks.value_action_condition_ratio_405ce6_with_dependencies(unit_record, nullptr);
  return ratio_bands(value, unit_value, value, unit_value * 3U);
}

std::uint32_t __fastcall
action_condition_marker_ratio_405d69_with_dependencies(
    const void* receiver, void*,
    ActionConditionRatioDependencies& hooks) noexcept {
  const auto value = hooks.value_fastcallaction_condition_marker_ratio_405d69_with_dependencies(
      pointer_at_receiver_0c(receiver), nullptr);
  const auto unit_record = hooks.unit_record(
      unit_index_from_receiver(receiver));
  const auto unit_value = hooks.value_fastcallaction_condition_marker_ratio_405d69_with_dependencies(unit_record, nullptr);
  const auto marker = hooks.marker_action_condition_ratio_dependencies(
      const_cast<void*>(pointer_at_receiver_08(receiver)), nullptr, 0x29);
  if (marker != 0U) return (marker & 0xFFFFFF00U) | 100U;
  return ratio_bands(value, unit_value, value, marker);
}

}  // namespace caocao::native
