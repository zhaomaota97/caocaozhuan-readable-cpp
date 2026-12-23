#pragma once

#include <caocao/native/action_route_restore.hpp>
#include <caocao/native/game_globals.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace action_route_restore_test_support {

struct Vector {
  std::string name;
  std::uint8_t budget{};
  std::vector<std::uint8_t> results;
  std::uint8_t target_five_x{};
  std::uint8_t target_five_y{};
  std::uint8_t target_nine_x{};
  std::uint8_t target_nine_y{};
};

struct Fixture {
  Vector vector;
  std::array<std::uint8_t, 0x24> unit{};
  std::array<std::array<std::uint8_t, 0x24>, 0x100> units{};
  std::array<std::uint8_t, 2> path_output{};
  std::string trace;
  std::size_t result_index{};
};

inline Fixture fixture;

inline void event(const std::string& value) {
  fixture.trace += value + ';';
}

inline std::uint8_t next_result() noexcept {
  if (fixture.result_index >= fixture.vector.results.size())
    return 0xFFU;
  return fixture.vector.results[fixture.result_index++];
}

inline std::uint8_t __fastcall range(
    void*, void*, const std::uint8_t*, std::uint32_t budget,
    std::uint32_t flags, std::uint8_t x, std::uint8_t y,
    std::int32_t adjacency) noexcept {
  const auto result = next_result();
  event("range=" + std::to_string(budget) + ',' +
        std::to_string(flags) + ',' + std::to_string(x) + ',' +
        std::to_string(y) + ',' + std::to_string(adjacency) + ',' +
        std::to_string(result));
  if (fixture.result_index == 2U && result != 0xFFU) {
    event("unit-record=" + std::to_string(result));
  }
  return result;
}

inline std::uint8_t* __fastcall path(
    const void*, void*, const std::uint8_t* destination,
    const std::uint8_t* start, std::uint8_t budget,
    std::uint8_t finalize) noexcept {
  event("path=" + std::to_string(destination[0]) + ',' +
        std::to_string(destination[1]) + ',' + std::to_string(start[0]) +
        ',' + std::to_string(start[1]) + ',' + std::to_string(budget) +
        ',' + std::to_string(finalize));
  return fixture.path_output.data();
}

inline std::uint8_t* unit_record(std::uint32_t index) noexcept {
  return fixture.units[index].data();
}

inline void mark_activity(std::uint8_t value) noexcept {
  caocao::native::set_action_route_activity(value);
}

inline caocao::native::ActionRangeSelectionState& selection_state() noexcept {
  return caocao::native::action_range_selection_state();
}

inline std::string run(const Vector& vector) {
  fixture = {};
  fixture.vector = vector;
  fixture.unit[6] = 2U;
  fixture.unit[7] = 3U;
  fixture.units[5][6] = vector.target_five_x;
  fixture.units[5][7] = vector.target_five_y;
  fixture.units[9][6] = vector.target_nine_x;
  fixture.units[9][7] = vector.target_nine_y;
  caocao::native::set_action_route_activity(0U);
  caocao::native::action_range_selection_state() = { {0xFFU, 0xFFU} };
  caocao::native::action_route_restore_dependencies() = {
      &range, &path, &unit_record, &mark_activity, &selection_state};
  caocao::native::restore_action_route(
      fixture.unit.data(), nullptr, vector.budget);
  caocao::native::reset_action_route_restore_dependencies();
  const auto& selected = caocao::native::action_range_selection_state();
  event("selected=" + std::to_string(selected.selected_coordinate[0]) +
        ',' + std::to_string(selected.selected_coordinate[1]));
  event("activity=" +
        std::to_string(caocao::native::action_route_activity()));
  return "name=" + vector.name + " events=" + fixture.trace;
}

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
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
    std::istringstream results(columns[2]);
    std::string value;
    Vector vector;
    vector.name = columns[0];
    vector.budget = static_cast<std::uint8_t>(parse_hex(columns[1]));
    while (std::getline(results, value, ',')) {
      vector.results.push_back(static_cast<std::uint8_t>(parse_hex(value)));
    }
    vector.target_five_x =
        static_cast<std::uint8_t>(parse_hex(columns[3]));
    vector.target_five_y =
        static_cast<std::uint8_t>(parse_hex(columns[4]));
    vector.target_nine_x =
        static_cast<std::uint8_t>(parse_hex(columns[5]));
    vector.target_nine_y =
        static_cast<std::uint8_t>(parse_hex(columns[6]));
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

}  // namespace action_route_restore_test_support
