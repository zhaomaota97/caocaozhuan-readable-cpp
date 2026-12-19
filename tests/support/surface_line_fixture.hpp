#pragma once

#include <caocao/native/game_globals.hpp>

#include <array>
#include <bit>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace surface_line_test_support {

using namespace caocao::native;

constexpr std::size_t kBufferSize = 0x4000;

struct Vector {
  std::string name;
  std::uint32_t selected_index;
  std::uint32_t width;
  std::uint32_t height;
  std::uint32_t offset_x;
  std::uint32_t offset_y;
  std::uint32_t orientation;
  std::uint32_t state;
  std::uint32_t mode;
  std::uint32_t x1;
  std::uint32_t y1;
  std::uint32_t x2;
  std::uint32_t y2;
  std::uint32_t seed;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open line vector file");
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 14> fields;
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
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        parse_hex(fields[6]), parse_hex(fields[7]), parse_hex(fields[8]),
        parse_hex(fields[9]), parse_hex(fields[10]), parse_hex(fields[11]),
        parse_hex(fields[12]), parse_hex(fields[13])});
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t crc32(const std::uint8_t* bytes,
                           std::size_t size) noexcept {
  std::uint32_t crc = 0xffffffffU;
  for (std::size_t index = 0; index < size; ++index) {
    crc ^= bytes[index];
    for (int bit = 0; bit < 8; ++bit) {
      crc = (crc >> 1U) ^ (0xedb88320U & (0U - (crc & 1U)));
    }
  }
  return ~crc;
}

inline void set_word(std::uint32_t address, std::uint32_t value) noexcept {
  set_differential_global_value(address, value);
}

inline void fill_pattern(std::uint8_t* bytes, std::uint32_t seed) noexcept {
  for (std::size_t offset = 0; offset < kBufferSize; ++offset) {
    bytes[offset] = static_cast<std::uint8_t>(
        seed + static_cast<std::uint32_t>(offset) * 37U + 11U);
  }
}

inline std::uint32_t raw(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::string run(const Vector& vector_value) {
  std::array<std::uint8_t, kBufferSize> buffer{};
  fill_pattern(buffer.data(), vector_value.seed);
  const auto offset = vector_value.selected_index * 4U;
  set_word(0x004bd044U, vector_value.selected_index);
  set_word(0x004b9220U + offset, vector_value.width);
  set_word(0x004b9ae0U + offset, vector_value.height);
  set_word(0x004b8598U + vector_value.selected_index * 8U, vector_value.offset_x);
  set_word(0x004b859cU + vector_value.selected_index * 8U, vector_value.offset_y);
  set_word(0x004b8a48U + offset, vector_value.orientation);
  set_word(0x004ba3e0U + offset, vector_value.state);
  set_word(0x004b88b8U + offset, vector_value.mode);
  set_word(0x004ba21cU, raw(buffer.data()));
  set_word(0x004bd120U + vector_value.selected_index * 16U, 0U);
  set_word(0x004bd124U + vector_value.selected_index * 16U, 0U);
  set_word(0x004bd128U + vector_value.selected_index * 16U, 0xFFU);
  set_word(0x004bd12cU + vector_value.selected_index * 16U, 0x1FU);
  set_word(0x004b78e8U, 0x00010200U);
  set_word(0x004b78ecU, 0x04050607U);
  set_word(0x004b78f0U, 0x08090A0BU);
  set_word(0x004b78f4U, 0x0C0D0E0FU);
  set_word(0x004b7dc8U + offset, 0xA1B2C3D4U);
  set_word(0x004b7f58U + offset, 0xE5F60718U);
  set_word(0x004b7a90U + offset, 0x293A4B5CU);
  set_word(0x004b7c20U + offset, 0x6D7E8F90U);

  std::array<std::int32_t, 4> line = {
      std::bit_cast<std::int32_t>(vector_value.x1),
      std::bit_cast<std::int32_t>(vector_value.y1),
      std::bit_cast<std::int32_t>(vector_value.x2),
      std::bit_cast<std::int32_t>(vector_value.y2)};
  draw_surface_line_47da09(line);
  const auto state = surface_update_snapshot();
  std::ostringstream output;
  output << "name=" << vector_value.name << " line="
         << hex8(std::bit_cast<std::uint32_t>(line[0])) << ','
         << hex8(std::bit_cast<std::uint32_t>(line[1])) << ','
         << hex8(std::bit_cast<std::uint32_t>(line[2])) << ','
         << hex8(std::bit_cast<std::uint32_t>(line[3])) << " rect="
         << hex8(static_cast<std::uint32_t>(state.rectangle_x_4b7dc8)) << ','
         << hex8(static_cast<std::uint32_t>(state.rectangle_y_4b7f58)) << ','
         << hex8(static_cast<std::uint32_t>(state.rectangle_width_4b7a90)) << ','
         << hex8(static_cast<std::uint32_t>(state.rectangle_height_4b7c20))
         << " buffer=" << hex8(crc32(buffer.data(), buffer.size()));
  return output.str();
}

}  // namespace surface_line_test_support
