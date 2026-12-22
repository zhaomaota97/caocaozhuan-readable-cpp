#pragma once

#include <caocao/native/turn_ratio_bar.hpp>
#include <caocao/native/window_module_state.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace turn_ratio_bar_test_support {

struct Vector {
  std::string name;
  std::uint32_t first = 0;
  std::uint32_t second = 0;
  std::uint32_t height = 0;
};

struct Context {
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

inline std::string hex_bytes(const std::uint8_t* bytes) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  while (*bytes != 0U) {
    stream << std::setw(2) << static_cast<std::uint32_t>(*bytes++);
  }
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
    if (fields.size() != 4U) continue;
    vectors.push_back({fields[0], number(fields[1]), number(fields[2]),
                       number(fields[3])});
  }
  return vectors;
}

inline void __cdecl select_surface(std::uint32_t surface) noexcept {
  context().events += "select=" + hex8(surface) + '/';
}

inline void __cdecl retain() noexcept {
  context().events += "retain/";
}

inline void __cdecl set_mode(std::uint32_t mode) noexcept {
  context().events += "mode=" + hex8(mode) + '/';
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
      std::to_string(count) + ':' + hex8(context().last_offset) + '/';
}

inline void __cdecl rectangle(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t mode) noexcept {
  context().events += "rect=" + std::to_string(left) + ':' +
      std::to_string(top) + ':' + std::to_string(right) + ':' +
      std::to_string(bottom) + ':' + std::to_string(mode) + '/';
}

inline void __cdecl configure(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  context().events += "configure=" + hex8(state) + ':' + hex8(color) +
      ':' + hex8(tail_color) + '/';
}

inline void __fastcall set_state(
    void*, void*, std::uint32_t value) noexcept {
  context().events += "state=" + hex8(value) + '/';
}

inline void __fastcall move_text(
    void*, void*, std::uint32_t x, std::uint32_t y) noexcept {
  context().events += "move=" + hex8(x) + ':' + hex8(y) + '/';
}

inline void __fastcall set_color(
    void*, void*, std::uint32_t value) noexcept {
  context().events += "color=" + hex8(value) + '/';
}

inline void __fastcall set_tail_color(
    void*, void*, std::uint32_t value) noexcept {
  context().events += "tail=" + hex8(value) + '/';
}

inline void __cdecl draw_formatted(
    const void*, const std::uint8_t* format, ...) noexcept {
  context().events += "draw=" + hex_bytes(format) + '/';
}

inline void __cdecl release() noexcept {
  context().events += "release/";
}

inline void install_dependencies() {
  caocao::native::turn_ratio_bar_dependencies() = {
      &select_surface,
      &retain,
      &set_mode,
      &lookup,
      &palette,
      &rectangle,
      &configure,
      &set_state,
      &move_text,
      &set_color,
      &set_tail_color,
      &draw_formatted,
      &release,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.events.clear();
  current.last_offset = 0U;
  auto metrics = caocao::native::window_module_metrics();
  metrics.value_window_module_metrics_slot_10 = vector.height;
  caocao::native::set_window_module_metrics(metrics);
  install_dependencies();
  caocao::native::render_turn_ratio_bar(vector.first, vector.second);
  caocao::native::reset_turn_ratio_bar_dependencies();
  return "name=" + vector.name + " events=" + current.events;
}

}  // namespace turn_ratio_bar_test_support
