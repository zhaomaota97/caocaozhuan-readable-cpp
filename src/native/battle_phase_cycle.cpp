#include <caocao/native/battle_phase_cycle.hpp>

#include <caocao/native/action_availability.hpp>
#include <caocao/native/action_unit_outcome_delta.hpp>
#include <caocao/native/active_battle_round.hpp>
#include <caocao/native/battle_side_round.hpp>
#include <caocao/native/map_phase_transition.hpp>
#include <caocao/native/side_unit_damage.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
#include <caocao/native/startup_notice_control.hpp>
#include <caocao/native/status_ui_toggle.hpp>

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kFriendlyUnitCount = 0x23U;
constexpr std::size_t kStatusToggleOffset = 0x520U;

void __fastcall default_refresh_round_indicator(void* state, void* unused) noexcept {
  (void)forward_receiver_pair(state, unused);
}

void __fastcall default_render_phase_transition(
    void* state, void* unused, std::uint32_t stage,
    std::uint32_t enemy_phase, std::uint32_t preserve_units) noexcept {
  render_map_phase_transition(
      state, unused, static_cast<std::uint8_t>(stage),
      static_cast<std::int32_t>(enemy_phase),
      static_cast<std::int32_t>(preserve_units));
}

void __fastcall default_add_unit_actions(void* record, void* unused) noexcept {
  add_available_actions(record, unused);
}

void __fastcall default_advance_unit_action_slots(
    void* record, void* unused) noexcept {
  cycle_unit_action_slots(record, unused);
}

void __fastcall default_prepare_unit_actions(
    void* state, void* unused, std::uint32_t side) noexcept {
  apply_side_unit_damage_records(state, unused, side);
}

void __fastcall default_finalize_unit_actions(
    void* record, void* unused) noexcept {
  apply_action_unit_outcome_delta(record, unused);
}

constexpr BattlePhaseCycleDependencies kDefaultDependencies = {
    &default_refresh_round_indicator,
    &default_render_phase_transition,
    &poll_fixed_scene_count,
    &default_add_unit_actions,
    &default_advance_unit_action_slots,
    &default_prepare_unit_actions,
    &default_finalize_unit_actions,
    &toggle_status_ui,
    &execute_active_battle_round,
    &execute_battle_side_round,
};

BattlePhaseCycleDependencies dependencies = kDefaultDependencies;

void* unit_record(std::uint32_t index) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      kUnitRecords + index * kUnitRecordStride));
}

void store_u32(void* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

}  // namespace

BattlePhaseCycleDependencies&
battle_phase_cycle_dependencies() noexcept {
  return dependencies;
}

void reset_battle_phase_cycle_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall execute_battle_phase_cycle(
    void* state, void*, std::uint32_t enemy_phase) noexcept {
  auto& hooks = battle_phase_cycle_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(state);

  hooks.refresh_round_indicator(state, nullptr);
  hooks.render_phase_transition(
      state, nullptr, static_cast<std::uint32_t>(bytes[2]) + 1U, 0U,
      enemy_phase);

  if (enemy_phase == 0U) {
    bytes[0x10] = 0U;
    hooks.poll_fixed_scene(state, nullptr);
    if (bytes[1] != 0U) return;

    for (std::uint32_t index = 0U; index < kFriendlyUnitCount; ++index) {
      void* const record = unit_record(index);
      hooks.add_unit_actions(record, nullptr);
      hooks.advance_unit_action_slots(record, nullptr);
    }

    hooks.prepare_unit_actions(state, nullptr, 0U);

    for (std::uint32_t index = 0U; index < kFriendlyUnitCount; ++index) {
      hooks.finalize_unit_actions(unit_record(index), nullptr);
    }
  }

  store_u32(bytes + kStatusToggleOffset, 1U);
  hooks.toggle_status_ui(1U);
  hooks.execute_round_body(state, nullptr);
  store_u32(bytes + kStatusToggleOffset, 0U);
  hooks.toggle_status_ui(0U);
  if (bytes[1] == 0U) hooks.complete_round(state, nullptr);
}

}  // namespace caocao::native
