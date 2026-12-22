#include <caocao/native/action_upgrade_requirement.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/startup_title_scene.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kItemRecordBase = 0x004A1140U;
constexpr std::uint32_t kItemRecordStride = 0x19U;
constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

constexpr std::uint32_t kLevelTooHighMessage = 0x0048B63CU;
constexpr std::uint32_t kNotUpgradeableMessage = 0x0048B64CU;
constexpr std::uint32_t kAlreadyMaxMessage = 0x0048B668U;
constexpr std::uint32_t kNextLevelMessage = 0x0048B67CU;

const void* native_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(address));
}

std::uint8_t __fastcall default_item_condition(
    const void* record, void*) noexcept {
  return record_byte_11(static_cast<const std::uint8_t*>(record));
}

std::uint32_t __fastcall default_action_record_index(
    const void* unit, void*) noexcept {
  return field_u32_add_available_actions(unit);
}

std::uint8_t __fastcall default_action_level(
    const void* record, void*) noexcept {
  return record_byte_2c(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_action_source(
    const void* record, void*) noexcept {
  return record_byte_2b(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_test_unit_bits(
    const void* record, void*, std::uint32_t mask) noexcept {
  return test_record_bits_1e(static_cast<const std::uint8_t*>(record), mask);
}

std::uint8_t __fastcall default_state_byte(
    const void* object, void*) noexcept {
  return field_u8_default_field_1e(object);
}

std::uint32_t __cdecl default_dispatch_error(
    std::uint32_t mode, const std::uint32_t* arguments) noexcept {
  return execute_title_menu_action(mode, arguments);
}

constexpr ActionUpgradeRequirementDependencies kDefaultDependencies = {
    &default_item_condition,
    &default_action_record_index,
    &default_action_level,
    &default_action_source,
    &default_test_unit_bits,
    &default_state_byte,
    &default_dispatch_error,
};

ActionUpgradeRequirementDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionUpgradeRequirementDependencies&
action_upgrade_requirement_dependencies() noexcept {
  return dependencies;
}

void reset_action_upgrade_requirement_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl upgrade_action_availability(
    std::uint32_t item_index, std::uint32_t unit_index,
    int suppress_errors) noexcept {
  auto& hooks = action_upgrade_requirement_dependencies();
  const auto item_address = kItemRecordBase +
      (item_index & 0xffU) * kItemRecordStride;
  const auto unit_address = kUnitRecordBase +
      (unit_index & 0xffU) * kUnitRecordStride;
  const auto* const unit = native_pointer(unit_address);
  const auto condition = hooks.item_condition(
      native_pointer(item_address), nullptr);
  auto result = 1U;

  const auto dispatch_error = [&](std::uint32_t format,
                                  std::uint32_t threshold = 0U) {
    if (suppress_errors != 0) return;
    const std::array<std::uint32_t, 2> arguments = {format, threshold};
    (void)hooks.dispatch_error(2U, arguments.data());
  };

  switch (condition) {
    case 0x3f:
      break;
    case 0x41:
      if (suppress_errors != 0 &&
          hooks.test_unit_bits(unit, nullptr, 0x08U) == 0U) {
        result = 0U;
      }
      break;
    case 0x42:
      if (suppress_errors != 0 &&
          hooks.test_unit_bits(unit, nullptr, 0x10U) == 0U) {
        result = 0U;
      }
      break;
    case 0x43:
      if (suppress_errors != 0 &&
          hooks.test_unit_bits(unit, nullptr, 0x02U) == 0U) {
        result = 0U;
      }
      break;
    case 0x44:
      if (suppress_errors != 0 &&
          hooks.test_unit_bits(unit, nullptr, 0x04U) == 0U) {
        result = 0U;
      }
      break;
    case 0x45:
      if (suppress_errors != 0 &&
          hooks.state_byte(unit, nullptr) == 0U) {
        result = 0U;
      }
      break;
    case 0x4b: {
      const auto index = hooks.action_record_index(unit, nullptr);
      const auto record_address = kActionRecordBase +
          index * kActionRecordStride;
      const auto* const action_record = native_pointer(record_address);
      if (hooks.action_level(action_record, nullptr) >= 0x32U) {
        dispatch_error(kLevelTooHighMessage);
        result = 0U;
      }
      break;
    }
    case 0x4c: {
      auto index = hooks.action_record_index(unit, nullptr);
      auto record_address = kActionRecordBase + index * kActionRecordStride;
      auto* const action_record = native_pointer(record_address);
      const auto source = hooks.action_source(action_record, nullptr);
      if (source > 0x26U) {
        dispatch_error(kNotUpgradeableMessage);
        result = 0U;
        break;
      }

      const auto remainder = source % 3U;
      if (remainder == 2U) {
        dispatch_error(kAlreadyMaxMessage);
        result = 0U;
        break;
      }

      index = hooks.action_record_index(unit, nullptr);
      record_address = kActionRecordBase + index * kActionRecordStride;
      const auto* const level_record = native_pointer(record_address);
      const auto level = hooks.action_level(level_record, nullptr);
      const auto threshold = (remainder + 1U) * 15U;
      if (level < threshold) {
        dispatch_error(kNextLevelMessage, threshold);
        result = 0U;
      }
      break;
    }
    default:
      break;
  }

  return result;
}

}  // namespace caocao::native
