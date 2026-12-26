#pragma once

#include <caocao/native/action_unit_outcome_delta.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_outcome_delta_test_support {

struct Vector {
  std::string name;
  std::uint32_t unit_class{0};
  std::uint32_t action_code{0};
  std::uint32_t in_range{0};
  std::uint32_t score_500{0};
  std::uint32_t score_250{0};
  std::uint32_t active{0};
  std::uint32_t marker_mask{0};
  std::uint32_t divisor_12{0};
  std::uint32_t divisor_13{0};
  std::uint32_t divisor_15{0};
  std::uint32_t divisor_16{0};
  std::uint32_t divisor_17{0};
  std::uint32_t floor_score{0};
  std::uint32_t field_10{0};
  std::uint32_t field_14{0};
  std::uint32_t record_digit{0};
  std::uint32_t source{0};
  std::uint32_t x{0};
  std::uint32_t y{0};
  std::uint32_t expected_card{0};
  std::uint32_t attack_delta{0};
  std::uint32_t movement_delta{0};
  std::uint32_t primary_extra{0};
  std::uint32_t first_secondary_extra{0};
  std::uint32_t second_secondary_extra{0};
};

inline std::string field(const std::string& line, std::size_t index) {
  std::size_t start = 0;
  for (std::size_t current = 0; current < index; ++current) {
    start = line.find('\t', start);
    if (start == std::string::npos) return {};
    ++start;
  }
  const auto end = line.find('\t', start);
  return line.substr(start, end == std::string::npos ? std::string::npos
                                                     : end - start);
}

