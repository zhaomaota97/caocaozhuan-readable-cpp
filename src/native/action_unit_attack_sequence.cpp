#include <caocao/native/action_unit_attack_sequence.hpp>

#include <caocao/native/action_display_delta.hpp>
#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_unit_card_draw.hpp>
#include <caocao/native/action_unit_image_effect.hpp>
#include <caocao/native/action_upgrade_requirement.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/unit_action_selection.hpp>

#include <cstddef>
#include <cstdint>
#include <iostream>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMap = 0x004B4250U;
constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uintptr_t kActionRecords = 0x004A1B68U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(object) + offset;
  return static_cast<std::uint32_t>(bytes[0]) |
      (static_cast<std::uint32_t>(bytes[1]) << 8U) |
      (static_cast<std::uint32_t>(bytes[2]) << 16U) |
      (static_cast<std::uint32_t>(bytes[3]) << 24U);
}

void store_u32(void* object, std::size_t offset, std::uintptr_t value) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object) + offset;
  bytes[0] = static_cast<std::uint8_t>(value);
  bytes[1] = static_cast<std::uint8_t>(value >> 8U);
  bytes[2] = static_cast<std::uint8_t>(value >> 16U);
  bytes[3] = static_cast<std::uint8_t>(value >> 24U);
}

void* pointer_from(std::uintptr_t value) noexcept {
  return reinterpret_cast<void*>(value);
}

std::uint8_t __fastcall default_select_attack_action(
    void* map, void*, std::uint8_t unit, std::uint8_t interaction_mode,
    std::uint8_t range_mode, std::uint8_t class_index) noexcept {
  return select_unit_action(
      map, nullptr, unit, range_mode, interaction_mode, class_index);
}

std::uint32_t __fastcall default_action_class(
    const void* unit_record, void*) noexcept {
  return field_u32_add_available_actions(unit_record);
}

std::uint32_t __cdecl default_availability(
    std::uint32_t sound, std::uint32_t unit,
    std::int32_t suppress_errors) noexcept {
  return upgrade_action_availability(sound, unit, suppress_errors);
}

std::uint32_t __fastcall default_display_delta(
    const void* object, void*, std::uint32_t item_index) noexcept {
  return action_display_delta(object, nullptr, item_index);
}

void __fastcall default_show_effect(
    void* object, void*, std::int8_t effect) noexcept {
  show_action_unit_image_effect(object, nullptr, effect);
}

std::uintptr_t __fastcall default_record_coordinates(
    const void* record, void*) noexcept {
  return pointer_offset_default_coordinates(record);
}

std::uint8_t* __fastcall default_copy_coordinates(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  return copy_record_prefix(destination, source);
}

void __fastcall default_follow_unit(
    void* map, void*, std::uint8_t x, std::uint8_t y,
    std::uint32_t unit) noexcept {
  follow_map_unit(map, nullptr, x, y, unit);
}

void __cdecl default_draw_action_card(
    std::uint32_t unit, std::uint32_t mode, std::int32_t attack_delta,
    std::int32_t movement_delta, std::uint32_t secondary_delta,
    std::uint32_t first_extra, std::uint32_t second_extra,
    std::int32_t delayed) noexcept {
  draw_action_unit_card(
      unit, mode, attack_delta, movement_delta, secondary_delta,
      first_extra, second_extra, delayed);
}

std::uint32_t __fastcall default_current_attack(
    const void* record, void*) noexcept {
  return field_u32_default_attack_value(record);
}

void __fastcall default_apply_attack_limit(
    std::uint32_t* record, void*, std::uint32_t limit) noexcept {
  action_record_apply_score_cap_500(record, nullptr, limit);
}

constexpr ActionUnitAttackSequenceDependencies kDefaultDependencies = {
    &default_select_attack_action,
    &default_action_class,
    &default_availability,
    &default_display_delta,
    &default_show_effect,
    &default_record_coordinates,
    &default_copy_coordinates,
    &default_follow_unit,
    &default_draw_action_card,
    &default_current_attack,
    &default_apply_attack_limit,
};

ActionUnitAttackSequenceDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionUnitAttackSequenceDependencies&
action_unit_attack_sequence_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_attack_sequence_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall resolve_action_unit_attack(
    void* object, void*, std::int32_t mode) noexcept {
  auto& hooks = action_unit_attack_sequence_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(object);
  if (mode == 0) {
    bytes[3] = bytes[2];
    store_u32(object, 0x08U, load_u32(object, 0x04U));
    store_u32(object, 0x10U, load_u32(object, 0x0CU));
  } else {
    bytes[3] = hooks.select_attack_action(
        pointer_from(kMap), nullptr, bytes[2], bytes[0x18U], 4U, bytes[0]);
    if (bytes[3] == 0xFFU) return;

    const auto unit_record = kUnitRecords +
        static_cast<std::uint32_t>(bytes[3]) * kUnitRecordStride;
    store_u32(object, 0x08U, unit_record);
    const auto action_class = hooks.action_class(
        pointer_from(unit_record), nullptr);
    store_u32(object, 0x10U, kActionRecords +
        action_class * kActionRecordStride);
  }

  if (hooks.check_availability(bytes[0], bytes[3], 0) == 0U) return;

  auto* const unit_record = pointer_from(load_u32(object, 0x08U));
  const auto delta = hooks.display_delta(unit_record, nullptr, bytes[0]);
  hooks.show_effect(object, nullptr, -1);
  const auto* const coordinates = reinterpret_cast<const std::uint8_t*>(
      hooks.record_coordinates(unit_record, nullptr));
  hooks.copy_coordinates(bytes + 0x19U, nullptr, coordinates);
  hooks.follow_unit(pointer_from(kMap), nullptr, bytes[0x19U], bytes[0x1AU],
                    bytes[2]);
  hooks.draw_action_card(
      bytes[3], bytes[2], static_cast<std::int32_t>(0U - delta),
      0, 0U, 0U, 0U, 1);
  const auto before = hooks.current_attack(unit_record, nullptr);
  const auto total = before + delta;
  hooks.apply_attack_limit(
      static_cast<std::uint32_t*>(unit_record), nullptr, total);
  if (readable_runtime_trace_enabled()) {
    const auto after = hooks.current_attack(unit_record, nullptr);
    std::cerr << "action-unit-attack-score attacker="
              << static_cast<unsigned int>(bytes[2])
              << " target=" << static_cast<unsigned int>(bytes[3])
              << " before=" << before << " delta=" << delta
              << " after=" << after << std::endl;
  }
}

}  // namespace caocao::native
