#pragma once

#include <cstdint>

namespace caocao::native {

using BattlePhaseMethodIntEntry = void (__fastcall*)(
    void* object, void* unused_edx, std::int32_t value) noexcept;
using BattlePhaseValueEntry = void (__cdecl*)(std::uint32_t value) noexcept;
using BattlePhaseMethodEntry = void (__fastcall*)(void* object, void*) noexcept;
using BattlePhaseNoArgEntry = void (__cdecl*)() noexcept;
using BattlePhaseUpdateWindowEntry = std::int32_t (__stdcall*)(void*) noexcept;
using BattlePhaseSequenceEntry = std::uint32_t (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value) noexcept;
using BattlePhaseRecordByteEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using BattlePhaseRecordU32Entry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using BattlePhaseActionPredicateEntry = std::uint32_t (__cdecl*)(
    std::uint32_t action_index) noexcept;
using BattlePhaseActionByteEntry = std::uint8_t (__fastcall*)(
    const void* action, void* unused_edx) noexcept;
using BattlePhaseSaturatingEntry = std::uint32_t (__cdecl*)(
    std::uint32_t first, std::uint32_t second, std::uint32_t limit) noexcept;
using BattlePhaseActionStoreEntry = void (__fastcall*)(
    void* action, void* unused_edx, std::uint32_t value) noexcept;

struct BattlePhaseProcessDependencies {
  BattlePhaseMethodIntEntry update_title_window_476176;
  BattlePhaseValueEntry enable_game_menu_4759bc;
  BattlePhaseMethodEntry clear_map_state_44a421;
  BattlePhaseNoArgEntry hide_action_dialog_479bf1;
  BattlePhaseUpdateWindowEntry update_window;
  BattlePhaseSequenceEntry process_sequence_4180c1;
  BattlePhaseNoArgEntry pump_message_47eac4;
  BattlePhaseRecordByteEntry record_state_418c90;
  BattlePhaseRecordU32Entry action_index_45f670;
  BattlePhaseActionPredicateEntry action_configuration_clear_41a190;
  BattlePhaseActionByteEntry action_byte_44f9c0;
  BattlePhaseSaturatingEntry saturating_sum_47fab5;
  BattlePhaseActionStoreEntry store_action_byte_443180;
  BattlePhaseNoArgEntry reset_session_window_4764b8;
  BattlePhaseNoArgEntry reset_game_window_47b4f7;
  BattlePhaseNoArgEntry prompt_and_save_44ed5b;
};

BattlePhaseProcessDependencies& battle_phase_process_dependencies() noexcept;
void reset_battle_phase_process_dependencies() noexcept;

// Native function 0x0044EBFD. Hide and refresh the title/menu/window state,
// then when receiver byte +1 is 2, wait for sequence state 2 or 4, scan the 35
// player unit records, and for eligible state-2 records saturate action byte
// +0 from 1 and store it at action byte +0x28. The tail always resets session
// and game windows, runs the save prompt, and processes the sequence once more.
void __fastcall process_battle_phase_44ebfd(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
