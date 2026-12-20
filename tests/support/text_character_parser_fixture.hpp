#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/text_layout_cursor.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace text_character_parser_test_support {

struct Vector {
  std::string name;
  std::uint32_t state;
  std::uint8_t flags;
  std::uint8_t color;
  std::uint8_t tail_color;
  std::uint32_t render_mode;
  std::uint8_t character;
  std::uint32_t cursor_x;
  std::uint32_t cursor_y;
  std::uint32_t left;
  std::uint32_t right;
  std::uint32_t top;
  std::uint32_t bottom;
  std::uint32_t line_start_x;
  std::uint32_t shadow_index;
  std::uint8_t line_height;
  std::uint8_t pending_character;
  std::uint32_t shadow_enabled;
  std::uint32_t surface_mode;
  std::uint32_t render_result;
};

struct Context {
  const Vector* vector = nullptr;
  std::string glyph_event;
  std::string notice_event;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string hex8(std::uint8_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(2) << static_cast<unsigned>(value);
  return stream.str();
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 20> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos
                              : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({
        fields[0], parse_hex(fields[1]),
        static_cast<std::uint8_t>(parse_hex(fields[2])),
        static_cast<std::uint8_t>(parse_hex(fields[3])),
        static_cast<std::uint8_t>(parse_hex(fields[4])),
        parse_hex(fields[5]),
        static_cast<std::uint8_t>(parse_hex(fields[6])),
        parse_hex(fields[7]), parse_hex(fields[8]), parse_hex(fields[9]),
        parse_hex(fields[10]), parse_hex(fields[11]), parse_hex(fields[12]),
        parse_hex(fields[13]), parse_hex(fields[14]),
        static_cast<std::uint8_t>(parse_hex(fields[15])),
        static_cast<std::uint8_t>(parse_hex(fields[16])),
        parse_hex(fields[17]), parse_hex(fields[18]), parse_hex(fields[19])});
  }
  return vectors;
}

inline std::uint32_t __fastcall render(
    void* receiver, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t character, std::uint32_t render_mode) noexcept {
  auto* object = static_cast<caocao::native::TextLayoutCursor*>(receiver);
  auto& current = context();
  current.glyph_event = "x=" + hex32(x) + ":y=" + hex32(y) +
      ":char=" + hex32(character) + ":mode=" + hex32(render_mode) +
      ":object=" + (object == nullptr ? std::string("null")
                                      : std::string("match"));
  return current.vector->render_result;
}

inline void __cdecl notice(std::uint32_t value) noexcept {
  context().notice_event = hex32(value);
}

inline void reset_globals(std::uint32_t surface_mode) {
  using caocao::native::set_differential_global_value;
  set_differential_global_value(0x004BD044U, 0U);
  set_differential_global_value(0x004B88B8U, surface_mode);
  set_differential_global_value(0x004B75C0U, 0U);
  set_differential_global_value(0x004B80E8U, 0U);
  set_differential_global_value(0x004B8408U, 0U);
}

inline std::string object_bytes(const caocao::native::TextLayoutCursor& object) {
  const auto* bytes = reinterpret_cast<const std::uint8_t*>(&object);
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < sizeof(object); ++index) {
    stream << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return stream.str();
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.glyph_event.clear();
  current.notice_event.clear();
  reset_globals(vector.surface_mode);

  TextLayoutCursor object{};
  object.surface = {vector.flags, vector.color, vector.tail_color};
  object.reserved_03 = 0xA5;
  object.cursor_x = vector.cursor_x;
  object.cursor_y = vector.cursor_y;
  object.left = vector.left;
  object.right = vector.right;
  object.top = vector.top;
  object.bottom = vector.bottom;
  object.line_start_x = vector.line_start_x;
  object.shadow_index = vector.shadow_index;
  object.line_height = vector.line_height;
  object.pending_character = vector.pending_character;
  object.reserved_26_33.fill(0xA5);
  object.shadow_enabled = vector.shadow_enabled;
  object.render_mode = vector.render_mode;
  object.parser_state = vector.state;
  object.tail.fill(0xA5);

  text_character_parser_dependencies() = {&render, &notice};
  const auto result = process_text_character_40edc0(
      object, vector.character, vector.render_mode);
  reset_text_character_parser_dependencies();
  const auto renderer = renderer_global_state_snapshot();

  std::ostringstream output;
  output << "name=" << vector.name << " result=" << hex32(result)
         << " state=" << hex32(object.parser_state)
         << " x=" << hex32(object.cursor_x)
         << " y=" << hex32(object.cursor_y)
         << " line=" << hex32(object.line_start_x)
         << " pending=" << hex8(object.pending_character)
         << " surface=" << hex8(object.surface.surface_state) << ':'
         << hex8(object.surface.color) << ':' << hex8(object.surface.tail_color)
         << " shadow=" << hex32(object.shadow_index) << ':'
         << hex32(object.shadow_enabled)
         << " glyph=" << (current.glyph_event.empty() ? "none"
                                                      : current.glyph_event)
         << " notice=" << (current.notice_event.empty() ? "none"
                                                         : current.notice_event)
         << " renderer=" << hex32(renderer.secondary_surface_state_4b75c0)
         << ':' << hex32(renderer.secondary_color_4b80e8)
         << ':' << hex32(renderer.secondary_tail_color_4b8408)
         << " object=" << object_bytes(object);
  return output.str();
}

}  // namespace text_character_parser_test_support
