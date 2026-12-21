#pragma once

#include <caocao/native/centered_fullscreen_text.hpp>
#include <caocao/native/startup_notice_control.hpp>

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace centered_fullscreen_text_test_support {

struct Vector {
  std::string name;
  std::uint32_t function{0};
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
        parse_hex(field(line, 5)), field(line, 6)});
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

inline void append(const char* name, std::uint32_t first,
                   std::uint32_t second, std::uint32_t third) {
  trace += name;
  trace += ':' + hex32(first) + ':' + hex32(second) + ':' +
           hex32(third) + ';';
}

inline std::uint32_t __cdecl read_width() noexcept {
  return current->width;
}

inline std::uint32_t __cdecl read_height() noexcept {
  return current->height;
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
  trace += "lookup:" +
           hex32(static_cast<std::uint32_t>(
               reinterpret_cast<std::uintptr_t>(object))) +
           ':' + hex32(offset) + ':' + hex32(first_index) + ':' +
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
  trace += "rect:" + hex32(static_cast<std::uint32_t>(left)) + ':' +
           hex32(static_cast<std::uint32_t>(top)) + ':' +
           hex32(static_cast<std::uint32_t>(right)) + ':' +
           hex32(static_cast<std::uint32_t>(bottom)) + ':' +
           hex32(static_cast<std::uint32_t>(mode)) + ';';
}

inline void __cdecl configure(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  append("configure", state, color, tail_color);
}

inline std::uint32_t __cdecl string_length(const char* text) noexcept {
  trace += "length:" + hex32(current->text_length) + ':' +
           text_hex(text) + ';';
  return current->text_length;
}

inline void __fastcall set_state(
    void* text_layout, void*, std::uint32_t value) noexcept {
  append("state",
         static_cast<std::uint32_t>(
             reinterpret_cast<std::uintptr_t>(text_layout)),
         value);
}

inline void __fastcall move_text(
    void* text_layout, void*, std::uint32_t x, std::uint32_t y) noexcept {
  trace += "move:" +
           hex32(static_cast<std::uint32_t>(
               reinterpret_cast<std::uintptr_t>(text_layout))) +
           ':' + hex32(x) + ':' + hex32(y) + ';';
}

inline void __fastcall set_color(
    void* text_layout, void*, std::uint32_t value) noexcept {
  append("color",
         static_cast<std::uint32_t>(
             reinterpret_cast<std::uintptr_t>(text_layout)),
         value);
}

inline void __fastcall set_tail_color(
    void* text_layout, void*, std::uint32_t value) noexcept {
  append("tail",
         static_cast<std::uint32_t>(
             reinterpret_cast<std::uintptr_t>(text_layout)),
         value);
}

inline void __cdecl draw_text(
    const void* text_layout, const std::uint8_t* text) noexcept {
  trace += "draw:" +
           hex32(static_cast<std::uint32_t>(
               reinterpret_cast<std::uintptr_t>(text_layout))) +
           ':' +
           text_hex(reinterpret_cast<const char*>(text)) + ';';
}

inline void install_dependencies() {
  caocao::native::centered_fullscreen_text_dependencies() = {
      &read_width,
      &read_height,
      &select_surface,
      &retain_frame,
      &set_surface_mode,
      &lookup_palette,
      &expand_palette,
      &rectangle,
      &configure,
      &string_length,
      &set_state,
      &move_text,
      &set_color,
      &set_tail_color,
      &draw_text,
      &release_frame,
  };
}

inline std::string run(const Vector& vector) {
  current = &vector;
  trace.clear();
  install_dependencies();
  auto text = vector.text;
  if (vector.function == 0x00449EA4U) {
    auto& buffer = caocao::native::notice_text_buffer_4b0758();
    buffer.fill('\0');
    const auto count = std::min(text.size(), buffer.size() - 1U);
    std::copy_n(text.begin(), count, buffer.begin());
    char dummy{};
    caocao::native::render_fixed_centered_fullscreen_text_449ea4(
        &dummy, nullptr);
  } else if (vector.function == 0x0047622DU) {
    caocao::native::render_centered_fullscreen_text_47622d(text.data());
  } else {
    caocao::native::reset_centered_fullscreen_text_dependencies();
    return {};
  }
  caocao::native::reset_centered_fullscreen_text_dependencies();
  return "name=" + vector.name + " trace=" + trace;
}

}  // namespace centered_fullscreen_text_test_support
