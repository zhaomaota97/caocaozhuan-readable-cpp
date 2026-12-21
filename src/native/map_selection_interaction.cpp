#include <caocao/native/map_selection_interaction.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_panel_main_render.hpp>
#include <caocao/native/cursor_field_refresh.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_cursor_position.hpp>
#include <caocao/native/map_interaction_state.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/simple_dialog_forwarders.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kExitCallback4544ce = 0x004544CEU;
constexpr std::uintptr_t kMapContainer4aeb38 = 0x004AEB38U;
constexpr std::uintptr_t kTiming4b1b18 = 0x004B1B18U;
constexpr std::uintptr_t kIncrementRecord4b3d08 = 0x004B3D08U;
constexpr std::uint32_t kMapCellBase = 0x12C0U;

std::uintptr_t __fastcall default_initialize_pair(void* object) noexcept {
  return pointer_self_45f710(object);
}

std::int32_t __cdecl default_register_exit(
    std::uint32_t callback) noexcept {
  return append_heap_vector_boolean_481100(callback);
}

std::intptr_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return get_send_message_entry()(window, message, wparam, lparam);
}

void __fastcall default_refresh_map_state(void* object, void*) noexcept {
  refresh_map_state_453e32(object, nullptr);
}

void __fastcall default_refresh_cursor(void* object, void*) noexcept {
  refresh_cursor_fields_453ea8(object, nullptr);
}

const std::uint8_t* __fastcall default_update_cursor(void* object) noexcept {
  return update_map_cursor_position_454003(object);
}

std::uint8_t* __fastcall default_copy_coordinates(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  return copy_record_prefix(destination, source);
}

std::uint8_t __cdecl default_occupant(
    const std::uint8_t* coordinate) noexcept {
  return action_occupant_at_tile_435884(coordinate);
}

std::uint32_t __cdecl default_interaction_code() noexcept {
  return cursor_interaction_code_42c56b();
}

void __cdecl default_pump_message() noexcept {
  pump_window_message_47eac4();
}

std::int32_t __fastcall default_map_interaction_state(
    void* object, void* unused_edx) noexcept {
  return update_map_interaction_state_454709(object, unused_edx);
}

std::uint32_t __fastcall default_timing_ready(
    const void* timing, void*) noexcept {
  return wait_timing_ready_42f7f0(timing, nullptr) ? 1U : 0U;
}

void __fastcall default_increment_record(std::uint8_t* record) noexcept {
  increment_record_byte_05_mod8(record);
}

void __fastcall default_refresh_map_region(void* object, void*) noexcept {
  refresh_map_region_453b13(object, nullptr);
}

void __cdecl default_start_delay(std::int32_t amount) noexcept {
  start_global_timing_delay_42c4cb(amount);
}

std::uint8_t __fastcall default_unit_configuration(
    const void* record, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

std::uint32_t __fastcall default_lookup_container(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer_47fa40(
      object, offset, first_index, count);
}

void __fastcall default_reset_panel(void* record, void*) noexcept {
  reset_forwarded_object_44049e(record, nullptr);
}

void __fastcall default_render_panel(
    void* record, void*, std::uint8_t mode, std::uint8_t unit_index,
    std::uint8_t selected_index) noexcept {
  render_action_panel_4404bd(
      record, nullptr, mode, unit_index, selected_index);
}

std::uint32_t __fastcall default_unit_flag(
    const void* record, void*) noexcept {
  return record_byte_04_is_below_23(
      static_cast<const std::uint8_t*>(record)) ? 1U : 0U;
}

std::int32_t __stdcall default_is_window_visible(void* window) noexcept {
  return get_is_window_visible_entry()(window);
}

std::uint32_t __fastcall default_action_identity(
    const void* record) noexcept {
  return field_u32_45f670(record);
}

void __cdecl default_select_action_identity(
    std::uint32_t identity) noexcept {
  select_action_identity_479795(identity);
}

constexpr MapSelectionInteractionDependencies kDefaultDependencies = {
    &default_initialize_pair,
    &default_register_exit,
    &default_send_message,
    &default_refresh_map_state,
    &default_refresh_cursor,
    &default_update_cursor,
    &default_copy_coordinates,
    &default_occupant,
    &default_interaction_code,
    &default_pump_message,
    &default_map_interaction_state,
    &default_timing_ready,
    &default_increment_record,
    &default_refresh_map_region,
    &default_start_delay,
    &default_unit_configuration,
    &default_lookup_container,
    &default_reset_panel,
    &default_render_panel,
    &default_unit_flag,
    &default_is_window_visible,
    &default_action_identity,
    &default_select_action_identity,
};

MapSelectionInteractionDependencies dependencies = kDefaultDependencies;
std::array<std::uint8_t, 2> coordinate{};
std::uint8_t initialization_flags{};
std::uint8_t edge_state{};
std::uint8_t selected_unit_index{};

const void* unit_record(std::uint8_t index) noexcept {
  return differential_unit_record_4b2c50(index);
}

}  // namespace

MapSelectionInteractionDependencies&
map_selection_interaction_dependencies() noexcept {
  return dependencies;
}

void reset_map_selection_interaction_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t map_selection_initialization_flags_4b4240() noexcept {
  return initialization_flags;
}

const std::uint8_t* map_selection_coordinate_4b4244() noexcept {
  return coordinate.data();
}

