#include <caocao/native/unit_action_selection.hpp>

#include <caocao/native/action_equipment_panel.hpp>
#include <caocao/native/action_record_state.hpp>
#include <caocao/native/action_tile_walk.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_origin_motion.hpp>
#include <caocao/native/map_outline.hpp>
#include <caocao/native/map_selection_interaction.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/startup_title_scene.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kMarkerBaseOffset = 0x12C0U;
constexpr std::uint32_t kMarkerByteCount = 0x640U;
constexpr std::uint32_t kClassRecordStride = 0x46U;
constexpr std::size_t kActionByteOffset = 0x61U;
constexpr std::size_t kInteractionDwordOffset = 0x1B78U;

constexpr std::uintptr_t kExpandFailureGroup = 0x0048E2FCU;
constexpr std::uintptr_t kExpandFailureOther = 0x0048E314U;
constexpr std::uintptr_t kInvalidTargetGroup = 0x0048E32CU;
constexpr std::uintptr_t kInvalidTargetOther = 0x0048E33CU;
constexpr std::uintptr_t kInvalidCell = 0x0048E350U;

std::uintptr_t __fastcall default_initialize(void* object) noexcept {
  return pointer_self_45f710(object);
}

std::uint8_t __fastcall default_unit_status(
    const void* record, void*) noexcept {
  return field_u8_425ad0(record);
}

const std::uint8_t* __fastcall default_coordinate(
    const void* record, void*) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      pointer_offset_403360(record));
}

std::uint8_t* __fastcall default_copy_coordinates(
    std::uint8_t* destination, void*,
    const std::uint8_t* source) noexcept {
  return copy_record_prefix(destination, source);
}

std::uint8_t* __fastcall default_lookup_container(
    void*, void*, std::uint32_t byte_offset, std::uint32_t,
    std::uint32_t) noexcept {
  return reinterpret_cast<std::uint8_t*>(
      map_container_data_4aeb38()) + byte_offset;
}

void __cdecl default_fill_bytes(
    std::uint8_t* output, std::uint32_t count,
    std::uint32_t value) noexcept {
  fill_u32_47fd13(output, count, value);
}

std::uint8_t __fastcall default_expand_range(
    const void* record, void*, const std::uint8_t* coordinates,
    std::uint32_t mode, std::uint8_t flags,
    std::uint8_t blocked) noexcept {
  return action_expand_range_shape_436586(
      record, nullptr, coordinates, mode, flags, blocked);
}

void __fastcall default_set_outline(
    void*, void*, std::uint32_t packed_position, std::uint32_t pattern,
    std::uint32_t include_center) noexcept {
  set_map_outline_4539dc(
      static_cast<MapOutlineState*>(window_layout_object_4b4250()),
      nullptr, packed_position, pattern, include_center);
}

void __fastcall default_prepare_camera(void* object, void*) noexcept {
  prepare_map_origin_motion_45461c(object, nullptr);
}

void __fastcall default_refresh_map(void* object, void*) noexcept {
  refresh_map_region_453b13(object, nullptr);
}

std::uint32_t __cdecl default_run_title_action(
    std::uint32_t mode, const std::uint32_t* argument) noexcept {
  return execute_title_menu_action_42f699(mode, argument);
}

std::uint8_t __fastcall default_special_class(
    const void* record, void*) noexcept {
  return action_record_special_class_discarded_43f917(
      static_cast<const std::uint32_t*>(record));
}

std::uint8_t __fastcall default_class_record_byte(
    const void* record, void*) noexcept {
  return field_u8_425b50(record);
}

const std::uint8_t* __fastcall default_select_interaction(
    void* object, void*, std::uint8_t mode,
    std::uint8_t selected_index) noexcept {
  return select_map_interaction_4541a9(
      object, nullptr, mode, selected_index);
}

void __cdecl default_pump_message() noexcept {
  pump_window_message_47eac4();
}

std::uint8_t __cdecl default_occupant(
    const std::uint8_t* coordinates) noexcept {
  return action_occupant_at_tile_435884(coordinates);
}

