#pragma once

#include <caocao/native/startup_window_text.hpp>
#include <caocao/native/window_transition.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_window_text_test_support {

struct Vector {
  std::string name;
  std::uint32_t function{0};
  std::uint32_t editor_mode{0};
  std::uint32_t width{0};
  std::uint32_t height{0};
  std::uint32_t text_length{0};
  std::uint32_t palette_address{0};
  std::string text;
};

inline std::string field(const std::string& line, std::size_t index) {
  std::size_t start = 0;
  for (std::size_t current = 0; current < index; ++current) {
    start = line.find('\t', start);
    if (start == std::string::npos) return {};
    ++start;
  }
  const auto end = line.find('\t', start);
  return line.substr(start, end == std::string::npos ? std::string::npos
                                                     : end - start);
}

inline std::uint32_t parse_hex(const std::string& value) {
  return value.empty()
             ? 0U
             : static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    result.push_back({
        field(line, 0), parse_hex(field(line, 1)), parse_hex(field(line, 2)),
        parse_hex(field(line, 3)), parse_hex(field(line, 4)),
        parse_hex(field(line, 5)), parse_hex(field(line, 6)), field(line, 7)});
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string text_hex(const char* text) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  if (text != nullptr) {
    while (*text != '\0') {
      stream << std::setw(2)
             << static_cast<unsigned>(static_cast<unsigned char>(*text));
      ++text;
    }
  }
  return stream.str();
}

inline const Vector* current = nullptr;
inline std::string trace;

inline void append(const char* name, std::uint32_t first) {
  trace += name;
  trace += ':' + hex32(first) + ';';
}

inline void append(const char* name, std::uint32_t first,
                   std::uint32_t second) {
  trace += name;
  trace += ':' + hex32(first) + ':' + hex32(second) + ';';
}

inline bool __cdecl editor_mode() noexcept {
  const auto result = current->editor_mode != 0U;
  append("mode", result ? 1U : 0U);
  return result;
}

inline std::uint32_t __cdecl read_metric(
    const std::uint32_t* metric) noexcept {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(metric));
  std::uint32_t value = 0;
  if (address == 0x00486908U || address == 0x00486918U) {
    value = current->width;
  } else if (address == 0x0048690cU) {
    value = current->height;
  }
  return value;
}

inline std::uint32_t __cdecl string_length(const char* text) noexcept {
  trace += "length:" + hex32(current->text_length) + ':' +
           text_hex(text) + ';';
  return current->text_length;
}

inline void __cdecl select_surface(std::int32_t surface) noexcept {
  append("surface", static_cast<std::uint32_t>(surface));
}

inline void __cdecl retain_frame() noexcept { trace += "frame+;"; }
inline void __cdecl release_frame() noexcept { trace += "frame-;"; }

inline void __cdecl set_surface_mode(std::uint32_t mode) noexcept {
  append("surface-mode", mode);
}

inline std::uint32_t __cdecl lookup_palette(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  trace += "lookup:";
  trace += hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object)));
  trace += ':' + hex32(offset) + ':' + hex32(first_index) + ':' +
           hex32(count) + ';';
  return current->palette_address;
}

inline void __cdecl expand_palette(
    std::uint32_t first, std::int32_t count,
    const std::uint8_t* source) noexcept {
  trace += "palette:" + hex32(first) + ':' +
           hex32(static_cast<std::uint32_t>(count)) + ':' +
           hex32(static_cast<std::uint32_t>(
               reinterpret_cast<std::uintptr_t>(source))) + ';';
}

inline void __cdecl rectangle(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t mode) noexcept {
  trace += "rect:" +
           hex32(static_cast<std::uint32_t>(left)) + ':' +
           hex32(static_cast<std::uint32_t>(top)) + ':' +
           hex32(static_cast<std::uint32_t>(right)) + ':' +
           hex32(static_cast<std::uint32_t>(bottom)) + ':' +
           hex32(static_cast<std::uint32_t>(mode)) + ';';
}

inline void __cdecl configure(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  trace += "configure:" + hex32(state) + ':' + hex32(color) + ':' +
           hex32(tail_color) + ';';
}

inline void __cdecl set_state(std::uint8_t value) noexcept {
  append("state", value);
}

inline void __cdecl move_text(std::uint32_t x, std::uint32_t y) noexcept {
  append("move", x, y);
}

inline void __cdecl set_color(std::uint8_t value) noexcept {
  append("color", value);
}

inline void __cdecl set_tail(std::uint8_t value) noexcept {
  append("tail", value);
}

inline void __cdecl draw_text(
    const void* surface, const std::uint8_t* text) noexcept {
  trace += "draw:" +
           hex32(static_cast<std::uint32_t>(
               reinterpret_cast<std::uintptr_t>(surface))) +
           ':' +
           text_hex(reinterpret_cast<const char*>(text)) + ';';
}

inline void __fastcall refresh_window(
    void* object, void*, std::int32_t selector) noexcept {
  const auto address =
      object == caocao::native::transition_window_object_4b6a98()
          ? 0x004b6a98U
          : static_cast<std::uint32_t>(
                reinterpret_cast<std::uintptr_t>(object));
  trace += "refresh:" + hex32(address) + ':' +
           hex32(static_cast<std::uint32_t>(selector)) + ';';
}

inline void install_dependencies() {
  caocao::native::startup_window_text_dependencies() = {
      &editor_mode,
      &read_metric,
      &string_length,
      &select_surface,
      &retain_frame,
      &set_surface_mode,
      &lookup_palette,
      &expand_palette,
      &rectangle,
      &configure,
      &set_state,
      &move_text,
      &set_color,
      &set_tail,
      &draw_text,
      &release_frame,
      &refresh_window,
  };
}

inline std::string run(const Vector& vector) {
  current = &vector;
  trace.clear();
  install_dependencies();
  auto text = vector.text;
  switch (vector.function) {
    case 0x0047650FU:
      caocao::native::render_action_window_text_47650f(text.data());
      break;
    case 0x00476612U:
      caocao::native::render_notice_window_text_476612(text.data());
      break;
    default:
      caocao::native::reset_startup_window_text_dependencies();
      return {};
  }
  caocao::native::reset_startup_window_text_dependencies();
  return "name=" + vector.name + " trace=" + trace;
}

}  // namespace startup_window_text_test_support
