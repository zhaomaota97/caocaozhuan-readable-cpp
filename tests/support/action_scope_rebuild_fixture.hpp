#pragma once

#include <caocao/native/action_scope_rebuild.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace action_scope_rebuild_test_support {

struct Vector {
  std::string name;
  std::uint8_t width{};
  std::uint8_t height{};
  std::uint8_t unit_group_byte{};
  std::uint8_t status{};
  std::uint8_t affordable{};
  std::uint8_t variant{};
  std::uint32_t marker{};
};

struct Fixture {
  Vector vector;
  std::array<std::uint8_t, 0x24> unit{};
  std::array<std::array<std::uint8_t, 0x24>, 0x73> records{};
  std::array<std::uint8_t, 0x640> table{};
  std::string trace;
};

inline Fixture fixture;

inline void event(const std::string& value) {
  fixture.trace += value + ';';
}

inline std::uint8_t __fastcall variant(
    const std::uint32_t*, void* marker) noexcept {
  event("variant=" + std::to_string(
      reinterpret_cast<std::uintptr_t>(marker)));
  return fixture.vector.variant;
}

inline std::uint8_t __cdecl width() noexcept { return fixture.vector.width; }
inline std::uint8_t __cdecl height() noexcept { return fixture.vector.height; }

inline void __cdecl clear_table(
    std::uint32_t table, std::uint32_t count, std::uint8_t value) noexcept {
  event("clear=" + std::to_string(table) + ',' + std::to_string(count) +
        ',' + std::to_string(value));
}

inline const std::uint8_t* __cdecl unit_record(std::uint32_t index) noexcept {
  return fixture.records[index].data();
}

inline std::uint8_t __fastcall unit_group(const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[4] < 0x23U ? 1U : 0U;
}

inline std::uint8_t __fastcall configuration(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x0C];
}

inline std::uint8_t __fastcall expand(
    void* record, void*, const std::uint8_t* coordinate,
    std::uint32_t variant_value, std::uint8_t flags,
    std::uint8_t blocked) noexcept {
  const auto offset = static_cast<std::uint8_t*>(record) -
      fixture.records.front().data();
  event("expand=" + std::to_string(offset / 0x24U) + ',' +
        std::to_string(coordinate[0]) + ',' + std::to_string(coordinate[1]) +
        ',' + std::to_string(variant_value) + ',' + std::to_string(flags) +
        ',' + std::to_string(blocked));
  return 0xFFU;
}

inline std::uint8_t __fastcall affordable(
    const std::uint32_t*, void*) noexcept {
  return fixture.vector.affordable;
}

inline std::uint8_t __fastcall status(const void* unit, void*) noexcept {
  return static_cast<const std::uint8_t*>(unit)[0x0E];
}

inline std::uint32_t __cdecl tile_action(
    const std::uint8_t* coordinate) noexcept {
  return (coordinate[0] == 1U && coordinate[1] == 0U) ||
                 (coordinate[0] == 2U && coordinate[1] == 1U)
             ? 1U : 0U;
}

inline void __cdecl accumulate(
    std::uint32_t index, std::uint8_t delta) noexcept {
  fixture.table[index] = static_cast<std::uint8_t>(
      fixture.table[index] + delta);
}

inline caocao::native::ActionRangeSelectionState& selection_state() noexcept {
  return caocao::native::action_range_selection_state();
}

inline std::string relevant_table_entries(std::size_t count) {
  std::string output;
  for (std::size_t index = 0; index < count; ++index) {
    if (fixture.table[index] == 0U) continue;
    if (!output.empty()) output += ',';
    output += std::to_string(index) + ':' +
        std::to_string(fixture.table[index]);
  }
  return output;
}

inline std::string run(const Vector& vector) {
  fixture = {};
  fixture.vector = vector;
  fixture.unit[4] = vector.unit_group_byte;
  fixture.unit[0x0E] = vector.status;
  auto* const opposite = fixture.records[5].data();
  opposite[4] = 0x80U;
  opposite[6] = 1U;
  opposite[7] = 2U;
  opposite[0x0C] = 2U;
  auto* const wrong_configuration = fixture.records[6].data();
  wrong_configuration[4] = 0x90U;
  wrong_configuration[0x0C] = 1U;
  auto* const same_group = fixture.records[7].data();
  same_group[4] = vector.unit_group_byte;
  same_group[0x0C] = 2U;

  auto& state = caocao::native::action_range_selection_state();
  state = {};
  state.selected_coordinate = {0x44U, 0x55U};
  state.action_scope_flag = 0x80U;
  state.matched_candidate = 0x22U;
  state.chosen_action = 0x33U;
  state.max_score = 0x44U;
  caocao::native::action_scope_rebuild_dependencies() = {
      &variant, &width, &height, &clear_table, &unit_record, &unit_group,
      &configuration, &expand, &affordable, &status, &tile_action,
      &accumulate, &selection_state,
  };
  caocao::native::rebuild_action_scope(
      fixture.unit.data(),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.marker)),
      0xFFU);
  caocao::native::reset_action_scope_rebuild_dependencies();
  event("selected=" + std::to_string(state.selected_coordinate[0]) + ',' +
        std::to_string(state.selected_coordinate[1]));
  event("scope=" + std::to_string(state.action_scope_flag));
  event("matched=" + std::to_string(state.matched_candidate));
  event("chosen=" + std::to_string(state.chosen_action));
  event("score=" + std::to_string(state.max_score));
  event("table=" + relevant_table_entries(
      static_cast<std::size_t>(vector.width) * vector.height));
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
    std::array<std::string, 8> columns{};
    for (auto& column : columns) std::getline(fields, column, '\t');
    vectors.push_back({
        columns[0],
        static_cast<std::uint8_t>(parse_hex(columns[1])),
        static_cast<std::uint8_t>(parse_hex(columns[2])),
        static_cast<std::uint8_t>(parse_hex(columns[3])),
        static_cast<std::uint8_t>(parse_hex(columns[4])),
        static_cast<std::uint8_t>(parse_hex(columns[5])),
        static_cast<std::uint8_t>(parse_hex(columns[6])),
        parse_hex(columns[7]),
    });
  }
  return vectors;
}

}  // namespace action_scope_rebuild_test_support
