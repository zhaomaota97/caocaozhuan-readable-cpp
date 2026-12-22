#pragma once

#include <caocao/native/popup_text_body.hpp>
#include <caocao/native/text_layout_cursor.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace popup_text_body_test_support {

struct Vector {
  std::string name;
  std::array<std::uint8_t, 64> text{};
  std::size_t text_size{0};
  std::int32_t text_length{0};
  std::int32_t frame_x{0};
  std::int32_t frame_y{0};
  std::int32_t frame_height{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string output(8U, '0');
  for (auto index = output.size(); index != 0U; --index) {
    output[index - 1U] = digits[value & 0xFU];
    value >>= 4U;
  }
  return output;
}

inline void __cdecl select_surface(std::int32_t value) noexcept {
  context().trace += "select=" + hex32(static_cast<std::uint32_t>(value)) + ';';
}

inline void __cdecl set_surface_mode(std::uint32_t value) noexcept {
  context().trace += "mode=" + hex32(value) + ';';
}

inline void __cdecl retain_frame() noexcept {
  context().trace += "retain;";
}

inline void __cdecl release_frame() noexcept {
  context().trace += "release;";
}

inline void __cdecl move_text_cursor(
    caocao::native::TextLayoutCursor& cursor, std::uint32_t x,
    std::uint32_t y) noexcept {
  const bool fixed = &cursor ==
      &caocao::native::fixed_text_layout_cursor_492f38();
  context().trace += "move=" + std::string(fixed ? "fixed" : "other") +
      ':' + hex32(x) + ':' + hex32(y) + ';';
}

inline void __cdecl set_text_color(
    caocao::native::TextSurfaceColorState& state,
    std::uint8_t value) noexcept {
  const bool fixed = &state ==
      &caocao::native::fixed_text_layout_cursor_492f38().surface;
  context().trace += "color=" + std::string(fixed ? "fixed" : "other") +
      ':' + hex32(value) + ';';
}

inline void __cdecl set_text_tail_color(
    caocao::native::TextSurfaceColorState& state,
    std::uint8_t value) noexcept {
  const bool fixed = &state ==
      &caocao::native::fixed_text_layout_cursor_492f38().surface;
  context().trace += "tail=" + std::string(fixed ? "fixed" : "other") +
      ':' + hex32(value) + ';';
}

inline void __cdecl draw_formatted_text(
    void* cursor, const std::uint8_t* text) noexcept {
  const bool fixed = cursor ==
      &caocao::native::fixed_text_layout_cursor_492f38();
  context().trace += "text=" + std::string(fixed ? "fixed" : "other") + ':';
  for (std::size_t index = 0; index != context().vector->text_size; ++index) {
    context().trace += hex32(text[index]).substr(6);
  }
  context().trace += ';';
}

inline void __cdecl fill_rectangle(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t mode,
    std::uint32_t color) noexcept {
  context().trace += "fill=" +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(static_cast<std::uint32_t>(mode)) + ':' + hex32(color) + ';';
}

inline std::int32_t parse_i32(const std::string& value) {
  return static_cast<std::int32_t>(std::stoul(value, nullptr, 16));
}

inline std::array<std::uint8_t, 64> parse_text(
    const std::string& value, std::size_t& size) {
  std::array<std::uint8_t, 64> output{};
  if (value == "-") return output;
  if (value.size() % 2 != 0 || value.size() > output.size() * 2) {
    throw std::runtime_error("invalid popup text bytes: " + value);
  }
  size = value.size() / 2;
  for (std::size_t index = 0; index != size; ++index) {
    output[index] = static_cast<std::uint8_t>(
        std::stoul(value.substr(index * 2, 2), nullptr, 16));
  }
  return output;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open " + path);
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    row >> vector.name;
    std::string text;
    std::string text_length;
    std::string frame_x;
    std::string frame_y;
    std::string frame_height;
    row >> text >> text_length >> frame_x >> frame_y >> frame_height;
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vector.text = parse_text(text, vector.text_size);
    vector.text_length = parse_i32(text_length);
    vector.frame_x = parse_i32(frame_x);
    vector.frame_y = parse_i32(frame_y);
    vector.frame_height = parse_i32(frame_height);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  caocao::native::popup_text_body_dependencies() = {
      &select_surface,
      &set_surface_mode,
      &retain_frame,
      &move_text_cursor,
      &set_text_color,
      &set_text_tail_color,
      &draw_formatted_text,
      &fill_rectangle,
      &release_frame,
      vector.frame_x,
      vector.frame_y,
      vector.frame_height,
  };
  const auto result = caocao::native::draw_popup_text_body(
      vector.text.data(), vector.text_length);
  caocao::native::reset_popup_text_body_dependencies();
  return "name=" + vector.name + " ret=" +
      hex32(static_cast<std::uint32_t>(result)) + " trace=" +
      context().trace;
}

}  // namespace popup_text_body_test_support
