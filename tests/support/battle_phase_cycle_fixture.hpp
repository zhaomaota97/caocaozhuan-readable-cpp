#pragma once

#include <caocao/native/battle_phase_cycle.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace battle_phase_cycle_test_support {

constexpr std::size_t kRecordSize = 0x524U;

struct Vector {
  std::string name;
  std::uint32_t record_seed = 0U;
  std::uint32_t flag_byte = 0U;
  std::uint32_t stage_byte = 0U;
  std::uint32_t trailing_byte = 0U;
  std::uint32_t enemy_phase = 0U;
  std::string expected;
};

struct Context {
  const void* state = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0U; index < count; ++index) {
    output << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return output.str();
}

inline std::uint32_t parse_hex(const std::string& value) {
  if (value.empty()) return 0U;
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 7> columns;
    std::size_t start = 0U;
    for (std::size_t index = 0U; index < columns.size(); ++index) {
      const auto end = line.find('\t', start);
      columns[index] = line.substr(
          start, end == std::string::npos ? std::string::npos : end - start);
      if (end == std::string::npos) break;
      start = end + 1U;
    }
    Vector vector;
    vector.name = columns[0];
    vector.record_seed = parse_hex(columns[1]);
    vector.flag_byte = parse_hex(columns[2]);
    vector.stage_byte = parse_hex(columns[3]);
    vector.trailing_byte = parse_hex(columns[4]);
    vector.enemy_phase = parse_hex(columns[5]);
    vector.expected = columns[6];
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline void trace(const std::string& text) {
  context().events += text + ';';
}

inline std::string receiver_name(const void* receiver) {
  if (receiver == context().state) return "record";
  const auto address = reinterpret_cast<std::uintptr_t>(receiver);
  constexpr std::uintptr_t kUnits = 0x004B2C50U;
  constexpr std::uintptr_t kStride = 0x24U;
  if (address >= kUnits && address < kUnits + 0x73U * kStride &&
      (address - kUnits) % kStride == 0U) {
    return "unit:" + hex32(static_cast<std::uint32_t>(
        (address - kUnits) / kStride));
  }
  return "other";
}

inline void __fastcall refresh_round_indicator(void* receiver, void*) noexcept {
  trace("reset:" + receiver_name(receiver));
}

inline void __fastcall render_phase_transition(
    void* receiver, void*, std::uint32_t stage,
    std::uint32_t enemy_phase, std::uint32_t preserve_units) noexcept {
  trace("render:" + receiver_name(receiver) + ':' + hex32(stage) + ':' +
        hex32(enemy_phase) + ':' + hex32(preserve_units));
}

inline void __fastcall poll_fixed_scene(void* receiver, void*) noexcept {
  trace("poll:" + receiver_name(receiver));
}

inline void __fastcall add_unit_actions(void* receiver, void*) noexcept {
  trace("availability:" + receiver_name(receiver));
}

inline void __fastcall advance_unit_action_slots(
    void* receiver, void*) noexcept {
  trace("advance:" + receiver_name(receiver));
}

inline void __fastcall prepare_unit_actions(
    void* receiver, void*, std::uint32_t enemy_phase) noexcept {
  trace("prepare:" + receiver_name(receiver) + ':' + hex32(enemy_phase));
}

inline void __fastcall finalize_unit_actions(void* receiver, void*) noexcept {
  trace("finalize:" + receiver_name(receiver));
}

inline void __cdecl toggle_status_ui(std::uint32_t enabled) noexcept {
  trace("status:" + hex32(enabled));
}

inline void __fastcall execute_round_body(void* receiver, void*) noexcept {
  trace("execute:" + receiver_name(receiver));
}

inline void __fastcall complete_round(void* receiver, void*) noexcept {
  trace("complete:" + receiver_name(receiver));
}

inline caocao::native::BattlePhaseCycleDependencies dependencies() {
  return {
      &refresh_round_indicator,
      &render_phase_transition,
      &poll_fixed_scene,
      &add_unit_actions,
      &advance_unit_action_slots,
      &prepare_unit_actions,
      &finalize_unit_actions,
      &toggle_status_ui,
      &execute_round_body,
      &complete_round,
  };
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, kRecordSize> state;
  state.fill(static_cast<std::uint8_t>(vector.record_seed));
  state[1] = static_cast<std::uint8_t>(vector.flag_byte);
  state[2] = static_cast<std::uint8_t>(vector.stage_byte);
  state[3] = static_cast<std::uint8_t>(vector.trailing_byte);
  auto& current = context();
  current.state = state.data();
  current.events.clear();

  caocao::native::battle_phase_cycle_dependencies() = dependencies();
  caocao::native::execute_battle_phase_cycle(
      state.data(), nullptr, vector.enemy_phase);
  caocao::native::reset_battle_phase_cycle_dependencies();

  return "name=" + vector.name + " state=" +
         hex_bytes(state.data(), state.size()) + " events=" +
         current.events;
}

}  // namespace battle_phase_cycle_test_support
