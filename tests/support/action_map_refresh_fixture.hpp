#pragma once

#include <caocao/native/action_map_refresh.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_map_refresh_test_support {

struct Vector {
  std::string name;
  std::uint8_t state{};
  std::uint8_t record_x{};
  std::uint8_t record_y{};
  std::uint32_t camera_x{};
  std::uint32_t camera_y{};
};

struct Context {
  const Vector* vector{};
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_u32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::string hex(std::uint32_t value, int width) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(width) << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open action map vectors");
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string line;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::istringstream row(line);
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 6U) {
      throw std::runtime_error("bad action map vector");
    }
    vectors.push_back(Vector{
        fields[0],
        static_cast<std::uint8_t>(parse_u32(fields[1])),
        static_cast<std::uint8_t>(parse_u32(fields[2])),
        static_cast<std::uint8_t>(parse_u32(fields[3])),
        parse_u32(fields[4]),
        parse_u32(fields[5]),
    });
  }
  return vectors;
}

inline std::uint8_t __fastcall state(const void*, void*) noexcept {
  const auto value = context().vector->state;
  context().trace += "state=" + hex(value, 2) + ';';
  return value;
}

inline std::uint32_t __fastcall camera_x(const void*, void*) noexcept {
  const auto value = context().vector->camera_x;
  context().trace += "camera-x=" + hex(value, 8) + ';';
  return value;
}

inline std::uint32_t __fastcall camera_y(const void*, void*) noexcept {
  const auto value = context().vector->camera_y;
  context().trace += "camera-y=" + hex(value, 8) + ';';
  return value;
}

inline void __fastcall render(void*, void*, std::uint32_t x,
                              std::uint32_t y, std::uint32_t width,
                              std::uint32_t height) noexcept {
  context().trace += "render=004b4250:" + hex(x, 8) + ':' +
      hex(y, 8) + ':' + hex(width, 8) + ':' + hex(height, 8) + ';';
}

inline std::string run(const Vector& vector) {
  context() = Context{&vector, {}};
  std::array<std::uint8_t, 8> record{};
  record[6] = vector.record_x;
  record[7] = vector.record_y;
  auto& deps = caocao::native::action_map_refresh_dependencies();
  deps.record_state = &state;
  deps.camera_x = &camera_x;
  deps.camera_y = &camera_y;
  deps.render_region = &render;
  caocao::native::refresh_action_map_43fcc9(record.data(), nullptr);
  return "name=" + vector.name + " trace=" + context().trace;
}

}  // namespace action_map_refresh_test_support
