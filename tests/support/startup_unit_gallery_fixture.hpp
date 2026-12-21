#pragma once

#include <caocao/native/startup_unit_gallery.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace startup_unit_gallery_test_support {

struct Vector {
  std::string name;
  std::int32_t wait_result = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
  std::uint32_t frames = 0;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline void retain() noexcept { context().trace += "retain;"; }
inline void release() noexcept { context().trace += "release;"; }
inline void __cdecl fill(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t mode,
    std::uint32_t color) noexcept {
  context().trace += "fill:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
                     hex32(static_cast<std::uint32_t>(y)) + ":" +
                     hex32(static_cast<std::uint32_t>(width)) + ":" +
                     hex32(static_cast<std::uint32_t>(height)) + ":" +
                     hex32(static_cast<std::uint32_t>(mode)) + ":" +
                     hex32(color) + ";";
}
inline void __cdecl configure(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail) noexcept {
  context().trace += "configure:" + hex32(state) + ":" + hex32(color) + ":" +
                     hex32(tail) + ";";
}
inline void __cdecl decode(std::uint32_t index,
                           std::uint8_t* output) noexcept {
  context().trace += "decode:" + hex32(index) + ":" +
                     hex32(static_cast<std::uint32_t>(
                         reinterpret_cast<std::uintptr_t>(output))) + ";";
  ++context().frames;
}
inline void __cdecl draw(std::int32_t x, std::int32_t y,
                         const std::uint8_t* bitmap) noexcept {
  context().trace += "draw:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
                     hex32(static_cast<std::uint32_t>(y)) + ":" +
                     hex32(static_cast<std::uint32_t>(
                         reinterpret_cast<std::uintptr_t>(bitmap))) + ";";
}
inline void move(std::int32_t x, std::int32_t y) noexcept {
  context().trace += "move:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
                     hex32(static_cast<std::uint32_t>(y)) + ";";
}
inline void value(const char* name, std::uint32_t data) noexcept {
  context().trace += std::string(name) + ":" + hex32(data) + ";";
}
inline void set_shadow(std::uint32_t data) noexcept { value("shadow", data); }
inline void set_color(std::uint32_t data) noexcept { value("color", data); }
inline void set_tail(std::uint32_t data) noexcept { value("tail", data); }
inline void draw_early(std::uint32_t index) noexcept {
  value("early", index);
}
inline void draw_late(std::uint32_t index) noexcept { value("late", index); }
inline std::int32_t __cdecl wait() noexcept {
  context().trace += "wait:" + hex32(static_cast<std::uint32_t>(
                                      context().vector->wait_result)) + ";";
  return context().vector->wait_result;
}
inline void* __stdcall set_cursor(void*) noexcept {
  context().trace += "cursor;";
  return nullptr;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open gallery vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("gallery vector file has no header");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto separator = line.find('\t');
    if (separator == std::string::npos) {
      throw std::runtime_error("malformed gallery vector row");
    }
    vectors.push_back({line.substr(0, separator),
                       static_cast<std::int32_t>(
                           parse_hex(line.substr(separator + 1))) });
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.frames = 0;
  reset_startup_unit_gallery_dependencies();
  auto& dependencies = startup_unit_gallery_dependencies();
  dependencies.retain_frame_41e5db = &retain;
  dependencies.release_frame_41e5f6 = &release;
  dependencies.fill_rectangle_41e6a3 = &fill;
  dependencies.configure_primary_47d1f1 = &configure;
  dependencies.decode_resource_41e6e2 = &decode;
  dependencies.draw_fixed_image_41e8ba = &draw;
  dependencies.move_text_40ebd7 = &move;
  dependencies.set_shadow_40ed0a = &set_shadow;
  dependencies.set_color_40ec84 = &set_color;
  dependencies.set_tail_index_40ecf4 = &set_tail;
  dependencies.draw_early_index_40faa0 = &draw_early;
  dependencies.draw_late_index_40faa0 = &draw_late;
  dependencies.wait_for_cursor_press_42c615 = &wait;
  dependencies.set_cursor = &set_cursor;
  draw_startup_unit_gallery_41e6f9();
  return "name=" + vector.name + " frames=" + std::to_string(current.frames) +
         " trace=" + current.trace;
}

}  // namespace startup_unit_gallery_test_support
