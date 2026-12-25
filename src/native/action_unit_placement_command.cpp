#include <caocao/native/action_unit_placement_command.hpp>

#include <caocao/native/campaign_transition_action_restore.hpp>
#include <caocao/native/dialog_text.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/status_record_runtime_placement.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kFixedActionUnitState = 0x004b5df0U;
constexpr std::uintptr_t kConfigurationRecordBase = 0x004b2c50U;
constexpr std::uintptr_t kPackedRecordBase = 0x00492f90U;
constexpr std::uint32_t kConfigurationRecordStride = 0x24U;
constexpr std::uint32_t kMaximumNestedIndex = 0x0fU;
constexpr std::uint32_t kDwordSentinel = 0x80000000U;
constexpr std::uint32_t kWordSentinel = 0x8000U;
constexpr std::uint32_t kInvalidIdentity = 0xffffU;
constexpr std::uint32_t kDefaultMode = 0xffffU;
constexpr std::uint8_t kConfigurationTypeTwo = 2U;
constexpr std::uint16_t kReadyPackedValue = 0x32U;

std::uint32_t __fastcall default_select_value(
    void* command, void* unused_edx, std::uint32_t selector) noexcept {
  return select_packed_value(command, unused_edx, selector);
}

std::uint32_t __cdecl default_configuration_is_three() noexcept {
  return configuration_byte_is_three() ? 1U : 0U;
}

std::uint8_t __fastcall default_configuration_byte(
    const std::uint8_t* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return configuration_byte_0c(record);
}

std::uint16_t __fastcall default_packed_word(
    const void* object, void* unused_edx) noexcept {
  return read_first_packed_word(object, unused_edx);
}

const std::uint32_t* __fastcall default_nested_value(
    std::uint8_t* record, void* unused_edx,
    std::uint32_t index) noexcept {
  (void)unused_edx;
  return reinterpret_cast<const std::uint32_t*>(
      configuration_nested_record(record, index));
}

std::uint32_t __cdecl default_place_status_record(
    std::int16_t identifier, std::uint16_t destination_x,
    std::uint16_t destination_y,
    std::uint16_t payload_selector) noexcept {
  return place_status_record_at_runtime_location(
      identifier, destination_x, destination_y, payload_selector);
}

std::int32_t __fastcall default_restore_action_unit(
    void* receiver, void* unused_edx, std::uint32_t action,
    std::uint32_t x, std::uint32_t y,
    std::uint32_t target) noexcept {
  return restore_campaign_transition_action_unit(
      receiver, unused_edx, action, x, y, target);
}

std::uint32_t __cdecl default_set_dialog_action_word(
    std::uint16_t action) noexcept {
  return set_dialog_action_word(action);
}

constexpr ActionUnitPlacementCommandDependencies kDefaultDependencies = {
    &default_select_value,
    &default_configuration_is_three,
    &default_configuration_byte,
    &default_packed_word,
    &default_nested_value,
    &default_place_status_record,
    &default_restore_action_unit,
    &default_set_dialog_action_word,
};

ActionUnitPlacementCommandDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionUnitPlacementCommandDependencies&
action_unit_placement_command_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_placement_command_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_action_unit_placement_command(
    void* command) noexcept {
  auto& hooks = dependencies;

  const auto mode_raw = hooks.select_value(command, nullptr, 0x40U);
  auto mode = static_cast<std::uint16_t>(mode_raw);
  if (mode == kWordSentinel) return 5U;

  const auto raw_identity = hooks.select_value(command, nullptr, 2U);
  const auto identity = static_cast<std::uint16_t>(raw_identity);
  if (identity == kWordSentinel) return 5U;

  const auto first = hooks.select_value(command, nullptr, 4U);
  if (first == kDwordSentinel) return 5U;
  const auto second = hooks.select_value(command, nullptr, 4U);
  if (second == kDwordSentinel) return 5U;
  const auto third = hooks.select_value(command, nullptr, 4U);
  if (third == kDwordSentinel) return 5U;

  const auto raw_payload = hooks.select_value(command, nullptr, 0x2bU);
  const auto payload = static_cast<std::uint16_t>(raw_payload);
  if (payload == kWordSentinel) return 5U;

  if (readable_native_diagnostic_enabled()) {
    std::fprintf(stderr,
                 "unit-place raw_id=%04x mode=%04x nested=%08lx,%08lx,%08lx "
                 "payload=%04x config3=%u\n",
                 static_cast<unsigned>(identity),
                 static_cast<unsigned>(mode),
                 static_cast<unsigned long>(first),
                 static_cast<unsigned long>(second),
                 static_cast<unsigned long>(third),
                 static_cast<unsigned>(payload),
                 hooks.configuration_is_three() ? 1U : 0U);
  }

  if (mode == kDefaultMode) mode = 0U;

  if (hooks.configuration_is_three() != 0U) {
    std::uint32_t selected_identity = kInvalidIdentity;
    if (mode == 1U && first < kMaximumNestedIndex) {
      auto* const configuration_record = reinterpret_cast<std::uint8_t*>(
          kConfigurationRecordBase + first * kConfigurationRecordStride);
      if (hooks.configuration_byte(
              configuration_record, nullptr) == kConfigurationTypeTwo) {
        const auto* const nested = hooks.nested_value(
            reinterpret_cast<std::uint8_t*>(kPackedRecordBase), nullptr,
            first);
        selected_identity = *nested;
      }
    } else if (mode == 0U) {
      selected_identity = identity;
    }

    if (selected_identity == kInvalidIdentity) return 0U;
    (void)hooks.restore_action_unit(
        reinterpret_cast<void*>(kFixedActionUnitState), nullptr,
        selected_identity, static_cast<std::uint8_t>(second),
        static_cast<std::uint8_t>(third), payload);
    return 1U;
  }

  (void)hooks.place_status_record(
      static_cast<std::int16_t>(identity | 0x1000U),
      static_cast<std::uint16_t>(second),
      static_cast<std::uint16_t>(third), payload);

  const auto packed_value = hooks.packed_word(
      reinterpret_cast<const void*>(kPackedRecordBase), nullptr);
  if (packed_value == kReadyPackedValue) {
    (void)hooks.set_dialog_action_word(0U);
    return 1U;
  }
  return 2U;
}

}  // namespace caocao::native
