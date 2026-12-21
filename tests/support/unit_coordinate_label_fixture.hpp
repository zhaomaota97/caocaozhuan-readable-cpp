#pragma once

#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/unit_coordinate_label.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace unit_coordinate_label_test_support {

struct Vector {
  std::string name;
  std::uint32_t unit_index;
  std::uint32_t value;
  std::uint32_t color;
  std::uint32_t shadow_index;
  std::uint32_t record_x;
  std::uint32_t record_y;
  std::uint32_t camera_x;
  std::uint32_t camera_y;
  std::uint32_t extent_x;
  std::uint32_t extent_y;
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
    std::array<std::string, 10> values;
    if (!(row >> vector.name >> values[0] >> values[1] >> values[2] >>
          values[3] >> values[4] >> values[5] >> values[6] >> values[7] >>
          values[8] >> values[9])) continue;
    vector.unit_index = parse_hex(values[0]);
    vector.value = parse_hex(values[1]);
    vector.color = parse_hex(values[2]);
    vector.shadow_index = parse_hex(values[3]);
    vector.record_x = parse_hex(values[4]);
    vector.record_y = parse_hex(values[5]);
    vector.camera_x = parse_hex(values[6]);
    vector.camera_y = parse_hex(values[7]);
    vector.extent_x = parse_hex(values[8]);
    vector.extent_y = parse_hex(values[9]);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 2> record{};
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void append(const char* event) {
  context().events += event;
  context().events += ';';
}

inline void append_value(const char* event, std::uint32_t value) {
  context().events += event;
  context().events += ':' + hex32(value) + ';';
}

inline std::uint8_t* __fastcall capture_record(void*, void*) noexcept {
  append_value("record", context().record[0] * 0x100U + context().record[1]);
  return context().record.data();
}

inline std::uint32_t __cdecl capture_length(const char*) noexcept {
  append("length");
  return 0;
}

inline std::uint32_t __fastcall capture_camera_x(
    const void*, void*) noexcept {
  append("camera-x");
  return context().vector->camera_x;
}

inline std::uint32_t __fastcall capture_camera_y(
    const void*, void*) noexcept {
  append("camera-y");
  return context().vector->camera_y;
}

inline std::uint32_t __fastcall capture_extent_x(
    const void*, void*) noexcept {
  append("extent-x");
  return context().vector->extent_x;
}

inline std::uint32_t __fastcall capture_extent_y(
    const void*, void*) noexcept {
  append("extent-y");
  return context().vector->extent_y;
}

inline void __cdecl capture_fullwidth(
    char*, std::uint32_t value) noexcept {
  append_value("format", value);
}

inline void __cdecl capture_surface_state(
    caocao::native::TextLayoutCursor*, std::uint32_t value) noexcept {
  append_value("state", value);
}

inline void __cdecl capture_color(
    caocao::native::TextLayoutCursor*, std::uint32_t value) noexcept {
  append_value("color", value);
}

inline void __cdecl capture_tail_color(
    caocao::native::TextLayoutCursor*, std::uint32_t value) noexcept {
  append_value("tail", value);
}

inline void __cdecl capture_shadow_enabled(
    caocao::native::TextLayoutCursor*, std::uint32_t value) noexcept {
  append_value("shadow", value);
}

inline void __cdecl capture_shadow_index(
    caocao::native::TextLayoutCursor*, std::uint32_t value) noexcept {
  append_value("shadow-index", value);
}

inline void __cdecl capture_move(
    caocao::native::TextLayoutCursor*, std::uint32_t x,
    std::uint32_t y) noexcept {
  append_value("move-x", x);
  append_value("move-y", y);
}

inline void __cdecl capture_retain() noexcept {
  append("retain");
}

inline void __cdecl capture_release() noexcept {
  append("release");
}

inline void __cdecl capture_draw(
    const void*, const char* format, std::uint32_t value) noexcept {
  append_value("draw-format", static_cast<std::uint8_t>(format[0]));
  append_value("draw-format-tail", static_cast<std::uint8_t>(format[1]));
  append_value("draw-value", value);
}

inline caocao::native::UnitCoordinateLabelDependencies dependencies() {
  return {
      &capture_record,
      &capture_length,
      &capture_camera_x,
      &capture_camera_y,
      &capture_extent_x,
      &capture_extent_y,
      &capture_fullwidth,
      &capture_surface_state,
      &capture_color,
      &capture_tail_color,
      &capture_shadow_enabled,
      &capture_shadow_index,
      &capture_move,
      &capture_retain,
      &capture_draw,
      &capture_release,
  };
}

inline std::string run(const Vector& input) {
  auto& current = context();
  current.vector = &input;
  current.record[0] = static_cast<std::uint8_t>(input.record_x);
  current.record[1] = static_cast<std::uint8_t>(input.record_y);
  current.events.clear();

  using namespace caocao::native;
  reset_unit_coordinate_label_dependencies();
  unit_coordinate_label_dependencies() = dependencies();
  draw_unit_coordinate_label_44faf1(
      input.unit_index, input.value, static_cast<std::uint8_t>(input.color),
      static_cast<std::uint8_t>(input.shadow_index));
  reset_unit_coordinate_label_dependencies();
  return "name=" + input.name + " events=" + current.events;
}

}  // namespace unit_coordinate_label_test_support
