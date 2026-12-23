#pragma once

#include <caocao/native/field_action_dispatch.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace field_action_dispatch_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t block_mask = 0U;
  std::uint32_t completion_mask = 0U;
  std::uint32_t start_sets_completion = 0U;
  std::vector<std::uint8_t> actions;
};

struct Context {
  const Vector* vector = nullptr;
  std::size_t action_index = 0U;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(2) << std::hex
         << (value & 0xFFU);
  return output.str();
}

inline std::string hex32(std::uintptr_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << (value & 0xFFFFFFFFU);
  return output.str();
}

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_actions(const std::string& text) {
  std::vector<std::uint8_t> actions;
  std::size_t start = 0U;
  while (start < text.size()) {
    const auto end = text.find(',', start);
    actions.push_back(static_cast<std::uint8_t>(
        parse_word(text.substr(start, end - start))));
    if (end == std::string::npos) break;
    start = end + 1U;
  }
  return actions;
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
    if (fields.size() != 5U) return {};
    vectors.push_back({fields[0], parse_word(fields[1]),
                       parse_word(fields[2]), parse_word(fields[3]),
                       parse_actions(fields[4])});
  }
  return vectors;
}

inline std::uint32_t __fastcall query_mask(
    void* state, void*, std::uint8_t mask) noexcept {
  const auto byte = static_cast<std::uint8_t*>(state)[0x1E];
  const auto result = static_cast<std::uint32_t>(byte & mask);
  context().trace += "mask:" + hex8(byte) + ":" + hex8(mask) + ":" +
      hex8(result) + "/";
  return result;
}

inline std::uint32_t __fastcall query_completion(
    void* state, void*, std::uint8_t mask) noexcept {
  const auto byte = static_cast<std::uint8_t*>(state)[0x0D];
  const auto result = static_cast<std::uint32_t>((byte & mask) == mask);
  context().trace += "complete:" + hex8(byte) + ":" + hex8(mask) + ":" +
      hex8(result) + "/";
  return result;
}

inline std::uint8_t __cdecl read_action(void*) noexcept {
  auto& current = context();
  const auto action = current.action_index < current.vector->actions.size()
      ? current.vector->actions[current.action_index] : 0xFFU;
  ++current.action_index;
  current.trace += "read:" + hex8(action) + "/";
  return action;
}

inline void __fastcall start_action(
    void* state, void*, std::uint8_t action) noexcept {
  auto& current = context();
  current.trace += "start:" + hex8(action) + "/";
  if (current.vector->start_sets_completion != 0U) {
    static_cast<std::uint8_t*>(state)[0x0D] = 2U;
  }
}

inline void __fastcall stop_sound(
    void* receiver, void*, std::uint32_t route,
    std::uint32_t immediate) noexcept {
  context().trace += "stop:" +
      hex32(reinterpret_cast<std::uintptr_t>(receiver)) + ":" +
      hex8(route) + ":" + hex8(immediate) + "/";
}

inline std::uint32_t __cdecl set_title_mode(std::uint32_t mode) noexcept {
  context().trace += "title:" + hex8(mode) + "/";
  return 1U;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.action_index = 0U;
  current.trace.clear();

  FieldActionDispatchState state{};
  state.completion_mask = static_cast<std::uint8_t>(vector.completion_mask);
  state.block_mask = static_cast<std::uint8_t>(vector.block_mask);

  reset_field_action_dispatch_dependencies();
  field_action_dispatch_dependencies() = {
      &query_mask,
      &query_completion,
      &read_action,
      &start_action,
      &stop_sound,
      &set_title_mode,
  };
  dispatch_field_actions(&state);
  current.trace += "state:" + hex8(state.block_mask) + ":" +
      hex8(state.completion_mask) + "/";
  reset_field_action_dispatch_dependencies();
  return "name=" + vector.name + " trace=" + current.trace;
}

}  // namespace field_action_dispatch_test_support
