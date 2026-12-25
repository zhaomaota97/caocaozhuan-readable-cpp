#include <caocao/native/action_three_slot_update_command.hpp>

#include <caocao/native/action_growth_selection.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecordBase = 0x004a1b68U;
constexpr std::uintptr_t kConfigurationRecordBase = 0x004b2c50U;
constexpr std::uint32_t kUnitRecordStride = 0x48U;
constexpr std::uint32_t kConfigurationRecordStride = 0x24U;
constexpr std::uint32_t kConfigurationRecordCount = 0x73U;
constexpr std::uint32_t kWordSentinel = 0x8000U;
constexpr std::uint32_t kInvalidWord = 0xffffU;
constexpr std::uint32_t kMaximumIdentity = 0x1ffU;

std::uint32_t __fastcall default_select_value(
    void* command, void* unused_edx, std::uint32_t selector) noexcept {
  return select_packed_value(command, unused_edx, selector);
}

std::uint32_t __cdecl default_configuration_is_three() noexcept {
  return configuration_byte_is_three() ? 1U : 0U;
}

std::uint8_t __fastcall default_configuration_byte(
    const void* record, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

std::uint32_t __fastcall default_record_identity(
    const void* record, void*) noexcept {
  return *static_cast<const std::uint32_t*>(record);
}

void __fastcall default_update_base_slot(
    void* record, void* unused_edx, std::uint32_t selector) noexcept {
  store_indexed(record, unused_edx, static_cast<std::uint8_t>(selector));
}
void __fastcall default_update_detail_slot(
    void* record, void* unused_edx, std::uint32_t selector,
    std::uint32_t index, std::uint32_t requested) noexcept {
  (void)apply_action_growth_request(
      record, unused_edx, selector, index, requested);
}
void __fastcall default_update_configuration_slot(
    void* record, void* unused_edx, std::uint32_t selector,
    std::uint32_t index, std::uint32_t requested) noexcept {
  (void)apply_action_growth_request(
      record, unused_edx, selector, index, requested);
}

constexpr ActionThreeSlotUpdateCommandDependencies kDefaultDependencies = {
    &default_select_value,
    &default_configuration_is_three,
    &default_configuration_byte,
    &default_record_identity,
    &default_update_base_slot,
    &default_update_detail_slot,
    &default_update_configuration_slot,
};

ActionThreeSlotUpdateCommandDependencies dependencies = kDefaultDependencies;

std::uint16_t read_word(void* command,
                        ActionThreeSlotPackedValueEntry select,
                        std::uint32_t selector) noexcept {
  return static_cast<std::uint16_t>(select(command, nullptr, selector));
}

std::uint16_t normalize_word(std::uint16_t value) noexcept {
  return value == kInvalidWord ? 0U : value;
}

}  // namespace

ActionThreeSlotUpdateCommandDependencies&
action_three_slot_update_command_dependencies() noexcept {
  return dependencies;
}

void reset_action_three_slot_update_command_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl dispatch_action_three_slot_update_command(
    void* command) noexcept {
  auto& hooks = dependencies;
  const auto identity = read_word(command, hooks.select_value, 2U);
  if (identity == kWordSentinel) return 5U;
  auto slot_zero = read_word(command, hooks.select_value, 0x3bU);
  if (slot_zero == kWordSentinel) return 5U;
  auto slot_zero_quantity = read_word(command, hooks.select_value, 0x49U);
  if (slot_zero_quantity == kWordSentinel) return 5U;
  auto slot_one = read_word(command, hooks.select_value, 0x3cU);
  if (slot_one == kWordSentinel) return 5U;
  auto slot_one_quantity = read_word(command, hooks.select_value, 0x49U);
  if (slot_one_quantity == kWordSentinel) return 5U;
  auto slot_two = read_word(command, hooks.select_value, 0x3dU);
  if (slot_two == kWordSentinel) return 5U;

  if (identity == kInvalidWord ||
      static_cast<std::int32_t>(identity) >=
          static_cast<std::int32_t>(kMaximumIdentity + 1U)) {
    return 0U;
  }
  slot_zero = normalize_word(slot_zero);
  slot_one = normalize_word(slot_one);
  slot_two = normalize_word(slot_two);
  slot_zero_quantity = normalize_word(slot_zero_quantity);
  slot_one_quantity = normalize_word(slot_one_quantity);

  if (hooks.configuration_is_three() == 0U) {
    auto* const record = reinterpret_cast<void*>(
        kUnitRecordBase + identity * kUnitRecordStride);
    if (slot_zero != 0U) {
      if (slot_zero == 1U) hooks.update_base_slot(record, nullptr, 0U);
      else hooks.update_detail_slot(
          record, nullptr, 0U, slot_zero, slot_zero_quantity);
    }
    if (slot_one != 0U) {
      if (slot_zero == 1U) hooks.update_base_slot(record, nullptr, 1U);
      else hooks.update_detail_slot(
          record, nullptr, 1U, slot_one, slot_one_quantity);
    }
    if (slot_two != 0U) {
      if (slot_zero == 1U) hooks.update_base_slot(record, nullptr, 2U);
      else hooks.update_detail_slot(record, nullptr, 2U, slot_two, 0xffU);
    }
    return 1U;
  }

  std::uint32_t found = kConfigurationRecordCount;
  for (std::uint32_t index = 0; index < kConfigurationRecordCount; ++index) {
    auto* const record = reinterpret_cast<void*>(
        kConfigurationRecordBase + index * kConfigurationRecordStride);
    if (hooks.configuration_byte(record, nullptr) != 0U &&
        hooks.record_identity(record, nullptr) == identity) {
      found = index;
      break;
    }
    if (index == kConfigurationRecordCount - 1U) return 0U;
  }
  if (found == kConfigurationRecordCount) return 0U;

  auto* const record = reinterpret_cast<void*>(
      kConfigurationRecordBase + found * kConfigurationRecordStride);
  if (slot_zero != 0U) {
    hooks.update_configuration_slot(
        record, nullptr, 0U, slot_zero, slot_zero_quantity);
  }
  if (slot_one != 0U) {
    hooks.update_configuration_slot(
        record, nullptr, 1U, slot_one, slot_one_quantity);
  }
  if (slot_two != 0U) {
    hooks.update_configuration_slot(record, nullptr, 2U, slot_two, 0xffU);
  }
  return 1U;
}

}  // namespace caocao::native
