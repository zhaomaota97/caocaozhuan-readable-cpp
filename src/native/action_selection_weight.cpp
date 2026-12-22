#include <caocao/native/action_selection_weight.hpp>

#include <caocao/native/action_records.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kClassRecords = 0x004AF4C0U;
constexpr std::uint32_t kUnitRecords = 0x004B2C50U;
constexpr std::uint32_t kActionRecords = 0x004A1B68U;

std::uint32_t load_u32(const std::uint8_t* address) noexcept {
  return static_cast<std::uint32_t>(address[0]) |
         (static_cast<std::uint32_t>(address[1]) << 8U) |
         (static_cast<std::uint32_t>(address[2]) << 16U) |
         (static_cast<std::uint32_t>(address[3]) << 24U);
}

const void* fixed_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address));
}

std::uint8_t default_record_byte(const void* record) noexcept {
  return record_byte_2c(static_cast<const std::uint8_t*>(record));
}

const ActionSelectionWeightDependencies kDefaultDependencies = {
    &default_record_byte,
    &field_u32_add_available_actions,
    &field_u8_default_action_state,
    &byte_is_zero,
    &action_score_with_floor,
};

ActionSelectionWeightDependencies dependencies = kDefaultDependencies;

const void* unit_record(const std::uint8_t* object) noexcept {
  return fixed_pointer(
      kUnitRecords + static_cast<std::uint32_t>(object[0x0CU]) * 0x24U);
}

const void* selected_action_record(std::uint32_t identity) noexcept {
  return fixed_pointer(
      kActionRecords + static_cast<std::uint32_t>(identity * 0x48U));
}

}  // namespace

ActionSelectionWeightDependencies&
action_selection_weight_dependencies() noexcept {
  return dependencies;
}

void reset_action_selection_weight_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall action_selection_weight(
    const std::uint8_t* object, void*,
    std::uint32_t slot_index) noexcept {
  auto& hooks = action_selection_weight_dependencies();
  const auto acting_action = fixed_pointer(load_u32(object + 4U));
  const auto acting = static_cast<std::uint32_t>(
      hooks.record_byte(acting_action));
  const auto selected_unit = unit_record(object);
  const auto first_identity = hooks.unit_identity(selected_unit);
  const auto selected = static_cast<std::uint32_t>(
      hooks.record_byte(selected_action_record(first_identity)));
  const auto unit_class = hooks.class_byte_action_condition_weight_dependencies(fixed_pointer(
      kClassRecords + static_cast<std::uint32_t>(object[0]) * 0x46U));
  if (hooks.unit_predicate(selected_unit) == 0U) return 0U;

  std::uint32_t weight = 0U;
  if (unit_class == 0U &&
      load_u32(object + 0x84U + (slot_index & 0xFFU) * 4U) != 0U) {
    weight = selected > acting ? 3U : 4U;
  }

  const auto second_identity = hooks.unit_identity(selected_unit);
  const auto score = static_cast<std::uint32_t>(
      hooks.score_action_selection_weight_dependencies(selected_action_record(second_identity), nullptr));
  return ((score & 0xFFU) * weight) / 10U;
}

}  // namespace caocao::native
