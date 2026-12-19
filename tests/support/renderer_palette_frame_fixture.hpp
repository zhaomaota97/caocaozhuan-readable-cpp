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

namespace renderer_palette_frame_test_support {

using namespace caocao::native;

constexpr std::size_t kOutputSize = 0x100;
constexpr std::array<const char*, 17> kFieldNames = {
    "operation", "selected_index", "render_mode", "palette_shift", "first",
    "count", "frame_counter", "frame_operation", "surface_width",
    "surface_height", "dirty_x", "dirty_y", "dirty_width", "dirty_height",
    "block_copy", "palette_seed", "output_seed"};

struct Vector {
  std::string name;
  std::array<std::uint32_t, kFieldNames.size()> values{};

  std::uint32_t operator[](const char* field) const {
    for (std::size_t index = 0; index < kFieldNames.size(); ++index) {
      if (std::string(kFieldNames[index]) == field) return values[index];
    }
    throw std::runtime_error("unknown vector field");
  }
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open palette frame vectors");
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, kFieldNames.size() + 1> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos
                              : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    Vector vector;
    vector.name = fields[0];
    for (std::size_t index = 0; index < kFieldNames.size(); ++index) {
      vector.values[index] = parse_hex(fields[index + 1]);
    }
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < count; ++index) {
    output << std::setw(2) << static_cast<std::uint32_t>(bytes[index]);
  }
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

inline void fill_pattern(std::uint8_t* bytes, std::size_t size,
                         std::uint32_t seed) noexcept {
  for (std::size_t offset = 0; offset < size; ++offset) {
    bytes[offset] = static_cast<std::uint8_t>(
        seed + static_cast<std::uint32_t>(offset) * 37U + 11U);
  }
}

inline void fill_palette(std::uint32_t seed) noexcept {
  for (std::uint32_t offset = 0; offset < 0x400U; offset += 4U) {
    set_word(0x004b9548U + offset,
             seed + offset * 0x01010101U + 0x07060504U);
  }
}

inline std::string run(const Vector& vector) {
  const auto selected = vector["selected_index"];
  const auto word_offset = selected * 4U;
  std::array<std::uint8_t, kOutputSize> output{};
  fill_pattern(output.data(), output.size(), vector["output_seed"]);
  fill_palette(vector["palette_seed"]);

  set_word(0x004bd044U, selected);
  set_word(0x004b88b8U + word_offset, vector["render_mode"]);
  set_word(0x004ba228U + word_offset, vector["palette_shift"]);
  set_word(0x004b9220U + word_offset, vector["surface_width"]);
  set_word(0x004b9ae0U + word_offset, vector["surface_height"]);
  set_word(0x004b7dc8U + word_offset, vector["dirty_x"]);
  set_word(0x004b7f58U + word_offset, vector["dirty_y"]);
  set_word(0x004b7a90U + word_offset, vector["dirty_width"]);
  set_word(0x004b7c20U + word_offset, vector["dirty_height"]);
  set_word(0x004bc018U, vector["frame_counter"]);
  set_word(0x004bc02cU, vector["block_copy"]);

  int result = 0;
  if (vector["operation"] == 0U) {
    result = update_surface_frame_counter_47eba5(
                 std::bit_cast<std::int32_t>(vector["frame_operation"]))
                 ? 1
                 : 0;
  } else {
    read_palette_rgb_47e9f1(
        std::bit_cast<std::int32_t>(vector["first"]),
        std::bit_cast<std::int32_t>(vector["count"]), output.data());
  }

  const auto surface = surface_update_snapshot();
  std::ostringstream text;
  text << "name=" << vector.name << " result=" << result
       << " counter=" << hex8(surface.update_mode_4bc018)
       << " rect="
       << hex8(static_cast<std::uint32_t>(surface.rectangle_x_4b7dc8)) << ','
       << hex8(static_cast<std::uint32_t>(surface.rectangle_y_4b7f58)) << ','
       << hex8(static_cast<std::uint32_t>(surface.rectangle_width_4b7a90)) << ','
       << hex8(static_cast<std::uint32_t>(surface.rectangle_height_4b7c20))
       << " output=" << hex8(crc32(output.data(), output.size()))
       << " sample=" << hex_bytes(output.data(), 96);
  return text.str();
}

}  // namespace renderer_palette_frame_test_support