void __fastcall default_play_sound(
    void*, std::int32_t sound, std::int32_t restart) noexcept {
  play_sound_reset_47467a(
      reinterpret_cast<DirectSoundState*>(fixed_global_sound_state_4b69b0()),
      sound, restart);
}

std::uint8_t __fastcall default_identity_group(
    const void* record, void*) noexcept {
  return record_byte_04_is_below_23(
      static_cast<const std::uint8_t*>(record)) ? 1U : 0U;
}

void __cdecl default_wait_for_interaction_end() noexcept {
  wait_for_cursor_interaction_end_42c600();
}

constexpr UnitActionSelectionDependencies kDefaultDependencies = {
    &default_initialize,
    &default_unit_status,
    &global_byte_4b4230,
    &global_byte_4b2c28,
    &default_coordinate,
    &default_copy_coordinates,
    &default_lookup_container,
    &default_fill_bytes,
    &default_expand_range,
    &default_set_outline,
    &default_prepare_camera,
    &default_refresh_map,
    &default_run_title_action,
    &default_special_class,
    &default_class_record_byte,
    &default_select_interaction,
    &default_pump_message,
    &default_occupant,
    &default_play_sound,
    &default_identity_group,
    &default_wait_for_interaction_end,
    &update_game_window_cursor_42b81b,
};

UnitActionSelectionDependencies dependencies = kDefaultDependencies;

const std::uint32_t* expand_failure_prompt(bool group_mode) noexcept {
  return reinterpret_cast<const std::uint32_t*>(group_mode
      ? kExpandFailureGroup : kExpandFailureOther);
}

const std::uint32_t* identity_error_prompt(bool group_mode) noexcept {
  return reinterpret_cast<const std::uint32_t*>(group_mode
      ? kInvalidTargetGroup : kInvalidTargetOther);
}

std::uint8_t* marker_cell(
    UnitActionSelectionDependencies& hooks,
    std::uint8_t x, std::uint8_t y) noexcept {
  const auto offset = kMarkerBaseOffset + static_cast<std::uint32_t>(x) +
      static_cast<std::uint32_t>(y) *
          static_cast<std::uint32_t>(global_state_snapshot().value_4b422c);
  return hooks.lookup_container_47fa40(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004AEB38U)),
      nullptr, offset, 0U, 4U);
}

}  // namespace

UnitActionSelectionDependencies&
unit_action_selection_dependencies() noexcept {
  return dependencies;
}

