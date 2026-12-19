#pragma once

#include <caocao/native/tile_lookup.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace tile_lookup_test_support {
namespace detail {

constexpr std::uint32_t kMapHeaderSize = 0x640U;
constexpr std::uint32_t kOccupantTableOffset = 0xC80U;
constexpr std::uint32_t kMapBufferSize = kOccupantTableOffset + 0x10000U;

struct Vector {
  std::string name;
  std::uint32_t x = 0;
  std::uint32_t y = 0;
  std::uint32_t width = 0;
  std::uint32_t height = 0;
  std::uint32_t map_value = 0;
  std::uint32_t expected = 0;
  std::uint32_t occupant_map_value = 0;
  std::uint32_t occupant_expected = 0;
};

struct State {
  const Vector* vector = nullptr;
  std::vector<std::uint8_t> map = std::vector<std::uint8_t>(kMapBufferSize);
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
    if (fields.size() != 9) {
      throw std::runtime_error("malformed tile-lookup vector row: " + line);
    }
    vectors.push_back({
        fields[0], parse_number(fields[1]), parse_number(fields[2]),
        parse_number(fields[3]), parse_number(fields[4]),
        parse_number(fields[5]), parse_number(fields[6]),
        parse_number(fields[7]), parse_number(fields[8])});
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
  const auto value = static_cast<std::uint8_t>(active->vector->width);
  return value;
}

inline std::uint8_t hook_height() noexcept {
  const auto value = static_cast<std::uint8_t>(active->vector->height);
  return value;
}

inline std::uintptr_t hook_map_base() noexcept {
  event("mapbase0");
  return reinterpret_cast<std::uintptr_t>(active->map.data());
}

inline std::uintptr_t hook_occupant_map_base() noexcept {
  event("mapbase-c80");
  return reinterpret_cast<std::uintptr_t>(
      active->map.data() + kOccupantTableOffset);
}

inline void install_dependencies() {
  caocao::native::reset_tile_lookup_dependencies();
  auto& hooks = caocao::native::tile_lookup_dependencies();
  hooks.width = &hook_width;
  hooks.height = &hook_height;
  hooks.map_base = &hook_map_base;
  hooks.occupant_map_base = &hook_occupant_map_base;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  detail::active = &state;
  const auto width = static_cast<std::uint8_t>(vector.width);
  const auto height = static_cast<std::uint8_t>(vector.height);
  const auto x = static_cast<std::uint8_t>(vector.x);
  const auto y = static_cast<std::uint8_t>(vector.y);
  if (x < width && y < height) {
    const auto linear_index =
        static_cast<std::uint32_t>(x) +
        static_cast<std::uint32_t>(y) * static_cast<std::uint32_t>(width);
    state.map[detail::kMapHeaderSize + linear_index] =
        static_cast<std::uint8_t>(vector.map_value);
    state.map[detail::kOccupantTableOffset + linear_index] =
        static_cast<std::uint8_t>(vector.occupant_map_value);
  }
  detail::install_dependencies();
  const std::uint8_t coordinates[2] = {x, y};
  const auto result = action_code_at_tile_435991(coordinates);
  const auto occupant = action_occupant_at_tile_435884(coordinates);
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " occupant=" << detail::hex8(occupant)
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_tile_lookup_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace tile_lookup_test_support
