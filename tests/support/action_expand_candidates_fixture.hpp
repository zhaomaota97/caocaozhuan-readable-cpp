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

namespace action_expand_candidates_test_support {
namespace detail {

struct Vector {
  std::string name;
  std::uint32_t unit = 0;
  std::uint32_t flag = 0;
  std::uint32_t coordinates[2] = {};
  std::uint32_t mode = 0;
  std::uint32_t first_limit = 0;
  std::uint32_t second_limit = 0;
  std::uint32_t result_offset = 0;
  std::uint32_t expected = 0;
};

struct State {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 2> coordinates{};
  std::array<std::uint8_t, 0x20> output{};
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

inline void event(const std::string& text) {
  active->events << text << '/';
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
      throw std::runtime_error(
          "malformed action-expand-candidates row: " + line);
    }
    Vector vector;
    vector.name = fields[0];
    vector.unit = parse_number(fields[1]);
    vector.flag = parse_number(fields[2]);
    vector.coordinates[0] = parse_number(fields[3]);
    vector.coordinates[1] = parse_number(fields[4]);
    vector.mode = parse_number(fields[5]);
    vector.first_limit = parse_number(fields[6]);
    vector.second_limit = parse_number(fields[7]);
    vector.result_offset = parse_number(fields[8]);
    vector.expected = parse_number(fields[9]);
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

inline const std::uint8_t* hook_unit_coordinates(std::uint32_t unit) noexcept {
  event("coords:" + hex8(unit) + ":" +
        hex8(active->vector->coordinates[0]) + ":" +
        hex8(active->vector->coordinates[1]));
  return active->coordinates.data();
}

inline std::uint8_t* __fastcall hook_expand_from_position(
    const void*, void*, std::uint16_t position, std::uint8_t flag,
    std::uint8_t* output, std::uint8_t mode,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept {
  event("expand:" + hex8(position) + ":" + hex8(flag) + ":" +
        hex8(mode) + ":" + hex8(first_limit) + ":" +
        hex8(second_limit) + ":" +
        hex8(active->vector->result_offset));
  return output + active->vector->result_offset;
}

inline void install_dependencies() {
  caocao::native::reset_action_candidate_dependencies();
  auto& hooks = caocao::native::action_candidate_dependencies();
  hooks.expand_from_position = &hook_expand_from_position;
  hooks.unit_coordinates = &hook_unit_coordinates;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  state.coordinates[0] = static_cast<std::uint8_t>(vector.coordinates[0]);
  state.coordinates[1] = static_cast<std::uint8_t>(vector.coordinates[1]);
  state.output.fill(0xCCU);
  detail::active = &state;
  detail::install_dependencies();
  auto* const result = action_expand_candidates_default_expand_neighbors(
      nullptr, nullptr, vector.unit,
      static_cast<std::uint8_t>(vector.flag), state.output.data(),
      static_cast<std::uint8_t>(vector.mode),
      static_cast<std::uint8_t>(vector.first_limit),
      static_cast<std::uint8_t>(vector.second_limit));
  const auto offset = static_cast<std::uint32_t>(result - state.output.data());
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(offset)
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_action_candidate_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace action_expand_candidates_test_support
