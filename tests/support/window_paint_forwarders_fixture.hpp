#pragma once

#include <caocao/native/window_paint_forwarders.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_paint_forwarders_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t dc = 0;
  std::uint32_t window = 0;
  std::array<std::int32_t, 4> rectangle{};
  std::uint32_t rectangle_valid = 0;
  std::array<std::int32_t, 2> point{};
  std::uint32_t point_valid = 0;
  std::int32_t mode = 0;
  std::uint32_t color = 0;
  std::uint32_t system_color = 0;
  std::uint32_t secondary_system_color = 0;
  std::uint32_t background_result = 0;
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

inline std::string rectangle_text(const std::int32_t* rectangle) {
  if (rectangle == nullptr) return "<null>";
  return hex32(static_cast<std::uint32_t>(rectangle[0])) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle[1])) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle[2])) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle[3]));
}

inline std::string point_text(const std::int32_t* point) {
  if (point == nullptr) return "<null>";
  return hex32(static_cast<std::uint32_t>(point[0])) + ':' +
         hex32(static_cast<std::uint32_t>(point[1]));
}

inline std::uint32_t __stdcall record_system_color(
    std::int32_t index) noexcept {
  const auto value = index == 8 ? context().vector->secondary_system_color
                                : context().vector->system_color;
  context().trace += "sys=" + hex32(static_cast<std::uint32_t>(index)) + ':' +
                     hex32(value) + ';';
  return value;
}

inline std::uint32_t __cdecl record_background(
    void* device_context, void* window, std::uint32_t color,
    const std::int32_t* rectangle, std::int32_t mode,
    std::int32_t* point) noexcept {
  context().trace += "background=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' + hex32(color) +
      ':' + rectangle_text(rectangle) + ':' +
      hex32(static_cast<std::uint32_t>(mode)) + ':' +
      (point == nullptr ? std::string("<null>")
                        : hex32(static_cast<std::uint32_t>(point[0])) + ':' +
                              hex32(static_cast<std::uint32_t>(point[1]))) +
      ';';
  return context().vector->background_result;
}

inline void __cdecl record_border(
    void* device_context, void* window, std::uint32_t color,
    std::int32_t mode, std::int32_t* rectangle) noexcept {
  context().trace += "border=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' + hex32(color) +
      ':' + hex32(static_cast<std::uint32_t>(mode)) + ':' +
      rectangle_text(rectangle) + ';';
}

inline void __cdecl record_styled_border(
    void* device_context, void* window, std::uint32_t primary_color,
    std::uint32_t secondary_color, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  context().trace += "styled=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(primary_color) + ':' + hex32(secondary_color) + ':' +
      hex32(static_cast<std::uint32_t>(mode)) + ':' +
      rectangle_text(rectangle) + ';';
}

inline void __cdecl record_owner_draw_border(
    void* device_context, void* window, std::uint32_t primary_color,
    std::uint32_t secondary_color, std::int32_t mode, void* parameters,
    std::int32_t* rectangle) noexcept {
  context().trace += "owner=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(primary_color) + ':' + hex32(secondary_color) + ':' +
      hex32(static_cast<std::uint32_t>(mode)) + ':' +
      point_text(static_cast<std::int32_t*>(parameters)) + ':' +
      rectangle_text(rectangle) + ';';
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open window-paint vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("window-paint vector file is empty");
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
    if (columns.size() != 16U) {
      throw std::runtime_error("window-paint vector has " +
                               std::to_string(columns.size()) +
                               " columns, expected 16");
    }
    Vector vector;
    vector.name = columns[0];
    vector.operation = parse_hex(columns[1]);
    vector.dc = parse_hex(columns[2]);
    vector.window = parse_hex(columns[3]);
    vector.rectangle = {parse_i32(columns[4]), parse_i32(columns[5]),
                        parse_i32(columns[6]), parse_i32(columns[7])};
    vector.rectangle_valid = parse_hex(columns[8]);
    vector.point = {parse_i32(columns[9]), parse_i32(columns[10])};
    vector.point_valid = parse_hex(columns[11]);
    vector.mode = parse_i32(columns[12]);
    vector.color = parse_hex(columns[13]);
    vector.system_color = parse_hex(columns[14]);
    vector.secondary_system_color = parse_hex(columns[15]);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("window-paint vectors are empty");
  return vectors;
}

inline std::string run(Vector vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  auto& dependencies =
      caocao::native::window_paint_forwarder_dependencies();
  dependencies.get_system_color = &record_system_color;
  dependencies.draw_background = &record_background;
  dependencies.draw_border = &record_border;
  dependencies.draw_styled_border = &record_styled_border;
  dependencies.draw_owner_draw_border = &record_owner_draw_border;

  auto* rectangle = vector.rectangle_valid
                        ? vector.rectangle.data()
                        : nullptr;
  auto* point = vector.point_valid ? vector.point.data() : nullptr;
  auto* device_context = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.dc));
  auto* window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.window));
  if (vector.operation == 0x47109eU) {
    caocao::native::draw_window_background_default_47109e(
        device_context, window, rectangle, vector.mode, point);
  } else if (vector.operation == 0x47128bU) {
    caocao::native::draw_window_border_default_47128b(
        device_context, window, vector.mode, rectangle);
  } else if (vector.operation == 0x47158bU) {
    caocao::native::draw_window_styled_border_default_47158b(
        device_context, window, vector.mode, rectangle);
  } else if (vector.operation == 0x471981U) {
    caocao::native::draw_window_owner_draw_default_471981(
        device_context, window, vector.mode, point, rectangle);
  } else {
    throw std::runtime_error("unknown window-paint operation");
  }
  return "name=" + vector.name + " result=00000000 trace=" + current.trace;
}

}  // namespace window_paint_forwarders_test_support
