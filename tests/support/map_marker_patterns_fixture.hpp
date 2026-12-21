#pragma once

#include <caocao/native/action_candidates.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/map_marker_patterns.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace map_marker_patterns_test_support {

struct Vector {
  std::string name;
  std::uint32_t function;
  std::uint8_t width;
  std::uint8_t height;
  std::uint32_t position;
};

namespace detail {

inline const Vector* active = nullptr;
inline std::uint8_t cell_storage = 0;
inline std::string cell_events;

inline std::uint32_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size()) {
    throw std::runtime_error("invalid hexadecimal value: " + text);
  }
  return static_cast<std::uint32_t>(value);
}

inline std::array<std::string, 5> split(const std::string& line) {
  std::array<std::string, 5> fields;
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
        static_cast<std::uint8_t>(parse_hex(fields[3])),
        parse_hex(fields[4]),
    });
  }
  return result;
}

inline std::uint8_t width() noexcept { return active->width; }
inline std::uint8_t height() noexcept { return active->height; }
inline std::uint8_t* cell(std::uint16_t x, std::uint16_t y,
                          std::uint16_t) noexcept {
  cell_events += std::to_string(x);
  cell_events += ':';
  cell_events += std::to_string(y);
  cell_events += ',';
  return &cell_storage;
}
inline std::int32_t register_cleanup(std::uint32_t) noexcept { return 0; }

inline std::string hex(std::uint32_t value, int width_value) {
  std::ostringstream output;
  output << std::uppercase << std::hex << std::setfill('0')
         << std::setw(width_value) << value;
  return output.str();
}

inline void configure_dependencies() {
  caocao::native::reset_action_candidate_dependencies();
  auto& action = caocao::native::action_candidate_dependencies();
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
  detail::cell_events.clear();
  detail::configure_dependencies();
  reset_neighbor_coordinate_scratch_4359f5();

  if (vector.function == 0x0045389FU) {
    mark_adjacent_cells_45389f(static_cast<std::uint16_t>(vector.position));
  } else if (vector.function == 0x00453913U) {
    mark_diagonal_cells_453913(static_cast<std::uint16_t>(vector.position));
  } else if (vector.function == 0x00453978U) {
    mark_entire_map_453978();
  } else {
    throw std::runtime_error("unknown marker function");
  }

  const auto* const scratch = neighbor_coordinate_scratch_4359f5();
  std::ostringstream output;
  output << vector.name << '\t' << detail::cell_events
         << '\t' << detail::hex(scratch[0], 2)
         << detail::hex(scratch[1], 2);
  reset_action_candidate_dependencies();
  reset_grid_cell_dependencies();
  detail::active = nullptr;
  return output.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace map_marker_patterns_test_support
