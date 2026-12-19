#pragma once

#include <caocao/native/action_eligibility.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_eligibility_test_support {
namespace detail {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionStateBase = 0x004AF4C0U;
constexpr std::uint32_t kActionStateStride = 0x46U;

struct Vector {
  std::string name;
  std::uint32_t unit = 0;
  std::uint32_t target = 0;
  std::uint32_t action = 0;
  std::uint32_t record_result = 0;
  std::uint32_t target_result = 0;
  std::uint32_t table_state = 0;
  std::uint32_t unit_friendly = 0;
  std::uint32_t target_friendly = 0;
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
    if (fields.size() != 10U) {
      throw std::runtime_error("malformed action-eligibility row: " + line);
    }
    vectors.push_back({
        fields[0], parse_number(fields[1]), parse_number(fields[2]),
        parse_number(fields[3]), parse_number(fields[4]),
        parse_number(fields[5]), parse_number(fields[6]),
        parse_number(fields[7]), parse_number(fields[8]),
        parse_number(fields[9])});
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

inline std::uint32_t object_index(
    const void* object, std::uint32_t base,
    std::uint32_t stride) {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object));
  if (value < base) return 0xffffffffU;
  return (value - base) / stride;
}

inline std::uint32_t __cdecl hook_validate_record(
    std::uint8_t action, std::uint32_t unit,
    std::int32_t show_message) noexcept {
  const auto result = active->vector->record_result;
  event("record:" + hex8(action) + ":" +
        hex8(static_cast<std::uint32_t>(unit) & 0xffU) + ":" +
        hex8(static_cast<std::uint32_t>(show_message)) + ":" +
        hex8(result));
  return result;
}

inline std::uint32_t __cdecl hook_validate_target(
    std::uint8_t action, std::uint8_t unit, std::uint8_t target,
    std::int32_t show_message) noexcept {
  const auto result = active->vector->target_result;
  event("target:" + hex8(action) + ":" + hex8(unit) + ":" +
        hex8(target) + ":" +
        hex8(static_cast<std::uint32_t>(show_message)) + ":" +
        hex8(result));
  return result;
}

inline std::uint8_t __fastcall hook_action_state(
    const void* object, void*) noexcept {
  const auto index = object_index(object, kActionStateBase, kActionStateStride);
  const auto result = static_cast<std::uint8_t>(active->vector->table_state);
  event("state:" + hex8(index) + ":" + hex8(result));
  return result;
}

inline std::uint8_t __fastcall hook_unit_friendly(
    const void* object, void*) noexcept {
  const auto index = object_index(object, kUnitRecordBase, kUnitRecordStride);
  const auto result = index == active->vector->target
      ? static_cast<std::uint8_t>(active->vector->target_friendly)
      : static_cast<std::uint8_t>(active->vector->unit_friendly);
  event("friendly:" + hex8(index) + ":" + hex8(result));
  return result;
}

inline void install_dependencies() {
  caocao::native::reset_action_eligibility_dependencies();
  auto& hooks = caocao::native::action_eligibility_dependencies();
  hooks.validate_record = &hook_validate_record;
  hooks.validate_target = &hook_validate_target;
  hooks.action_state = &hook_action_state;
  hooks.unit_is_friendly = &hook_unit_friendly;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  detail::active = &state;
  detail::install_dependencies();
  const auto result = can_execute_action_4390ef(
      static_cast<std::uint8_t>(vector.unit),
      static_cast<std::uint8_t>(vector.target),
      static_cast<std::uint8_t>(vector.action));
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_action_eligibility_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace action_eligibility_test_support
