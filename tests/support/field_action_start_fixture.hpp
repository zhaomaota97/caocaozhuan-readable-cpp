#pragma once

#include <caocao/native/field_action_start.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace field_action_start_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t action = 0U;
  std::uint32_t source_mode = 0U;
  std::uint32_t transition_result = 0U;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 4U) return {};
    vectors.push_back({
        fields[0], parse_word(fields[1]), parse_word(fields[2]),
        parse_word(fields[3])});
  }
  return vectors;
}

inline std::uint32_t __fastcall begin_transition(
    void*, void*, std::uint8_t action,
    std::uint8_t source_mode) noexcept {
  auto& current = context();
  current.trace += "transition:" + hex32(action) + ":" +
      hex32(source_mode) + ";";
  return current.vector->transition_result;
}

inline void __fastcall set_object_bits(
    void* object, void*, std::uint32_t bits) noexcept {
  auto* const state = static_cast<FieldActionState*>(object);
  state->reserved[0] = static_cast<std::uint8_t>(
      state->reserved[0] | (bits & 0xFFU));
  context().trace += "set-bits:" + hex32(bits) + ";";
}

inline void __fastcall refresh_global_events(
    void*, void*, std::uint32_t mode) noexcept {
  context().trace += "refresh:" + hex32(mode) + ";";
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();

  FieldActionState state{};
  state.reserved[0] = 0x81U;
  state.source_mode = static_cast<std::uint8_t>(vector.source_mode);

  reset_field_action_dependencies();
  auto& hooks = field_action_dependencies();
  hooks.begin_transition = &begin_transition;
  hooks.set_object_bits = &set_object_bits;
  hooks.refresh_global_events = &refresh_global_events;
  start_field_action(
      &state, nullptr, static_cast<std::uint8_t>(vector.action));
  current.trace += "state:" + hex32(state.reserved[0]) + ":" +
      hex32(state.source_mode) + ";";
  reset_field_action_dependencies();
  return "name=" + vector.name + " trace=" + current.trace;
}

}  // namespace field_action_start_test_support
