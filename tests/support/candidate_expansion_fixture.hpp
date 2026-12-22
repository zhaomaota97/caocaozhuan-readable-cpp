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

namespace candidate_expansion_test_support {
namespace detail {

constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uintptr_t kUnitRecordStride = 0x24U;

struct Vector {
  std::string name;
  std::uint32_t position = 0;
  std::uint32_t shape = 0;
  std::uint32_t filter = 0;
  std::uint32_t first_limit = 0;
  std::uint32_t second_limit = 0;
  std::uint32_t object_first = 0;
  std::uint32_t object_second = 0;
  std::uint32_t object_group = 0;
  std::uint32_t target_group = 0;
  std::uint32_t blocked_direction = 0;
};

struct State {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 8> object{};
  std::array<std::uint8_t, 2> neighbor{};
  std::array<std::uint8_t, 0x40> output{};
  std::uint32_t current_direction = 0;
  std::uint32_t direction_calls = 0;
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
    if (fields.size() != 11U) {
      throw std::runtime_error("malformed candidate-expansion row: " + line);
    }
    Vector vector;
    vector.name = fields[0];
    for (std::size_t index = 1; index < fields.size(); ++index) {
      const auto value = parse_number(fields[index]);
      switch (index) {
        case 1: vector.position = value; break;
        case 2: vector.shape = value; break;
        case 3: vector.filter = value; break;
        case 4: vector.first_limit = value; break;
        case 5: vector.second_limit = value; break;
        case 6: vector.object_first = value; break;
        case 7: vector.object_second = value; break;
        case 8: vector.object_group = value; break;
        case 9: vector.target_group = value; break;
        case 10: vector.blocked_direction = value; break;
      }
    }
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

inline const std::uint8_t* __cdecl hook_neighbor_coordinates(
    const std::uint8_t* position, std::uint32_t direction) noexcept {
  constexpr int offsets[8][2] = {
      {1, 0}, {0, 1}, {-1, 0}, {0, -1},
      {1, 1}, {-1, 1}, {-1, -1}, {1, -1}};
  active->current_direction = direction;
  active->neighbor[0] = static_cast<std::uint8_t>(
      position[0] + offsets[direction][0]);
  active->neighbor[1] = static_cast<std::uint8_t>(
      position[1] + offsets[direction][1]);
  const auto packed = static_cast<std::uint32_t>(active->neighbor[0]) |
      (static_cast<std::uint32_t>(active->neighbor[1]) << 8U);
  event("neighbor:" + hex8(direction) + ":" + hex8(packed));
  return active->neighbor.data();
}

inline std::uint8_t __cdecl hook_tile_occupant(
    const std::uint8_t* position) noexcept {
  const auto packed = static_cast<std::uint32_t>(position[0]) |
      (static_cast<std::uint32_t>(position[1]) << 8U);
  event("occupant:" + hex8(packed));
  if (active->current_direction == active->vector->blocked_direction) {
    return 0xFFU;
  }
  return static_cast<std::uint8_t>(active->current_direction + 1U);
}

inline bool __cdecl hook_record_group(const void* record) noexcept {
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

inline std::uint8_t* __fastcall hook_direction_candidate(
    const void*, void*, std::uint8_t first, std::uint8_t second,
    std::uint8_t* output, std::uint8_t filter) noexcept {
  const auto offset = static_cast<std::uint32_t>(
      output - active->output.data());
  event("direction:" + hex8(first) + ":" + hex8(second) + ":" +
        hex8(filter) + ":" + hex8(offset));
  *output = static_cast<std::uint8_t>(0xA0U + active->direction_calls++);
  return output + 1;
}

inline void install_dependencies() {
  caocao::native::reset_action_candidate_dependencies();
  auto& hooks = caocao::native::action_candidate_dependencies();
  hooks.neighbor_coordinates = &hook_neighbor_coordinates;
  hooks.tile_occupant = &hook_tile_occupant;
  hooks.record_is_first_group = &hook_record_group;
  hooks.add_direction_candidate = &hook_direction_candidate;
}

inline std::string encode_bytes(
    const std::array<std::uint8_t, 0x40>& bytes) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (const auto byte : bytes) output << std::setw(2) << unsigned(byte);
  return output.str();
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  state.object[6] = static_cast<std::uint8_t>(vector.object_first);
  state.object[7] = static_cast<std::uint8_t>(vector.object_second);
  state.output.fill(0xCCU);
  detail::active = &state;
  detail::install_dependencies();
  auto* const result = action_expand_candidates_default_expand_from_position(
      state.object.data(), nullptr,
      static_cast<std::uint16_t>(vector.position),
      static_cast<std::uint8_t>(vector.shape), state.output.data(),
      static_cast<std::uint8_t>(vector.filter),
      static_cast<std::uint8_t>(vector.first_limit),
      static_cast<std::uint8_t>(vector.second_limit));
  const auto offset = static_cast<std::uint32_t>(result - state.output.data());
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(offset)
         << " bytes=" << detail::encode_bytes(state.output)
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_action_candidate_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace candidate_expansion_test_support
