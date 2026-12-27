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
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/simple_dialog_forwarders.hpp>
#include <caocao/native/startup_heap.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstdio>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kExitCallback = 0x004544CEU;
constexpr std::uintptr_t kMapContainer = 0x004AEB38U;
constexpr std::uintptr_t kTiming = 0x004B1B18U;
constexpr std::uintptr_t kIncrementRecord = 0x004B3D08U;
constexpr std::uintptr_t kNativeInitializationFlags = 0x004B4240U;
constexpr std::uintptr_t kNativeCoordinate = 0x004B4244U;
constexpr std::uintptr_t kNativeEdgeState = 0x004B4234U;
constexpr std::uintptr_t kNativeSelectedUnitIndex = 0x004B5DD8U;
constexpr std::uint32_t kMapCellBase = 0x12C0U;

std::uintptr_t __fastcall default_initialize_pair(void* object) noexcept {
  return pointer_self(object);
}

std::int32_t __cdecl default_register_exit(
    std::uint32_t callback) noexcept {
  return append_heap_vector_boolean(callback);
}

std::intptr_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return get_send_message_entry()(window, message, wparam, lparam);
}

void __fastcall default_refresh_map_state(void* object, void*) noexcept {
  refresh_map_state(object, nullptr);
}

void __fastcall default_refresh_cursor(void* object, void*) noexcept {
  refresh_cursor_fields(object, nullptr);
}

const std::uint8_t* __fastcall default_update_cursor(void* object) noexcept {
  return update_map_cursor_position(object);
}

std::uint8_t* __fastcall default_copy_coordinates(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  return copy_record_prefix(destination, source);
}

std::uint8_t __cdecl default_occupant(
    const std::uint8_t* coordinate) noexcept {
  return action_occupant_at_tile(coordinate);
}

std::uint32_t __cdecl default_interaction_code() noexcept {
  return cursor_interaction_code();
}

void __cdecl default_pump_message() noexcept {
  pump_window_message();
}

std::int32_t __fastcall default_map_interaction_state(
    void* object, void* unused_edx) noexcept {
  return update_map_interaction_state(object, unused_edx);
}

std::uint32_t __fastcall default_timing_ready(
    const void* timing, void*) noexcept {
  return wait_timing_ready(timing, nullptr) ? 1U : 0U;
}

void __fastcall default_increment_record(std::uint8_t* record) noexcept {
  increment_record_byte_05_mod8(record);
}

void __fastcall default_refresh_map_region(void* object, void*) noexcept {
  refresh_map_region_default_refresh_map(object, nullptr);
}

void __cdecl default_start_delay(std::int32_t amount) noexcept {
  start_global_timing_delay(amount);
}

std::uint8_t __fastcall default_unit_configuration(
    const void* record, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

std::uint32_t __fastcall default_lookup_container(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer(
      object, offset, first_index, count);
}

void __fastcall default_reset_panel(void* record, void*) noexcept {
  reset_forwarded_object(record, nullptr);
}

void __fastcall default_render_panel(
    void* record, void*, std::uint8_t mode, std::uint8_t unit_index,
    std::uint8_t selected_index) noexcept {
  render_action_panel_default_render_slot_1(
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
  return field_u32_add_available_actions(record);
}

void __cdecl default_select_action_identity(
    std::uint32_t identity) noexcept {
  select_action_identity(identity);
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

std::uint8_t& initialization_flags_state() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint8_t*>(kNativeInitializationFlags);
  }
  return initialization_flags;
}

std::uint8_t* coordinate_state() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint8_t*>(kNativeCoordinate);
  }
  return coordinate.data();
}

std::uint8_t& edge_state_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint8_t*>(kNativeEdgeState);
  }
  return edge_state;
}

std::uint8_t& selected_unit_index_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint8_t*>(kNativeSelectedUnitIndex);
  }
  return selected_unit_index;
}

const void* unit_record(std::uint8_t index) noexcept {
  return differential_unit_record(index);
}

}  // namespace

MapSelectionInteractionDependencies&
map_selection_interaction_dependencies() noexcept {
  return dependencies;
}

void reset_map_selection_interaction_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t map_selection_initialization_flags() noexcept {
  return initialization_flags_state();
}

