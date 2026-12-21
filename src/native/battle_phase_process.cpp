#include <caocao/native/battle_phase_process.hpp>

#include <caocao/native/action_dialog_lifecycle.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/sequence_control_flow.hpp>
#include <caocao/native/save_prompt_sequence.hpp>
#include <caocao/native/window_runtime.hpp>
#include <caocao/native/window_state.hpp>

#include <Windows.h>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTitleWindowState4b6bc0 = 0x004B6BC0U;
constexpr std::uintptr_t kSequenceState492f90 = 0x00492F90U;

std::int32_t __stdcall default_update_window(void* window) noexcept {
  return ::UpdateWindow(static_cast<HWND>(window));
}

std::uint32_t __fastcall default_sequence(
    void* object, void*, std::uint32_t) noexcept {
  return process_sequence_control_4180c1(object, nullptr);
}

std::uint8_t __fastcall default_record_state(
    const void* record, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

void __fastcall default_clear_map_state(void* object, void*) noexcept {
  clear_u32_44a421(object);
}

std::uint32_t __fastcall default_action_index(
    const void* record, void*) noexcept {
  return field_u32_45f670(record);
}

std::uint32_t __cdecl default_action_configuration(
    std::uint32_t action_index) noexcept {
  return action_record_configuration_is_clear_41a190(action_index) ? 1U : 0U;
}

std::uint8_t __fastcall default_action_byte(
    const void* action, void*) noexcept {
  return field_u8_44f9c0(action);
}

void __fastcall default_store_action(
    void* action, void*, std::uint32_t value) noexcept {
  store_u8_443180(action, value);
}

const BattlePhaseProcessDependencies kDefaultDependencies = {
    &update_title_window_content_476176,
    &enable_game_menu_4759bc,
    &default_clear_map_state,
    &hide_action_dialog_479bf1,
    &default_update_window,
    &default_sequence,
    &pump_window_message_47eac4,
    &default_record_state,
    &default_action_index,
    &default_action_configuration,
    &default_action_byte,
    &saturating_byte_sum_47fab5,
    &default_store_action,
    &reset_session_window_4764b8,
    &reset_window_layout_47b4f7,
    &prompt_and_save_state_44ed5b,
};

BattlePhaseProcessDependencies dependencies = kDefaultDependencies;

}  // namespace

BattlePhaseProcessDependencies& battle_phase_process_dependencies() noexcept {
  return dependencies;
}

void reset_battle_phase_process_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall process_battle_phase_44ebfd(
    void* receiver, void*) noexcept {
  auto& access = battle_phase_process_dependencies();
  auto* const title_state =
      reinterpret_cast<void*>(kTitleWindowState4b6bc0);
  void* const main_window =
      reinterpret_cast<void*>(game_window_handle_4b6a68());
  auto* const sequence_state =
      reinterpret_cast<void*>(kSequenceState492f90);

  access.update_title_window_476176(title_state, nullptr, 0);
  access.enable_game_menu_4759bc(0U);
  access.clear_map_state_44a421(receiver, nullptr);
  access.hide_action_dialog_479bf1();
  (void)access.update_window(main_window);

  if (static_cast<std::uint8_t*>(receiver)[1] == 2U) {
    std::uint32_t sequence = 0U;
    while (sequence != 4U && sequence != 2U) {
      sequence = access.process_sequence_4180c1(sequence_state, nullptr, 0U);
      access.pump_message_47eac4();
    }

    for (std::uint8_t index = 0; index < 0x23U; ++index) {
      auto* const record = differential_unit_record_4b2c50(index);
      if (access.record_state_418c90(record, nullptr) != 2U) continue;
      const auto action_index = access.action_index_45f670(record, nullptr);
      if (access.action_configuration_clear_41a190(action_index) == 0U) {
        continue;
      }
      const auto read_action_index =
          access.action_index_45f670(record, nullptr);
      auto* const action =
          differential_action_record_4a1b68(read_action_index);
      const auto current = access.action_byte_44f9c0(action, nullptr);
      const auto updated =
          access.saturating_sum_47fab5(current, 1U, 0xFFU);
      const auto store_action_index =
          access.action_index_45f670(record, nullptr);
      auto* const store_action =
          differential_action_record_4a1b68(store_action_index);
      access.store_action_byte_443180(store_action, nullptr, updated);
    }

    access.reset_session_window_4764b8();
    access.reset_game_window_47b4f7();
    access.prompt_and_save_44ed5b();
    (void)access.process_sequence_4180c1(sequence_state, nullptr, 0U);
  }
}

}  // namespace caocao::native
