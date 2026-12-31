#include <caocao/native/active_battle_round.hpp>

#include <caocao/native/action_unit_record.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/autodll_autosave_hook.hpp>
#include <caocao/native/battle_unit_selection.hpp>
#include <caocao/native/cursor_field_refresh.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/inactive_unit_cleanup.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/map_camera_origin_motion.hpp>
#include <caocao/native/map_cursor_position.hpp>
#include <caocao/native/map_interaction_state.hpp>
#include <caocao/native/map_selection_interaction.hpp>
#include <caocao/native/map_unit_hover.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/selected_unit_action.hpp>
#include <caocao/native/sequence_runtime.hpp>
#include <caocao/native/simple_dialog_forwarders.hpp>
#include <caocao/native/startup_notice_control.hpp>
#include <caocao/native/startup_title_scene.hpp>
#include <caocao/native/status_ui_toggle.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_state.hpp>

#include <cstdint>
#include <cstring>
#include <iostream>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uintptr_t kMapObject = 0x004B4250U;
constexpr std::uintptr_t kActionObject = 0x004B5DF0U;
constexpr std::uintptr_t kMapUiObject = 0x004B3D08U;
constexpr std::uintptr_t kGameRecord = 0x004B1B18U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kFriendlyRecordCount = 0x23U;
constexpr std::uint32_t kConfiguredUnitMask = 0x80U;
constexpr std::uint32_t kCandidateMask = 0x02U;
constexpr std::uint32_t kSpentUnitMask = 0x08U;
constexpr std::uint8_t kFriendlyConfiguration = 2U;
constexpr std::uint8_t kActiveUnitStatus = 7U;
constexpr std::uint8_t kInvalidUnit = 0xFFU;
constexpr std::uint32_t kRoundDialogMode = 1U;
constexpr std::uint32_t kRoundDialogTextAddress = 0x0048E120U;

void* native_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address));
}

void trace_active_battle_candidate(const void* record, std::uint32_t index) noexcept {
  if (readable_runtime_trace_enabled()) {
    const auto* const bytes = static_cast<const std::uint8_t*>(record);
    std::cerr << "battle-active-candidate unit=" << index
              << " x=" << static_cast<unsigned int>(bytes[0x06])
              << " y=" << static_cast<unsigned int>(bytes[0x07])
              << std::endl;
  }
}

void trace_active_battle_candidate_count(std::uint32_t count) noexcept {
  if (readable_runtime_trace_enabled()) {
    std::cerr << "battle-active-candidate-count value=" << count << std::endl;
  }
}

void trace_battle_round_transition_begin() noexcept {
  if (readable_runtime_trace_enabled()) {
    std::cerr << "battle-round-transition begin" << std::endl;
  }
}

void trace_battle_round_transition_end(std::uint32_t result) noexcept {
  if (readable_runtime_trace_enabled()) {
    std::cerr << "battle-round-transition end result=" << result << std::endl;
  }
}

void trace_unit_action_begin(std::uint32_t unit) noexcept {
  if (readable_runtime_trace_enabled()) {
    std::cerr << "battle-unit-action begin unit=" << unit << std::endl;
  }
}

void trace_unit_action_end(
    std::uint32_t unit, std::uint32_t result) noexcept {
  if (readable_runtime_trace_enabled()) {
    std::cerr << "battle-unit-action end unit=" << unit
              << " result=" << result << std::endl;
  }
}

void trace_hover_selected(std::uint32_t unit) noexcept {
  if (readable_runtime_trace_enabled()) {
    std::cerr << "battle-hover-selected unit=" << unit << std::endl;
  }
}

void trace_initial_candidate(const void* record, std::uint32_t unit) noexcept {
  if (!readable_runtime_trace_enabled()) return;
  const auto* const bytes = static_cast<const std::uint8_t*>(record);
  std::cerr << "battle-initial-candidate unit=" << unit
            << " x=" << static_cast<unsigned int>(bytes[0x06])
            << " y=" << static_cast<unsigned int>(bytes[0x07])
            << " selection_flags=" << static_cast<unsigned int>(bytes[0x0D])
            << " action_flags=" << static_cast<unsigned int>(bytes[0x1E])
            << std::endl;
}

