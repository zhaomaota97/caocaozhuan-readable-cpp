#pragma once

#include <caocao/native/battle_phase_process.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace battle_phase_process_test_support {

struct Vector {
  std::string name;
  std::uint32_t receiver_state;
  std::uint32_t sequence_result;
  std::uint32_t unit_mask;
  std::uint32_t clear_mask;
  std::uint32_t action_byte;
  std::uint32_t game_window;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector{};
    std::array<std::string, 6> values;
    if (!(row >> vector.name >> values[0] >> values[1] >> values[2] >>
          values[3] >> values[4] >> values[5])) continue;
    vector.receiver_state = parse_hex(values[0]);
    vector.sequence_result = parse_hex(values[1]);
    vector.unit_mask = parse_hex(values[2]);
    vector.clear_mask = parse_hex(values[3]);
    vector.action_byte = parse_hex(values[4]);
    vector.game_window = parse_hex(values[5]);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::string marker(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << value;
  return stream.str();
}

inline std::uint32_t address_of(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::array<std::uint8_t, 4> receiver{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t unit_index(const void* record) {
  const auto* const base = caocao::native::differential_unit_record_4b2c50(0U);
  return static_cast<std::uint32_t>(
      (static_cast<const std::uint8_t*>(record) - base) / 0x24U);
}

inline std::uint32_t action_index(const void* action) {
  const auto* const base = caocao::native::differential_action_record_4a1b68(0U);
  return static_cast<std::uint32_t>(
      (static_cast<const std::uint8_t*>(action) - base) / 0x48U);
}

inline void __fastcall capture_update_title(
    void* object, void*, std::int32_t selector) noexcept {
  context().events += "update-title:" + hex32(address_of(object)) + ':' +
                      std::to_string(selector) + ';';
}

inline void __cdecl capture_menu(std::uint32_t value) noexcept {
  context().events += "menu:" + hex32(value) + ';';
}

inline void __fastcall capture_clear(void*, void*) noexcept {
  context().events += "clear;";
}

inline void __cdecl capture_hide() noexcept {
  context().events += "hide;";
}

inline std::int32_t __stdcall capture_update_window(void* window) noexcept {
  context().events += "update-window:" + hex32(address_of(window)) + ';';
  return 1;
}

inline std::uint32_t __fastcall capture_sequence(
    void* object, void*, std::uint32_t value) noexcept {
  context().events += "sequence:" + hex32(address_of(object)) + ':' +
                      hex32(value) + ';';
  return context().vector->sequence_result;
}

inline void __cdecl capture_pump() noexcept {
  context().events += "pump;";
}

inline std::uint8_t __fastcall capture_record_state(
    const void* record, void*) noexcept {
  const auto index = unit_index(record);
  const auto state = static_cast<std::uint8_t>(
      (context().vector->unit_mask >> (index & 31U)) & 1U ? 2U : 0U);
  context().events += "unit:" + std::to_string(index) + ':' +
                      std::to_string(state) + ';';
  return state;
}

inline std::uint32_t __fastcall capture_action_index(
    const void* record, void*) noexcept {
  const auto index = unit_index(record);
  context().events += "action-index:" + std::to_string(index) + ';';
  return index;
}

inline std::uint32_t __cdecl capture_configuration(
    std::uint32_t index) noexcept {
  const auto clear = (index & context().vector->clear_mask) == 0U;
  context().events += "configuration:" + std::to_string(index) + ':' +
                      (clear ? "1;" : "0;");
  return clear ? 1U : 0U;
}

inline std::uint8_t __fastcall capture_action_byte(
    const void* action, void*) noexcept {
  context().events += "byte:" + std::to_string(action_index(action)) + ';';
  return static_cast<std::uint8_t>(context().vector->action_byte);
}

inline std::uint32_t __cdecl capture_sum(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t limit) noexcept {
  const auto sum = (first & 0xFFU) + (second & 0xFFU);
  const auto bounded = limit & 0xFFU;
  const auto result = sum < bounded ? sum : bounded;
  context().events += "sum:" + marker(first & 0xFFU) + ':' +
                      marker(second & 0xFFU) + ':' + marker(bounded) + ':' +
                      marker(result) + ';';
  return result;
}

inline void __fastcall capture_store(
    void* action, void*, std::uint32_t value) noexcept {
  context().events += "store:" + std::to_string(action_index(action)) + ':' +
                      marker(value) + ';';
}

inline void __cdecl capture_reset_session() noexcept {
  context().events += "reset-session;";
}

inline void __cdecl capture_reset_layout() noexcept {
  context().events += "reset-layout;";
}

inline void __cdecl capture_prompt() noexcept {
  context().events += "prompt;";
}

inline caocao::native::BattlePhaseProcessDependencies dependencies() {
  return {
      &capture_update_title,
      &capture_menu,
      &capture_clear,
      &capture_hide,
      &capture_update_window,
      &capture_sequence,
      &capture_pump,
      &capture_record_state,
      &capture_action_index,
      &capture_configuration,
      &capture_action_byte,
      &capture_sum,
      &capture_store,
      &capture_reset_session,
      &capture_reset_layout,
      &capture_prompt,
  };
}

inline std::string run(const Vector& input) {
  auto& current = context();
  current.vector = &input;
  current.events.clear();
  current.receiver.fill(0);
  current.receiver[1] = static_cast<std::uint8_t>(input.receiver_state);
  using namespace caocao::native;
  set_game_window_handle_4b6a68(input.game_window);
  reset_battle_phase_process_dependencies();
  battle_phase_process_dependencies() = dependencies();
  process_battle_phase_44ebfd(current.receiver.data(), nullptr);
  reset_battle_phase_process_dependencies();
  return "name=" + input.name + " events=" + current.events;
}

}  // namespace battle_phase_process_test_support
