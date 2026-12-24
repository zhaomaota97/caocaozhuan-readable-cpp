#pragma once

#include <cstdint>

namespace caocao::native {

using SideRoundVoidEntry = void(__cdecl*)();
using SideRoundThisEntry = void(__fastcall*)(void* object, void* unused_edx);
using SideRoundUnitEntry = void(__fastcall*)(
    void* unit_record, void* unused_edx);
using SideRoundUnitValueEntry = void(__fastcall*)(
    void* unit_record, void* unused_edx, std::uint32_t value);
using SideRoundUnitByteEntry = std::uint8_t(__fastcall*)(
    const void* unit_record, void* unused_edx);
using SideRoundUnitMaskEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx, std::uint32_t mask);
using SideRoundTransitionEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::uint8_t stage,
    std::int32_t enemy_phase, std::int32_t preserve_units);
using SideRoundSideEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t side);
using SideRoundValueEntry = void(__cdecl*)(std::uint32_t value);
using SideRoundU32Entry = std::uint32_t(__cdecl*)();
using SideRoundWindowEntry = std::uint32_t(__stdcall*)(
    std::uint32_t window, std::uint32_t message, std::uint32_t first,
    std::uint32_t second);

struct BattleSideRoundDependencies {
  SideRoundVoidEntry pump_window_message;
  SideRoundTransitionEntry render_phase_transition;
  SideRoundThisEntry poll_fixed_scene_count;
  SideRoundUnitEntry add_available_actions;
  SideRoundUnitEntry cycle_unit_action_slots;
  SideRoundSideEntry apply_side_unit_damage_records;
  SideRoundUnitEntry apply_action_unit_outcome_delta;
  SideRoundSideEntry assign_battle_action_order;
  SideRoundUnitByteEntry read_configuration;
  SideRoundUnitByteEntry read_default_action_state;
  SideRoundUnitByteEntry read_unit_status;
  SideRoundUnitMaskEntry test_unit_mask;
  SideRoundU32Entry read_map_flags;
  SideRoundValueEntry update_game_window_cursor;
  SideRoundUnitEntry complete_action_unit_update;
  SideRoundU32Entry read_game_window;
  SideRoundWindowEntry send_window_message;
  SideRoundUnitValueEntry execute_selected_unit_action;
  SideRoundThisEntry cleanup_inactive_units;
  SideRoundUnitEntry refresh_action_map;
};

BattleSideRoundDependencies& battle_side_round_dependencies() noexcept;
void reset_battle_side_round_dependencies() noexcept;

// Execute the two native battle-side scans. Phase zero prepares friendly slots
// 0x00..0x22 and phase one prepares enemy slots 0x23..0x72, including action
// availability, damage settlement, action ordering and the first matching
// selected-unit action. A nonzero dispatch request at state +0x504 reruns the
// current phase's order assignment and restarts its selection scan.
void __fastcall execute_battle_side_round(void* state, void*) noexcept;

}  // namespace caocao::native
