#include <caocao/native/action_unit_movement_sequence.hpp>

#include <caocao/native/action_display_delta.hpp>
#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_unit_card_draw.hpp>
#include <caocao/native/action_unit_image_effect.hpp>
#include <caocao/native/action_upgrade_requirement.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/unit_action_selection.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMap = 0x004B4250U;
constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;

void* pointer_from(std::uintptr_t value) noexcept {
  return reinterpret_cast<void*>(value);
}

void store_u32(void* object, std::size_t offset,
               std::uintptr_t value) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object) + offset;
  bytes[0] = static_cast<std::uint8_t>(value);
  bytes[1] = static_cast<std::uint8_t>(value >> 8U);
  bytes[2] = static_cast<std::uint8_t>(value >> 16U);
  bytes[3] = static_cast<std::uint8_t>(value >> 24U);
}

std::uint8_t __fastcall default_select_movement_action(
    void* map, void* unused_edx, std::uint8_t unit,
    std::uint8_t interaction_mode, std::uint8_t range_mode,
    std::uint8_t class_index) noexcept {
  (void)unused_edx;
  return select_unit_action(
      map, nullptr, unit, interaction_mode, range_mode, class_index);
}

std::uint32_t __cdecl default_availability(
    std::uint32_t item_index, std::uint32_t unit_index,
    std::int32_t suppress_errors) noexcept {
  return upgrade_action_availability(
      item_index, unit_index, suppress_errors);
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

std::uint32_t __fastcall default_current_movement(
    const void* record, void*) noexcept {
  return field_u32_default_movement_value(record);
}

void __fastcall default_apply_movement_limit(
    std::uint32_t* record, void*, std::uint32_t limit) noexcept {
  action_record_apply_score_cap(record, nullptr, limit);
}

constexpr ActionUnitMovementSequenceDependencies kDefaultDependencies = {
    &default_select_movement_action,
    &default_availability,
    &default_display_delta,
    &default_show_effect,
    &default_record_coordinates,
    &default_copy_coordinates,
    &default_follow_unit,
    &default_draw_action_card,
    &default_current_movement,
    &default_apply_movement_limit,
};

ActionUnitMovementSequenceDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionUnitMovementSequenceDependencies&
action_unit_movement_sequence_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_movement_sequence_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall resolve_action_unit_movement(
    void* object, void*) noexcept {
  auto& hooks = action_unit_movement_sequence_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(object);
  bytes[3] = hooks.select_movement_action(
      pointer_from(kMap), nullptr, bytes[2], bytes[0x18U], 4U, bytes[0]);
  if (bytes[3] == 0xFFU) return;

  const auto unit_record = kUnitRecords +
      static_cast<std::uint32_t>(bytes[3]) * kUnitRecordStride;
  store_u32(object, 0x08U, unit_record);
  if (hooks.check_availability(bytes[0], bytes[3], 0) == 0U) return;

  auto* const selected_unit = pointer_from(unit_record);
  const auto delta = hooks.display_delta(
      selected_unit, nullptr, bytes[0]);
  const auto delta_byte = static_cast<std::uint8_t>(delta);
  hooks.show_effect(object, nullptr, -1);
  const auto* const coordinates = reinterpret_cast<const std::uint8_t*>(
      hooks.record_coordinates(selected_unit, nullptr));
  hooks.copy_coordinates(bytes + 0x19U, nullptr, coordinates);
  hooks.follow_unit(pointer_from(kMap), nullptr, bytes[0x19U], bytes[0x1AU],
                    bytes[2]);
  hooks.draw_action_card(
      bytes[3], bytes[2], 0,
      static_cast<std::int32_t>(0U - delta_byte),
      0U, 0U, 0U, 1);
  const auto total =
      hooks.current_movement(selected_unit, nullptr) + delta_byte;
  hooks.apply_movement_limit(
      static_cast<std::uint32_t*>(selected_unit), nullptr, total);
}

}  // namespace caocao::native