void trace_active_round_entry() noexcept {
  if (readable_runtime_trace_enabled()) {
    std::cerr << "battle-active-round enter" << std::endl;
  }
}

// The round entry trace is emitted before the native camera, selection state
// and message pump are initialized. Publish readiness only after the first
// cursor update so runtime differential tests do not post input into the
// setup interval before the original loop can consume it.
void trace_active_round_ready() noexcept {
  if (readable_runtime_trace_enabled()) {
    std::cerr << "battle-active-round ready" << std::endl;
  }
}

void trace_cursor_interaction(
    std::uint32_t interaction, std::uint8_t gate) noexcept {
  if (readable_runtime_trace_enabled() && interaction != 0U) {
    std::cerr << "battle-cursor-interaction value=" << interaction
              << " gate=" << static_cast<unsigned int>(gate) << std::endl;
  }
}

void __fastcall default_initialize_name(void*, void*) noexcept {}

void __cdecl default_pump_window_message() noexcept {
  pump_window_message();
}

void __fastcall default_refresh_cursor_fields(
    void* object, void* unused) noexcept {
  refresh_cursor_fields(object, unused);
}

std::uint32_t __fastcall default_update_map_interaction_state(
    void* object, void* unused) noexcept {
  return static_cast<std::uint32_t>(
      update_map_interaction_state(object, unused));
}

std::uint8_t __cdecl default_wait_timing_ready() noexcept {
  return wait_timing_ready(timing_deadline_object(), nullptr) ? 1U : 0U;
}

void __cdecl default_start_timing_delay(std::uint32_t amount) noexcept {
  start_global_timing_delay(static_cast<std::int32_t>(amount));
}

void __fastcall default_advance_record_state(void* record, void*) noexcept {
  increment_record_byte_05_mod8(static_cast<std::uint8_t*>(record));
}

const std::uint8_t* __fastcall default_update_map_cursor_position(
    void* object, void*) noexcept {
  return update_map_cursor_position(object);
}

std::uint32_t __fastcall default_read_map_refresh_flag(
    void* object, void*) noexcept {
  return field_u32_refresh_map_state(object);
}

std::uint8_t __cdecl default_read_configuration(const void* record) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_read_object_byte(void* object, void*) noexcept {
  return field_u8_default_class_table_byte(object);
}

void __fastcall default_select_configured_unit_name(
    void* state, void* unused, std::uint8_t* name,
    std::uint32_t mode) noexcept {
  (void)select_configured_unit_name(
      state, unused, reinterpret_cast<std::uint16_t*>(name), mode);
}

void __fastcall default_set_map_origin(
    void* map, void* unused, std::uint32_t x,
    std::uint32_t y) noexcept {
  set_map_origin(
      map, unused, static_cast<std::uint8_t>(x),
      static_cast<std::uint8_t>(y));
}

void __cdecl default_update_game_window_cursor(
    std::uint32_t cursor) noexcept {
  update_game_window_cursor(static_cast<std::int32_t>(cursor));
}

void __fastcall default_select_action_identity(
    void*, void*, std::uint32_t identity) noexcept {
  select_action_identity(identity);
}

std::uint32_t __cdecl default_is_window_visible(
    std::uint32_t window) noexcept {
  return static_cast<std::uint32_t>(get_is_window_visible_entry()(
      native_pointer(window)));
}

std::uint32_t __cdecl default_read_active_window() noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      get_get_active_window_entry()()));
}

std::uint32_t __cdecl default_read_game_window() noexcept {
  return static_cast<std::uint32_t>(game_window_handle());
}

void __fastcall default_select_unit_action_slot(
    void*, void*, std::uint32_t unit_index) noexcept {
  queue_unit_action_notification(nullptr, nullptr, unit_index);
}

std::uint8_t __cdecl default_read_action_gate() noexcept {
  return map_selection_edge_state();
}

std::uint32_t __cdecl default_read_cursor_interaction() noexcept {
  return cursor_interaction_code();
}

void __fastcall default_play_direct_sound(
    void* sound_state, void*, std::uint32_t sound,
    std::uint32_t restart) noexcept {
  play_sound_reset(
      static_cast<DirectSoundState*>(sound_state), static_cast<std::int32_t>(sound),
      static_cast<std::int32_t>(restart));
}

