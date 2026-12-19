#pragma once

#include <caocao/native/action_tile_bonus.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_tile_bonus_test_support {
namespace detail {

struct Vector {
  std::string name;
  std::int32_t expected = 0;
  std::uint8_t coordinate_x = 0;
  std::uint8_t coordinate_y = 0;
  std::uint8_t tile_result = 0;
  std::vector<std::uint8_t> chance_results;
};

struct State {
  const Vector* vector = nullptr;
  std::size_t chance_index = 0;
  std::ostringstream events;
};

inline State* active = nullptr;

inline std::uint32_t parse_number(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size()) throw std::runtime_error("invalid number");
  return static_cast<std::uint32_t>(value);
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& text) {
  std::vector<std::uint8_t> values;
  if (text.empty()) return values;
  std::size_t start = 0;
  while (true) {
    const auto position = text.find(',', start);
    values.push_back(static_cast<std::uint8_t>(
        parse_number(text.substr(start, position - start))));
    if (position == std::string::npos) return values;
    start = position + 1;
  }
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vector file");
  std::string line;
  if (!std::getline(stream, line)) throw std::runtime_error("empty vectors");
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 6> fields{};
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto position = line.find('\t', start);
      fields[index] = line.substr(start, position - start);
      if (index + 1 != fields.size() && position == std::string::npos)
        throw std::runtime_error("malformed tile-bonus row");
      start = position == std::string::npos ? line.size() : position + 1;
    }
    Vector vector;
    vector.name = fields[0];
    vector.expected = static_cast<std::int32_t>(parse_number(fields[1]));
    vector.coordinate_x = static_cast<std::uint8_t>(parse_number(fields[2]));
    vector.coordinate_y = static_cast<std::uint8_t>(parse_number(fields[3]));
    vector.tile_result = static_cast<std::uint8_t>(parse_number(fields[4]));
    vector.chance_results = parse_bytes(fields[5]);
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

inline std::uint8_t __cdecl hook_tile(
    const std::uint8_t* coordinates) noexcept {
  active->events << "tile:" << hex8(coordinates[0]) << ':'
                 << hex8(coordinates[1]) << ':'
                 << hex8(active->vector->tile_result) << '/';
  return active->vector->tile_result;
}

inline std::uint32_t __fastcall hook_chance(const void*, void*) noexcept {
  if (active->chance_index >= active->vector->chance_results.size()) {
    active->events << "missing/";
    return 0;
  }
  const auto index = active->chance_index++;
  const auto result = active->vector->chance_results[index];
  active->events << "chance:" << hex8(static_cast<std::uint32_t>(index))
                 << ':' << hex8(result) << '/';
  return result;
}

inline void install_dependencies() {
  caocao::native::reset_action_tile_bonus_dependencies();
  auto& hooks = caocao::native::action_tile_bonus_dependencies();
  hooks.tile_code = &hook_tile;
  hooks.chance_stat = &hook_chance;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  const std::array<std::uint8_t, 2> coordinates{
      vector.coordinate_x, vector.coordinate_y};
  detail::active = &state;
  detail::install_dependencies();
  const auto result = action_tile_bonus_43a4bf(
      &state, nullptr, coordinates.data());
  detail::active = nullptr;
  reset_action_tile_bonus_dependencies();

  std::ostringstream output;
  output << "name=" << vector.name << " result="
         << detail::hex8(static_cast<std::uint32_t>(result))
         << " events=" << state.events.str();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace action_tile_bonus_test_support
