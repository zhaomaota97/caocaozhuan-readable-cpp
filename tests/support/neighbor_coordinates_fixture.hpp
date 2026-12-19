#pragma once

#include <caocao/native/action_candidates.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace neighbor_coordinates_test_support {
namespace detail {

struct Vector {
  std::string name;
  std::uint32_t start[2] = {};
  std::uint32_t directions[4] = {};
  std::uint32_t width = 0;
  std::uint32_t height = 0;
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
    if (fields.size() != 9U) {
      throw std::runtime_error("malformed neighbor-coordinates row: " + line);
    }
    Vector vector;
    vector.name = fields[0];
    vector.start[0] = parse_number(fields[1]);
    vector.start[1] = parse_number(fields[2]);
    for (std::size_t index = 0; index < 4U; ++index) {
      vector.directions[index] = parse_number(fields[3 + index]);
    }
    vector.width = parse_number(fields[7]);
    vector.height = parse_number(fields[8]);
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

inline std::uint8_t hook_width() noexcept {
  return static_cast<std::uint8_t>(active->vector->width);
}

inline std::uint8_t hook_height() noexcept {
  return static_cast<std::uint8_t>(active->vector->height);
}

inline std::int32_t hook_register_cleanup(std::uint32_t) noexcept {
  return 0;
}

inline void install_dependencies() {
  caocao::native::reset_action_candidate_dependencies();
  auto& hooks = caocao::native::action_candidate_dependencies();
  hooks.map_width = &hook_width;
  hooks.map_height = &hook_height;
  hooks.register_cleanup = &hook_register_cleanup;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  detail::active = &state;
  detail::install_dependencies();
  reset_neighbor_coordinate_scratch_4359f5();
  const std::uint8_t start[2] = {
      static_cast<std::uint8_t>(vector.start[0]),
      static_cast<std::uint8_t>(vector.start[1])};
  const std::uint8_t* previous = nullptr;
  for (const auto direction : vector.directions) {
    auto* const result = action_neighbor_coordinates_4359f5(start, direction);
    const auto same = previous != nullptr && result == previous;
    detail::event("call:" + detail::hex8(direction) + ":" +
                  detail::hex8(result[0]) + ":" +
                  detail::hex8(result[1]) + ":" +
                  detail::hex8(same ? 1U : 0U));
    previous = result;
  }
  std::ostringstream output;
  output << "name=" << vector.name << " events=" << state.events.str();
  detail::active = nullptr;
  reset_action_candidate_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace neighbor_coordinates_test_support