inline std::uint32_t parse_hex(const std::string& value) {
  return value.empty() ? 0U : static_cast<std::uint32_t>(
      std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    Vector vector;
    vector.name = field(line, 0);
    vector.unit_class = parse_hex(field(line, 1));
    vector.action_code = parse_hex(field(line, 2));
    vector.in_range = parse_hex(field(line, 3));
    vector.score_500 = parse_hex(field(line, 4));
    vector.score_250 = parse_hex(field(line, 5));
    vector.active = parse_hex(field(line, 6));
    vector.marker_mask = parse_hex(field(line, 7));
    vector.divisor_12 = parse_hex(field(line, 8));
    vector.divisor_13 = parse_hex(field(line, 9));
    vector.divisor_15 = parse_hex(field(line, 10));
    vector.divisor_16 = parse_hex(field(line, 11));
    vector.divisor_17 = parse_hex(field(line, 12));
    vector.floor_score = parse_hex(field(line, 13));
    vector.field_10 = parse_hex(field(line, 14));
    vector.field_14 = parse_hex(field(line, 15));
    vector.record_digit = parse_hex(field(line, 16));
    vector.source = parse_hex(field(line, 17));
    vector.x = parse_hex(field(line, 18));
    vector.y = parse_hex(field(line, 19));
    vector.expected_card = parse_hex(field(line, 20));
    vector.attack_delta = parse_hex(field(line, 21));
    vector.movement_delta = parse_hex(field(line, 22));
    vector.primary_extra = parse_hex(field(line, 23));
    vector.first_secondary_extra = parse_hex(field(line, 24));
    vector.second_secondary_extra = parse_hex(field(line, 25));
    result.push_back(vector);
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(2) << (value & 0xFFU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string signed_hex32(std::int32_t value) {
  return hex32(static_cast<std::uint32_t>(value));
}

inline const Vector* current = nullptr;
inline std::string events;
constexpr std::uint32_t kActionRecord = 0x004A1B68U;
constexpr std::uint32_t kMapState = 0x004B4250U;

inline std::uint8_t __cdecl unit_class(const void* unit) noexcept {
  (void)unit;
  events += "class:unit:" + hex8(current->unit_class) + ';';
  return static_cast<std::uint8_t>(current->unit_class);
}

inline std::uint8_t __cdecl action_code(const std::uint8_t* coordinates) noexcept {
  events += "code:" + hex8(coordinates[0]) + ':' + hex8(coordinates[1]) +
            ':'; events += hex8(current->action_code) + ';';
  return static_cast<std::uint8_t>(current->action_code);
}

inline std::uint32_t __cdecl action_range(const std::uint8_t* coordinates) noexcept {
  events += "range:" + hex8(coordinates[0]) + ':' + hex8(coordinates[1]) +
            ':' + hex32(current->in_range) + ';';
  return current->in_range;
}

inline std::uint32_t __fastcall score_500(const void* action, void*) noexcept {
  (void)action;
  events += "score500:action:" + hex32(current->score_500) + ';';
  return current->score_500;
}

inline std::uint32_t __cdecl weight(std::uint32_t code) noexcept {
  std::uint32_t value = 0U;
  switch (code & 0xFFU) {
    case 0x12U: value = 0x19U; break;
    case 0x13U: case 0x14U: case 0x16U: value = 0x14U; break;
    case 0x15U: value = 0x0FU; break;
    default: break;
  }
  events += "weight:" + hex8(code) + ':' + hex32(value) + ';';
  return value;
}

inline bool marker_present(std::int32_t marker) noexcept {
  const auto bit = static_cast<std::uint32_t>(marker - 0x12);
  return bit < 6U && (current->marker_mask & (1U << bit)) != 0U;
}

inline std::uint32_t __fastcall marker_query(
    void* action, void*, std::int32_t marker) noexcept {
  const auto value = marker_present(marker) ? 1U : 0U;
  events += "marker:" + hex8(static_cast<std::uint32_t>(marker)) + ':' +
            hex32(value) + ':'; events += "action;";
  (void)action;
  return value;
}

inline std::uint8_t __fastcall marker_value(
    void* action, void*, std::int32_t marker) noexcept {
  std::uint32_t value = 0U;
  switch (marker) {
    case 0x12: value = current->divisor_12; break;
    case 0x13: value = current->divisor_13; break;
    case 0x15: value = current->divisor_15; break;
    case 0x16: value = current->divisor_16; break;
    case 0x17: value = current->divisor_17; break;
    default: break;
  }
  events += "value:" + hex8(static_cast<std::uint32_t>(marker)) + ':' +
            hex8(value) + ':'; events += "action;";
  (void)action;
  return static_cast<std::uint8_t>(value);
}

inline std::uint32_t __fastcall score_250(const void* action, void*) noexcept {
  (void)action;
  events += "score250:action:" + hex32(current->score_250) + ';';
  return current->score_250;
}

inline std::uint32_t __fastcall active(const void* unit, void*) noexcept {
  (void)unit;
  events += "active:" + hex32(current->active) + ';';
  return current->active;
}

inline std::uint8_t __fastcall floor_score(const void* action, void*) noexcept {
  (void)action;
  events += "floor:action:" + hex8(current->floor_score) + ';';
  return static_cast<std::uint8_t>(current->floor_score);
}

inline void __fastcall map_origin(void* map, void*, std::uint8_t x,
                                  std::uint8_t y) noexcept {
  events += "map:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(map))) + ':' + hex8(x) + ':' +
      hex8(y) + ';';
}

inline void __cdecl draw_card(std::uint32_t unit, std::uint32_t mode,
                              std::int32_t attack, std::int32_t movement,
                              std::uint32_t primary,
                              std::uint32_t first_secondary,
                              std::uint32_t second_secondary,
                              std::int32_t delayed) noexcept {
  events += "card:" + hex8(unit) + ':' + hex8(mode) + ':' +
            signed_hex32(attack) + ':' + signed_hex32(movement) + ':' +
            hex32(primary) + ':' + hex32(first_secondary) + ':' +
            hex32(second_secondary) + ':' + signed_hex32(delayed) + ';';
}

inline std::uint8_t __fastcall record_digit(const void* action, void*) noexcept {
  (void)action;
  events += "digit:action:" + hex8(current->record_digit) + ';';
  return static_cast<std::uint8_t>(current->record_digit);
}

inline void __fastcall set_digit(void* action, void*, std::uint32_t value,
                                 std::int32_t refresh) noexcept {
  events += "set:" + hex32(value) + ':' + hex32(static_cast<std::uint32_t>(refresh)) + ':' +
            "action;";
  (void)action;
}

inline void __fastcall set_secondary(void* action, void*, std::uint32_t lane,
                                     std::int32_t value) noexcept {
  events += "secondary:" + hex32(lane) + ':' + signed_hex32(value) + ':' +
            "action;";
  (void)action;
}

inline void store_u32(std::uint8_t* address, std::uint32_t value) {
  address[0] = static_cast<std::uint8_t>(value);
  address[1] = static_cast<std::uint8_t>(value >> 8U);
  address[2] = static_cast<std::uint8_t>(value >> 16U);
  address[3] = static_cast<std::uint8_t>(value >> 24U);
}

inline std::uint32_t load_u32(const std::uint8_t* address) {
  return static_cast<std::uint32_t>(address[0]) |
      (static_cast<std::uint32_t>(address[1]) << 8U) |
      (static_cast<std::uint32_t>(address[2]) << 16U) |
      (static_cast<std::uint32_t>(address[3]) << 24U);
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  std::vector<std::uint8_t> unit(0x24U);
  store_u32(unit.data(), 0U);
  unit[4] = static_cast<std::uint8_t>(vector.source);
  unit[6] = static_cast<std::uint8_t>(vector.x);
  unit[7] = static_cast<std::uint8_t>(vector.y);
  unit[0x0C] = static_cast<std::uint8_t>(vector.unit_class);
  store_u32(unit.data() + 0x10U, vector.field_10);
  store_u32(unit.data() + 0x14U, vector.field_14);
  caocao::native::action_unit_outcome_delta_dependencies() = {
      &unit_class, &action_code, &action_range, &score_500, &weight,
      &marker_query, &marker_value, &score_250, &active, &floor_score,
      &map_origin, &draw_card, &record_digit, &set_digit, &set_secondary};
  caocao::native::apply_action_unit_outcome_delta(unit.data(), nullptr);
  caocao::native::reset_action_unit_outcome_delta_dependencies();
  return "name=" + vector.name + " field10=" +
         hex32(load_u32(unit.data() + 0x10U)) + " field14=" +
         hex32(load_u32(unit.data() + 0x14U)) + " events=" + events;
}

}  // namespace action_unit_outcome_delta_test_support
