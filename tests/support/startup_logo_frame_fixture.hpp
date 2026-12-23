#pragma once

#include <caocao/native/startup_logo.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_logo_frame_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t page = 0U;
  std::uint32_t title_length = 0U;
  std::uint32_t author_length = 0U;
  std::uint32_t open_ok = 0U;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::vector<std::uint8_t> cstring_bytes(
    const std::uint8_t* text) {
  std::vector<std::uint8_t> result;
  if (text == nullptr) return result;
  for (std::size_t index = 0U; index < 256U && text[index] != 0U; ++index) {
    result.push_back(text[index]);
  }
  result.push_back(0U);
  return result;
}

inline std::string hex_bytes(
    const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::hex;
  for (std::size_t index = 0U; index < count; ++index) {
    output << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return output.str();
}

inline std::string hex_cstring(const std::uint8_t* text) {
  const auto bytes = cstring_bytes(text);
  return hex_bytes(bytes.data(), bytes.size());
}

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 5U) return {};
    vectors.push_back({
        fields[0], parse_word(fields[1]), parse_word(fields[2]),
        parse_word(fields[3]), parse_word(fields[4]),
    });
  }
  return vectors;
}

inline std::uint32_t __fastcall container(
    void*, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  auto& current = context();
  const auto value = 0x01000000U + offset;
  current.trace += "container:" + hex32(offset) + ":" + hex32(first) +
      ":" + hex32(count) + ":" + hex32(value) + ";";
  return value;
}

inline bool __fastcall open_resource(
    void* resource, void*, const char* path) noexcept {
  auto& current = context();
  auto* const handle = static_cast<std::uint32_t*>(resource);
  const auto opened = current.vector->open_ok != 0U;
  *handle = opened ? 0x22222222U : 0U;
  current.trace += "open:" + hex_cstring(
      reinterpret_cast<const std::uint8_t*>(path)) + ":" +
      hex32(*handle) + ";";
  return opened;
}

inline std::uint32_t __fastcall decode_resource(
    void* resource, void*, std::int32_t index, void* output) noexcept {
  auto& current = context();
  current.trace += "decode:" +
      hex32(*static_cast<std::uint32_t*>(resource)) + ":" +
      hex32(static_cast<std::uint32_t>(index)) + ":" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(output)) - 0x01000000U) + ";";
  return 0U;
}

inline std::uint32_t __fastcall close_owned(
    std::uint32_t* handle) noexcept {
  auto& current = context();
  current.trace += "close:" + hex32(*handle) + ";";
  *handle = 0U;
  return 1U;
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  auto& current = context();
  current.trace += "bitmap:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
      hex32(static_cast<std::uint32_t>(y)) + ":" + hex32(width) + ":" +
      hex32(static_cast<std::uint32_t>(height)) + ":" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(bitmap)) - 0x01000000U) + ";";
}

inline std::uint32_t __cdecl string_length(const char* text) noexcept {
  const auto bytes = cstring_bytes(
      reinterpret_cast<const std::uint8_t*>(text));
  const std::array<std::uint8_t, 8> title = {
      0xD7, 0xDC, 0xD6, 0xC6, 0xD7, 0xF7, 0x00, 0x00};
  const auto is_title = bytes.size() == 7U &&
      std::equal(bytes.begin(), bytes.end(), title.begin());
  const auto value = is_title ? context().vector->title_length
                              : context().vector->author_length;
  context().trace += "length:" +
      hex_bytes(bytes.data(), bytes.size()) + ":" + hex32(value) + ";";
  return value;
}

inline void __cdecl configure_secondary(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  context().trace += "configure:" + hex32(state) + ":" + hex32(color) +
      ":" + hex32(tail_color) + ";";
}

inline void __cdecl draw_oriented_text(
    const std::int32_t* rectangle, std::int32_t half_width,
    std::int32_t height, const char* text, std::uint32_t center,
    std::uint32_t top_left, std::uint32_t length) noexcept {
  auto& current = context();
  current.trace += "draw:" +
      hex32(static_cast<std::uint32_t>(rectangle[0])) + ":" +
      hex32(static_cast<std::uint32_t>(rectangle[1])) + ":" +
      hex32(static_cast<std::uint32_t>(rectangle[2])) + ":" +
      hex32(static_cast<std::uint32_t>(rectangle[3])) + ":" +
      hex32(static_cast<std::uint32_t>(half_width)) + ":" +
      hex32(static_cast<std::uint32_t>(height)) + ":" +
      hex_cstring(reinterpret_cast<const std::uint8_t*>(text)) + ":" +
      hex32(center) + ":" + hex32(top_left) + ":" + hex32(length) + ";";
}

inline void __cdecl release_and_fade() noexcept {
  context().trace += "release-fade;";
}
inline void __cdecl retain_frame() noexcept { context().trace += "retain;"; }
inline void __cdecl refresh_surface() noexcept {
  context().trace += "refresh;";
}
inline void __cdecl release_frame() noexcept { context().trace += "release;"; }
inline void __cdecl restore_palette() noexcept {
  context().trace += "restore;";
}

inline void __fastcall set_deadline(
    void*, void*, std::uint32_t amount) noexcept {
  context().trace += "deadline:" + hex32(amount) + ";";
}

inline void __cdecl wait_for_deadline() noexcept {
  context().trace += "wait;";
}

inline std::string run(const Vector& vector) {
  reset_startup_logo_dependencies();
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();

  auto& dependencies = startup_logo_dependencies();
  dependencies.container = &container;
  dependencies.open_resource = &open_resource;
  dependencies.decode_resource = &decode_resource;
  dependencies.close_owned_handle = &close_owned;
  dependencies.draw_bitmap = &draw_bitmap;
  dependencies.string_length = &string_length;
  dependencies.configure_secondary = &configure_secondary;
  dependencies.draw_oriented_text = &draw_oriented_text;
  dependencies.release_and_fade_palette = &release_and_fade;
  dependencies.retain_frame = &retain_frame;
  dependencies.refresh_surface = &refresh_surface;
  dependencies.release_frame = &release_frame;
  dependencies.restore_palette = &restore_palette;
  dependencies.set_deadline = &set_deadline;
  dependencies.wait_for_deadline = &wait_for_deadline;

  render_startup_logo_frame(static_cast<std::uint8_t>(vector.page));
  const auto result = "name=" + vector.name + " trace=" + current.trace;
  reset_startup_logo_dependencies();
  return result;
}

}  // namespace startup_logo_frame_test_support
