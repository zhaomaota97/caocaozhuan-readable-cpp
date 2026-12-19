#pragma once

#include <caocao/native/action_records.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_records_test_support {
namespace detail {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kFillerMask = 0x5A5A0000U;
constexpr std::uint32_t kNoMatch = 0xFFFFFFFFU;

struct Vector {
  std::string name;
  std::string operation;
  std::int32_t selection = 0;
  std::uint32_t action_byte = 0;
  std::uint32_t value = 0;
  std::uint32_t match_index = kNoMatch;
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
      throw std::runtime_error("malformed action-record row: " + line);
    }
    Vector vector;
    vector.name = fields[0];
    vector.operation = fields[1];
    vector.selection = static_cast<std::int32_t>(parse_number(fields[2]));
    vector.action_byte = parse_number(fields[3]);
    vector.value = parse_number(fields[4]);
    vector.match_index = parse_number(fields[5]);
    vector.expected = parse_number(fields[6]);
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

inline std::uint32_t pointer_low(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::uint8_t __fastcall hook_record_byte(
    const void* record, void*) noexcept {
  const auto address = pointer_low(record);
  const auto index = (address - kActionRecordBase) / kActionRecordStride;
  event("record:" + hex8(index));
  return static_cast<std::uint8_t>(active->vector->action_byte);
}

inline std::uint32_t __fastcall hook_unit_field(
    const void* record, void*) noexcept {
  const auto address = pointer_low(record);
  const auto index = (address - kUnitRecordBase) / kUnitRecordStride;
  event("unit:" + hex8(index));
  if (index == active->vector->match_index) {
    return active->vector->value;
  }
  return kFillerMask | (index & 0xFFU);
}

inline void install_dependencies() {
  caocao::native::reset_action_record_dependencies();
  auto& hooks = caocao::native::action_record_dependencies();
  hooks.record_byte_2c = &hook_record_byte;
  hooks.unit_field_00 = &hook_unit_field;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  detail::active = &state;
  detail::install_dependencies();
  std::uint32_t result = 0;
  if (vector.operation == "record_byte") {
    const std::int32_t selection = vector.selection;
    result = selected_action_record_byte_43e3f0(&selection) & 0xFFU;
  } else if (vector.operation == "unit_lookup") {
    result = unit_index_by_field_43e4d6(vector.value);
  } else {
    throw std::runtime_error("unknown action-record operation");
  }
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_action_record_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace action_records_test_support
