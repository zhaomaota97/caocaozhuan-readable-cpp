#include <caocao/native/battle_phase_state_machine.hpp>

#include <caocao/native/action_commit_sequence.hpp>
#include <caocao/native/action_dialog_lifecycle.hpp>
#include <caocao/native/battle_phase_cycle.hpp>
#include <caocao/native/battle_phase_process.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/palette_transition.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_title_scene.hpp>
#include <caocao/native/weather_selection_update.hpp>
#include <caocao/native/window_runtime.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kRoundTriggerAddress = 0x004B4238U;
constexpr std::uintptr_t kActionRecordTable = 0x004B2C50U;
constexpr std::uint32_t kActionRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordCount = 0x23U;
constexpr std::uintptr_t kFixedTitleObject = 0x004B6BC0U;
constexpr std::uintptr_t kAbortTitleArguments = 0x0048E220U;

template <typename T>
T* native_pointer(std::uintptr_t address) noexcept {
  return reinterpret_cast<T*>(address);
}

std::uint32_t load_u32(const void* address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void trace_battle_state(
    const char* event, const std::uint8_t* bytes,
    std::uint32_t caller_argument) noexcept {
  if (!readable_runtime_trace_enabled()) return;
  std::fprintf(
      stderr,
      "battle-phase-state event=%s state=%u phase=%u limit=%u caller=%lu\n",
      event, static_cast<unsigned int>(bytes[1]),
      static_cast<unsigned int>(bytes[2]),
      static_cast<unsigned int>(bytes[3]),
      static_cast<unsigned long>(caller_argument));
  std::fflush(stderr);
}

void __fastcall default_update_weather(
    void* state, void* edx, std::uint32_t requested) noexcept {
  update_weather_selection(state, edx, requested);
}

void __fastcall default_execute_phase(
    void* state, void* edx, std::uint32_t caller_argument) noexcept {
  execute_battle_phase_cycle(state, edx, caller_argument);
}

void __fastcall default_clear_state_u32(void* state, void* edx) noexcept {
  clear_u32(state);
  (void)edx;
}

void __fastcall default_update_title_content(
    void* state, void* edx, std::uint32_t selector) noexcept {
  update_title_window_content(
      state, edx, static_cast<std::int32_t>(selector));
}

std::uint32_t __fastcall default_read_record_value(
    const void* record, void*) noexcept {
  return load_u32(record);
}

void __fastcall default_reset_action(
    void* record, void* edx, std::uint32_t first,
    std::uint32_t second) noexcept {
  reset_action_state(record, edx, first, second);
}

std::uint8_t __cdecl default_read_record_configuration(
    const void* record) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

void __fastcall default_process_battle_phase(void* state, void* edx) noexcept {
  process_battle_phase(state, edx);
}

void __cdecl default_clear_round_trigger() noexcept {
  *reinterpret_cast<std::uint8_t*>(kRoundTriggerAddress) = 0;
}

void* __stdcall default_action_records() noexcept {
  return native_pointer<void>(kActionRecordTable);
}

constexpr BattlePhaseStateMachineDependencies kDefaultDependencies = {
    &default_clear_round_trigger,
    &default_action_records,
    &default_update_weather,
    &default_execute_phase,
    &default_clear_state_u32,
    &hide_action_dialog,
    &default_update_title_content,
    &release_and_fade_loaded_palette,
    &reset_window_layout,
    &reset_session_window,
    &execute_title_menu_action,
    &default_read_record_value,
    &default_reset_action,
    &default_read_record_configuration,
    &default_process_battle_phase,
};

BattlePhaseStateMachineDependencies dependencies = kDefaultDependencies;

}  // namespace

BattlePhaseStateMachineDependencies&
battle_phase_state_machine_dependencies() noexcept {
  return dependencies;
}

void reset_battle_phase_state_machine_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __fastcall run_battle_phase_state_machine(
    void* state, void*, std::uint32_t caller_argument) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(state);
  trace_battle_state("enter", bytes, caller_argument);

  while (true) {
    if (bytes[1] != 0U) break;
    if (static_cast<std::uint32_t>(bytes[3]) <=
        static_cast<std::uint32_t>(bytes[2])) {
      const std::array<std::uint32_t, 1> title_arguments = {
          static_cast<std::uint32_t>(kAbortTitleArguments),
      };
      (void)hooks.execute_title_action(2U, title_arguments.data());

      auto cleared = false;
      auto* const record_table = static_cast<std::uint8_t*>(
          hooks.action_records());
      for (std::uint32_t index = 0; index < kActionRecordCount; ++index) {
        auto* const record = record_table + index * kActionRecordStride;
        if (hooks.read_record_value(record, nullptr) == 0U) {
          hooks.reset_action(record, nullptr, 0U, 0U);
          cleared = true;
        }
      }

      auto* const first_record = record_table;
      if (!cleared &&
          hooks.read_record_configuration(first_record) == 2U) {
        hooks.reset_action(first_record, nullptr, 0U, 0U);
      }
      bytes[1] = 3U;
      trace_battle_state("limit-terminal", bytes, caller_argument);
      break;
    }

    hooks.clear_round_trigger();
    if (bytes[1] == 0U && caller_argument == 0U && bytes[2] != 0U) {
      hooks.update_weather(state, nullptr, 0xFFU);
    }

    if (bytes[1] == 0U) {
      hooks.execute_phase(state, nullptr, caller_argument);
      trace_battle_state("phase-return", bytes, caller_argument);
      caller_argument = 0U;
      if (bytes[1] == 5U) {
        hooks.clear_state_u32(state, nullptr);
        hooks.hide_action_dialog();
        hooks.update_title_content(
            native_pointer<void>(kFixedTitleObject), nullptr, 0U);
        hooks.release_palette();
        hooks.reset_window_layout();
        hooks.reset_session_window();
        trace_battle_state("state-five-return", bytes, caller_argument);
        return bytes[1];
      }
    }

    ++bytes[2];
  }

  trace_battle_state("process-begin", bytes, caller_argument);
  hooks.process_battle_phase(state, nullptr);
  trace_battle_state("return", bytes, caller_argument);
  return bytes[1];
}

}  // namespace caocao::native
