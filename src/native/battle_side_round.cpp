#include <caocao/native/battle_side_round.hpp>

#include <caocao/native/action_availability.hpp>
#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/action_unit_outcome_delta.hpp>
#include <caocao/native/action_unit_record.hpp>
#include <caocao/native/battle_action_order_assignment.hpp>
#include <caocao/native/complete_action_unit_update.hpp>
#include <caocao/native/inactive_unit_cleanup.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/map_phase_transition.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/side_unit_damage.hpp>
#include <caocao/native/startup_notice_control.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/window_state.hpp>

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iostream>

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

void trace_side_round_phase(std::uint8_t phase) noexcept {
  if (readable_runtime_trace_enabled()) {
    std::cerr << "battle-side-round phase="
              << static_cast<unsigned int>(phase) << std::endl;
  }
}

void trace_side_round_end(std::uint8_t state_flag) noexcept {
  if (readable_runtime_trace_enabled()) {
    std::cerr << "battle-side-round end state="
              << static_cast<unsigned int>(state_flag) << std::endl;
  }
}

void trace_side_unit_snapshot(const char* boundary) noexcept {
  if (!readable_runtime_trace_enabled()) return;
  std::fprintf(stderr,
      "battle-side-unit-snapshot-start boundary=%s\n", boundary);
  for (std::uint32_t index = 0U; index < kSelectionCount; ++index) {
    const auto* const record = reinterpret_cast<const std::uint8_t*>(
        kUnitRecords + index * kUnitRecordStride);
    std::uint32_t attack = 0U;
    std::memcpy(&attack, record + 0x10U, sizeof(attack));
    if (record[6] == 0xFFU && record[7] == 0xFFU) {
      continue;
    }
    std::fprintf(stderr,
        "battle-side-unit-snapshot boundary=%s unit=%u x=%u y=%u "
        "config=%u action_state=%u flags=%u status=%u attack=%u\n",
        boundary, index, record[6], record[7], record[12], record[11],
        record[13], record[14], attack);
  }
  std::fprintf(stderr, "battle-side-unit-snapshot-end boundary=%s\n",
      boundary);
}

void trace_side_unit_overlap(const char* point) noexcept {
  if (!readable_runtime_trace_enabled()) return;
  for (std::uint32_t first = 0U; first < kSelectionCount; ++first) {
    const auto* const left = reinterpret_cast<const std::uint8_t*>(
        kUnitRecords + first * kUnitRecordStride);
    if ((left[6] == 0xFFU && left[7] == 0xFFU) || left[0x0CU] == 3U ||
        left[0x0EU] == 7U) {
      continue;
    }
    for (std::uint32_t second = first + 1U; second < kSelectionCount;
         ++second) {
      const auto* const right = reinterpret_cast<const std::uint8_t*>(
          kUnitRecords + second * kUnitRecordStride);
      if ((right[6] == 0xFFU && right[7] == 0xFFU) ||
          right[0x0CU] == 3U || right[0x0EU] == 7U) {
        continue;
      }
      if (left[6] == right[6] && left[7] == right[7]) {
        std::fprintf(stderr,
            "battle-side-overlap point=%s first=%u second=%u x=%u y=%u\n",
            point, first, second, left[6], left[7]);
      }
    }
    const auto occupant = action_occupant_at_tile(left + 6U);
    if (occupant != first) {
      std::fprintf(stderr,
          "battle-side-occupancy-mismatch point=%s unit=%u occupant=%u "
          "x=%u y=%u\n",
          point, first, occupant, left[6], left[7]);
    }
  }
}

void __fastcall default_render_phase_transition(
    void* state, void* unused_edx, std::uint8_t stage,
    std::int32_t enemy_phase, std::int32_t preserve_units) noexcept {
  render_map_phase_transition(
      state, unused_edx, stage, enemy_phase, preserve_units);
}

void __fastcall default_add_available_actions(void* unit, void* unused_edx) noexcept {
  add_available_actions(unit, unused_edx);
}

void __fastcall default_cycle_unit_action_slots(void* unit, void* unused_edx) noexcept {
  cycle_unit_action_slots(unit, unused_edx);
}

void __cdecl default_update_game_window_cursor(std::uint32_t cursor) noexcept {
  update_game_window_cursor(static_cast<std::int32_t>(cursor));
}

void __fastcall default_queue_unit_action_notification(
    void* unused_this, void* unused_edx, std::uint32_t unit_index) noexcept {
  queue_unit_action_notification(unused_this, unused_edx, unit_index);
}

void __fastcall default_cleanup_inactive_units(void*, void*) noexcept {
  cleanup_inactive_units();
}

void __fastcall default_refresh_action_map(void* unit, void* unused_edx) noexcept {
  refresh_action_map(unit, unused_edx);
}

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

std::uint32_t __stdcall default_send_window_message(
    std::uint32_t window, std::uint32_t message, std::uint32_t first,
    std::uint32_t second) noexcept {
  return static_cast<std::uint32_t>(get_send_message_entry()(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(window)), message,
      first, static_cast<std::intptr_t>(second)));
}

constexpr BattleSideRoundDependencies kDefaultDependencies = {
    &pump_window_message,
    &default_render_phase_transition,
    &poll_fixed_scene_count,
    &default_add_available_actions,
    &default_cycle_unit_action_slots,
    &apply_side_unit_damage_records,
    &apply_action_unit_outcome_delta,
    &assign_battle_action_order,
    &default_configuration,
    &default_action_state,
    &default_status,
    &default_mask,
    &default_map_flags,
    &default_update_game_window_cursor,
    &complete_action_unit_update,
    &default_game_window,
    &default_send_window_message,
    &default_queue_unit_action_notification,
    &default_cleanup_inactive_units,
    &default_refresh_action_map,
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
  trace_side_unit_snapshot("begin");

  std::uint8_t phase = 0U;
  while (phase < 2U) {
    if (bytes[1] != 0U) return;
    trace_side_round_phase(phase);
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

    trace_side_unit_snapshot("prepared");
    hooks.assign_battle_action_order(
        state, nullptr, static_cast<std::uint32_t>(phase == 0U));
    trace_side_unit_snapshot("assigned");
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

        const auto map_flags = hooks.read_map_flags();
        if (readable_runtime_trace_enabled()) {
          std::fprintf(stderr,
              "battle-side-round eligible phase=%u unit=%u selection=%u "
              "map_flags=%u\n", static_cast<unsigned int>(phase), index,
              static_cast<unsigned int>(selection), map_flags);
        }
        if ((map_flags & kMapInputBlockedMask) == 0U) {
          hooks.update_game_window_cursor(0U);
          hooks.complete_action_unit_update(record, nullptr);
          trace_side_unit_overlap("post-move");
          hooks.send_window_message(hooks.read_game_window(),
                                    kSentWindowMessage, 0U, 0U);
          if (hooks.test_unit_mask(record, nullptr, kCandidateMask) != 0U) {
            hooks.execute_selected_unit_action(action_object(), nullptr, index);
            trace_side_unit_overlap("post-action");
          }
        }

        hooks.cleanup_inactive_units(state, nullptr);
        trace_side_unit_overlap("post-cleanup");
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
  trace_side_unit_snapshot("end");
  trace_side_round_end(bytes[1]);
}

}  // namespace caocao::native
