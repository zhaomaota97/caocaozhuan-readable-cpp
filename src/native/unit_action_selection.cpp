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
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/startup_title_scene.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>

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
  return pointer_self(object);
}

std::uint8_t __fastcall default_unit_status(
    const void* record, void*) noexcept {
  return field_u8_default_unit_status(record);
}

const std::uint8_t* __fastcall default_coordinate(
    const void* record, void*) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      pointer_offset_default_coordinates(record));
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
      map_container_data()) + byte_offset;
}

void __cdecl default_fill_bytes(
    std::uint8_t* output, std::uint32_t count,
    std::uint32_t value) noexcept {
  fill_u32(output, count, value);
}

std::uint8_t __fastcall default_expand_range(
    const void* record, void*, const std::uint8_t* coordinates,
    std::uint32_t mode, std::uint8_t flags,
    std::uint8_t blocked) noexcept {
  return action_expand_range_shape(
      record, nullptr, coordinates, mode, flags, blocked);
}

void __fastcall default_set_outline(
    void*, void*, std::uint32_t packed_position, std::uint32_t pattern,
    std::uint32_t include_center) noexcept {
  set_map_outline(
      static_cast<MapOutlineState*>(window_layout_object()),
      nullptr, packed_position, pattern, include_center);
}

void __fastcall default_prepare_camera(void* object, void*) noexcept {
  prepare_map_origin_motion(object, nullptr);
}

void __fastcall default_refresh_map(void* object, void*) noexcept {
  refresh_map_region_default_refresh_map(object, nullptr);
}

std::uint32_t __cdecl default_run_title_action(
    std::uint32_t mode, const std::uint32_t* argument) noexcept {
  return execute_title_menu_action(mode, argument);
}

std::uint8_t __fastcall default_special_class(
    const void* record, void*) noexcept {
  return action_record_special_class_discarded(
      static_cast<const std::uint32_t*>(record));
}

std::uint8_t __fastcall default_class_record_byte(
    const void* record, void*) noexcept {
  return field_u8_default_branch(record);
}

const std::uint8_t* __fastcall default_select_interaction(
    void* object, void*, std::uint8_t mode,
    std::uint8_t selected_index) noexcept {
  return select_map_interaction(
      object, nullptr, mode, selected_index);
}

void __cdecl default_pump_message() noexcept {
  pump_window_message();
}

std::uint8_t __cdecl default_occupant(
    const std::uint8_t* coordinates) noexcept {
  return action_occupant_at_tile(coordinates);
}

void __fastcall default_play_sound(
    void*, std::int32_t sound, std::int32_t restart) noexcept {
  play_sound_reset(
      reinterpret_cast<DirectSoundState*>(fixed_global_sound_state()),
      sound, restart);
}

std::uint8_t __fastcall default_identity_group(
    const void* record, void*) noexcept {
  return record_byte_04_is_below_23(
      static_cast<const std::uint8_t*>(record)) ? 1U : 0U;
}

void __cdecl default_wait_for_interaction_end() noexcept {
  wait_for_cursor_interaction_end();
}

constexpr UnitActionSelectionDependencies kDefaultDependencies = {
    &default_initialize,
    &default_unit_status,
    &global_byte_default_global_flags,
    &global_byte_default_result,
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
    &update_game_window_cursor,
};

UnitActionSelectionDependencies dependencies = kDefaultDependencies;

std::uintptr_t expand_failure_prompt(bool group_mode) noexcept {
  return group_mode ? kExpandFailureGroup : kExpandFailureOther;
}

std::uintptr_t identity_error_prompt(bool group_mode) noexcept {
  return group_mode ? kInvalidTargetGroup : kInvalidTargetOther;
}

std::uint32_t run_title_message(
    UnitActionSelectionDependencies& hooks, std::uint32_t mode,
    std::uintptr_t text) noexcept {
  const std::array<std::uint32_t, 1> arguments = {
      static_cast<std::uint32_t>(text),
  };
  return hooks.run_title_action(mode, arguments.data());
}

