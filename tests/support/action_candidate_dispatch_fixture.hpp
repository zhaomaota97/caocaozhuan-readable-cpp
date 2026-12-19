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

namespace action_candidate_dispatch_test_support {
namespace detail {

struct Vector {
  std::string name;
  std::uint32_t expected = 0;
  std::uint32_t position = 0;
  std::uint32_t mode = 0;
  std::uint32_t flag = 0;
  std::uint32_t first_limit = 0;
  std::uint32_t second_limit = 0;
  std::uint32_t object_byte_4 = 0;
  std::uint32_t occupant_result = 0;
  std::uint32_t expand_offset = 0;
};

struct State {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 8> output{};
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
      throw std::runtime_error("malformed action-candidate-dispatch row");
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

inline std::uint8_t __cdecl hook_occupant(
    const std::uint8_t* coordinates) noexcept {
  event("occupant:" + hex8(coordinates[0]) + ":" +
        hex8(coordinates[1]) + ":" + hex8(active->vector->occupant_result));
  return static_cast<std::uint8_t>(active->vector->occupant_result);
}

inline std::uint8_t* __fastcall hook_expand(
    const void*, void*, std::uint16_t position, std::uint8_t flag,
    std::uint8_t* output, std::uint8_t filter,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept {
  output[0] = 0x90U;
  output[1] = 0x91U;
  output[2] = 0x92U;
  output[3] = 0x93U;
  event("expand:" + hex8(position) + ":" + hex8(flag) + ":" +
        hex8(filter) + ":" + hex8(first_limit) + ":" + hex8(second_limit) +
        ":" + hex8(active->vector->expand_offset));
  return output + active->vector->expand_offset;
}

inline void install_dependencies() {
  caocao::native::reset_action_candidate_dependencies();
  auto& hooks = caocao::native::action_candidate_dependencies();
  hooks.tile_occupant = &hook_occupant;
  hooks.expand_from_position = &hook_expand;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  state.output.fill(0xCCU);
  detail::active = &state;
  detail::install_dependencies();
  std::array<std::uint8_t, 8> object{};
  object[4] = static_cast<std::uint8_t>(vector.object_byte_4);
  auto* const result = action_candidate_dispatch_435b3e(
      object.data(), nullptr, static_cast<std::uint16_t>(vector.position),
      vector.mode, static_cast<std::uint8_t>(vector.flag),
      state.output.data(), static_cast<std::uint8_t>(vector.first_limit),
      static_cast<std::uint8_t>(vector.second_limit));
  const auto offset = static_cast<std::uint32_t>(result - state.output.data());
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(offset)
         << " bytes=";
  for (std::size_t index = 0; index < state.output.size(); ++index) {
    if (index != 0U) output << ':';
    output << detail::hex8(state.output[index]);
  }
  output << " events=" << state.events.str();
  detail::active = nullptr;
  reset_action_candidate_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace action_candidate_dispatch_test_support
