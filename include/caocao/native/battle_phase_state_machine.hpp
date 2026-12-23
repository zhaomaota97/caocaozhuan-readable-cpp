#pragma once

#include <cstdint>

namespace caocao::native {

using BattleStateMachineStateEntry = void (__fastcall*)(
    void* state, void* unused_edx) noexcept;
using BattleStateMachineValueEntry = void (__fastcall*)(
    void* state, void* unused_edx, std::uint32_t value) noexcept;
using BattleStateMachineClearEntry = void (__fastcall*)(
    void* state, void* unused_edx) noexcept;
using BattleStateMachineNoArgEntry = void (__cdecl*)() noexcept;
using BattleStateMachineTableEntry = void* (__stdcall*)() noexcept;
using BattleStateMachineRecordEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using BattleStateMachineRecordResetEntry = void (__fastcall*)(
    void* record, void* unused_edx, std::uint32_t first,
    std::uint32_t second) noexcept;
using BattleStateMachineRecordByteEntry = std::uint8_t (__cdecl*)(
    const void* record) noexcept;
using BattleStateMachineTitleActionEntry = std::uint32_t (__cdecl*)(
    std::uint32_t mode, const std::uint32_t* arguments) noexcept;

struct BattlePhaseStateMachineDependencies {
  BattleStateMachineNoArgEntry clear_round_trigger;
  BattleStateMachineTableEntry action_records;
  BattleStateMachineValueEntry update_weather;
  BattleStateMachineValueEntry execute_phase;
  BattleStateMachineClearEntry clear_state_u32;
  BattleStateMachineNoArgEntry hide_action_dialog;
  BattleStateMachineValueEntry update_title_content;
  BattleStateMachineNoArgEntry release_palette;
  BattleStateMachineNoArgEntry reset_window_layout;
  BattleStateMachineNoArgEntry reset_session_window;
  BattleStateMachineTitleActionEntry execute_title_action;
  BattleStateMachineRecordEntry read_record_value;
  BattleStateMachineRecordResetEntry reset_action;
  BattleStateMachineRecordByteEntry read_record_configuration;
  BattleStateMachineStateEntry process_battle_phase;
};

BattlePhaseStateMachineDependencies&
battle_phase_state_machine_dependencies() noexcept;
void reset_battle_phase_state_machine_dependencies() noexcept;

// Advance the session phase byte through the native bounded loop. The caller
// argument is consumed by the first phase execution, weather selection is
// serviced only on later zero-argument iterations, state five returns through
// the cleanup chain, and every other terminal path scans the 35 action records
// before entering the battle-phase processor. The returned state byte is read
// again after that processor.
std::uint8_t __fastcall run_battle_phase_state_machine(
    void* state, void* unused_edx, std::uint32_t caller_argument) noexcept;

}  // namespace caocao::native
