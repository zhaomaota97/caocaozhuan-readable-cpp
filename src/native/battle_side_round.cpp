#include <caocao/native/battle_side_round.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uintptr_t kMapFlags = 0x004B4230U;
constexpr std::uintptr_t kGameWindow = 0x004B6A68U;
constexpr std::uintptr_t kActionObject = 0x004B5DF0U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kFriendlyFirst = 0x00U;
constexpr std::uint32_t kFriendlyLast = 0x23U;
constexpr std::uint32_t kEnemyFirst = 0x23U;
constexpr std::uint32_t kEnemyLast = 0x73U;
constexpr std::uint32_t kSelectionCount = 0x73U;
constexpr std::uint32_t kConfiguredUnit = 2U;
constexpr std::uint32_t kEmptySelection = 7U;
constexpr std::uint32_t kCandidateMask = 0x02U;
constexpr std::uint32_t kUnavailableMask = 0x04U;
constexpr std::uint32_t kMapInputBlockedMask = 0x04U;
constexpr std::uint32_t kStateDispatchOffset = 0x504U;
constexpr std::uint32_t kSentWindowMessage = 0x202U;

void __cdecl ignore_void() noexcept {}
void __fastcall ignore_this(void*, void*) noexcept {}
void __fastcall ignore_unit(void*, void*) noexcept {}
void __fastcall ignore_unit_value(void*, void*, std::uint32_t) noexcept {}
void __fastcall ignore_transition(
    void*, void*, std::uint8_t, std::int32_t, std::int32_t) noexcept {}
void __cdecl ignore_value(std::uint32_t) noexcept {}

std::uint8_t __fastcall default_configuration(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x0CU];
}

std::uint8_t __fastcall default_action_state(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x0BU];
}

std::uint8_t __fastcall default_status(const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x0EU];
}

std::uint32_t __fastcall default_mask(
    const void* record, void*, std::uint32_t mask) noexcept {
  return (static_cast<const std::uint8_t*>(record)[0x0DU] & mask) == mask;
}

std::uint32_t __cdecl default_map_flags() noexcept {
  return *reinterpret_cast<const std::uint8_t*>(kMapFlags);
}

std::uint32_t __cdecl default_game_window() noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, reinterpret_cast<const void*>(kGameWindow),
              sizeof(value));
  return value;
}

std::uint32_t __stdcall ignore_message(
    std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept {
  return 0U;
}

constexpr BattleSideRoundDependencies kDefaultDependencies = {
    &ignore_void,
    &ignore_transition,
    &ignore_this,
    &ignore_unit,
    &ignore_unit,
    &ignore_unit_value,
    &ignore_unit,
    &ignore_unit_value,
    &default_configuration,
    &default_action_state,
    &default_status,
    &default_mask,
    &default_map_flags,
    &ignore_value,
    &ignore_unit,
    &default_game_window,
    &ignore_message,
    &ignore_unit_value,
    &ignore_this,
    &ignore_unit,
};

BattleSideRoundDependencies dependencies = kDefaultDependencies;

void* unit_record(std::uint32_t index) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      kUnitRecords + index * kUnitRecordStride));
}

void* action_object() noexcept {
  return reinterpret_cast<void*>(kActionObject);
}

bool direct_scan_eligible(
    const BattleSideRoundDependencies& hooks, void* record,
    std::uint8_t selection) noexcept {
  return hooks.read_configuration(record, nullptr) == kConfiguredUnit &&
         hooks.read_default_action_state(record, nullptr) == selection &&
         hooks.read_unit_status(record, nullptr) != kEmptySelection &&
         hooks.test_unit_mask(record, nullptr, kUnavailableMask) == 0U &&
         hooks.test_unit_mask(record, nullptr, kCandidateMask) == 0U;
}

std::uint32_t load_u32(const std::uint8_t* address) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void store_u32(std::uint8_t* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

}  // namespace

BattleSideRoundDependencies& battle_side_round_dependencies() noexcept {
  return dependencies;
}

void reset_battle_side_round_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall execute_battle_side_round(void* state, void*) noexcept {
  auto& hooks = battle_side_round_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(state);
  store_u32(bytes + kStateDispatchOffset, 0U);

  std::uint8_t phase = 0U;
  while (phase < 2U) {
    if (bytes[1] != 0U) return;
    hooks.pump_window_message();

    if (phase == 1U) {
      hooks.render_phase_transition(
          state, nullptr, static_cast<std::uint8_t>(bytes[2] + 1U), 1, 0);
      bytes[0x10U] = 2U;
      hooks.poll_fixed_scene_count(state, nullptr);
      if (bytes[1] != 0U) return;
      for (std::uint32_t index = kEnemyFirst; index < kEnemyLast; ++index) {
        void* const record = unit_record(index);
        hooks.add_available_actions(record, nullptr);
        hooks.cycle_unit_action_slots(record, nullptr);
      }
      hooks.apply_side_unit_damage_records(state, nullptr, 1U);
      for (std::uint32_t index = kEnemyFirst; index < kEnemyLast; ++index) {
        hooks.apply_action_unit_outcome_delta(unit_record(index), nullptr);
      }
    } else {
      bytes[0x10U] = 1U;
      hooks.poll_fixed_scene_count(state, nullptr);
      if (bytes[1] != 0U) return;
    }

    hooks.assign_battle_action_order(
        state, nullptr, static_cast<std::uint32_t>(phase == 0U));
    std::int8_t selection = 0;
    while (bytes[1] == 0U && selection < 0x73) {
      hooks.pump_window_message();
      const std::uint8_t first = phase == 0U ? 0x00U : 0x23U;
      const std::uint8_t last = phase == 0U ? 0x23U : 0x73U;
      for (std::uint8_t index = first; index < last; ++index) {
        void* const record = unit_record(index);
        if (!direct_scan_eligible(hooks, record,
                                  static_cast<std::uint8_t>(selection))) {
          continue;
        }

        if ((hooks.read_map_flags() & kMapInputBlockedMask) == 0U) {
          hooks.update_game_window_cursor(0U);
          hooks.complete_action_unit_update(record, nullptr);
          hooks.send_window_message(hooks.read_game_window(),
                                    kSentWindowMessage, 0U, 0U);
          if (hooks.test_unit_mask(record, nullptr, kCandidateMask) != 0U) {
            hooks.execute_selected_unit_action(action_object(), nullptr, index);
          }
        }

        hooks.cleanup_inactive_units(state, nullptr);
        if (bytes[1] == 0U &&
            hooks.test_unit_mask(record, nullptr, kCandidateMask) != 0U) {
          hooks.refresh_action_map(record, nullptr);
          hooks.poll_fixed_scene_count(state, nullptr);
        }
        break;
      }

      if (load_u32(bytes + kStateDispatchOffset) != 0U) {
        hooks.assign_battle_action_order(
            state, nullptr, static_cast<std::uint32_t>(phase == 0U));
        store_u32(bytes + kStateDispatchOffset, 0U);
        selection = -1;
      }
      selection = static_cast<std::int8_t>(selection + 1);
    }
    ++phase;
  }
}

}  // namespace caocao::native
