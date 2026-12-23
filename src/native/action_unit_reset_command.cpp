#include <caocao/native/action_unit_reset_command.hpp>

#include <caocao/native/action_search.hpp>
#include <caocao/native/action_unit_configuration.hpp>
#include <caocao/native/action_unit_region_reset.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/status_records.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kFixedActionUnitState = 0x004b5df0U;
constexpr std::uint32_t kDwordSentinel = 0x80000000U;
constexpr std::uint32_t kWordSentinel = 0x8000U;
constexpr std::uint32_t kDefaultState = 0xffffU;
constexpr std::uint32_t kFallbackState = 6U;

std::uint32_t __fastcall default_select_value(
    void* command, void* unused_edx, std::uint32_t selector) noexcept {
  return select_packed_value(command, unused_edx, selector);
}

std::uint32_t __cdecl default_configuration_is_three() noexcept {
  return configuration_byte_is_three() ? 1U : 0U;
}

std::uint32_t __cdecl default_clear_status_record(
    std::int16_t identifier) noexcept {
  return clear_status_record(identifier);
}

std::uint32_t __fastcall default_validate_identity(
    const void* identity_holder, void* unused_edx) noexcept {
  return validate_unit_identity_in_second_field(
      identity_holder, unused_edx);
}

std::uint32_t __fastcall default_reset_single_unit(
    void* receiver, void* unused_edx, std::uint32_t identity,
    std::uint32_t first, std::uint32_t second) noexcept {
  return reset_action_unit_state(
      receiver, unused_edx, identity, first, second);
}

void __fastcall default_reset_unit_region(
    void* receiver, void* unused_edx, std::uint32_t x_start,
    std::uint32_t y_start, std::uint32_t x_end, std::uint32_t y_end,
    std::uint32_t state_selector, std::uint32_t first,
    std::uint32_t second) noexcept {
  reset_action_units_in_region(
      receiver, unused_edx, x_start, y_start, x_end, y_end,
      state_selector, first, second);
}

constexpr ActionUnitResetCommandDependencies kDefaultDependencies = {
    &default_select_value,
    &default_configuration_is_three,
    &default_clear_status_record,
    &default_validate_identity,
    &default_reset_single_unit,
    &default_reset_unit_region,
};

ActionUnitResetCommandDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionUnitResetCommandDependencies&
action_unit_reset_command_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_reset_command_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_action_unit_reset_command(
    void* command) noexcept {
  auto& hooks = dependencies;

  const auto mode_value = hooks.select_value(command, nullptr, 0x2cU);
  const auto mode = static_cast<std::uint16_t>(mode_value);
  if (mode == kWordSentinel) return 5U;

  const auto raw_identity = hooks.select_value(command, nullptr, 2U);
  auto identity = static_cast<std::uint16_t>(raw_identity);
  if (identity == kWordSentinel) return 5U;

  const auto x_start_raw = hooks.select_value(command, nullptr, 4U);
  if (x_start_raw == kDwordSentinel) return 5U;
  const auto y_start_raw = hooks.select_value(command, nullptr, 4U);
  if (y_start_raw == kDwordSentinel) return 5U;
  const auto x_end_raw = hooks.select_value(command, nullptr, 4U);
  if (x_end_raw == kDwordSentinel) return 5U;
  const auto y_end_raw = hooks.select_value(command, nullptr, 4U);
  if (y_end_raw == kDwordSentinel) return 5U;

  const auto state_raw = hooks.select_value(command, nullptr, 3U);
  auto state = static_cast<std::uint16_t>(state_raw);
  if (state == kWordSentinel) return 5U;

  if (hooks.configuration_is_three() == 0U) {
    (void)hooks.clear_status_record(
        static_cast<std::int16_t>(identity | 0x1000U));
    return 1U;
  }

  if (mode == 0U) {
    if (identity >= 0x400U && identity <= 0x402U) {
      identity = static_cast<std::uint16_t>(hooks.validate_identity(
          reinterpret_cast<const void*>(kFixedActionUnitState), nullptr));
    }
    (void)hooks.reset_single_unit(
        reinterpret_cast<void*>(kFixedActionUnitState), nullptr,
        identity, 1U, 0U);
  } else {
    if (state == kDefaultState) state = kFallbackState;
    hooks.reset_unit_region(
        reinterpret_cast<void*>(kFixedActionUnitState), nullptr,
        static_cast<std::uint8_t>(x_start_raw),
        static_cast<std::uint8_t>(y_start_raw),
        static_cast<std::uint8_t>(x_end_raw),
        static_cast<std::uint8_t>(y_end_raw),
        static_cast<std::uint8_t>(state), 1U, 0U);
  }
  return 1U;
}

}  // namespace caocao::native
