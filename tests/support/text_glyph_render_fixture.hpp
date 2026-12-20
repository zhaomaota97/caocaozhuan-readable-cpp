#pragma once

#include <caocao/native/text_layout_cursor.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace text_glyph_render_test_support {

struct Vector {
  std::string name;
  std::uint32_t character;
  std::uint32_t x;
  std::uint32_t y;
  std::uint32_t render_mode;
  std::uint32_t surface_state;
  std::uint32_t color;
  std::uint32_t tail_color;
  std::uint32_t shadow_enabled;
  std::uint32_t shadow_index;
};

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string bitmap_hex(const std::uint8_t* bytes,
                              std::size_t count) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < count; ++index) {
    stream << std::setw(2) << static_cast<unsigned>(bytes[index]);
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
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
      const auto separator = line.find('\t', start);
      fields.push_back(line.substr(start, separator - start));
      if (separator == std::string::npos) break;
      start = separator + 1;
    }
    if (fields.size() != 10U) return {};
    const auto parse = [](const std::string& value) {
      return static_cast<std::uint32_t>(std::stoull(value, nullptr, 16));
    };
    vectors.push_back({fields[0], parse(fields[1]), parse(fields[2]),
                       parse(fields[3]), parse(fields[4]), parse(fields[5]),
                       parse(fields[6]), parse(fields[7]), parse(fields[8]),
                       parse(fields[9])});
  }
  return vectors;
}

struct Context {
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void append_event(const std::string& event) {
  auto& events = context().events;
  if (!events.empty()) events += '|';
  events += event;
}

inline void __cdecl build_single(std::uint32_t character,
                                 void* output) noexcept {
  auto* bytes = static_cast<std::uint8_t*>(output);
  append_event("B1:" + hex32(character));
  for (std::uint32_t index = 0; index < 0x10U; ++index) {
    bytes[index] = static_cast<std::uint8_t>(
        character + index * 0x11U + 0x5AU);
  }
}

inline void __cdecl build_double(std::uint32_t character,
                                 void* output) noexcept {
  auto* bytes = static_cast<std::uint8_t*>(output);
  append_event("B2:" + hex32(character));
  for (std::uint32_t index = 0; index < 0x20U; ++index) {
    bytes[index] = static_cast<std::uint8_t>(
        character + index * 0x13U + 0xA5U);
  }
}

inline void __cdecl configure(std::uint32_t state, std::uint32_t color,
                              std::uint32_t tail) noexcept {
  append_event("C:" + hex32(state) + ":" + hex32(color) + ":" +
               hex32(tail));
}

inline void __cdecl draw(std::int32_t x, std::int32_t y,
                         std::uint32_t width, std::int32_t height,
                         const std::uint8_t* bitmap) noexcept {
  const auto byte_count = static_cast<std::size_t>(width / 8U) *
                          static_cast<std::size_t>(height);
  append_event("D:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
               hex32(static_cast<std::uint32_t>(y)) + ":" +
               hex32(width) + ":" +
               hex32(static_cast<std::uint32_t>(height)) + ":" +
               bitmap_hex(bitmap, byte_count));
}

inline std::string run(const Vector& vector) {
  using caocao::native::TextLayoutCursor;
  using caocao::native::render_text_glyph_40f548;
  using caocao::native::reset_text_glyph_render_dependencies;
  using caocao::native::text_glyph_render_dependencies;

  context().events.clear();
  text_glyph_render_dependencies() = {
      &build_single, &build_double, &configure, &draw};

  TextLayoutCursor object{};
  object.surface.surface_state =
      static_cast<std::uint8_t>(vector.surface_state);
  object.surface.color = static_cast<std::uint8_t>(vector.color);
  object.surface.tail_color =
      static_cast<std::uint8_t>(vector.tail_color);
  object.shadow_enabled = vector.shadow_enabled;
  object.shadow_index = vector.shadow_index;

  const auto result = render_text_glyph_40f548(
      object, nullptr, vector.x, vector.y, vector.character,
      vector.render_mode);
  reset_text_glyph_render_dependencies();

  std::ostringstream output;
  output << "name=" << vector.name << " result=" << hex32(result)
         << " events=" << context().events;
  return output.str();
}

}  // namespace text_glyph_render_test_support
