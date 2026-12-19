#include <caocao/native/action_selection.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

namespace caocao::native {
namespace {

constexpr std::uint32_t kActionStateBase = 0x004AF4C0U;
constexpr std::uint32_t kActionStateStride = 0x46U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

using RawProjectedField = std::uint32_t(__fastcall*)(
    const void*, void*) noexcept;

const void* address_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address));
}

std::uint8_t __fastcall default_initial_branch_flag(
    const void* object, void*) noexcept {
  return field_u8_425b50(object);
}

std::uint32_t __fastcall default_projected_field(
    const void* object, void*) noexcept {
  return reinterpret_cast<RawProjectedField>(
      static_cast<std::uintptr_t>(0x0040721BU))(object, nullptr);
}

std::uint8_t __fastcall default_action_class_byte(
    const void* object, void*) noexcept {
  return record_byte_2b(static_cast<const std::uint8_t*>(object));
}

std::uint32_t __fastcall default_class_from_state(
    const void* object, void*) noexcept {
  return class_from_state_4077d0(object);
}

constexpr ActionSelectionDependencies kDefaultDependencies = {
    &default_initial_branch_flag,
    &default_projected_field,
    &default_action_class_byte,
    &default_class_from_state,
};

ActionSelectionDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionSelectionDependencies& action_selection_dependencies() noexcept {
  return dependencies;
}

void reset_action_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __cdecl action_initial_branch_439522(
    std::uint8_t action) noexcept {
  auto& hooks = action_selection_dependencies();
  const auto* const state_object = address_pointer(
      kActionStateBase + static_cast<std::uint32_t>(action) *
                             kActionStateStride);
  if (hooks.initial_branch_flag(state_object, nullptr) == 0U) return 0U;
  if (action < 0x27U || action > 0x39U) return 1U;
  return 2U;
}

std::uint8_t __fastcall action_is_affordable_43a1f4(
    const std::uint32_t* unit_record, void*) noexcept {
  auto& hooks = action_selection_dependencies();
  const auto action_index = unit_record[0];
  const auto* const action_record = address_pointer(
      kActionRecordBase + action_index * kActionRecordStride);
  const auto unit_value = unit_record[4];
  if (unit_value == 0U) return 0U;

  if (action_index < 0xAEU) {
    const auto projected = hooks.projected_field(action_record, nullptr);
    const auto threshold =
        static_cast<std::uint32_t>(projected << 1) / 5U;
    return threshold >= unit_value ? 1U : 0U;
  }

  const auto class_byte = hooks.action_class_byte(action_record, nullptr);
  if (class_byte != 0x31U &&
      hooks.class_from_state(action_record, nullptr) != 0x32U) {
    const auto projected = hooks.projected_field(action_record, nullptr);
    const auto threshold = projected / 5U;
    return threshold >= unit_value ? 1U : 0U;
  }
  return 0U;
}

}  // namespace caocao::native
