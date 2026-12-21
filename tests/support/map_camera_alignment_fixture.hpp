#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_camera_alignment.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace map_camera_alignment_test_support {

struct Vector {
  std::string name;
  std::string function;
  std::uint32_t object_x;
  std::uint32_t object_y;
  std::uint32_t extent_x;
  std::uint32_t extent_y;
  std::uint32_t unit_index;
  std::uint32_t unit_x;
  std::uint32_t unit_y;
  std::uint32_t mode;
  std::uint32_t map_width;
  std::uint32_t map_height;
  std::uint32_t param1;
  std::uint32_t param2;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector{};
    std::array<std::string, 12> fields{};
    if (!(row >> vector.name >> vector.function)) continue;
    bool valid = true;
    for (auto& field : fields) valid = valid && static_cast<bool>(row >> field);
    if (!valid) continue;
    vector.object_x = parse_hex(fields[0]);
    vector.object_y = parse_hex(fields[1]);
    vector.extent_x = parse_hex(fields[2]);
    vector.extent_y = parse_hex(fields[3]);
    vector.unit_index = parse_hex(fields[4]);
    vector.unit_x = parse_hex(fields[5]);
    vector.unit_y = parse_hex(fields[6]);
    vector.mode = parse_hex(fields[7]);
    vector.map_width = parse_hex(fields[8]);
    vector.map_height = parse_hex(fields[9]);
    vector.param1 = parse_hex(fields[10]);
    vector.param2 = parse_hex(fields[11]);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2)
         << (value & 0xFFU);
  return stream.str();
}

struct Context {
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void store_u32(void* object, std::size_t offset,
                      std::uint32_t value) {
  auto* bytes = static_cast<std::uint8_t*>(object) + offset;
  bytes[0] = static_cast<std::uint8_t>(value);
  bytes[1] = static_cast<std::uint8_t>(value >> 8U);
  bytes[2] = static_cast<std::uint8_t>(value >> 16U);
  bytes[3] = static_cast<std::uint8_t>(value >> 24U);
}

inline void __fastcall capture_origin(
    void*, void*, std::uint32_t x, std::uint32_t y) noexcept {
  context().trace += "origin:x=" + hex8(x) + ":y=" + hex8(y) + ";";
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.trace.clear();
  std::array<std::uint8_t, 0x40> object{};
  store_u32(object.data(), 0x04U, vector.object_x);
  store_u32(object.data(), 0x08U, vector.object_y);
  store_u32(object.data(), 0x14U, vector.extent_x);
  store_u32(object.data(), 0x18U, vector.extent_y);

  auto* const record = caocao::native::differential_unit_record_4b2c50(
      vector.unit_index);
  record[6] = static_cast<std::uint8_t>(vector.unit_x);
  record[7] = static_cast<std::uint8_t>(vector.unit_y);
  caocao::native::set_differential_global_value(
      0x004B422CU, vector.map_width | (vector.map_height << 8U));

  using namespace caocao::native;
  reset_map_camera_alignment_dependencies();
  map_camera_alignment_dependencies().set_origin_454cef =
      &capture_origin;
  if (vector.function == "align") {
    align_camera_to_unit_454f10(
        object.data(), nullptr, vector.unit_index, vector.mode);
  } else if (vector.function == "wrap") {
    set_map_origin_45503f(
        object.data(), nullptr,
        static_cast<std::uint8_t>(vector.unit_x),
        static_cast<std::uint8_t>(vector.unit_y));
  } else {
    follow_map_unit_455123(
        object.data(), nullptr,
        static_cast<std::uint8_t>(vector.param1),
        static_cast<std::uint8_t>(vector.param2), vector.unit_index);
  }
  reset_map_camera_alignment_dependencies();
  return "name=" + vector.name + " trace=" + current.trace;
}

}  // namespace map_camera_alignment_test_support
