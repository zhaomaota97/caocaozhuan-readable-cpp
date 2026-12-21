#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_camera.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace map_reachable_area_test_support {

struct Record {
  std::uint8_t type{0};
  std::uint8_t group{0};
  std::uint8_t mask{0};
  std::uint8_t x{0};
  std::uint8_t y{0};
};

struct Vector {
  std::string name;
  std::uint8_t state_x{0};
  std::uint8_t state_y{0};
  std::array<Record, 6> records{};
};

struct Context {
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline void __cdecl select_surface(std::int32_t surface) noexcept {
  context().trace += "select=" +
      hex32(static_cast<std::uint32_t>(surface)) + ';';
}

inline void __cdecl set_surface_mode(std::uint32_t mode) noexcept {
  context().trace += "mode=" + hex32(mode) + ';';
}

inline void __cdecl configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail) noexcept {
  context().trace += "configure=" + hex32(state) + ':' + hex32(color) + ':' +
      hex32(tail) + ';';
}

inline void __cdecl draw_rectangle(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t mode) noexcept {
  context().trace += "rectangle=" +
      hex32(static_cast<std::uint32_t>(left)) + ':' +
      hex32(static_cast<std::uint32_t>(top)) + ':' +
      hex32(static_cast<std::uint32_t>(right)) + ':' +
      hex32(static_cast<std::uint32_t>(bottom)) + ':' +
      hex32(static_cast<std::uint32_t>(mode)) + ';';
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("failed to open reachable vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 33U) {
      throw std::runtime_error("malformed reachable-area vector");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint8_t>(
          std::stoul(fields[index], nullptr, 16));
    };
    Vector vector;
    vector.name = fields[0];
    vector.state_x = number(1);
    vector.state_y = number(2);
    for (std::size_t index = 0; index < 5U; ++index) {
      const auto offset = 3U + index * 5U;
      vector.records[index] = {
          number(offset), number(offset + 1U), number(offset + 2U),
          number(offset + 3U), number(offset + 4U)};
    }
    vector.records[5] = {
        number(28), number(29), number(30), number(31), number(32)};
    result.push_back(vector);
  }
  return result;
}

inline void seed_record(std::uint32_t index, const Record& source) {
  auto* const record = caocao::native::differential_unit_record_4b2c50(index);
  record[0x05] = source.group;
  record[0x06] = source.x;
  record[0x07] = source.y;
  record[0x0C] = source.type;
  record[0x0D] = source.mask;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.trace.clear();
  caocao::native::seed_differential_unit_records_4b2c50(0U);
  for (std::uint32_t index = 0; index < 5U; ++index) {
    seed_record(index, vector.records[index]);
  }
  seed_record(0x72U, vector.records[5]);

  std::array<std::uint8_t, 0x520> state{};
  state[0x508] = vector.state_x;
  state[0x509] = vector.state_y;
  caocao::native::map_camera_reachable_area_dependencies() = {
      &select_surface, &set_surface_mode, &configure_surface,
      &draw_rectangle};
  caocao::native::draw_map_reachable_area_44a436(state.data(), nullptr);
  caocao::native::reset_map_camera_reachable_area_dependencies();

  return "name=" + vector.name + " trace=" + current.trace;
}

}  // namespace map_reachable_area_test_support
