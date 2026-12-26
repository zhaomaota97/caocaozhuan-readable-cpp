#pragma once

#include <caocao/native/battle_phase_state_machine.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace battle_phase_state_machine_test_support {

struct Vector {
  std::string name;
  std::uint32_t state_seed;
  std::uint32_t state_byte;
  std::uint32_t state_index;
  std::uint32_t state_limit;
  std::uint32_t caller_argument;
  std::uint32_t phase_state;
  std::uint32_t phase_set_call;
  std::uint32_t zero_record_count;
  std::uint32_t configuration_byte;
  std::uint32_t tail_state;
  std::uint32_t trigger_initial;
  std::uint32_t record_value;
};

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 0x20> state{};
  std::array<std::uint8_t, 0x23 * 0x24> records{};
  std::uint8_t trigger = 0;
  std::uint32_t scanned = 0;
  std::uint32_t phase_calls = 0;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::uint32_t address(const void* value) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(value));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 13> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        parse_hex(fields[6]), parse_hex(fields[7]), parse_hex(fields[8]),
        parse_hex(fields[9]), parse_hex(fields[10]), parse_hex(fields[11]),
        parse_hex(fields[12])});
  }
  return vectors;
}

inline void __cdecl clear_round_trigger() noexcept {
  context().trigger = 0;
}

inline void* __stdcall action_records() noexcept {
  return context().records.data();
}

inline std::string record_offset(const void* record) {
  const auto base = reinterpret_cast<std::uintptr_t>(context().records.data());
  const auto value = reinterpret_cast<std::uintptr_t>(record);
  return "+" + hex32(static_cast<std::uint32_t>(value - base));
}

inline void __fastcall update_weather(
    void* state, void*, std::uint32_t requested) noexcept {
  context().trace += "weather=self:" +
      hex32(requested) + ";";
}

inline void __fastcall execute_phase(
    void* state, void*, std::uint32_t caller_argument) noexcept {
  auto& current = context();
  current.trace += "phase=self:" +
      hex32(caller_argument) + ";";
  ++current.phase_calls;
  if (current.vector->phase_set_call == current.phase_calls) {
    static_cast<std::uint8_t*>(state)[1] = static_cast<std::uint8_t>(
        current.vector->phase_state);
  }
}

inline void __fastcall clear_state_u32(void* state, void*) noexcept {
  context().trace += "clear=self;";
  auto value = std::uint32_t{0};
  std::memcpy(static_cast<std::uint8_t*>(state) + 0x14, &value,
              sizeof(value));
}

inline void __cdecl hide_action_dialog() noexcept {
  context().trace += "hide;";
}

inline void __fastcall update_title_content(
    void* state, void*, std::uint32_t selector) noexcept {
  context().trace += "title=" + hex32(address(state)) + ":" +
      hex32(selector) + ";";
}

inline void __cdecl release_palette() noexcept {
  context().trace += "palette;";
}

inline void __cdecl reset_window_layout() noexcept {
  context().trace += "layout;";
}

inline void __cdecl reset_session_window() noexcept {
  context().trace += "session;";
}

inline std::uint32_t __cdecl execute_title_action(
    std::uint32_t mode, const std::uint32_t* arguments) noexcept {
  context().trace += "menu=" + hex32(mode) + ":" +
      hex32(arguments == nullptr ? 0U : arguments[0]) + ";";
  return 1;
}

inline std::uint32_t __fastcall read_record_value(
    const void* record, void*) noexcept {
  auto& current = context();
  ++current.scanned;
  std::uint32_t value = 0;
  std::memcpy(&value, record, sizeof(value));
  return value;
}

inline void __fastcall reset_action(
    void* record, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  context().trace += "reset=" + record_offset(record) + ":" +
      hex32(first) + ":" + hex32(second) + ";";
}

inline std::uint8_t __cdecl read_record_configuration(
    const void* record) noexcept {
  context().trace += "config=" + record_offset(record) + ";";
  return static_cast<std::uint8_t>(context().vector->configuration_byte);
}

inline void __fastcall process_battle_phase(void* state, void*) noexcept {
  auto& current = context();
  current.trace += "process=self;";
  static_cast<std::uint8_t*>(state)[1] = static_cast<std::uint8_t>(
      current.vector->tail_state);
}

inline std::string memory_hex() {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < 4; ++index) {
    stream << std::setw(2)
           << static_cast<unsigned int>(context().state[index]);
  }
  stream << ":14=";
  for (std::size_t index = 0x14; index < 0x18; ++index) {
    stream << std::setw(2)
           << static_cast<unsigned int>(context().state[index]);
  }
  stream << ":trigger=" << std::setw(2)
         << static_cast<unsigned int>(context().trigger);
  return stream.str();
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.state.fill(0);
  current.state[0] = static_cast<std::uint8_t>(vector.state_seed);
  current.state[1] = static_cast<std::uint8_t>(vector.state_byte);
  current.state[2] = static_cast<std::uint8_t>(vector.state_index);
  current.state[3] = static_cast<std::uint8_t>(vector.state_limit);
  const auto state_field = std::uint32_t{0x55667788U};
  std::memcpy(current.state.data() + 0x14, &state_field,
              sizeof(state_field));
  current.records.fill(0);
  for (std::uint32_t index = vector.zero_record_count;
       index < 0x23U; ++index) {
    std::memcpy(current.records.data() + index * 0x24U,
                &vector.record_value, sizeof(vector.record_value));
  }
  current.trigger = static_cast<std::uint8_t>(vector.trigger_initial);
  current.scanned = 0;
  current.phase_calls = 0;
  current.trace.clear();

  battle_phase_state_machine_dependencies() = {
      &clear_round_trigger,
      &action_records,
      &update_weather,
      &execute_phase,
      &clear_state_u32,
      &hide_action_dialog,
      &update_title_content,
      &release_palette,
      &reset_window_layout,
      &reset_session_window,
      &execute_title_action,
      &read_record_value,
      &reset_action,
      &read_record_configuration,
      &process_battle_phase,
  };

  const auto result = run_battle_phase_state_machine(
      current.state.data(), nullptr, vector.caller_argument);
  reset_battle_phase_state_machine_dependencies();

  return vector.name + "|result=" + hex32(result) +
      ";scanned=" + hex32(current.scanned) +
      ";memory=" + memory_hex() + ";trace=" + current.trace;
}

}  // namespace battle_phase_state_machine_test_support
