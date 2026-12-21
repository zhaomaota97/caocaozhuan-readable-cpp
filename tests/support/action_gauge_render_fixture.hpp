#pragma once

#include <caocao/native/action_gauge.hpp>
#include <caocao/native/action_gauge_render.hpp>

#include <cstdarg>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_gauge_render_test_support {

struct Vector {
  std::string name;
  std::string operation;
  std::uint32_t mode = 0;
  std::uint32_t x = 0;
  std::int32_t y = 0;
  std::uint32_t first_value = 0;
  std::uint32_t second_value = 0;
  std::uint32_t label_mode = 0;
  std::uint32_t limit_500 = 0;
  std::uint32_t limit_250 = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::uint32_t last_offset = 0;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 10U) continue;
    vectors.push_back({fields[0], fields[1], number(fields[2]), number(fields[3]),
                       static_cast<std::int32_t>(number(fields[4])),
                       number(fields[5]), number(fields[6]), number(fields[7]),
                       number(fields[8]), number(fields[9])});
  }
  return vectors;
}

inline void __cdecl retain() noexcept { context().events += "retain/"; }
inline void __cdecl release() noexcept { context().events += "release/"; }

inline void __cdecl fill(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t mode,
    std::uint32_t color) noexcept {
  context().events += "fill=" + std::to_string(x) + ':' +
      std::to_string(y) + ':' + std::to_string(width) + ':' +
      std::to_string(height) + ':' + std::to_string(mode) + ':' +
      hex8(color) + '/';
}

inline std::uint32_t __cdecl lookup(
    void*, std::uint32_t offset, std::uint32_t,
    std::uint32_t) noexcept {
  context().last_offset = offset;
  context().events += "lookup=" + hex8(offset) + '/';
  return 0x21000000U + offset;
}

inline void __cdecl palette(
    std::uint32_t first, std::int32_t count,
    const std::uint8_t*) noexcept {
  context().events += "palette=" + hex8(first) + ':' +
      std::to_string(count) + ':' +
      hex8(context().last_offset) + '/';
}

inline void __cdecl rectangle(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t mode) noexcept {
  context().events += "rect=" + std::to_string(left) + ':' +
      std::to_string(top) + ':' + std::to_string(right) + ':' +
      std::to_string(bottom) + ':' + std::to_string(mode) + '/';
}

inline void __fastcall text_value(
    void*, void*, std::uint32_t value) noexcept {
  context().events += "set=" + hex8(value) + '/';
}

inline void __fastcall text_named(
    void*, void*, std::uint32_t value) noexcept {
  context().events += "set=" + hex8(value) + '/';
}

inline void __fastcall move_text(
    void*, void*, std::uint32_t x, std::uint32_t y) noexcept {
  context().events += "move=" + hex8(x) + ':' + hex8(y) + '/';
}

inline std::uint32_t __fastcall score_500(
    const void*, void*) noexcept {
  context().events += "score=500/";
  return context().vector->limit_500;
}

inline std::uint32_t __fastcall score_250(
    const void*, void*) noexcept {
  context().events += "score=250/";
  return context().vector->limit_250;
}

inline void __cdecl draw_formatted(
    const void*, const std::uint8_t* format, ...) noexcept {
  va_list arguments;
  va_start(arguments, format);
  const auto value = va_arg(arguments, std::uint32_t);
  std::uint32_t maximum = 0U;
  context().events += "draw=";
  for (const auto* cursor = format; *cursor != 0; ++cursor) {
    context().events += static_cast<char>(*cursor);
  }
  context().events += ':' + hex8(value);
  if (format[4] == 'M') {
    context().events += '/';
  } else {
    maximum = va_arg(arguments, std::uint32_t);
    context().events += ':' + hex8(maximum) + '/';
  }
  va_end(arguments);
}

inline void install_dependencies() {
  caocao::native::action_gauge_dependencies() = {
      &score_500,
      &score_250,
  };
  // The unnumbered setters below intentionally share one observable event;
  // native differential traces identify their call order, while the readable
  // unit test verifies the exact values at each named field.
  caocao::native::action_gauge_render_dependencies() = {
      &retain,
      &fill,
      &lookup,
      &palette,
      &rectangle,
      &release,
      &text_value,
      &text_value,
      &text_value,
      &text_value,
      &text_value,
      &move_text,
      &score_500,
      &score_250,
      &draw_formatted,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.last_offset = 0U;
  install_dependencies();
  const auto* const record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(0x00700000U));
  if (vector.operation == "dual") {
    caocao::native::render_dual_action_gauge_450ed5(
        vector.mode, vector.x, vector.y, record, vector.first_value,
        vector.second_value, vector.label_mode);
  } else {
    caocao::native::render_action_gauge_45119f(
        vector.mode, vector.x, vector.y, record, vector.first_value);
  }
  caocao::native::reset_action_gauge_dependencies();
  caocao::native::reset_action_gauge_render_dependencies();
  return "name=" + vector.name + " events=" + current.events;
}

}  // namespace action_gauge_render_test_support
