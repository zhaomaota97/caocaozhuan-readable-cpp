#pragma once

#include <cstdint>

namespace caocao::native {

using BattlePhaseRecordEntry = void(__fastcall*)(void* receiver, void*);
using BattlePhaseTransitionEntry = void(__fastcall*)(
    void* state, void*, std::uint32_t stage, std::uint32_t enemy_phase,
    std::uint32_t preserve_units);
using BattlePhaseStatusEntry = void(__cdecl*)(std::uint32_t enabled);
using BattlePhasePrepareEntry = void(__fastcall*)(
    void* state, void*, std::uint32_t enemy_phase);

struct BattlePhaseCycleDependencies {
  BattlePhaseRecordEntry refresh_round_indicator;
  BattlePhaseTransitionEntry render_phase_transition;
  BattlePhaseRecordEntry poll_fixed_scene;
  BattlePhaseRecordEntry add_unit_actions;
  BattlePhaseRecordEntry advance_unit_action_slots;
  BattlePhasePrepareEntry prepare_unit_actions;
  BattlePhaseRecordEntry finalize_unit_actions;
  BattlePhaseStatusEntry toggle_status_ui;
  BattlePhaseRecordEntry execute_round_body;
  BattlePhaseRecordEntry complete_round;
};

BattlePhaseCycleDependencies& battle_phase_cycle_dependencies() noexcept;
void reset_battle_phase_cycle_dependencies() noexcept;

// Refresh the round indicator, render the selected phase transition, prepare
// and finalize the 35 friendly unit action records for a non-enemy transition,
// then run the round body with status UI disabled in the native call order.
void __fastcall execute_battle_phase_cycle(
    void* state, void* unused_edx, std::uint32_t enemy_phase) noexcept;

}  // namespace caocao::native
