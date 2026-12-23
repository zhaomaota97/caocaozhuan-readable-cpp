#include <caocao/native/battle_phase_cycle.hpp>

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

void __fastcall unavailable_record(void*, void*) noexcept {}

void __fastcall unavailable_transition(
    void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept {}

void __cdecl unavailable_status(std::uint32_t) noexcept {}

void __fastcall unavailable_prepare(
    void*, void*, std::uint32_t) noexcept {}

constexpr BattlePhaseCycleDependencies kDefaultDependencies = {
    &unavailable_record,
    &unavailable_transition,
    &unavailable_record,
    &unavailable_record,
    &unavailable_record,
    &unavailable_prepare,
    &unavailable_record,
    &unavailable_status,
    &unavailable_record,
    &unavailable_record,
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
