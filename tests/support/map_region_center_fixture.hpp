#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_region_center.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace map_region_center_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t flag{0};
  std::uint32_t force{0};
  std::uint8_t x1{0};
  std::uint8_t y1{0};
  std::uint8_t x2{0};
  std::uint8_t y2{0};
  std::uint8_t map_width{0};
  std::uint8_t map_height{0};
  std::uint32_t camera_x{0};
  std::uint32_t camera_y{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline void __fastcall set_origin(
    void*, void*, std::uint32_t x, std::uint32_t y) noexcept {
  context().trace += "origin=" + hex32(x) + ':' + hex32(y) + ';';
}

inline std::uint32_t __fastcall read_camera_x(
    const void*, void*) noexcept {
  context().trace += "read-x;";
  return context().vector->camera_x;
}

inline std::uint32_t __fastcall read_camera_y(
    const void*, void*) noexcept {
  context().trace += "read-y;";
  return context().vector->camera_y;
}

inline void __fastcall initialize_checkerboard(
    void*, void*, std::uint32_t value) noexcept {
  context().trace += "checkerboard=" + hex32(value) + ';';
}

inline void __fastcall render_region(
    void*, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept {
  context().trace += "region=" + hex32(x) + ':' + hex32(y) + ':' +
      hex32(width) + ':' + hex32(height) + ';';
}

inline void __fastcall set_deadline(
    void*, void*, std::uint32_t amount) noexcept {
  context().trace += "deadline=" + hex32(amount) + ';';
}

inline void __cdecl wait() noexcept {
  context().trace += "wait;";
}

inline void __fastcall clear_checkerboard(void*, void*) noexcept {
  context().trace += "clear;";
}

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("failed to open region vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 11U) {
      throw std::runtime_error("malformed map region vector");
    }
    const auto number = [&fields](std::size_t index) {
      return parse_hex(fields[index]);
    };
    result.push_back({
        fields[0], number(1), number(2),
        static_cast<std::uint8_t>(number(3)),
        static_cast<std::uint8_t>(number(4)),
        static_cast<std::uint8_t>(number(5)),
        static_cast<std::uint8_t>(number(6)),
        static_cast<std::uint8_t>(number(7)),
        static_cast<std::uint8_t>(number(8)), number(9), number(10)});
  }
  return result;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  auto* const state = fixed_condition_state_4b3d08();
  std::memset(state, 0, 0x18U);
  set_differential_fixed_condition_value(0x004b3d10U, vector.flag);
  state[0x0cU] = vector.x1;
  state[0x0dU] = vector.y1;
  state[0x0eU] = vector.x2;
  state[0x0fU] = vector.y2;
  set_differential_global_value(
      0x004b422cU, static_cast<std::uint32_t>(vector.map_width) |
                       (static_cast<std::uint32_t>(vector.map_height) << 8U));

  map_region_center_dependencies() = {
      &set_origin, &read_camera_x, &read_camera_y,
      &initialize_checkerboard, &render_region, &set_deadline,
      &wait, &clear_checkerboard};
  center_fixed_map_region_45a0ce(vector.force);
  reset_map_region_center_dependencies();

  return "name=" + vector.name + " trace=" + current.trace +
      " fields=" + hex32(vector.flag) + ':' +
      hex32(vector.x1) + ':' + hex32(vector.y1) + ':' +
      hex32(vector.x2) + ':' + hex32(vector.y2);
}

}  // namespace map_region_center_test_support
