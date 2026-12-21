#pragma once

#include <caocao/native/action_candidates.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/map_outline.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace map_outline_test_support {

struct Vector {
  std::string name;
  std::uint8_t pattern;
  std::uint8_t x;
  std::uint8_t y;
  std::uint32_t include_center;
  std::uint8_t width;
  std::uint8_t height;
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

inline std::array<std::string, 7> split(const std::string& line) {
  std::array<std::string, 7> fields;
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
        fields[0],
        static_cast<std::uint8_t>(parse_hex(fields[1])),
        static_cast<std::uint8_t>(parse_hex(fields[2])),
        static_cast<std::uint8_t>(parse_hex(fields[3])),
        parse_hex(fields[4]),
        static_cast<std::uint8_t>(parse_hex(fields[5])),
        static_cast<std::uint8_t>(parse_hex(fields[6])),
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

  MapOutlineState state{};
  state.pattern = vector.pattern;
  state.x = vector.x;
  state.y = vector.y;
  mark_map_outline_452898(&state, nullptr, vector.include_center);

  reset_action_candidate_dependencies();
  reset_grid_cell_dependencies();
  detail::active = nullptr;
  return vector.name + '\t' + detail::cell_events;
}

inline std::vector<Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace map_outline_test_support
