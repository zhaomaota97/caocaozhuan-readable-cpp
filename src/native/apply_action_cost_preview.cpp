#include <caocao/native/apply_action_cost_preview.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/action_unit_card_draw.hpp>
#include <caocao/native/action_value_display.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/record_validation.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionClassRowBase = 0x004AF4C0U;
constexpr std::uint32_t kActionClassRowStride = 0x46U;
constexpr std::uintptr_t kMapState = 0x004B4250U;
constexpr std::uint32_t kEquipmentSpeedMarker = 0x31U;

template <typename T>
T load_value(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t signed_value(std::uint32_t value) noexcept {
  std::int32_t result = 0;
  std::memcpy(&result, &value, sizeof(result));
  return result;
}

std::uint32_t negative_bits(std::uint32_t value) noexcept {
  return 0U - value;
}

std::uint8_t __fastcall default_entry_byte(
    const void* entry, void*) noexcept {
  return load_value<std::uint8_t>(entry, 0x0EU);
}

std::uint32_t __fastcall default_marker(
    const void* record, void* unused_edx, std::uint32_t marker) noexcept {
  return record_has_marker(
      const_cast<void*>(record), unused_edx, static_cast<std::int32_t>(marker));
}

std::uint8_t __fastcall default_divisor(
    const void* record, void* unused_edx, std::uint32_t marker) noexcept {
  return record_marker_value(
      const_cast<void*>(record), unused_edx, static_cast<std::int32_t>(marker));
}

std::uint32_t __fastcall default_unit_attack(
    const void* unit, void*) noexcept {
  return load_value<std::uint32_t>(unit, 0x10U);
}

std::uint32_t __fastcall default_unit_movement(
    const void* unit, void*) noexcept {
  return load_value<std::uint32_t>(unit, 0x14U);
}

std::uint8_t __fastcall default_action_digit(
    const void* action, void*) noexcept {
  return load_value<std::uint8_t>(action, 0x2DU);
}

std::uint32_t __fastcall default_unit_action(
    const void* unit, void*) noexcept {
  return field_u32_add_available_actions(unit);
}

void __fastcall default_apply_attack_cap(
    std::uint32_t* unit, void*, std::uint32_t limit) noexcept {
  action_record_apply_score_cap_500(unit, nullptr, limit);
}

void __fastcall default_set_action_digit(
    void* action, void*, std::uint32_t value,
    std::int32_t refresh) noexcept {
  set_action_digit(action, nullptr, value, refresh);
}

void __fastcall default_set_action_secondary_digit(
    void* action, void*, std::uint32_t mode,
    std::int32_t value) noexcept {
  set_action_secondary_digit(action, nullptr, mode, value);
}

void __fastcall default_apply_movement_cap(
    std::uint32_t* unit, void*, std::uint32_t limit) noexcept {
  action_record_apply_score_cap(unit, nullptr, limit);
}

void __fastcall default_align_camera(
    void* map, void*, std::uint32_t unit, std::uint32_t mode) noexcept {
  align_camera_to_unit(map, nullptr, unit, mode);
}

constexpr ActionCostPreviewDependencies kDefaultDependencies = {
    &default_entry_byte,
    &default_marker,
    &default_divisor,
    &action_score_limit_500,
    &action_score_limit_250,
    &default_unit_attack,
    &default_unit_movement,
    &draw_action_unit_card,
    &default_apply_attack_cap,
    &default_apply_movement_cap,
    &default_set_action_digit,
    &default_set_action_secondary_digit,
    &default_unit_action,
    &toggle_action_selection,
    &default_align_camera,
};

ActionCostPreviewDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionCostPreviewDependencies&
action_cost_preview_dependencies() noexcept {
  return dependencies;
}

void reset_action_cost_preview_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall apply_action_cost_preview(
    void* object, void*) noexcept {
  if (load_value<std::uint32_t>(object, 0x4ACU) == 0U) return;

  auto& hooks = dependencies;
  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  const auto action_class = bytes[0x00U];
  const auto source = bytes[0x01U];
  auto* const action = load_value<void*>(object, 0x04U);
  auto* const unit = load_value<void*>(object, 0x08U);
  const auto* const class_row = reinterpret_cast<const void*>(
      kActionClassRowBase +
      static_cast<std::uint32_t>(action_class) * kActionClassRowStride);

  auto scaled_speed = static_cast<std::uint32_t>(
      hooks.entry_byte(class_row, nullptr));
  if (hooks.has_marker(action, nullptr, kEquipmentSpeedMarker) != 0U) {
    const auto divisor = hooks.marker_divisor(
        action, nullptr, kEquipmentSpeedMarker);
    scaled_speed = static_cast<std::uint32_t>(
        signed_value(scaled_speed) / signed_value(divisor));
  }

  const auto movement = hooks.unit_movement(unit, nullptr);
  const auto movement_remainder =
      scaled_speed < movement ? movement - scaled_speed : 0U;
  std::uint32_t attack_delta = 0U;
  std::uint32_t movement_update = movement_remainder;
  std::uint32_t movement_delta = negative_bits(scaled_speed);

  if (action_class == 0x14U) {
    const auto first_score = hooks.action_score_500(action, nullptr);
    const auto first_attack = hooks.unit_attack(unit, nullptr);
    const auto first = first_score - first_attack;
    const auto clamp = load_value<std::uint32_t>(object, 0x84U);
    if (signed_value(clamp) < signed_value(first)) {
      attack_delta = clamp;
    } else {
      const auto repeated_score = hooks.action_score_500(action, nullptr);
      const auto repeated_attack = hooks.unit_attack(unit, nullptr);
      attack_delta = repeated_score - repeated_attack;
    }
  } else if (action_class == 0x16U) {
    const auto first = hooks.action_score_250(action, nullptr) -
        movement_remainder;
    const auto clamp = load_value<std::uint32_t>(object, 0x84U);
    const auto selected = signed_value(clamp) < signed_value(first)
        ? clamp
        : hooks.action_score_250(action, nullptr) - movement_remainder;
    movement_delta = selected - scaled_speed;
    movement_update = movement_remainder + selected;
  }

  hooks.align_camera(reinterpret_cast<void*>(kMapState), nullptr,
                     static_cast<std::uint32_t>(source), 1U);
  hooks.draw_card(
      static_cast<std::uint32_t>(source), bytes[0x0CU],
      signed_value(negative_bits(attack_delta)),
      signed_value(negative_bits(movement_delta)),
      load_value<std::uint32_t>(object, 0x2D0U),
      load_value<std::uint32_t>(object, 0x2D4U), 0U, 1);

  hooks.apply_attack_cap(
      reinterpret_cast<std::uint32_t*>(unit), nullptr,
      hooks.unit_attack(unit, nullptr) + attack_delta);
  hooks.apply_movement_cap(
      reinterpret_cast<std::uint32_t*>(unit), nullptr, movement_update);
  hooks.set_action_digit(
      action, nullptr,
      static_cast<std::uint32_t>(default_action_digit(action, nullptr)) +
          load_value<std::uint32_t>(object, 0x2D0U),
      1);
  hooks.set_action_secondary_digit(
      action, nullptr, 0U,
      static_cast<std::int32_t>(
          load_value<std::uint32_t>(object, 0x2D4U)));
  hooks.toggle_action_selection(hooks.unit_action(unit, nullptr));
}

}  // namespace caocao::native