void reset_unit_action_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __fastcall select_unit_action_45533d(
    void* object, void* unused_edx, std::uint8_t unit_index,
    std::uint8_t range_mode, std::uint8_t interaction_mode,
    std::uint8_t class_index) noexcept {
  (void)unused_edx;
  auto& hooks = unit_action_selection_dependencies();

  std::uint32_t selecting = 1U;
  bool group_mode = false;
  std::uint8_t result = 0xFFU;
  std::array<std::uint8_t, 2> selection_coordinate{};
  std::array<std::uint8_t, 2> range_coordinate{};

  (void)hooks.initialize_45f710(selection_coordinate.data());
  (void)hooks.initialize_45f710(range_coordinate.data());

  const void* const unit = differential_unit_record_4b2c50(unit_index);
  if (hooks.unit_status_425ad0(unit, nullptr) != 7U &&
      (hooks.global_flags_4b4230() & 4U) == 0U) {
    return hooks.default_result_4b2c28();
  }

  if (interaction_mode == 3U || interaction_mode == 4U) {
    group_mode = true;
  }

  (void)hooks.copy_coordinates_4065a0(
      range_coordinate.data(), nullptr,
      hooks.coordinate_403360(unit, nullptr));

  auto* const marker = marker_cell(hooks, 0U, 0U);
  hooks.fill_bytes_47fd13(marker, kMarkerByteCount, 0xFFU);

  result = hooks.expand_range_436586(
      unit, nullptr, range_coordinate.data(), range_mode,
      group_mode ? 1U : 0U, 0U);

  if (range_mode != 0xFFU) {
    const auto packed = static_cast<std::uint32_t>(range_coordinate[0]) |
        (static_cast<std::uint32_t>(range_coordinate[1]) << 8U);
    hooks.set_outline_4539dc(
        window_layout_object_4b4250(), nullptr, packed, range_mode,
        group_mode ? 1U : 0U);
  }

  hooks.refresh_map_453b13(object, nullptr);
  set_map_selection_unit_index_4b5dd8(unit_index);

  if (result == 0xFFU) {
    (void)hooks.run_title_action_42f699(
        2U, expand_failure_prompt(group_mode));
    selecting = 0U;
  }

  auto* const object_bytes = static_cast<std::uint8_t*>(object);
  if (interaction_mode == 1U) {
    object_bytes[kActionByteOffset] =
        hooks.special_class_43f917(unit, nullptr);
  } else if (interaction_mode == 2U || interaction_mode == 3U) {
    std::size_t table_bytes = 0U;
    auto* const class_table =
        differential_action_equipment_table_4af4c0(table_bytes);
    const auto offset = static_cast<std::size_t>(class_index) *
        kClassRecordStride;
    object_bytes[kActionByteOffset] =
        hooks.class_record_byte_425b50(class_table + offset, nullptr);
  }

  while (selecting != 0U) {
    const auto* const selected = hooks.select_interaction_4541a9(
        object, nullptr, interaction_mode, class_index);
    (void)hooks.copy_coordinates_4065a0(
        selection_coordinate.data(), nullptr, selected);
    hooks.pump_message_47eac4();

    if (selection_coordinate[0] == 0xFFU) {
      selecting = 0U;
      result = 0xFFU;
      break;
    }

    auto* const cell = marker_cell(
        hooks, selection_coordinate[0], selection_coordinate[1]);
    if (*cell == 0xFFU) {
      hooks.play_sound_47467a(
          reinterpret_cast<void*>(fixed_global_sound_state_4b69b0()), 2, 1);
      (void)hooks.run_title_action_42f699(
          2U, reinterpret_cast<const std::uint32_t*>(kInvalidCell));
      continue;
    }

    const auto occupant = hooks.occupant_435884(
        selection_coordinate.data());
    result = occupant;
    if (occupant == 0xFFU) continue;

    const auto selected_group = hooks.identity_group_406710(unit, nullptr) != 0U;
    const auto target = differential_unit_record_4b2c50(occupant);
    const auto target_group = hooks.identity_group_406710(target, nullptr) != 0U;
    const bool groups_match = selected_group == target_group;
    if ((!group_mode && groups_match) || (group_mode && !groups_match)) {
      hooks.play_sound_47467a(
          reinterpret_cast<void*>(fixed_global_sound_state_4b69b0()), 2, 1);
      (void)hooks.run_title_action_42f699(
          2U, identity_error_prompt(group_mode));
      result = 0xFFU;
      continue;
    }
    selecting = 0U;
  }

  const auto packed = static_cast<std::uint32_t>(range_coordinate[0]) |
      (static_cast<std::uint32_t>(range_coordinate[1]) << 8U);
  hooks.set_outline_4539dc(
      window_layout_object_4b4250(), nullptr, packed, 0xFFU, 0U);
  hooks.prepare_camera_45461c(object, nullptr);
  hooks.refresh_map_453b13(object, nullptr);

  if (result == 0xFFU) {
    hooks.play_sound_47467a(
        reinterpret_cast<void*>(fixed_global_sound_state_4b69b0()), 1, 1);
    hooks.wait_for_interaction_end_42c600();
  }

  object_bytes[kActionByteOffset] = 0U;
  const std::uint32_t zero = 0U;
  std::memcpy(
      object_bytes + kInteractionDwordOffset, &zero, sizeof(zero));
  hooks.update_cursor_42b81b(0);
  return result;
}

}  // namespace caocao::native
