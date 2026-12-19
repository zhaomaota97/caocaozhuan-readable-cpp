#pragma once

#include <caocao/native/action_candidates.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace direction_candidate_test_support {
namespace detail {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;

struct Vector {
  std::string name;
  std::uint32_t object_group = 0;
  std::uint32_t target_group = 0;
  std::uint32_t bounds = 0;
  std::uint32_t occupant = 0;
  std::uint32_t filter = 0;
  std::uint32_t first = 0;
  std::uint32_t second = 0;
  std::uint32_t result_offset = 0;
  std::uint32_t result_byte = 0;
};

struct State {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 8> object = {};
  std::array<std::uint8_t, 4> output = {};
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
      throw std::runtime_error("malformed direction-candidate row: " + line);
    }
    Vector vector;
    vector.name = fields[0];
    vector.object_group = parse_number(fields[1]);
    vector.target_group = parse_number(fields[2]);
    vector.bounds = parse_number(fields[3]);
    vector.occupant = parse_number(fields[4]);
    vector.filter = parse_number(fields[5]);
    vector.first = parse_number(fields[6]);
    vector.second = parse_number(fields[7]);
    vector.result_offset = parse_number(fields[8]);
    vector.result_byte = parse_number(fields[9]);
    vectors.push_back(vector);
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

inline std::uint32_t __cdecl hook_bounds(
    const std::uint8_t* position) noexcept {
  event("bounds:" + hex8(position[0]) + ":" + hex8(position[1]));
  return active->vector->bounds;
}

inline std::uint8_t __cdecl hook_occupant(
    const std::uint8_t* position) noexcept {
  event("occupant:" + hex8(position[0]) + ":" + hex8(position[1]));
  return static_cast<std::uint8_t>(active->vector->occupant);
}

inline bool __cdecl hook_group(const void* record) noexcept {
  if (record == active->object.data()) {
    const auto group = active->vector->object_group != 0U;
    event("group:object:" + hex8(group ? 1U : 0U));
    return group;
  }
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  const auto index = address < kUnitRecordBase
      ? 0xFFFFFFFFU
      : static_cast<std::uint32_t>(
            (address - kUnitRecordBase) / kUnitRecordStride);
  const auto group = active->vector->target_group != 0U;
  event("group:target:" + hex8(index) + ":" + hex8(group ? 1U : 0U));
  return group;
}

inline void install_dependencies() {
  caocao::native::reset_action_candidate_dependencies();
  auto& hooks = caocao::native::action_candidate_dependencies();
  hooks.within_bounds = &hook_bounds;
  hooks.tile_occupant = &hook_occupant;
  hooks.record_is_first_group = &hook_group;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  state.output.fill(0xCCU);
  detail::active = &state;
  detail::install_dependencies();
  auto* const result = action_add_direction_candidate_435bf2(
      state.object.data(), nullptr, static_cast<std::uint8_t>(vector.first),
      static_cast<std::uint8_t>(vector.second), state.output.data(),
      static_cast<std::uint8_t>(vector.filter));
  std::ostringstream output;
  output << "name=" << vector.name
         << " result=" << detail::hex8(
                static_cast<std::uint32_t>(result - state.output.data()))
         << " byte=" << detail::hex8(state.output[0])
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_action_candidate_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace direction_candidate_test_support
