#pragma once

#include <caocao/native/unit_map_position.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace unit_map_position_test_support {

struct Vector {
  std::string name;
  std::uint8_t x = 0U;
  std::uint8_t y = 0U;
  std::uint32_t image_state = 0U;
  std::uint32_t skip_state_update = 0U;
  std::uint8_t state = 0U;
  std::uint8_t unit = 0U;
  std::uint16_t old_coordinate = 0U;
  std::uint8_t candidate_x = 0U;
  std::uint8_t candidate_y = 0U;
  std::uint32_t action_class = 0U;
  std::string expected;
};

struct Context {
  const std::uint8_t* record = nullptr;
  Vector vector{};
  std::string events;
  std::array<std::uint8_t, 2> pair{};
  std::array<std::uint8_t, 2> candidate{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_u32(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::uint8_t parse_u8(const std::string& text) {
  return static_cast<std::uint8_t>(parse_u32(text));
}

inline std::string hex8(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string output(2, '0');
  output[0] = digits[(value >> 4U) & 0xFU];
  output[1] = digits[value & 0xFU];
  return output;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> result;
  std::string line;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector{};
    std::string x;
    std::string y;
    std::string image_state;
    std::string skip;
    std::string state;
    std::string unit;
    std::string coordinate;
    std::string candidate_x;
    std::string candidate_y;
    std::string action_class;
    if (!(row >> vector.name >> x >> y >> image_state >> skip >> state >>
          unit >> coordinate >> candidate_x >> candidate_y >> action_class)) {
      continue;
    }
    vector.x = parse_u8(x);
    vector.y = parse_u8(y);
    vector.image_state = parse_u32(image_state);
    vector.skip_state_update = parse_u32(skip);
    vector.state = parse_u8(state);
    vector.unit = parse_u8(unit);
    vector.old_coordinate = static_cast<std::uint16_t>(parse_u32(coordinate));
    vector.candidate_x = parse_u8(candidate_x);
    vector.candidate_y = parse_u8(candidate_y);
    vector.action_class = parse_u32(action_class);
    std::getline(row, vector.expected);
    if (!vector.expected.empty() && vector.expected.front() == '\t') {
      vector.expected.erase(vector.expected.begin());
    }
    result.push_back(vector);
  }
  return result;
}

inline std::uint8_t __fastcall state(const void*, void*) noexcept {
  context().events += "state=" + std::to_string(context().vector.state) + ';';
  return context().vector.state;
}

inline void __fastcall store_state(
    void*, void*, std::uint32_t value) noexcept {
  context().events += "store_state=" + std::to_string(value) + ';';
}

inline void __fastcall refresh_image(
    void*, void*, std::uint32_t value) noexcept {
  context().events += "image=" + std::to_string(value) + ';';
}

inline std::uint8_t* __cdecl store_pair(
    std::uint8_t* output, std::uint32_t x, std::uint32_t y) noexcept {
  output[0] = static_cast<std::uint8_t>(x);
  output[1] = static_cast<std::uint8_t>(y);
  context().events += "pair=" + hex8(output[0]) + ':' + hex8(output[1]) + ';';
  return output;
}

inline std::uint32_t __fastcall action_class(const void*, void*) noexcept {
  context().events += "class=" +
      std::to_string(context().vector.action_class) + ';';
  return context().vector.action_class;
}

inline std::uint16_t* __cdecl nearest_candidate(
    std::uint16_t* output, std::uint32_t packed,
    std::uint32_t requested_class) noexcept {
  auto* const bytes = reinterpret_cast<std::uint8_t*>(output);
  bytes[0] = context().vector.candidate_x;
  bytes[1] = context().vector.candidate_y;
  context().events += "candidate=" + hex8(packed) + ':' +
      hex8(packed >> 8U) + ':' + std::to_string(requested_class) + ';';
  return output;
}

inline std::uint8_t* __cdecl copy_pair(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  context().events += "copy=" + hex8(destination[0]) + ':' +
      hex8(destination[1]) + ';';
  return destination;
}

inline void __cdecl write_occupancy(
    const std::uint8_t* coordinate, std::uint8_t unit) noexcept {
  auto& current = context();
  const auto relative = static_cast<std::ptrdiff_t>(
      coordinate - current.record);
  current.events += "marker=" + std::to_string(relative) + ':' +
      hex8(coordinate[0]) + ':' + hex8(coordinate[1]) + ':' +
      hex8(unit) + ';';
}

inline void __fastcall refresh_map(void*, void*) noexcept {
  context().events += "refresh;";
}

inline caocao::native::UnitMapPositionDependencies dependencies() {
  return {
      &state,
      &store_state,
      &refresh_image,
      &store_pair,
      &action_class,
      &nearest_candidate,
      &copy_pair,
      &write_occupancy,
      &refresh_map,
  };
}

inline std::string format_result(std::uint32_t result,
                                 const std::uint8_t* record) {
  return "ret=" + std::to_string(result) + ";events=" +
      context().events + "record=" + hex8(record[6]) + ':' +
      hex8(record[7]) + "unit=" + hex8(record[4]);
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current = Context{};
  current.vector = vector;
  std::array<std::uint8_t, 0x24> record{};
  record[4] = vector.unit;
  record[6] = static_cast<std::uint8_t>(vector.old_coordinate);
  record[7] = static_cast<std::uint8_t>(vector.old_coordinate >> 8U);
  current.record = record.data();

  using namespace caocao::native;
  reset_unit_map_position_dependencies();
  unit_map_position_dependencies() = dependencies();
  const auto result = apply_unit_map_position(
      record.data(), nullptr, vector.x, vector.y, vector.image_state,
      vector.skip_state_update);
  reset_unit_map_position_dependencies();
  return format_result(result, record.data());
}

}  // namespace unit_map_position_test_support