const std::uint8_t* map_selection_coordinate() noexcept {
  return coordinate_state();
}

std::uint8_t map_selection_edge_state() noexcept {
  return edge_state_storage();
}

void set_map_selection_edge_state(std::uint8_t value) noexcept {
  edge_state_storage() = value;
}

std::uint8_t map_selection_unit_index() noexcept {
  return selected_unit_index_storage();
}

void set_map_selection_unit_index(std::uint8_t value) noexcept {
  selected_unit_index_storage() = value;
}

void set_map_selection_state(
    std::uint8_t flags, std::uint8_t coordinate_x, std::uint8_t coordinate_y,
    std::uint8_t new_edge_state, std::uint8_t unit_index) noexcept {
  initialization_flags_state() = flags;
  auto* const selected_coordinate = coordinate_state();
  selected_coordinate[0] = coordinate_x;
  selected_coordinate[1] = coordinate_y;
  edge_state_storage() = new_edge_state;
  selected_unit_index_storage() = unit_index;
}

const std::uint8_t* __fastcall select_map_interaction(
    void* object, void* unused_edx, std::uint8_t mode,
    std::uint8_t selected_index) noexcept {
  auto& hooks = map_selection_interaction_dependencies();
  (void)unused_edx;
  auto& flags = initialization_flags_state();
  auto* const selected_coordinate = coordinate_state();
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr,
                 "map-selection-enter mode=%u selected=%u flags=%u\n",
                 static_cast<unsigned int>(mode),
                 static_cast<unsigned int>(selected_index),
                 static_cast<unsigned int>(flags));
    std::fflush(stderr);
  }

  if ((flags & 1U) == 0U) {
    flags = static_cast<std::uint8_t>(flags | 1U);
    (void)hooks.initialize_pair(selected_coordinate);
    (void)hooks.register_exit_map_cursor_position_dependencies(kExitCallback);
    if (readable_runtime_trace_enabled()) {
      std::fprintf(stderr, "map-selection-step=registered\n");
      std::fflush(stderr);
    }
  }

  std::uint8_t previous_occupant = 0xFFU;
  hooks.refresh_map_state(object, nullptr);
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "map-selection-step=map-refreshed\n");
    std::fflush(stderr);
  }
  hooks.refresh_cursor(object, nullptr);
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "map-selection-step=cursor-refreshed\n");
    std::fflush(stderr);
  }
  const auto* const current = hooks.update_cursor_select_map_interaction(object);
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr,
                 "map-selection-step=cursor-updated coordinate=%u,%u\n",
                 static_cast<unsigned int>(current[0]),
                 static_cast<unsigned int>(current[1]));
    std::fflush(stderr);
  }
  (void)hooks.copy_coordinates(
      selected_coordinate, nullptr, current);
  const auto occupant = hooks.occupant(selected_coordinate);
  if (mode == 0U) previous_occupant = occupant;

  (void)hooks.send_message(
      reinterpret_cast<void*>(game_window_handle()),
      0x0202U, 0U, 0);
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "map-selection-step=message-reset\n");
    std::fflush(stderr);
  }

  std::uint32_t loop_active = 1U;
  std::uint32_t previous_first_code = 0xFFFFFFFFU;
  std::uint32_t previous_second_code = 0xFFFFFFFFU;
  std::uint8_t previous_edge_state = 0xFFU;
  std::uint8_t previous_x = 0xFFU;
  std::uint8_t previous_y = 0xFFU;
  std::uint8_t previous_poll_x = 0xFFU;
  std::uint8_t previous_poll_y = 0xFFU;
  for (;;) {
    const auto first_code =
        hooks.interaction_code_select_map_interaction();
    const auto second_code = first_code == 1U
        ? hooks.interaction_code_select_map_interaction()
        : 0xFFFFFFFFU;
    const auto current_edge_state = edge_state_storage();
    if (readable_runtime_trace_enabled() &&
        (first_code != previous_first_code ||
         second_code != previous_second_code ||
         current_edge_state != previous_edge_state ||
         selected_coordinate[0] != previous_x ||
         selected_coordinate[1] != previous_y)) {
      std::fprintf(
          stderr,
          "map-selection-state first=%lu second=%lu edge=%u coordinate=%u,%u\n",
          static_cast<unsigned long>(first_code),
          static_cast<unsigned long>(second_code),
          static_cast<unsigned int>(current_edge_state),
          static_cast<unsigned int>(selected_coordinate[0]),
          static_cast<unsigned int>(selected_coordinate[1]));
      std::fflush(stderr);
      previous_first_code = first_code;
      previous_second_code = second_code;
      previous_edge_state = current_edge_state;
      previous_x = selected_coordinate[0];
      previous_y = selected_coordinate[1];
    }
    if (first_code == 1U && second_code == 1U && current_edge_state == 0U &&
        selected_coordinate[0] != 0xFFU) {
      break;
    }

    hooks.pump_message();
    hooks.refresh_cursor(object, nullptr);
    if (hooks.map_interaction_state(object, nullptr) == 0U &&
        hooks.timing_ready(
            reinterpret_cast<const void*>(kTiming), nullptr) != 0U) {
      hooks.increment_record_05(
          reinterpret_cast<std::uint8_t*>(kIncrementRecord));
      hooks.refresh_map_region_default_refresh_map(object, nullptr);
      hooks.start_delay(4);
    }

    const auto* const next = hooks.update_cursor_select_map_interaction(object);
    (void)hooks.copy_coordinates(
        selected_coordinate, nullptr, next);
    if (readable_runtime_trace_enabled() &&
        (selected_coordinate[0] != previous_poll_x ||
         selected_coordinate[1] != previous_poll_y)) {
      std::fprintf(stderr,
                   "map-selection-cursor coordinate=%u,%u\n",
                   static_cast<unsigned int>(selected_coordinate[0]),
                   static_cast<unsigned int>(selected_coordinate[1]));
      std::fflush(stderr);
      previous_poll_x = selected_coordinate[0];
      previous_poll_y = selected_coordinate[1];
    }
    const auto next_occupant = hooks.occupant(selected_coordinate);
    if (previous_occupant != next_occupant) {
      hooks.refresh_map_state(object, nullptr);
      previous_occupant = next_occupant;
      if (next_occupant != 0xFFU) {
        const void* const record = unit_record(next_occupant);
        if (hooks.unit_configuration(record, nullptr) == 2U) {
          const auto cell_offset =
              kMapCellBase +
              static_cast<std::uint32_t>(selected_coordinate[0]) +
              static_cast<std::uint32_t>(selected_coordinate[1]) *
                  static_cast<std::uint32_t>(
                      global_state_snapshot().value_default_map_width);
          const auto cell_address = hooks.lookup_container_render_map_region(
              reinterpret_cast<void*>(kMapContainer), nullptr,
              cell_offset, 0U, 4U);
          const auto* const cell =
              reinterpret_cast<const std::uint8_t*>(
                  static_cast<std::uintptr_t>(cell_address));
          if (*cell == 0xFFU) {
            hooks.reset_panel(
                const_cast<void*>(record), nullptr);
          } else {
            const auto caller_identity_group =
                mode == 3U || mode == 4U;
            const auto selected_identity_group =
                hooks.unit_flag(
                    unit_record(selected_unit_index_storage()), nullptr) != 0U;
            const auto hovered_identity_group =
                hooks.unit_flag(record, nullptr) != 0U;
            if (caller_identity_group ==
                (selected_identity_group == hovered_identity_group)) {
              hooks.render_panel(
                  const_cast<void*>(record), nullptr, mode,
                  selected_unit_index_storage(), selected_index);
            } else {
              hooks.reset_panel(
                  const_cast<void*>(record), nullptr);
            }
          }

          const auto panel = reinterpret_cast<void*>(
              auxiliary_window_snapshot().secondary_window);
          if (hooks.is_window_visible(panel) != 0) {
            hooks.select_action_identity(
                hooks.action_identity(record));
          }
        }
      }
    }

    if (hooks.interaction_code_select_map_interaction() == 2U) {
      loop_active = 0U;
      break;
    }
  }

  hooks.refresh_map_state(object, nullptr);
  if (loop_active == 0U) selected_coordinate[0] = 0xFFU;
  return selected_coordinate;
}

}  // namespace caocao::native