void __fastcall default_stage_selected_unit_record(
    void* record, void*, std::uint32_t identity) noexcept {
  store_u32_default_store_slot_4(record, identity);
}

std::uint32_t __cdecl default_send_window_message(
    std::uint32_t window, std::uint32_t message, std::uint32_t first,
    std::uint32_t second) noexcept {
  return static_cast<std::uint32_t>(get_send_message_entry()(
      native_pointer(window), message,
      static_cast<std::uintptr_t>(first),
      static_cast<std::intptr_t>(second)));
}

void __cdecl default_set_active_window(std::uint32_t window) noexcept {
  (void)get_set_active_window_entry()(native_pointer(window));
}

void __fastcall default_render_map_unit_hover(
    void* map, void* unused, const std::uint8_t* coordinates,
    std::uint32_t flag) noexcept {
  render_map_unit_hover(
      map, unused, coordinates, static_cast<std::int32_t>(flag));
}

void __fastcall store_object_byte(
    void* object, void*, std::uint32_t value) noexcept {
  static_cast<std::uint8_t*>(object)[1] = static_cast<std::uint8_t>(value);
}

std::uint32_t __cdecl default_show_round_action(
    std::uint32_t mode, std::uint32_t text_address) noexcept {
  return execute_title_message(
      mode, reinterpret_cast<const void*>(
                static_cast<std::uintptr_t>(text_address)));
}

bool __fastcall default_masked_unit_bits(
    void* record, void*, std::uint32_t mask) noexcept {
  return byte_mask_is_set(record, mask) != 0U;
}

bool __fastcall default_record_byte_1e_has_mask(
    void* record, void*, std::uint32_t mask) noexcept {
  return test_record_bits_1e(
             static_cast<const std::uint8_t*>(record), mask) != 0U;
}

std::uint8_t __cdecl default_read_unit_status(const void* record) noexcept {
  return field_u8_default_unit_status(record);
}

void __cdecl default_auto_save() noexcept {
  (void)run_autodll_autosave_hook(false);
}

constexpr ActiveBattleRoundDependencies kDefaultDependencies = {
    &default_initialize_name,
    &default_pump_window_message,
    &default_refresh_cursor_fields,
    &default_update_map_interaction_state,
    &default_wait_timing_ready,
    &default_start_timing_delay,
    &default_advance_record_state,
    &refresh_map_region_default_refresh_map,
    &default_update_map_cursor_position,
    &action_occupant_at_tile,
    &default_read_map_refresh_flag,
    &refresh_map_state,
    &default_read_configuration,
    &default_read_object_byte,
    &default_read_action_gate,
    &default_read_game_window,
    &reset_forwarded_object,
    &field_u32_add_available_actions,
    &default_select_configured_unit_name,
    &default_set_map_origin,
    &enable_game_menu,
    &default_update_game_window_cursor,
    &default_select_action_identity,
    &default_is_window_visible,
    &default_read_active_window,
    &default_select_unit_action_slot,
    &default_read_cursor_interaction,
    &toggle_status_ui,
    &default_play_direct_sound,
    &execute_selected_unit_action,
    &default_stage_selected_unit_record,
    &default_send_window_message,
    &default_set_active_window,
    &default_render_map_unit_hover,
    &rotate_available_unit_selection,
    &store_object_byte,
    &prepare_map_origin_motion,
    &default_show_round_action,
    &cleanup_inactive_units,
    &poll_fixed_scene_count,
    &default_masked_unit_bits,
    &default_record_byte_1e_has_mask,
    &default_read_unit_status,
    &default_auto_save,
};

ActiveBattleRoundDependencies dependencies = kDefaultDependencies;

void* unit_record(std::uint32_t index) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      kUnitRecords + index * kUnitRecordStride));
}

void* fixed_object(std::uintptr_t address) noexcept {
  return reinterpret_cast<void*>(address);
}

