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

namespace surface_bitmap_test_support {

using namespace caocao::native;

constexpr std::size_t kBufferSize = 0x6000;
constexpr std::array<const char*, 24> kFieldNames = {
    "operation", "selected_index", "surface_width", "surface_height",
    "stride", "offset_x", "offset_y", "orientation",
    "draw_clip_left", "draw_clip_top", "draw_clip_right", "draw_clip_bottom",
    "capture_clip_left", "capture_clip_top", "capture_clip_right",
    "capture_clip_bottom", "state", "mode", "x", "y", "width", "height",
    "seed", "output_seed"};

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
  if (!stream) throw std::runtime_error("cannot open bitmap vector file");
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

inline void fill_pattern(std::uint8_t* bytes, std::uint32_t seed) noexcept {
  for (std::size_t offset = 0; offset < kBufferSize; ++offset) {
    bytes[offset] = static_cast<std::uint8_t>(
        seed + static_cast<std::uint32_t>(offset) * 37U + 11U);
  }
}

inline std::uint32_t raw(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::string run(const Vector& vector) {
  const auto selected = vector["selected_index"];
  const auto word_offset = selected * 4U;
  const auto surface_offset = selected * 8U;
  const auto clip_offset = selected * 16U;
  std::array<std::uint8_t, kBufferSize> framebuffer{};
  std::array<std::uint8_t, kBufferSize> bitmap{};
  const bool draw = vector["operation"] == 0U;
  fill_pattern(framebuffer.data(), draw ? vector["output_seed"] : vector["seed"]);
  fill_pattern(bitmap.data(), draw ? vector["seed"] : vector["output_seed"]);

  set_word(0x004bd044U, selected);
  set_word(0x004bc018U, 1U);
  set_word(0x004b9220U + word_offset, vector["surface_width"]);
  set_word(0x004b9ae0U + word_offset, vector["surface_height"]);
  set_word(0x004ba570U + word_offset, vector["stride"]);
  set_word(0x004b8598U + surface_offset, vector["offset_x"]);
  set_word(0x004b859cU + surface_offset, vector["offset_y"]);
  set_word(0x004b8a48U + word_offset, vector["orientation"]);
  set_word(0x004ba3e0U + word_offset, vector["state"]);
  set_word(0x004b88b8U + word_offset, vector["mode"]);
  set_word(0x004ba21cU, raw(framebuffer.data()));
  set_word(0x004bd120U + clip_offset, vector["draw_clip_left"]);
  set_word(0x004bd124U + clip_offset, vector["draw_clip_top"]);
  set_word(0x004bd128U + clip_offset, vector["draw_clip_right"]);
  set_word(0x004bd12cU + clip_offset, vector["draw_clip_bottom"]);
  set_word(0x004b8be0U + clip_offset, vector["capture_clip_left"]);
  set_word(0x004b8be4U + clip_offset, vector["capture_clip_top"]);
  set_word(0x004b8be8U + clip_offset, vector["capture_clip_right"]);
  set_word(0x004b8becU + clip_offset, vector["capture_clip_bottom"]);
  set_word(0x004b7dc8U + word_offset, 0U);
  set_word(0x004b7f58U + word_offset, 0U);
  set_word(0x004b7a90U + word_offset, 0U);
  set_word(0x004b7c20U + word_offset, 0U);

  const auto x = std::bit_cast<std::int32_t>(vector["x"]);
  const auto y = std::bit_cast<std::int32_t>(vector["y"]);
  const auto width = vector["width"];
  const auto height = std::bit_cast<std::int32_t>(vector["height"]);
  if (draw) {
    draw_surface_bitmap_47e09b(x, y, width, height, bitmap.data());
  } else {
    capture_surface_bitmap_47e251(x, y, width, height, bitmap.data());
  }

  const auto state = surface_update_snapshot();
  std::ostringstream output;
  output << "name=" << vector.name << " input="
         << hex8(vector["x"]) << ',' << hex8(vector["y"]) << ','
         << hex8(width) << ',' << hex8(vector["height"]) << " rect="
         << hex8(static_cast<std::uint32_t>(state.rectangle_x_4b7dc8)) << ','
         << hex8(static_cast<std::uint32_t>(state.rectangle_y_4b7f58)) << ','
         << hex8(static_cast<std::uint32_t>(state.rectangle_width_4b7a90)) << ','
         << hex8(static_cast<std::uint32_t>(state.rectangle_height_4b7c20))
         << " framebuffer=" << hex8(crc32(framebuffer.data(), framebuffer.size()))
         << " bitmap=" << hex8(crc32(bitmap.data(), bitmap.size()))
         << " sample=" << hex_bytes(bitmap.data(), 64);
  return output.str();
}

}  // namespace surface_bitmap_test_support
