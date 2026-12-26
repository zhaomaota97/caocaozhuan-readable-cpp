#pragma once

#include <caocao/native/action_range.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_range_test_support {
namespace detail {

constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uintptr_t kUnitRecordStride = 0x24U;

struct Vector {
  std::string name;
  std::string operation;
  std::uint32_t action = 0;
  std::uint32_t target = 0;
  std::uint32_t action_index = 0;
  std::uint32_t class_input = 0;
  std::uint32_t branch_input = 0;
  std::uint32_t byte_18 = 0;
  std::uint32_t byte_19 = 0;
  std::uint32_t byte_1a = 0;
  std::uint32_t byte_1b = 0;
  std::uint32_t byte_1c = 0;
  std::uint32_t byte_1d = 0;
  std::uint32_t expected = 0;
};

struct State {
  const Vector* vector = nullptr;
  std::ostringstream events;
};

inline State* active = nullptr;

inline std::uint32_t parse_number(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size()) {
    throw std::runtime_error("invalid hexadecimal value: " + text);
  }
  return static_cast<std::uint32_t>(value);
}

inline std::vector<std::string> split(
    const std::string& text, char separator) {
  std::vector<std::string> result;
  std::size_t start = 0;
  while (true) {
    const auto position = text.find(separator, start);
    result.push_back(text.substr(start, position - start));
    if (position == std::string::npos) return result;
    start = position + 1;
  }
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vector file");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("vector file is empty");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() != 14) {
      throw std::runtime_error("malformed action-range vector row: " + line);
    }
    Vector vector;
    vector.name = fields[0];
    vector.operation = fields[1];
    vector.action = parse_number(fields[2]);
    vector.target = parse_number(fields[3]);
    vector.action_index = parse_number(fields[4]);
    vector.class_input = parse_number(fields[5]);
    vector.branch_input = parse_number(fields[6]);
    vector.byte_18 = parse_number(fields[7]);
    vector.byte_19 = parse_number(fields[8]);
    vector.byte_1a = parse_number(fields[9]);
    vector.byte_1b = parse_number(fields[10]);
    vector.byte_1c = parse_number(fields[11]);
    vector.byte_1d = parse_number(fields[12]);
    vector.expected = parse_number(fields[13]);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline void event(const std::string& text) {
  active->events << text << '/';
}

inline const void* unit_record(std::uint32_t index) {
  return reinterpret_cast<const void*>(
      kUnitRecordBase + (index & 0xFFU) * kUnitRecordStride);
}

inline std::uint32_t __fastcall hook_class(const void*, void*) noexcept {
  event("class:" + hex8(active->vector->class_input));
  return active->vector->class_input;
}

inline std::uint32_t __fastcall hook_branch(const void*, void*) noexcept {
  event("branch:" + hex8(active->vector->branch_input));
  return active->vector->branch_input;
}

inline std::uint8_t __fastcall hook_byte_18(
    const void*, void*) noexcept {
  event("byte18:" + hex8(active->vector->byte_18));
  return static_cast<std::uint8_t>(active->vector->byte_18);
}

inline std::uint8_t __fastcall hook_byte_19(
    const void*, void*) noexcept {
  event("byte19:" + hex8(active->vector->byte_19));
  return static_cast<std::uint8_t>(active->vector->byte_19);
}

inline std::uint8_t __fastcall hook_byte_1a(
    const void*, void*) noexcept {
  event("byte1a:" + hex8(active->vector->byte_1a));
  return static_cast<std::uint8_t>(active->vector->byte_1a);
}

inline std::uint8_t __fastcall hook_byte_1b(
    const void*, void*) noexcept {
  event("byte1b:" + hex8(active->vector->byte_1b));
  return static_cast<std::uint8_t>(active->vector->byte_1b);
}

inline std::uint8_t __fastcall hook_byte_1c(
    const void*, void*) noexcept {
  event("byte1c:" + hex8(active->vector->byte_1c));
  return static_cast<std::uint8_t>(active->vector->byte_1c);
}

inline std::uint8_t __fastcall hook_byte_1d(
    const void*, void*) noexcept {
  event("byte1d:" + hex8(active->vector->byte_1d));
  return static_cast<std::uint8_t>(active->vector->byte_1d);
}

inline void install_dependencies() {
  caocao::native::reset_action_range_dependencies();
  auto& hooks = caocao::native::action_range_dependencies();
  hooks.action_record_class = &hook_class;
  hooks.branch_from_unit = &hook_branch;
  hooks.byte_18 = &hook_byte_18;
  hooks.byte_19 = &hook_byte_19;
  hooks.byte_1a = &hook_byte_1a;
  hooks.byte_1b = &hook_byte_1b;
  hooks.byte_1c = &hook_byte_1c;
  hooks.byte_1d = &hook_byte_1d;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  detail::active = &state;
  if (vector.operation == "default-branch") {
    reset_action_range_dependencies();
    action_range_dependencies().action_record_class = &detail::hook_class;
  } else {
    detail::install_dependencies();
  }
  std::uint32_t result = 0;
  std::array<std::uint8_t, 0x24> local_record{};
  local_record[0] = static_cast<std::uint8_t>(vector.action_index);
  local_record[1] = static_cast<std::uint8_t>(vector.action_index >> 8);
  local_record[2] = static_cast<std::uint8_t>(vector.action_index >> 16);
  local_record[3] = static_cast<std::uint8_t>(vector.action_index >> 24);
  const auto* const record = detail::unit_record(vector.target);
  if (vector.operation == "class") {
    result = action_class_default_action_class(local_record.data(), nullptr);
  } else if (vector.operation == "branch") {
    result = range_branch(local_record.data(), nullptr);
  } else if (vector.operation == "default-branch") {
    result = action_range_dependencies().branch_from_unit(
        local_record.data(), nullptr);
  } else if (vector.operation == "range") {
    result = action_target_range(
        static_cast<std::uint8_t>(vector.action), vector.target);
  } else {
    throw std::runtime_error("unknown action-range operation");
  }
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_action_range_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace action_range_test_support
