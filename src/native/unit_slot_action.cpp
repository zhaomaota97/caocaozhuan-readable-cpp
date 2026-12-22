#include <caocao/native/unit_slot_action.hpp>

#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/action_upgrade_requirement.hpp>
#include <caocao/native/action_value_display.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/unit_action_selection.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint8_t kInvalidUnit = 0xFFU;

std::uint8_t __fastcall default_select_unit(
    void* window_state, void* unused_edx, std::uint32_t unit_argument,
    std::uint32_t range_argument, std::uint32_t interaction_argument,
    std::uint32_t class_argument) noexcept {
  return select_unit_action_45533d(
      window_state, unused_edx, static_cast<std::uint8_t>(unit_argument),
      static_cast<std::uint8_t>(range_argument),
      static_cast<std::uint8_t>(interaction_argument),
      static_cast<std::uint8_t>(class_argument));
}

std::uint32_t __fastcall default_action_record_index(
    const void* unit_record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_45f670(unit_record);
}

void __fastcall default_render_effect(
    void* object, void* unused_edx, char effect) noexcept {
  using Entry = void(__fastcall*)(void*, void*, char);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0041C762U))(
      object, unused_edx, effect);
}

std::uint8_t __fastcall default_action_record_state(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return record_byte_2d(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_item_value(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_41dd70(record);
}

void __fastcall default_apply_attack_limit(
    std::uint8_t* unit_record, void* context, std::uint32_t limit) noexcept {
  action_record_apply_score_cap_500_43f6cd(
      reinterpret_cast<std::uint32_t*>(unit_record), context, limit);
}

void __fastcall default_apply_movement_limit(
    std::uint8_t* unit_record, void* context, std::uint32_t limit) noexcept {
  action_record_apply_score_cap_43f70e(
      reinterpret_cast<std::uint32_t*>(unit_record), context, limit);
}

constexpr UnitSlotActionDependencies kDefaultDependencies = {
    &default_select_unit,
    &default_action_record_index,
    &upgrade_action_availability_41c4e9,
    &default_render_effect,
    &default_action_record_state,
    &default_item_value,
    &set_action_digit_408950,
    &action_score_limit_500_40721b,
    &default_apply_attack_limit,
    &action_score_limit_250_40724a,
    &default_apply_movement_limit,
};

UnitSlotActionDependencies dependencies = kDefaultDependencies;

template <typename T>
T load_value(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

template <typename T>
void store_value(void* object, std::size_t offset, T value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

}  // namespace

UnitSlotActionDependencies& unit_slot_action_dependencies() noexcept {
  return dependencies;
}

void reset_unit_slot_action_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall prepare_unit_slot_action(void* object, void*) noexcept {
  auto& hooks = dependencies;
  const auto object_bits = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object));
  const auto preserved_bits = object_bits & 0xFFFFFF00U;

  const auto selected_unit = hooks.select_unit(
      window_layout_object_4b4250(), nullptr,
      preserved_bits | load_value<std::uint8_t>(object, 2U),
      preserved_bits | load_value<std::uint8_t>(object, 0x18U), 4U,
      preserved_bits | load_value<std::uint8_t>(object, 0U));
  store_value<std::uint8_t>(object, 3U, selected_unit);
  if (selected_unit == kInvalidUnit) return;

  auto* const unit_record = differential_unit_record_4b2c50(selected_unit);
  store_value<const std::uint8_t*>(object, 8U, unit_record);

  const auto action_index = hooks.action_record_index(unit_record, nullptr);
  auto* const action_record = differential_action_record_4a1b68(action_index);
  store_value<const std::uint8_t*>(object, 0x10U, action_record);

  if (hooks.check_availability(
          preserved_bits | load_value<std::uint8_t>(object, 0U),
          selected_unit, 0) == 0U) {
    return;
  }

  hooks.render_effect(object, nullptr, static_cast<char>(0xFFU));

  const auto action_state = hooks.action_record_state(action_record, nullptr);
  const auto item_value = hooks.item_value(
      load_value<const void*>(object, 0x14U), nullptr);
  const auto digit = static_cast<std::uint32_t>(action_state) + item_value;
  hooks.set_action_digit(action_record, nullptr, digit, 1);

  const auto attack_limit = hooks.score_limit_500(action_record, nullptr);
  hooks.apply_attack_limit(unit_record, object, attack_limit);

  const auto movement_limit = hooks.score_limit_250(action_record, nullptr);
  hooks.apply_movement_limit(unit_record, nullptr, movement_limit);
}

}  // namespace caocao::native
