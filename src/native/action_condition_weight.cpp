#include <caocao/native/action_condition_weight.hpp>

#include <caocao/native/action_records.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kClassRecords = 0x004AF4C0U;
constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uintptr_t kActionRecords = 0x004A1B68U;

std::uint32_t load_u32(const std::uint8_t* address) noexcept {
  return static_cast<std::uint32_t>(address[0]) |
         (static_cast<std::uint32_t>(address[1]) << 8U) |
         (static_cast<std::uint32_t>(address[2]) << 16U) |
         (static_cast<std::uint32_t>(address[3]) << 24U);
}

std::uint32_t load_pointer_value(const std::uint8_t* object) noexcept {
  return load_u32(object + 4U);
}

std::uint8_t default_action_byte(const void* action_record) noexcept {
  return record_triple_2e(
      static_cast<const std::uint8_t*>(action_record), 0U);
}

std::uint8_t default_record_byte(const void* record) noexcept {
  return record_byte_2c(static_cast<const std::uint8_t*>(record));
}

const ActionConditionWeightDependencies kDefaultDependencies = {
    &field_u8_default_action_state,
    &default_action_byte,
    &action_condition_class,
    &default_record_byte,
    &field_u32_add_available_actions,
    &action_score_with_floor,
};

ActionConditionWeightDependencies dependencies = kDefaultDependencies;

const void* fixed_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address));
}

}  // namespace

ActionConditionWeightDependencies&
action_condition_weight_dependencies() noexcept {
  return dependencies;
}

void reset_action_condition_weight_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall action_condition_weight(
    const std::uint8_t* object, void*) noexcept {
  auto& hooks = action_condition_weight_dependencies();
  const auto action_type = object[0];
  const auto unit_class = hooks.class_byte_action_condition_weight_dependencies(fixed_pointer(
      static_cast<std::uint32_t>(kClassRecords) + action_type * 0x46U));
  if (load_u32(object + 0x4A8U) == 0U) return 0U;

  const auto action_record = fixed_pointer(load_pointer_value(object));
  const auto entry_index = hooks.action_byte_action_condition_weight_dependencies(action_record);
  const auto condition = hooks.condition_class(entry_index);
  if ((condition & 0xFFU) != 2U) return 0U;

  std::uint32_t weight = 0U;
  if (unit_class < 2U) {
    const auto acting = static_cast<std::uint32_t>(
        hooks.record_byte(action_record));
    const auto unit_record = fixed_pointer(
        static_cast<std::uint32_t>(kUnitRecords) + object[0x0C] * 0x24U);
    const auto unit_index = hooks.action_identity(unit_record);
    const auto selected_record = fixed_pointer(
        static_cast<std::uint32_t>(kActionRecords) +
        static_cast<std::uint32_t>(unit_index * 0x48U));
    const auto selected = static_cast<std::uint32_t>(
        hooks.record_byte(selected_record));
    weight = acting > selected ? 2U : 3U;
  } else if (unit_class == 2U) {
    weight = 3U;
  }
  const auto score = static_cast<std::uint32_t>(
      hooks.action_score_action_condition_weight_dependencies(action_record, const_cast<std::uint8_t*>(object)));
  return ((score & 0xFFU) * weight) / 10U;
}

}  // namespace caocao::native
