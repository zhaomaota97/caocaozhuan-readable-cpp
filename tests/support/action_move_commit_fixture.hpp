#pragma once

#include <caocao/native/action_move_commit.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace action_move_commit_test_support {

struct Vector {
  std::string name;
  std::uint8_t configuration{};
  std::uint8_t selected_x{};
  std::uint8_t selected_y{};
  std::uint8_t route_mask{};
  std::vector<std::uint8_t> route;
  std::vector<std::array<std::uint8_t, 2>> neighbors;
};

struct Fixture {
  Vector vector;
  std::array<std::uint8_t, 0x24> unit{};
  std::array<std::uint8_t, 2> path_output{};
  std::string trace;
  std::size_t neighbor_index{};
};

inline Fixture fixture;

inline void event(const std::string& value) {
  fixture.trace += value + ';';
}

inline std::uint8_t __fastcall configuration_type(
    const void*, void*) noexcept {
  event("configuration");
  return fixture.vector.configuration;
}

inline caocao::native::ActionRangeSelectionState& selection_state() noexcept {
  return caocao::native::action_range_selection_state();
}

inline std::uint32_t __fastcall mask_is_set(
    const void*, void*, std::uint32_t mask) noexcept {
  event("mask=" + std::to_string(mask));
  return mask == 0x80U ? fixture.vector.route_mask : 0U;
}

inline std::uint32_t __cdecl coordinates_equal(
    const std::uint8_t* left, const std::uint8_t* right) noexcept {
  event("equal=" + std::to_string(left[0]) + ',' +
        std::to_string(left[1]) + ',' + std::to_string(right[0]) + ',' +
        std::to_string(right[1]));
  return left[0] == right[0] && left[1] == right[1] ? 1U : 0U;
}

inline std::uint8_t* __fastcall search_path(
    const void*, void*, const std::uint8_t* destination,
    const std::uint8_t* start, std::uint8_t budget,
    std::uint8_t finalize) noexcept {
  event("path=" + std::to_string(destination[0]) + ',' +
        std::to_string(destination[1]) + ',' + std::to_string(start[0]) +
        ',' + std::to_string(start[1]) + ',' + std::to_string(budget) +
        ',' + std::to_string(finalize));
  if (fixture.vector.route.empty()) fixture.path_output[0] = 0xFFU;
  else {
    fixture.path_output.fill(0xFFU);
    for (std::size_t index = 0; index < fixture.vector.route.size(); ++index)
      fixture.path_output[index] = fixture.vector.route[index];
  }
  return fixture.path_output.data();
}

inline const std::uint8_t* __cdecl neighbor(
    const std::uint8_t* coordinate, std::uint32_t direction) noexcept {
  event("neighbor=" + std::to_string(coordinate[0]) + ',' +
        std::to_string(coordinate[1]) + ',' + std::to_string(direction));
  static const std::array<std::uint8_t, 2> missing{0xFFU, 0xFFU};
  if (fixture.neighbor_index >= fixture.vector.neighbors.size())
    return missing.data();
  return fixture.vector.neighbors[fixture.neighbor_index++].data();
}

inline void __fastcall update_panel(
    void*, void*, std::uint8_t mode, std::uint8_t unit_index,
    std::uint8_t selected_index) noexcept {
  event("panel=" + std::to_string(mode) + ',' +
        std::to_string(unit_index) + ',' + std::to_string(selected_index));
}

inline void __fastcall center_camera(
    void*, void*, std::uint8_t x, std::uint8_t y) noexcept {
  event("camera=" + std::to_string(x) + ',' + std::to_string(y));
}

inline void __fastcall begin_move(void*, void*) noexcept {
  event("begin-move");
}

inline void __fastcall advance_tile(
    void*, void*, std::uint8_t direction) noexcept {
  event("advance=" + std::to_string(direction));
}

inline void __fastcall set_bits(void*, std::uint32_t value) noexcept {
  event("bit=" + std::to_string(value));
}

inline std::uint32_t __fastcall refresh_record(void*, void*) noexcept {
  event("refresh-record");
  return 0U;
}

inline void __fastcall refresh_map(void*, void*) noexcept {
  event("refresh-map");
}

inline std::string run(const Vector& vector) {
  fixture = {};
  fixture.vector = vector;
  fixture.unit[6] = 1U;
  fixture.unit[7] = 1U;
  caocao::native::action_range_selection_state() = {
      {vector.selected_x, vector.selected_y}};
  caocao::native::action_move_commit_dependencies() = {
      &configuration_type, &selection_state, &mask_is_set,
      &coordinates_equal, &search_path, &neighbor, &update_panel,
      &center_camera, &begin_move, &advance_tile, &set_bits,
      &refresh_record, &refresh_map,
  };
  caocao::native::commit_selected_action_route(
      fixture.unit.data(), nullptr);
  caocao::native::reset_action_move_commit_dependencies();
  event("coordinate=" + std::to_string(fixture.unit[6]) + ',' +
        std::to_string(fixture.unit[7]));
  return "name=" + vector.name + " events=" + fixture.trace;
}

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_byte_list(const std::string& text) {
  std::vector<std::uint8_t> values;
  if (text.empty() || text == "-") return values;
  std::istringstream stream(text);
  std::string value;
  while (std::getline(stream, value, ','))
    values.push_back(static_cast<std::uint8_t>(parse_hex(value)));
  return values;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 7> columns{};
    for (auto& column : columns) std::getline(fields, column, '\t');
    Vector vector;
    vector.name = columns[0];
    vector.configuration =
        static_cast<std::uint8_t>(parse_hex(columns[1]));
    vector.selected_x = static_cast<std::uint8_t>(parse_hex(columns[2]));
    vector.selected_y = static_cast<std::uint8_t>(parse_hex(columns[3]));
    vector.route_mask = static_cast<std::uint8_t>(parse_hex(columns[4]));
    vector.route = parse_byte_list(columns[5]);
    const auto coordinates = parse_byte_list(columns[6]);
    for (std::size_t index = 0; index + 1 < coordinates.size(); index += 2)
      vector.neighbors.push_back({coordinates[index], coordinates[index + 1]});
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

}  // namespace action_move_commit_test_support