std::uint8_t map_selection_edge_state_4b4234() noexcept {
  return edge_state;
}

void set_map_selection_edge_state_4b4234(std::uint8_t value) noexcept {
  edge_state = value;
}

std::uint8_t map_selection_unit_index_4b5dd8() noexcept {
  return selected_unit_index;
}

void set_map_selection_unit_index_4b5dd8(std::uint8_t value) noexcept {
  selected_unit_index = value;
}

void set_map_selection_state_4541a9(
    std::uint8_t flags, std::uint8_t coordinate_x, std::uint8_t coordinate_y,
    std::uint8_t new_edge_state, std::uint8_t unit_index) noexcept {
  initialization_flags = flags;
  coordinate = {coordinate_x, coordinate_y};
  edge_state = new_edge_state;
  selected_unit_index = unit_index;
}

const std::uint8_t* __fastcall select_map_interaction_4541a9(
    void* object, void* unused_edx, std::uint8_t mode,
    std::uint8_t selected_index) noexcept {
  auto& hooks = map_selection_interaction_dependencies();
  (void)unused_edx;

  if ((initialization_flags & 1U) == 0U) {
    initialization_flags = static_cast<std::uint8_t>(
        initialization_flags | 1U);
    (void)hooks.initialize_pair_45f710(coordinate.data());
    (void)hooks.register_exit_481100(kExitCallback4544ce);
  }

  std::uint8_t previous_occupant = 0xFFU;
  hooks.refresh_map_state_453e32(object, nullptr);
  hooks.refresh_cursor_453ea8(object, nullptr);
  const auto* const current = hooks.update_cursor_454003(object);
  (void)hooks.copy_coordinates_4065a0(
      coordinate.data(), nullptr, current);
  const auto occupant = hooks.occupant_435884(coordinate.data());
  if (mode == 0U) previous_occupant = occupant;

  (void)hooks.send_message(
      reinterpret_cast<void*>(game_window_handle_4b6a68()),
      0x0202U, 0U, 0);

  std::uint32_t loop_active = 1U;
  for (;;) {
    if (hooks.interaction_code_42c56b() == 1U &&
        hooks.interaction_code_42c56b() == 1U && edge_state == 0U &&
        coordinate[0] != 0xFFU) {
      break;
    }

    hooks.pump_message_47eac4();
    hooks.refresh_cursor_453ea8(object, nullptr);
    if (hooks.map_interaction_state_454709(object, nullptr) == 0U &&
        hooks.timing_ready_42f7f0(
            reinterpret_cast<const void*>(kTiming4b1b18), nullptr) != 0U) {
      hooks.increment_record_05_406730(
          reinterpret_cast<std::uint8_t*>(kIncrementRecord4b3d08));
      hooks.refresh_map_region_453b13(object, nullptr);
      hooks.start_delay_42c4cb(4);
    }

    const auto* const next = hooks.update_cursor_454003(object);
    (void)hooks.copy_coordinates_4065a0(
        coordinate.data(), nullptr, next);
    const auto next_occupant = hooks.occupant_435884(coordinate.data());
    if (previous_occupant != next_occupant) {
      hooks.refresh_map_state_453e32(object, nullptr);
      previous_occupant = next_occupant;
      if (next_occupant != 0xFFU) {
        const void* const record = unit_record(next_occupant);
        if (hooks.unit_configuration_418c90(record, nullptr) == 2U) {
          const auto cell_offset =
              kMapCellBase + static_cast<std::uint32_t>(coordinate[0]) +
              static_cast<std::uint32_t>(coordinate[1]) *
                  static_cast<std::uint32_t>(
                      global_state_snapshot().value_4b422c);
          const auto cell_address = hooks.lookup_container_47fa40(
              reinterpret_cast<void*>(kMapContainer4aeb38), nullptr,
              cell_offset, 0U, 4U);
          const auto* const cell =
              reinterpret_cast<const std::uint8_t*>(
                  static_cast<std::uintptr_t>(cell_address));
          if (*cell == 0xFFU) {
            hooks.reset_panel_44049e(
                const_cast<void*>(record), nullptr);
          } else {
            const auto caller_identity_group =
                mode == 3U || mode == 4U;
            const auto selected_identity_group =
                hooks.unit_flag_406710(
                    unit_record(selected_unit_index), nullptr) != 0U;
            const auto hovered_identity_group =
                hooks.unit_flag_406710(record, nullptr) != 0U;
            if (caller_identity_group ==
                (selected_identity_group == hovered_identity_group)) {
              hooks.render_panel_4404bd(
                  const_cast<void*>(record), nullptr, mode,
                  selected_unit_index, selected_index);
            } else {
              hooks.reset_panel_44049e(
                  const_cast<void*>(record), nullptr);
            }
          }

          const auto panel = reinterpret_cast<void*>(
              auxiliary_window_snapshot().secondary_window_4b7508);
          if (hooks.is_window_visible(panel) != 0) {
            hooks.select_action_identity_479795(
                hooks.action_identity_45f670(record));
          }
        }
      }
    }

    if (hooks.interaction_code_42c56b() == 2U) {
      loop_active = 0U;
      break;
    }
  }

  hooks.refresh_map_state_453e32(object, nullptr);
  if (loop_active == 0U) coordinate[0] = 0xFFU;
  return coordinate.data();
}

}  // namespace caocao::native
