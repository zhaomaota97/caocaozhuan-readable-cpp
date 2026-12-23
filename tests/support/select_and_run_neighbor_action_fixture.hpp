#pragma once

#include <caocao/native/select_and_run_neighbor_action.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace select_and_run_neighbor_action_test_support {

struct Vector {
  std::string name;
  std::uint8_t mask_80{};
  std::uint8_t state{};
  std::uint8_t first_candidate{};
  std::uint8_t second_candidate{};
  std::uint32_t condition_result{};
  std::uint8_t mask_02{};
  std::uint32_t target_field_10{};
  std::uint32_t marker_result{};
  std::uint8_t condition_index{};
  std::uint32_t action_index{};
  std::uint8_t acting_unit{};
};

struct Fixture {
  Vector vector;
  std::array<std::uint8_t, 0x24> unit{};
  std::array<std::uint8_t, 0x30> target_units{};
  std::array<std::uint8_t, 0x10> primary_block{};
  std::array<std::uint8_t, 0x10> offset_block{};
  std::array<std::uint8_t, 0x10> action_record{};
  std::array<std::uint8_t, 0x10> action_panel{};
  std::string trace;
  int expand_calls{};
};

inline Fixture fixture;

inline void event(const std::string& value) {
  fixture.trace += value + ';';
}

inline std::uint8_t* primary_block() noexcept {
  return fixture.primary_block.data();
}

inline std::uint8_t* offset_block() noexcept {
  return fixture.offset_block.data();
}

inline void fill(std::uint8_t* buffer, std::uint32_t count,
                 std::uint32_t value) noexcept {
  const auto label = buffer == fixture.primary_block.data()
      ? "primary" : "offset";
  event("fill:" + std::string(label) + "=" +
        std::to_string(count) + ',' + std::to_string(value));
}

inline std::uint8_t __fastcall record_class(const void*, void*) noexcept {
  event("record-class");
  return 0;
}

inline std::uint8_t __fastcall record_variant(
    const std::uint32_t*, void*) noexcept {
  event("record-variant");
  return 3;
}

inline std::uint8_t __fastcall expand(
    void*, void*, const std::uint8_t*, std::uint32_t mode,
    std::uint8_t flags, std::uint8_t blocked) noexcept {
  event("expand=" + std::to_string(mode) + ',' +
        std::to_string(flags) + ',' + std::to_string(blocked));
  return fixture.expand_calls++ == 0
      ? fixture.vector.first_candidate : fixture.vector.second_candidate;
}

inline std::uint32_t __fastcall mask(
    const void*, void*, std::uint32_t value) noexcept {
  event("mask=" + std::to_string(value));
  return value == 0x80U ? fixture.vector.mask_80 : fixture.vector.mask_02;
}

inline std::uint8_t __fastcall state(const void*, void*) noexcept {
  event("state");
  return fixture.vector.state;
}

inline std::uint32_t __fastcall condition_index(
    const void*, void*, std::uint32_t index) noexcept {
  event("condition-index=" + std::to_string(index));
  return fixture.vector.condition_index;
}

inline std::uint32_t condition_value(
    const void*, std::uint8_t index) noexcept {
  event("condition-value=" + std::to_string(index));
  return fixture.vector.condition_result;
}

inline std::uint8_t* action_record(std::uint32_t index) noexcept {
  event("action-record=" + std::to_string(index));
  return fixture.action_record.data();
}

inline std::uint8_t* unit_record(std::uint32_t index) noexcept {
  event("unit-record=" + std::to_string(index));
  return fixture.target_units.data();
}

inline const std::uint8_t* coordinate(std::uint8_t index) noexcept {
  event("coordinate=" + std::to_string(index));
  return fixture.target_units.data() + 6;
}

inline void select_image(std::uint8_t unit, std::uint8_t mode) noexcept {
  event("select=" + std::to_string(unit) + ',' + std::to_string(mode));
}

inline void __fastcall update_panel(
    void*, void*, std::uint8_t mode, std::uint8_t unit,
    std::uint8_t selected) noexcept {
  event("update-panel=" + std::to_string(mode) + ',' +
        std::to_string(unit) + ',' + std::to_string(selected));
}

inline void __fastcall run_panel(
    void* receiver, void*, std::uint8_t acting, std::uint8_t target) noexcept {
  (void)receiver;
  event("run-panel=" + std::to_string(acting) + ',' +
        std::to_string(target));
}

inline std::uint32_t __fastcall field_10(const void*, void*) noexcept {
  event("field-10");
  return fixture.vector.target_field_10;
}

inline std::uint32_t __fastcall marker(
    void*, void*, std::int32_t value) noexcept {
  event("marker=" + std::to_string(value));
  return fixture.vector.marker_result;
}

inline void __fastcall set_bits(void*, void*, std::uint32_t value) noexcept {
  event("set=" + std::to_string(value));
}

inline void __fastcall refresh_map(void*, void*) noexcept {
  event("refresh-map");
}

inline std::string run(const Vector& vector) {
  fixture = {};
  fixture.vector = vector;
  fixture.unit[0] = vector.action_index;
  fixture.unit[4] = vector.acting_unit;
  caocao::native::select_and_run_neighbor_action_dependencies() = {
      &primary_block, &offset_block, &fill, &record_class,
      &record_variant, &expand, &mask, &state, &condition_index,
      &condition_value, &action_record, &unit_record, &coordinate,
      &select_image, &update_panel, &run_panel, &field_10,
      &marker, &set_bits, &refresh_map,
  };
  caocao::native::select_and_run_neighbor_action(
      fixture.unit.data(), nullptr);
  caocao::native::reset_select_and_run_neighbor_action_dependencies();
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
    std::array<std::string, 12> columns{};
    for (auto& column : columns) std::getline(fields, column, '\t');
    vectors.push_back({
        columns[0],
        static_cast<std::uint8_t>(parse_hex(columns[1])),
        static_cast<std::uint8_t>(parse_hex(columns[2])),
        static_cast<std::uint8_t>(parse_hex(columns[3])),
        static_cast<std::uint8_t>(parse_hex(columns[4])),
        parse_hex(columns[5]),
        static_cast<std::uint8_t>(parse_hex(columns[6])),
        parse_hex(columns[7]),
        parse_hex(columns[8]),
        static_cast<std::uint8_t>(parse_hex(columns[9])),
        parse_hex(columns[10]),
        static_cast<std::uint8_t>(parse_hex(columns[11])),
    });
  }
  return vectors;
}

}  // namespace select_and_run_neighbor_action_test_support
