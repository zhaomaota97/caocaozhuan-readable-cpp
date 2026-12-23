#include <caocao/native/action_unit_progress_command.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/action_search.hpp>
#include <caocao/native/action_value_display.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionRecordBase = 0x004a1b68U;
constexpr std::uintptr_t kConfigurationRecordBase = 0x004b2c50U;
constexpr std::uintptr_t kIdentityHolder = 0x004b5df0U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kConfigurationRecordStride = 0x24U;
constexpr std::uint32_t kDwordSentinel = 0x80000000U;
constexpr std::uint32_t kWordSentinel = 0x8000U;
constexpr std::uint32_t kMissingUnit = 0xffU;
constexpr std::uint32_t kMinimumSyntheticIdentity = 0x400U;
constexpr std::uint32_t kMaximumSyntheticIdentity = 0x402U;

std::uint32_t __fastcall default_select_value(
    void* command, void* unused_edx, std::uint32_t selector) noexcept {
  return select_packed_value(command, unused_edx, selector);
}

std::uint32_t __cdecl default_configuration_is_three() noexcept {
  return configuration_byte_is_three() ? 1U : 0U;
}

std::uint32_t __fastcall default_validate_identity(
    const void* holder, void* unused_edx) noexcept {
  return validate_unit_identity_in_second_field(holder, unused_edx);
}

std::uint8_t __fastcall default_find_unit(
    const std::uint16_t* record, void* unused_edx) noexcept {
  return find_unit_index_by_action_identity(record, unused_edx);
}

std::uint32_t __fastcall default_configuration_field_10(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_attack_value(record);
}

std::uint32_t __fastcall default_action_x(
    const void* record, void* unused_edx) noexcept {
  return action_score_limit_500(record, unused_edx);
}

std::uint32_t __fastcall default_action_y(
    const void* record, void* unused_edx) noexcept {
  return action_score_limit_250(record, unused_edx);
}

std::uint8_t __fastcall default_grow_progress(
    void* record, void* unused_edx, std::uint8_t amount,
    std::int32_t rebuild) noexcept {
  return add_action_progress(record, unused_edx, amount, rebuild);
}

void __fastcall default_apply_cap_500(
    std::uint32_t* record, void* unused_edx,
    std::uint32_t limit) noexcept {
  action_record_apply_score_cap_500(record, unused_edx, limit);
}

void __fastcall default_apply_cap_250(
    std::uint32_t* record, void* unused_edx,
    std::uint32_t limit) noexcept {
  action_record_apply_score_cap(record, unused_edx, limit);
}

void __cdecl default_refresh_selection(
    std::uint32_t action_index) noexcept {
  toggle_action_selection(action_index);
}

constexpr ActionUnitProgressCommandDependencies kDefaultDependencies = {
    &default_select_value,
    &default_configuration_is_three,
    &default_validate_identity,
    &default_find_unit,
    &default_configuration_field_10,
    &default_action_x,
    &default_action_y,
    &default_grow_progress,
    &default_apply_cap_500,
    &default_apply_cap_250,
    &default_refresh_selection,
};

ActionUnitProgressCommandDependencies dependencies = kDefaultDependencies;

void* action_record(std::uint32_t index) noexcept {
  return reinterpret_cast<void*>(
      kActionRecordBase + index * kActionRecordStride);
}

std::uint32_t* configuration_record(std::uint32_t index) noexcept {
  return reinterpret_cast<std::uint32_t*>(
      kConfigurationRecordBase + index * kConfigurationRecordStride);
}

}  // namespace

ActionUnitProgressCommandDependencies&
action_unit_progress_command_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_progress_command_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_action_unit_progress_command(
    void* command) noexcept {
  auto& hooks = dependencies;

  const auto raw_index = hooks.select_value(command, nullptr, 2U);
  auto action_index = static_cast<std::uint16_t>(raw_index);
  if (action_index == kWordSentinel) return 5U;

  const auto raw_amount = hooks.select_value(command, nullptr, 4U);
  if (raw_amount == kDwordSentinel) return 5U;

  if (hooks.configuration_is_three() != 0U &&
      action_index >= kMinimumSyntheticIdentity &&
      action_index <= kMaximumSyntheticIdentity) {
    action_index = static_cast<std::uint16_t>(hooks.validate_identity(
        reinterpret_cast<const void*>(kIdentityHolder), nullptr));
  }

  auto unit_index = static_cast<std::uint8_t>(kMissingUnit);
  bool class_matches = false;
  if (hooks.configuration_is_three() != 0U) {
    unit_index = hooks.find_unit(
        static_cast<const std::uint16_t*>(action_record(action_index)),
        nullptr);
    if (unit_index != kMissingUnit) {
      const auto configured_value = hooks.configuration_field_10(
          configuration_record(unit_index), nullptr);
      const auto action_value = hooks.action_x(
          action_record(action_index), nullptr);
      class_matches = configured_value == action_value;
    }
  }

  (void)hooks.grow_progress(
      action_record(action_index), nullptr,
      static_cast<std::uint8_t>(raw_amount), 0);

  if (hooks.configuration_is_three() != 0U &&
      unit_index != kMissingUnit && class_matches) {
    const auto x = hooks.action_x(action_record(action_index), nullptr);
    hooks.apply_cap_500(configuration_record(unit_index), nullptr, x);
    const auto y = hooks.action_y(action_record(action_index), nullptr);
    hooks.apply_cap_250(configuration_record(unit_index), nullptr, y);
  }

  hooks.refresh_selection(action_index);
  return 1U;
}

}  // namespace caocao::native
