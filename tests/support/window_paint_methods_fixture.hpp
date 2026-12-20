#pragma once

#include <caocao/native/window_paint_methods.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_paint_methods_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t dc = 0;
  std::uint32_t window = 0;
  std::uint32_t parent = 0;
  std::int32_t offset_x = 0;
  std::int32_t offset_y = 0;
  std::array<std::int32_t, 4> rectangle{};
  std::int32_t client_add[2]{};
  std::int32_t parent_add[2]{};
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t parse_hex(const std::string& value) {
  return value.empty()
             ? 0
             : static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::int32_t parse_i32(const std::string& value) {
  return static_cast<std::int32_t>(parse_hex(value));
}

inline std::string point_text(const std::int32_t* point) {
  return hex32(static_cast<std::uint32_t>(point[0])) + ':' +
         hex32(static_cast<std::uint32_t>(point[1]));
}

inline std::string rectangle_text(const std::int32_t* rectangle) {
  return hex32(static_cast<std::uint32_t>(rectangle[0])) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle[1])) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle[2])) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle[3]));
}

inline std::int32_t __stdcall client_to_screen(
    void* window, std::int32_t* point) noexcept {
  const auto before = point_text(point);
  point[0] = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(point[0]) +
      static_cast<std::uint32_t>(context().vector->client_add[0]));
  point[1] = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(point[1]) +
      static_cast<std::uint32_t>(context().vector->client_add[1]));
  context().trace += "client_to_screen=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' + before + ':' +
      point_text(point) + ';';
  return 1;
}

inline std::int32_t __stdcall screen_to_client(
    void* window, std::int32_t* point) noexcept {
  const auto before = point_text(point);
  point[0] = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(point[0]) +
      static_cast<std::uint32_t>(context().vector->parent_add[0]));
  point[1] = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(point[1]) +
      static_cast<std::uint32_t>(context().vector->parent_add[1]));
  context().trace += "screen_to_client=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' + before + ':' +
      point_text(point) + ';';
  return 1;
}

inline void __cdecl draw_border(
    void* dc, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  context().trace += "border:" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(dc))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(mode)) + ':' +
      rectangle_text(rectangle) + ';';
}

inline void __cdecl draw_styled_border(
    void* dc, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  context().trace += "styled:" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(dc))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(mode)) + ':' +
      point_text(rectangle) + ';';
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open paint-method vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("paint-method vector file is empty");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> columns;
    std::size_t start = 0;
    while (true) {
      const auto tab = line.find('\t', start);
      columns.push_back(line.substr(start, tab == std::string::npos
                                              ? std::string::npos
                                              : tab - start));
      if (tab == std::string::npos) break;
      start = tab + 1;
    }
    if (columns.size() != 15U) {
      throw std::runtime_error("paint-method vector has " +
                               std::to_string(columns.size()) +
                               " columns, expected 15");
    }
    Vector vector;
    vector.name = columns[0];
    vector.operation = parse_hex(columns[1]);
    vector.dc = parse_hex(columns[2]);
    vector.window = parse_hex(columns[3]);
    vector.parent = parse_hex(columns[4]);
    vector.offset_x = parse_i32(columns[5]);
    vector.offset_y = parse_i32(columns[6]);
    vector.rectangle[0] = parse_i32(columns[7]);
    vector.rectangle[1] = parse_i32(columns[8]);
    vector.rectangle[2] = parse_i32(columns[9]);
    vector.rectangle[3] = parse_i32(columns[10]);
    vector.client_add[0] = parse_i32(columns[11]);
    vector.client_add[1] = parse_i32(columns[12]);
    vector.parent_add[0] = parse_i32(columns[13]);
    vector.parent_add[1] = parse_i32(columns[14]);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("paint-method vectors empty");
  return vectors;
}

inline std::string run(Vector vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  auto& hooks = caocao::native::window_paint_method_dependencies();
  hooks.client_to_screen = &client_to_screen;
  hooks.screen_to_client = &screen_to_client;
  hooks.draw_border = &draw_border;
  hooks.draw_styled_border = &draw_styled_border;

  std::array<std::uint8_t, 0x80> receiver{};
  const auto parent = vector.parent;
  const auto offset_x = vector.offset_x;
  const auto offset_y = vector.offset_y;
  std::memcpy(receiver.data() + 4, &parent, sizeof(parent));
  if (vector.operation == 0x4705d4U) {
    std::memcpy(receiver.data() + 0x18, vector.rectangle.data(),
                sizeof(vector.rectangle));
  } else {
    std::memcpy(receiver.data() + 0x18, &offset_x, sizeof(offset_x));
    std::memcpy(receiver.data() + 0x1c, &offset_y, sizeof(offset_y));
  }

  auto* const dc = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.dc));
  auto* const window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.window));
  if (vector.operation == 0x4705d4U) {
    caocao::native::draw_receiver_border_4705d4(
        receiver.data(), nullptr, dc, window);
  } else if (vector.operation == 0x4705faU) {
    caocao::native::draw_parent_relative_border_4705fa(
        receiver.data(), nullptr, dc, window);
  } else {
    throw std::runtime_error("unknown paint-method operation");
  }
  return "name=" + vector.name + " trace=" + current.trace;
}

}  // namespace window_paint_methods_test_support