std::uint8_t* marker_cell(
    UnitActionSelectionDependencies& hooks,
    std::uint8_t x, std::uint8_t y) noexcept {
  const auto offset = kMarkerBaseOffset + static_cast<std::uint32_t>(x) +
      static_cast<std::uint32_t>(y) *
          static_cast<std::uint32_t>(global_state_snapshot().value_default_map_width);
  return hooks.lookup_container_render_map_region(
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

std::uint8_t __fastcall select_unit_action(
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

  (void)hooks.initialize_select_unit_action(selection_coordinate.data());
  (void)hooks.initialize_select_unit_action(range_coordinate.data());

  const void* const unit = differential_unit_record(unit_index);
  if (hooks.unit_status(unit, nullptr) != 7U &&
      (hooks.global_flags() & 4U) == 0U) {
    return hooks.default_result();
  }

  if (interaction_mode == 3U || interaction_mode == 4U) {
    group_mode = true;
  }

  (void)hooks.copy_coordinates(
      range_coordinate.data(), nullptr,
      hooks.coordinate_action_restore_unit_dependencies(unit, nullptr));

  auto* const marker = marker_cell(hooks, 0U, 0U);
  hooks.fill_bytes_unit_action_selection_dependencies(marker, kMarkerByteCount, 0xFFU);

  result = hooks.expand_range(
      unit, nullptr, range_coordinate.data(), range_mode,
      group_mode ? 1U : 0U, 0U);

  if (range_mode != 0xFFU) {
    const auto packed = static_cast<std::uint32_t>(range_coordinate[0]) |
        (static_cast<std::uint32_t>(range_coordinate[1]) << 8U);
    hooks.set_outline(
        window_layout_object(), nullptr, packed, range_mode,
        group_mode ? 1U : 0U);
  }

  hooks.refresh_map_select_unit_action(object, nullptr);
  set_map_selection_unit_index(unit_index);

  if (result == 0xFFU) {
    (void)run_title_message(
        hooks, 2U, expand_failure_prompt(group_mode));
    selecting = 0U;
  }

  auto* const object_bytes = static_cast<std::uint8_t*>(object);
  if (interaction_mode == 1U) {
    object_bytes[kActionByteOffset] =
        hooks.special_class_unit_action_selection_dependencies(unit, nullptr);
  } else if (interaction_mode == 2U || interaction_mode == 3U) {
    std::size_t table_bytes = 0U;
    auto* const class_table =
        differential_action_equipment_table(table_bytes);
    const auto offset = static_cast<std::size_t>(class_index) *
        kClassRecordStride;
    object_bytes[kActionByteOffset] =
        hooks.class_record_byte(class_table + offset, nullptr);
  }

  if (readable_runtime_trace_enabled()) {
    std::cerr << "unit-action-selection ready unit="
              << static_cast<unsigned int>(unit_index)
              << " range=" << static_cast<unsigned int>(range_mode)
              << " interaction="
              << static_cast<unsigned int>(interaction_mode)
              << " class=" << static_cast<unsigned int>(class_index)
              << " expand=" << static_cast<unsigned int>(result)
              << std::endl;
    for (std::uint32_t candidate = 0U; candidate < 0x73U; ++candidate) {
      const auto* const candidate_record = differential_unit_record(candidate);
      // The recovered unit health and resource accessors expose the
      // authoritative 32-bit fields at record offsets +0x10 and +0x14. The
      // older 16-bit reads at +0x02/+0x04 were display/table data and made
      // live enemies appear dead to the acceptance driver.
      std::uint32_t candidate_hp = 0U;
      std::uint32_t candidate_resource = 0U;
      std::memcpy(
          &candidate_hp, candidate_record + 0x10U, sizeof(candidate_hp));
      std::memcpy(
          &candidate_resource, candidate_record + 0x14U,
          sizeof(candidate_resource));
      std::cerr << "unit-status-snapshot unit=" << candidate
                << " hp=" << candidate_hp
                << " resource=" << candidate_resource
                << " status=" << static_cast<unsigned int>(candidate_record[0x0E])
                << " flags=" << static_cast<unsigned int>(candidate_record[0x1E])
                << " complete="
                << static_cast<unsigned int>(candidate_record[0x0D])
                << std::endl;
    }
  }
  while (selecting != 0U) {
    const auto* const selected = hooks.select_interaction(
        object, nullptr, interaction_mode, class_index);
    (void)hooks.copy_coordinates(
        selection_coordinate.data(), nullptr, selected);
    if (readable_runtime_trace_enabled()) {
      std::cerr << "unit-action-selection click unit="
                << static_cast<unsigned int>(unit_index)
                << " coordinate="
                << static_cast<unsigned int>(selection_coordinate[0]) << ','
                << static_cast<unsigned int>(selection_coordinate[1])
                << std::endl;
    }
    hooks.pump_message();

    if (selection_coordinate[0] == 0xFFU) {
      selecting = 0U;
      result = 0xFFU;
      break;
    }

    auto* const cell = marker_cell(
        hooks, selection_coordinate[0], selection_coordinate[1]);
    if (*cell == 0xFFU) {
      if (readable_runtime_trace_enabled()) {
        std::cerr << "unit-action-selection reject=cell unit="
                  << static_cast<unsigned int>(unit_index) << std::endl;
      }
      hooks.play_sound(
          reinterpret_cast<void*>(fixed_global_sound_state()), 2, 1);
      (void)run_title_message(hooks, 2U, kInvalidCell);
      continue;
    }

    const auto occupant = hooks.occupant(
        selection_coordinate.data());
    result = occupant;
    if (occupant == 0xFFU) continue;

    const auto selected_group = hooks.identity_group(unit, nullptr) != 0U;
    const auto target = differential_unit_record(occupant);
    const auto target_group = hooks.identity_group(target, nullptr) != 0U;
    const bool groups_match = selected_group == target_group;
    if ((!group_mode && groups_match) || (group_mode && !groups_match)) {
      if (readable_runtime_trace_enabled()) {
        std::cerr << "unit-action-selection reject=group unit="
                  << static_cast<unsigned int>(unit_index)
                  << " target=" << static_cast<unsigned int>(occupant)
                  << std::endl;
      }
      hooks.play_sound(
          reinterpret_cast<void*>(fixed_global_sound_state()), 2, 1);
      (void)run_title_message(hooks, 2U, identity_error_prompt(group_mode));
      result = 0xFFU;
      continue;
    }
    if (readable_runtime_trace_enabled()) {
      std::cerr << "unit-action-selection accepted unit="
                << static_cast<unsigned int>(unit_index)
                << " target=" << static_cast<unsigned int>(occupant)
                << std::endl;
    }
    selecting = 0U;
  }

  const auto packed = static_cast<std::uint32_t>(range_coordinate[0]) |
      (static_cast<std::uint32_t>(range_coordinate[1]) << 8U);
  hooks.set_outline(
      window_layout_object(), nullptr, packed, 0xFFU, 0U);
  hooks.prepare_camera(object, nullptr);
  hooks.refresh_map_select_unit_action(object, nullptr);

  if (result == 0xFFU) {
    hooks.play_sound(
        reinterpret_cast<void*>(fixed_global_sound_state()), 1, 1);
    hooks.wait_for_interaction_end();
  }

  object_bytes[kActionByteOffset] = 0U;
  const std::uint32_t zero = 0U;
  std::memcpy(
      object_bytes + kInteractionDwordOffset, &zero, sizeof(zero));
  hooks.update_cursor_write_state_stream(0);
  return result;
}

}  // namespace caocao::native