bool no_active_friendly_units(
    const ActiveBattleRoundDependencies& hooks) noexcept {
  bool no_active = true;
  for (std::uint32_t index = 0U; index < kFriendlyRecordCount; ++index) {
    void* const record = unit_record(index);
    if (!hooks.masked_unit_bits(record, nullptr, kConfiguredUnitMask) &&
        hooks.read_unit_status(record) == kActiveUnitStatus &&
        hooks.read_configuration(record) == kFriendlyConfiguration) {
      no_active = false;
      trace_initial_candidate(record, index);
    }
  }
  return no_active;
}

void store_u32(std::uint8_t* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

}  // namespace

ActiveBattleRoundDependencies&
active_battle_round_dependencies() noexcept {
  return dependencies;
}

void reset_active_battle_round_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall execute_active_battle_round(void* state, void*) noexcept {
  auto& hooks = active_battle_round_dependencies();
  trace_active_round_entry();
  auto* const state_bytes = static_cast<std::uint8_t*>(state);
  void* const map = fixed_object(kMapObject);
  void* const action_object = fixed_object(kActionObject);
  void* const map_ui = fixed_object(kMapUiObject);
  std::uint8_t name[4] = {0U, 0U, 0U, 0U};
  std::uint8_t previous_unit = kInvalidUnit;
  std::uint32_t round_stopped = 1U;
  std::uint32_t action_started = 0U;
  bool round_ready_traced = false;

  hooks.initialize_name(name, nullptr);
  if (state_bytes[1] != 0U) return;

  if (!no_active_friendly_units(hooks)) round_stopped = 0U;
  hooks.select_configured_unit_name(state, nullptr, name, 1U);
  hooks.set_map_origin(map, nullptr, name[0], name[1]);
  state_bytes[5] = 0U;
  hooks.enable_game_menu(1U);
  hooks.update_game_window_cursor(0U);

  if (round_stopped != 0U) {
    hooks.auto_save();
    return;
  }

  hooks.pump_window_message();
  for (;;) {
    if (round_stopped != 0U) {
      hooks.auto_save();
      return;
    }

    hooks.pump_window_message();
    hooks.refresh_cursor_fields(map, nullptr);
    const std::uint32_t interaction = hooks.update_map_interaction_state(
        map, nullptr);
    if (hooks.wait_timing_ready() != 0U && interaction == 0U &&
        state_bytes[1] == 0U) {
      hooks.start_timing_delay(4U);
      hooks.advance_record_state(fixed_object(kGameRecord), nullptr);
      hooks.refresh_map_region(map, nullptr);
    }

    name[0] = 0U;
    name[1] = 0U;
    const std::uint8_t* const cursor_coordinates =
        hooks.update_map_cursor_position(map, nullptr);
    if (!round_ready_traced) {
      trace_active_round_ready();
      round_ready_traced = true;
    }
    name[0] = cursor_coordinates[0];
    name[1] = cursor_coordinates[1];
    std::uint8_t occupant = hooks.action_occupant_at_tile(name);

    if (occupant != kInvalidUnit && occupant != previous_unit) {
      if (hooks.read_map_refresh_flag(map, nullptr) != 0U) {
        hooks.refresh_map_state(map, nullptr);
        previous_unit = kInvalidUnit;
      }
      if (occupant != kInvalidUnit &&
          hooks.read_configuration(unit_record(occupant)) ==
              kFriendlyConfiguration &&
          hooks.read_action_gate() == 0U) {
        previous_unit = occupant;
        trace_hover_selected(occupant);
        hooks.reset_unit_action(unit_record(occupant), nullptr);
        if (hooks.is_window_visible(hooks.read_game_window()) != 0U) {
          hooks.select_action_identity(
              action_object, nullptr,
              hooks.read_record_identity(unit_record(occupant)));
        }
      }
    }

    if (occupant == kInvalidUnit) {
      const bool retain_invalid =
          state_bytes[0x500U] != 0U && name[1] == kInvalidUnit &&
          hooks.read_active_window() == hooks.read_game_window();
      if (!retain_invalid) {
        previous_unit = kInvalidUnit;
        if (hooks.read_map_refresh_flag(map, nullptr) != 0U) {
          hooks.refresh_map_state(map, nullptr);
        }
        store_u32(state_bytes + 0x500U, 0U);
      }
    }

    hooks.pump_window_message();
    const auto interaction_value = hooks.read_cursor_interaction();
    const auto action_gate = hooks.read_action_gate();
    trace_cursor_interaction(interaction_value, action_gate);
    if (interaction_value == 1U && action_gate == 0U) {
      hooks.toggle_status_ui(0U);
      hooks.play_direct_sound(fixed_object(0x004B69B0U), nullptr, 0U, 1U);
      if (previous_unit != kInvalidUnit && previous_unit < 0x73U) {
        trace_unit_action_begin(previous_unit);
        action_started = hooks.execute_selected_unit_action(
            unit_record(previous_unit), nullptr);
        trace_unit_action_end(previous_unit, action_started);
        hooks.send_window_message(hooks.read_game_window(), 0x202U, 0U, 0U);
        hooks.stage_selected_unit_record(
            action_object, nullptr,
            hooks.read_record_identity(unit_record(previous_unit)));
        hooks.select_unit_action_slot(
            action_object, nullptr, previous_unit);
        previous_unit = kInvalidUnit;
        hooks.send_window_message(hooks.read_game_window(), 0x202U, 0U, 0U);
      } else if (previous_unit == kInvalidUnit) {
        hooks.render_map_unit_hover(map, nullptr, name, 1U);
        hooks.play_direct_sound(fixed_object(0x004B69B0U), nullptr, 1U, 1U);
      }
      hooks.toggle_status_ui(1U);
    }

    if (hooks.read_object_byte(map_ui, nullptr) == 7U) {
      hooks.write_object_byte(state, nullptr, 0U);
      if (hooks.rotate_available_unit_selection() != 0U) {
        hooks.write_object_byte(map_ui, nullptr, 6U);
      }
      store_u32(state_bytes + 0x500U, 1U);
    }

    if (hooks.read_cursor_interaction() == 2U) {
      occupant = hooks.action_occupant_at_tile(name);
      if (occupant != kInvalidUnit) {
        hooks.select_action_identity(
            action_object, nullptr,
            hooks.read_record_identity(unit_record(occupant)));
        hooks.set_active_window(hooks.read_game_window());
      } else {
        hooks.write_object_byte(state, nullptr, 6U);
      }
    }

    if (state_bytes[1] == 6U) {
      if (previous_unit != kInvalidUnit) {
        hooks.refresh_map_state(map, nullptr);
        previous_unit = kInvalidUnit;
      }
      hooks.toggle_status_ui(0U);
      hooks.prepare_map_origin_motion(map, nullptr);
      trace_battle_round_transition_begin();
      round_stopped = hooks.show_round_action(
          kRoundDialogMode, kRoundDialogTextAddress);
      trace_battle_round_transition_end(round_stopped);
      hooks.write_object_byte(state, nullptr, 0U);
      hooks.toggle_status_ui(1U);
    }

    if (state_bytes[1] == 5U) return;

    if (action_started != 0U) {
      hooks.toggle_status_ui(0U);
      hooks.cleanup_inactive_units();
      if (state_bytes[1] == 0U) {
        hooks.poll_fixed_scene_count(state, nullptr);
      }
      if (state_bytes[1] != 0U) return;

      std::uint8_t active_candidates = 0U;
      for (std::uint32_t index = 0U; index < kFriendlyRecordCount; ++index) {
        void* const record = unit_record(index);
        if (!hooks.masked_unit_bits(record, nullptr, kCandidateMask) &&
            !hooks.record_byte_1e_has_mask(
                record, nullptr, kSpentUnitMask) &&
            hooks.read_configuration(record) == kFriendlyConfiguration &&
            hooks.read_unit_status(record) == kActiveUnitStatus) {
          ++active_candidates;
          trace_active_battle_candidate(record, index);
        }
      }
      trace_active_battle_candidate_count(active_candidates);

      if (active_candidates == 0U) {
        hooks.prepare_map_origin_motion(map, nullptr);
        trace_battle_round_transition_begin();
        round_stopped = hooks.show_round_action(
            kRoundDialogMode, kRoundDialogTextAddress);
        trace_battle_round_transition_end(round_stopped);
      }
      action_started = 0U;
      hooks.toggle_status_ui(1U);
      trace_active_round_ready();
    }
  }
}

}  // namespace caocao::native
