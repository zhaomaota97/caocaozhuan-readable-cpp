#pragma once

#include <caocao/native/dialog_fragment_render.hpp>

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace dialog_fragment_render_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::int32_t width;
  std::vector<std::uint8_t> text;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& value) {
  std::vector<std::uint8_t> result;
  for (std::size_t index = 0; index + 1 < value.size(); index += 2) {
    result.push_back(static_cast<std::uint8_t>(
        std::stoul(value.substr(index, 2), nullptr, 16)));
  }
  return result;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> result;
  std::string line;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::string name, operation, width, text;
    if (!(row >> name >> operation >> width >> text)) continue;
    result.push_back({
        name, parse_hex(operation), static_cast<std::int32_t>(parse_hex(width)),
        parse_bytes(text)});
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
  const std::uint8_t* text_begin = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void __cdecl select_surface(std::int32_t surface) noexcept {
  context().events += "surface=" +
      hex32(static_cast<std::uint32_t>(surface)) + ";";
}

inline void __cdecl retain_frame() noexcept {
  context().events += "retain;";
}

inline std::int32_t __cdecl window_width() noexcept {
  return context().vector->width;
}

inline void __cdecl fill_rectangle(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t mode, std::uint32_t color) noexcept {
  context().events += "fill:x=" + hex32(static_cast<std::uint32_t>(x)) +
      ":y=" + hex32(static_cast<std::uint32_t>(y)) + ":width=" +
      hex32(static_cast<std::uint32_t>(width)) + ":height=" +
      hex32(static_cast<std::uint32_t>(height)) + ":mode=" +
      hex32(static_cast<std::uint32_t>(mode)) + ":color=" + hex32(color) +
      ";";
}

inline void __cdecl set_text_color(std::uint32_t color) noexcept {
  context().events += "color=" + hex32(color) + ";";
}

inline std::int32_t fragment_length(const std::uint8_t* text) noexcept {
  std::int32_t count = 0;
  for (;;) {
    const auto byte = text[count];
    if (byte == 0U) break;
    ++count;
    if (byte == 0x0aU) break;
  }
  return count;
}

inline std::int32_t __cdecl render_text(
    std::uint32_t x, std::int32_t y, const std::uint8_t* text,
    std::int32_t interactive) noexcept {
  const auto offset = static_cast<std::uint32_t>(text - context().text_begin);
  context().events += "render:x=" + hex32(x) + ":y=" +
      hex32(static_cast<std::uint32_t>(y)) + ":offset=" + hex32(offset) +
      ":interactive=" + hex32(static_cast<std::uint32_t>(interactive)) + ";";
  return fragment_length(text);
}

inline void __cdecl release_frame() noexcept {
  context().events += "release;";
}

inline caocao::native::DialogFragmentRenderDependencies test_dependencies() {
  return {&select_surface, &retain_frame, &window_width, &fill_rectangle,
          &set_text_color, &render_text, &release_frame};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.text_begin = vector.text.data();
  current.events.clear();

  using namespace caocao::native;
  reset_dialog_fragment_render_dependencies();
  dialog_fragment_render_dependencies() = test_dependencies();
  render_dialog_fragment_46d43a(nullptr, nullptr, vector.text.data());
  reset_dialog_fragment_render_dependencies();
  current.vector = nullptr;
  current.text_begin = nullptr;
  return "name=" + vector.name + " events=" + current.events;
}

}  // namespace dialog_fragment_render_test_support
