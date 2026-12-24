#include <caocao/native/active_battle_round.hpp>

#include <cstdint>
#include <cstring>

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

void __cdecl ignore_void() noexcept {}

void __fastcall ignore_this(void*, void*) noexcept {}

std::uint32_t __fastcall zero_this_result(void*, void*) noexcept {
  return 0U;
}

std::uint8_t __fastcall zero_object_byte(void*, void*) noexcept {
  return 0U;
}

void __fastcall ignore_this_value(void*, void*, std::uint32_t) noexcept {}
void __cdecl ignore_value(std::uint32_t) noexcept {}

void __fastcall ignore_sound(
    void*, void*, std::uint32_t, std::uint32_t) noexcept {}

const std::uint8_t* __fastcall default_coordinates(void*, void*) noexcept {
  static const std::uint8_t coordinates[2] = {kInvalidUnit, kInvalidUnit};
  return coordinates;
}

std::uint8_t __cdecl empty_tile(const std::uint8_t*) noexcept {
  return kInvalidUnit;
}

std::uint8_t __cdecl default_configuration(const void* record) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x0CU];
}

std::uint32_t __cdecl default_identity(const void* record) noexcept {
  const auto* bytes = static_cast<const std::uint8_t*>(record);
  return static_cast<std::uint32_t>(bytes[0]) |
         (static_cast<std::uint32_t>(bytes[1]) << 8U) |
         (static_cast<std::uint32_t>(bytes[2]) << 16U) |
         (static_cast<std::uint32_t>(bytes[3]) << 24U);
}

bool __fastcall default_masked_bits(
    void* record, void*, std::uint32_t mask) noexcept {
  return (static_cast<std::uint8_t*>(record)[0x0DU] & mask) == mask;
}

std::uint8_t __cdecl zero_status() noexcept { return 0U; }
std::uint32_t __cdecl zero_window() noexcept { return 0U; }

void __fastcall ignore_selection(void*, void*, std::uint32_t) noexcept {}

std::uint32_t __fastcall zero_action_result(void*, void*) noexcept {
  return 0U;
}

std::uint32_t __cdecl hidden_window(std::uint32_t) noexcept { return 0U; }
void __cdecl ignore_window(std::uint32_t) noexcept {}

std::uint32_t __cdecl ignore_message(
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) noexcept {
  return 0U;
}

void __fastcall ignore_hover(
    void*, void*, const std::uint8_t*, std::uint32_t) noexcept {}

void __fastcall ignore_name(
    void*, void*, std::uint8_t*, std::uint32_t) noexcept {}

void __fastcall ignore_origin(
    void*, void*, std::uint32_t, std::uint32_t) noexcept {}

void __fastcall store_object_byte(
    void* object, void*, std::uint32_t value) noexcept {
  static_cast<std::uint8_t*>(object)[1] = static_cast<std::uint8_t>(value);
}

std::uint8_t __fastcall load_object_byte(void* object, void*) noexcept {
  return static_cast<std::uint8_t*>(object)[1];
}

std::uint32_t __cdecl ignore_dialog(std::uint32_t, std::uint32_t) noexcept {
  return 0U;
}

std::uint8_t __cdecl default_unit_status(const void* record) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x0EU];
}

constexpr ActiveBattleRoundDependencies kDefaultDependencies = {
    &ignore_this,
    &ignore_void,
    &ignore_this,
    &zero_this_result,
    &zero_status,
    &ignore_value,
    &ignore_this,
    &ignore_this,
    &default_coordinates,
    &empty_tile,
    &zero_this_result,
    &ignore_this,
    &default_configuration,
    &load_object_byte,
    &zero_status,
    &zero_window,
    &ignore_this,
    &default_identity,
    &ignore_name,
    &ignore_origin,
    &ignore_value,
    &ignore_value,
    &ignore_selection,
    &hidden_window,
    &zero_window,
    &ignore_selection,
    &zero_window,
    &ignore_value,
    &ignore_sound,
    &zero_action_result,
    &ignore_selection,
    &ignore_message,
    &ignore_window,
    &ignore_hover,
    &zero_window,
    &ignore_this_value,
    &ignore_this,
    &ignore_dialog,
    &ignore_void,
    &ignore_this,
    &default_masked_bits,
    &default_masked_bits,
    &default_unit_status,
    &ignore_void,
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
  auto* const state_bytes = static_cast<std::uint8_t*>(state);
  void* const map = fixed_object(kMapObject);
  void* const action_object = fixed_object(kActionObject);
  void* const map_ui = fixed_object(kMapUiObject);
  std::uint8_t name[4] = {0U, 0U, 0U, 0U};
  std::uint8_t previous_unit = kInvalidUnit;
  std::uint32_t round_stopped = 1U;
  std::uint32_t action_started = 0U;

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
    if (hooks.read_cursor_interaction() == 1U &&
        hooks.read_action_gate() == 0U) {
      hooks.toggle_status_ui(0U);
      hooks.play_direct_sound(fixed_object(0x004B69B0U), nullptr, 0U, 1U);
      if (previous_unit != kInvalidUnit && previous_unit < 0x73U) {
        action_started = hooks.execute_selected_unit_action(
            unit_record(previous_unit), nullptr);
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
      round_stopped = hooks.show_round_action(
          kRoundDialogMode, kRoundDialogTextAddress);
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
        }
      }

      if (active_candidates == 0U) {
        hooks.prepare_map_origin_motion(map, nullptr);
        round_stopped = hooks.show_round_action(
            kRoundDialogMode, kRoundDialogTextAddress);
      }
      action_started = 0U;
      hooks.toggle_status_ui(1U);
    }
  }
}

}  // namespace caocao::native
