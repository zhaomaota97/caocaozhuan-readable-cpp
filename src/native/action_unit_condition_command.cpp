#include <caocao/native/action_unit_condition_command.hpp>

#include <caocao/native/action_image_refresh.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/action_search.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionRecordBase = 0x004a1b68U;
constexpr std::uintptr_t kConfigurationRecordBase = 0x004b2c50U;
constexpr std::uintptr_t kIdentityHolder = 0x004b5df0U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kConfigurationRecordStride = 0x24U;
constexpr std::uint32_t kWordSentinel = 0x8000U;
constexpr std::uint32_t kMissingUnit = 0xffU;
constexpr std::uint32_t kMinimumSyntheticIdentity = 0x400U;
constexpr std::uint32_t kMaximumSyntheticIdentity = 0x402U;
constexpr std::uint32_t kMaximumDirectAction = 0x200U;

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

void __fastcall default_store_condition_selector(
    void* record, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  store_u8_invoke_slot_8(record, value);
}

std::uint8_t* __fastcall default_copy_condition(
    const void* record, void* unused_edx, std::uint8_t* output,
    std::uint32_t index) noexcept {
  (void)unused_edx;
  return copy_three(record, output, index);
}

std::uint32_t __fastcall default_evaluate_condition(
    const void* record, void* unused_edx, std::uint32_t condition) noexcept {
  (void)unused_edx;
  return evaluate_action_condition_value(
      record, static_cast<std::uint8_t>(condition));
}

void __fastcall default_clear_condition(
    void* record, void* unused_edx, std::uint32_t index) noexcept {
  store_indexed(record, unused_edx, static_cast<std::uint8_t>(index));
}

std::uint8_t __fastcall default_find_unit(
    const std::uint16_t* record, void* unused_edx) noexcept {
  return find_unit_index_by_action_identity(record, unused_edx);
}

void __fastcall default_prepare_movement_image(
    void* record, void* unused_edx) noexcept {
  prepare_action_movement_image(record, unused_edx);
}

void __fastcall default_refresh_action_map(
    void* record, void* unused_edx) noexcept {
  refresh_action_map(record, unused_edx);
}

void __cdecl default_refresh_selection(std::uint32_t action_index) noexcept {
  toggle_action_selection(action_index);
}

constexpr ActionUnitConditionCommandDependencies kDefaultDependencies = {
    &default_select_value,
    &default_configuration_is_three,
    &default_validate_identity,
    &default_store_condition_selector,
    &default_copy_condition,
    &default_evaluate_condition,
    &default_clear_condition,
    &default_find_unit,
    &default_prepare_movement_image,
    &default_refresh_action_map,
    &default_refresh_selection,
};

ActionUnitConditionCommandDependencies dependencies = kDefaultDependencies;

void* action_record(std::uint32_t index) noexcept {
  return reinterpret_cast<void*>(
      kActionRecordBase + index * kActionRecordStride);
}

void* configuration_record(std::uint32_t index) noexcept {
  return reinterpret_cast<void*>(
      kConfigurationRecordBase + index * kConfigurationRecordStride);
}

}  // namespace

ActionUnitConditionCommandDependencies&
action_unit_condition_command_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_condition_command_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_action_unit_condition_command(
    void* const command) noexcept {
  auto& hooks = dependencies;

  const auto raw_index = hooks.select_value(command, nullptr, 2U);
  auto action_index = static_cast<std::uint16_t>(raw_index);
  if (action_index == kWordSentinel) return 5U;

  const auto raw_selector = hooks.select_value(command, nullptr, 3U);
  const auto selector_low = static_cast<std::uint16_t>(raw_selector);
  if (selector_low == kWordSentinel) return 5U;

  if (hooks.configuration_is_three() != 0U &&
      action_index >= kMinimumSyntheticIdentity &&
      action_index <= kMaximumSyntheticIdentity) {
    action_index = static_cast<std::uint16_t>(hooks.validate_identity(
        reinterpret_cast<const void*>(kIdentityHolder), nullptr));
  }

  if (action_index >= kMaximumDirectAction) return 1U;

  auto* const record = action_record(action_index);
  hooks.store_condition_selector(
      record, nullptr, static_cast<std::uint8_t>(selector_low));

  for (std::uint32_t index = 0; index < 3U; ++index) {
    std::array<std::uint8_t, 3> condition{};
    (void)hooks.copy_condition(record, nullptr, condition.data(), index);
    if (hooks.evaluate_condition(
            record, nullptr, condition[0]) == 0U) {
      hooks.clear_condition(record, nullptr, index);
    }
  }

  if (hooks.configuration_is_three() != 0U) {
    const auto unit_index = hooks.find_unit(
        static_cast<const std::uint16_t*>(record), nullptr);
    if (unit_index != kMissingUnit) {
      auto* const configuration = configuration_record(unit_index);
      hooks.prepare_movement_image(configuration, nullptr);
      hooks.refresh_action_map(configuration, nullptr);
    }
  }

  hooks.refresh_selection(action_index);
  return 1U;
}

}  // namespace caocao::native
