#pragma once

#include <caocao/native/action_candidates.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/map_outline.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace map_marker_entries_test_support {

struct Vector {
  std::string name;
  std::uint32_t function;
  std::uint8_t pattern;
  std::uint32_t include_center;
  std::uint32_t unit;
  std::uint8_t x;
  std::uint8_t y;
  std::uint8_t width;
  std::uint8_t height;
};

namespace detail {

inline const Vector* active = nullptr;
inline std::uint8_t cell_storage = 0;
inline std::array<std::uint8_t, 2> coordinate_storage{};
inline std::string events;

inline std::uint32_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size()) {
    throw std::runtime_error("invalid hexadecimal value: " + text);
  }
  return static_cast<std::uint32_t>(value);
}

inline std::array<std::string, 9> split(const std::string& line) {
  std::array<std::string, 9> fields;
  std::size_t start = 0;
  for (auto& field : fields) {
    const auto end = line.find('\t', start);
    field = line.substr(
        start, end == std::string::npos ? std::string::npos : end - start);
    start = end == std::string::npos ? line.size() : end + 1U;
  }
  return fields;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vector file");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line);
    result.push_back({
        fields[0], parse_hex(fields[1]),
        static_cast<std::uint8_t>(parse_hex(fields[2])),
        parse_hex(fields[3]), parse_hex(fields[4]),
        static_cast<std::uint8_t>(parse_hex(fields[5])),
        static_cast<std::uint8_t>(parse_hex(fields[6])),
        static_cast<std::uint8_t>(parse_hex(fields[7])),
        static_cast<std::uint8_t>(parse_hex(fields[8])),
    });
  }
  return result;
}

inline void clear_marker_buffer() noexcept { events += "clear,"; }

inline void __fastcall apply_outline(
    const caocao::native::MapOutlineState* state, void*,
    std::uint32_t include_center) noexcept {
  events += "outline:";
  events += std::to_string(state->pattern);
  events += ':';
  events += std::to_string(state->x);
  events += ':';
  events += std::to_string(state->y);
  events += ':';
  events += std::to_string(include_center);
  events += ',';
}

inline const std::uint8_t* unit_coordinates(std::uint32_t unit) noexcept {
  events += "unit:";
  events += std::to_string(unit & 0xFFU);
  events += ',';
  coordinate_storage[0] = active->x;
  coordinate_storage[1] = active->y;
  return coordinate_storage.data();
}

inline std::uint8_t width() noexcept { return active->width; }
inline std::uint8_t height() noexcept { return active->height; }
inline std::uint8_t* cell(std::uint16_t x, std::uint16_t y,
                          std::uint16_t) noexcept {
  events += "cell:";
  events += std::to_string(x);
  events += ':';
  events += std::to_string(y);
  events += ',';
  return &cell_storage;
}
inline std::int32_t register_cleanup(std::uint32_t) noexcept { return 0; }

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::hex << std::setfill('0')
         << std::setw(2) << (value & 0xFFU);
  return output.str();
}

inline void configure_dependencies() {
  caocao::native::reset_map_marker_entry_dependencies();
  auto& marker = caocao::native::map_marker_entry_dependencies();
  marker.clear_marker_buffer = &clear_marker_buffer;
  marker.apply_outline_452898 = &apply_outline;

  caocao::native::reset_action_candidate_dependencies();
  auto& action = caocao::native::action_candidate_dependencies();
  action.unit_coordinates = &unit_coordinates;
  action.map_width = &width;
  action.map_height = &height;
  action.register_cleanup = &register_cleanup;

  caocao::native::reset_grid_cell_dependencies();
  auto& grid = caocao::native::grid_cell_dependencies();
  grid.width = &width;
  grid.height = &height;
  grid.cell = &cell;
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  detail::active = &vector;
  detail::events.clear();
  detail::configure_dependencies();

  MapOutlineState state{};
  const auto packed_position =
      static_cast<std::uint32_t>(vector.x) |
      (static_cast<std::uint32_t>(vector.y) << 8U);
  if (vector.function == 0x004539DCU) {
    set_map_outline_4539dc(
        &state, nullptr, packed_position, vector.pattern,
        vector.include_center);
  } else if (vector.function == 0x00453A40U) {
    mark_unit_outline_453a40(&state, nullptr, vector.unit);
  } else {
    throw std::runtime_error("unknown marker entry function");
  }

  const auto output = vector.name + '\t' + detail::hex8(state.pattern) +
      '\t' + detail::events;
  reset_map_marker_entry_dependencies();
  reset_action_candidate_dependencies();
  reset_grid_cell_dependencies();
  detail::active = nullptr;
  return output;
}

inline std::vector<Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace map_marker_entries_test_support
