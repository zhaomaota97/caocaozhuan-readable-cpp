#pragma once

#include <caocao/native/character_glyph.hpp>
#include <caocao/native/game_globals.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace draw_character_glyph_test_support {

struct Vector {
  std::string name;
  std::uint32_t character;
  std::uint32_t x;
  std::uint32_t y;
  std::uint32_t surface_state;
  std::uint32_t color;
  std::uint32_t tail_color;
  std::uint32_t stretch;
};

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::string bitmap_hex(const std::uint8_t* bytes,
                              std::size_t count) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < count; ++index) {
    output << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return output.str();
}

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) throw std::runtime_error("cannot open vectors: " + path);
  std::vector<Vector> vectors;
  std::string line;
  std::getline(input, line);
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector{};
    row >> vector.name >> std::hex >> vector.character >> vector.x >>
        vector.y >> vector.surface_state >> vector.color >>
        vector.tail_color >> vector.stretch;
    if (!row) throw std::runtime_error("malformed vector: " + line);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("vector file is empty");
  return vectors;
}

namespace detail {

inline std::string events;

inline void append(const std::string& event) {
  if (!events.empty()) events += '|';
  events += event;
}

inline void __cdecl dispatch_double(std::uint32_t character,
                                    void* output) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(output);
  append("D2:" + hex32(character));
  for (std::uint32_t index = 0; index < 0x20U; ++index) {
    bytes[index] = static_cast<std::uint8_t>(
        (character & 0xffU) + index * 0x13U + 0xa5U);
  }
}

inline void __cdecl configure(std::uint32_t state, std::uint32_t color,
                              std::uint32_t tail_color) noexcept {
  append("C:" + hex32(state) + ':' + hex32(color) + ':' +
         hex32(tail_color));
}

inline void __stdcall draw(std::int32_t x, std::int32_t y,
                           std::uint32_t width, std::int32_t height,
                           const std::uint8_t* bitmap) noexcept {
  if (width > 0x10U) {
    append("U:" + hex32(static_cast<std::uint32_t>(x)) + ':' +
           hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(width) +
           ':' + hex32(static_cast<std::uint32_t>(height)));
    return;
  }
  const auto count = static_cast<std::size_t>(width / 8U) *
                     static_cast<std::size_t>(height);
  append("M:" + hex32(static_cast<std::uint32_t>(x)) + ':' +
         hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(width) +
         ':' + hex32(static_cast<std::uint32_t>(height)) + ':' +
         bitmap_hex(bitmap, count));
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  detail::events.clear();
  character_glyph_draw_dependencies() = {
      &detail::dispatch_double, &detail::configure, &detail::draw};
  set_character_glyph_surface_parameters(
      vector.surface_state, vector.color, vector.tail_color);
  set_differential_global_value(0x004bcc3cU, vector.stretch);

  draw_character_glyph(nullptr, nullptr, static_cast<std::int32_t>(vector.x),
                       static_cast<std::int32_t>(vector.y),
                       vector.character);

  reset_character_glyph_draw_dependencies();
  set_differential_global_value(0x004bcc3cU, 0U);
  set_character_glyph_surface_parameters(0U, 0U, 0U);
  return "name=" + vector.name + " events=" + detail::events;
}

}  // namespace draw_character_glyph_test_support
