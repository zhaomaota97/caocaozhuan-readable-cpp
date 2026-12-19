#pragma once

#include <caocao/native/action_selection.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_affordability_test_support {
namespace detail {

constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

struct Vector {
  std::string name;
  std::uint32_t action_index = 0;
  std::uint32_t unit_value = 0;
  std::uint32_t projected = 0;
  std::uint32_t class_byte = 0;
  std::uint32_t state_class = 0;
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
    if (fields.size() != 7U) {
      throw std::runtime_error("malformed action-affordability row: " + line);
    }
    vectors.push_back({
        fields[0], parse_number(fields[1]), parse_number(fields[2]),
        parse_number(fields[3]), parse_number(fields[4]),
        parse_number(fields[5]), parse_number(fields[6])});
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

inline std::uint32_t record_index(const void* object) {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object));
  if (value < kActionRecordBase) return 0xffffffffU;
  return (value - kActionRecordBase) / kActionRecordStride;
}

inline std::uint32_t __fastcall hook_projected(
    const void* object, void*) noexcept {
  event("projected:" + hex8(record_index(object)) + ":" +
        hex8(active->vector->projected));
  return active->vector->projected;
}

inline std::uint8_t __fastcall hook_class_byte(
    const void* object, void*) noexcept {
  const auto result = static_cast<std::uint8_t>(active->vector->class_byte);
  event("byte2b:" + hex8(record_index(object)) + ":" + hex8(result));
  return result;
}

inline std::uint32_t __fastcall hook_state_class(
    const void* object, void*) noexcept {
  event("class:" + hex8(record_index(object)) + ":" +
        hex8(active->vector->state_class));
  return active->vector->state_class;
}

inline void install_dependencies() {
  caocao::native::reset_action_selection_dependencies();
  auto& hooks = caocao::native::action_selection_dependencies();
  hooks.projected_field = &hook_projected;
  hooks.action_class_byte = &hook_class_byte;
  hooks.class_from_state = &hook_state_class;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  detail::active = &state;
  detail::install_dependencies();
  std::array<std::uint32_t, 5> record{};
  record[0] = vector.action_index;
  record[4] = vector.unit_value;
  const auto result = action_is_affordable_43a1f4(record.data(), nullptr);
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_action_selection_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace action_affordability_test_support
