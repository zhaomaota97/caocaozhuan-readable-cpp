#pragma once

#include <caocao/native/character_glyph.hpp>
#include <caocao/native/game_globals.hpp>

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace glyph_bitmap_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t character = 0;
  std::uint32_t metrics_end = 0;
  std::uint32_t metrics_top = 0;
  std::uint32_t metrics_start = 0;
};

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) throw std::runtime_error("cannot open vectors: " + path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    row >> vector.name >> std::hex >> vector.character >>
        vector.metrics_end >> vector.metrics_top >> vector.metrics_start;
    if (!row) throw std::runtime_error("malformed vector: " + line);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("vector file is empty");
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::string hex_bytes(const std::uint8_t* data, std::size_t size) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < size; ++index) {
    output << std::setw(2) << static_cast<unsigned>(data[index]);
  }
  return output.str();
}

namespace detail {

std::string events;

inline std::uint32_t pointer_word(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::int32_t __stdcall pat_blt(
    void* dc, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::uint32_t operation) noexcept {
  events += "pat:" + hex8(pointer_word(dc)) + ':' + hex8(
      std::bit_cast<std::uint32_t>(x)) + ':' + hex8(
      std::bit_cast<std::uint32_t>(y)) + ':' + hex8(
      std::bit_cast<std::uint32_t>(width)) + ':' + hex8(
      std::bit_cast<std::uint32_t>(height)) + ':' + hex8(operation) + '/';
  return 1;
}

inline std::int32_t __stdcall set_bk_mode(
    void* dc, std::int32_t mode) noexcept {
  events += "bk:" + hex8(pointer_word(dc)) + ':' + hex8(
      std::bit_cast<std::uint32_t>(mode)) + '/';
  return 1;
}

inline std::uint32_t __stdcall set_text_color(
    void* dc, std::uint32_t color) noexcept {
  events += "color:" + hex8(pointer_word(dc)) + ':' + hex8(color) + '/';
  return 0;
}

inline std::int32_t __stdcall text_out(
    void* dc, std::int32_t x, std::int32_t y, const char* text,
    std::int32_t count) noexcept {
  events += "text:" + hex8(pointer_word(dc)) + ':' + hex8(
      std::bit_cast<std::uint32_t>(x)) + ':' + hex8(
      std::bit_cast<std::uint32_t>(y)) + ':' + hex8(
      std::bit_cast<std::uint32_t>(count)) + ':';
  for (std::int32_t index = 0; index < count; ++index) {
    events += hex_bytes(reinterpret_cast<const std::uint8_t*>(text + index), 1);
  }
  events += '/';
  return 1;
}

inline std::int32_t __stdcall get_di_bits(
    void* dc, void* bitmap, std::uint32_t start, std::uint32_t lines,
    void* bits, void* bitmap_info, std::uint32_t usage) noexcept {
  events += "dib:" + hex8(pointer_word(dc)) + ':' +
            hex8(pointer_word(bitmap)) + ':' + hex8(start) + ':' +
            hex8(lines) + ':' + hex8(pointer_word(bitmap_info)) + ':' +
            hex8(usage) + '/';
  auto* output = static_cast<std::uint8_t*>(bits);
  for (std::size_t index = 0; index < 0x40; ++index) {
    output[index] = static_cast<std::uint8_t>(0x80U + index);
  }
  return static_cast<std::int32_t>(lines);
}

inline void install_callbacks() noexcept {
  set_pat_blt_entry(&pat_blt);
  set_set_bk_mode_entry(&set_bk_mode);
  set_set_text_color_entry(&set_text_color);
  set_text_out_entry(&text_out);
  set_get_di_bits_entry(&get_di_bits);
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::events.clear();
  detail::install_callbacks();
  set_differential_global_value(0x004b78e0U, 0x12345678U);
  set_differential_global_value(0x004b9e00U, 0x23456789U);
  set_differential_global_value(0x004bd0e0U, vector.metrics_start);
  set_differential_global_value(0x004bd0e8U, vector.metrics_end);
  set_differential_global_value(0x004bd0f0U, vector.metrics_top);
  std::array<std::uint8_t, 0x20> output{};
  build_double_byte_glyph_47e6b9(vector.character, output.data());
  return "name=" + vector.name + " output=" +
         hex_bytes(output.data(), output.size()) + " events=" +
         detail::events;
}

}  // namespace glyph_bitmap_test_support
