#pragma once

#include <caocao/native/action_transition_initialization.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_transition_initialization_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t action = 0U;
  std::uint32_t source_record = 0U;
  std::uint32_t destination_record = 0U;
  std::uint32_t display_duration = 0U;
  std::uint32_t action_resource = 0U;
  std::uint32_t valid = 0U;
  std::uint32_t delay_score = 0U;
  std::uint32_t selection_score = 0U;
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
    if (fields.size() != 9U) return {};
    vectors.push_back({
        fields[0], parse_word(fields[1]), parse_word(fields[2]),
        parse_word(fields[3]), parse_word(fields[4]), parse_word(fields[5]),
        parse_word(fields[6]), parse_word(fields[7]), parse_word(fields[8])});
  }
  return vectors;
}

inline void __fastcall refresh_transition_source(void*, void*) noexcept {
  context().trace += "refresh-source;";
}

inline std::int32_t __cdecl validate_action(
    std::uint8_t action, std::uint8_t source_record,
    std::uint8_t destination_record, std::int32_t action_resource) noexcept {
  auto& current = context();
  current.trace += "validate:" + hex32(action) + ":" +
      hex32(source_record) + ":" + hex32(destination_record) + ":" +
      hex32(static_cast<std::uint32_t>(action_resource)) + ";";
  return current.vector->valid != 0U ? 1 : 0;
}

inline void __fastcall prepare_visual_state(void*, void*) noexcept {
  context().trace += "prepare-visual;";
}

inline void __fastcall prepare_unit_sequence(void*, void*) noexcept {
  context().trace += "prepare-sequence;";
}

inline std::uint32_t __fastcall compute_delay_score(
    void*, std::uint32_t argument) noexcept {
  context().trace += "delay:" + hex32(argument) + ";";
  return context().vector->delay_score;
}

inline std::uint32_t __fastcall compute_selection_score(
    void*, void*) noexcept {
  context().trace += "selection;";
  return context().vector->selection_score;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();

  ActionTransitionState state{};
  state.action = static_cast<std::uint8_t>(vector.action);
  state.source_record = static_cast<std::uint8_t>(vector.source_record);
  state.destination_record = static_cast<std::uint8_t>(
      vector.destination_record);
  state.previous_destination_record = 0xA5U;
  state.display_duration = static_cast<std::uint8_t>(
      vector.display_duration);
  state.previous_display_duration = 0x5AU;
  state.action_resource = static_cast<std::int32_t>(vector.action_resource);
  state.delay_score = 0x11111111U;
  state.selection_score = 0x22222222U;
  state.completion_flags = 0xFFFFFFFFU;

  reset_action_transition_dependencies();
  auto& hooks = action_transition_dependencies();
  hooks.refresh_transition_source = &refresh_transition_source;
  hooks.validate_action = &validate_action;
  hooks.prepare_visual_state = &prepare_visual_state;
  hooks.prepare_unit_sequence = &prepare_unit_sequence;
  hooks.compute_delay_score = &compute_delay_score;
  hooks.compute_selection_score = &compute_selection_score;
  initialize_action_transition_state(&state);

  current.trace += "state:" + hex32(state.destination_record) + ":" +
      hex32(state.previous_destination_record) + ":" +
      hex32(state.previous_display_duration) + ":" +
      hex32(state.delay_score) + ":" + hex32(state.selection_score) + ":" +
      hex32(state.completion_flags) + ";";
  reset_action_transition_dependencies();
  return "name=" + vector.name + " trace=" + current.trace;
}

}  // namespace action_transition_initialization_test_support
