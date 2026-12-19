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

namespace surface_rectangle_test_support {

using namespace caocao::native;

constexpr std::size_t kBufferSize = 0x4000;
constexpr std::array<const char*, 23> kFieldNames = {
    "selected_index", "width", "height", "offset_x", "offset_y",
    "clip_left", "clip_top", "clip_right", "clip_bottom", "state", "mode",
    "orientation", "color", "tail_color", "pattern_period", "pattern_seed",
    "operation", "draw_mode", "x1", "y1", "x2", "y2", "seed"};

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
  if (!stream) throw std::runtime_error("cannot open rectangle vector file");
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
  const auto stride_offset = selected * 8U;
  const auto clip_offset = selected * 16U;
  std::array<std::uint8_t, kBufferSize> buffer{};
  std::array<std::uint8_t, 32> pattern{};
  fill_pattern(buffer.data(), vector["seed"]);
  for (std::size_t index = 0; index < pattern.size(); ++index) {
    pattern[index] = static_cast<std::uint8_t>(
        vector["pattern_seed"] + static_cast<std::uint32_t>(index) * 37U + 11U);
  }

  set_word(0x004bd044U, selected);
  set_word(0x004bc018U, 1U);
  set_word(0x004b9220U + word_offset, vector["width"]);
  set_word(0x004b9ae0U + word_offset, vector["height"]);
  set_word(0x004ba570U + word_offset, vector["width"]);
  set_word(0x004b8598U + stride_offset, vector["offset_x"]);
  set_word(0x004b859cU + stride_offset, vector["offset_y"]);
  set_word(0x004b8a48U + word_offset, vector["orientation"]);
  set_word(0x004ba3e0U + word_offset, vector["state"]);
  set_word(0x004b88b8U + word_offset, vector["mode"]);
  set_word(0x004b9c70U + word_offset, vector["color"]);
  set_word(0x004b93b8U + word_offset, vector["tail_color"]);
  set_word(0x004ba21cU, raw(buffer.data()));
  set_word(0x004bd120U + clip_offset, vector["clip_left"]);
  set_word(0x004bd124U + clip_offset, vector["clip_top"]);
  set_word(0x004bd128U + clip_offset, vector["clip_right"]);
  set_word(0x004bd12cU + clip_offset, vector["clip_bottom"]);
  set_word(0x004b7dc8U + word_offset, 0U);
  set_word(0x004b7f58U + word_offset, 0U);
  set_word(0x004b7a90U + word_offset, 0U);
  set_word(0x004b7c20U + word_offset, 0U);
  expand_draw_palette_47d38d(
      0, static_cast<std::int32_t>(vector["pattern_period"]), pattern.data());

  const auto x1 = std::bit_cast<std::int32_t>(vector["x1"]);
  const auto y1 = std::bit_cast<std::int32_t>(vector["y1"]);
  const auto x2 = std::bit_cast<std::int32_t>(vector["x2"]);
  const auto y2 = std::bit_cast<std::int32_t>(vector["y2"]);
  if (vector["operation"] == 0U) {
    const std::array<std::int32_t, 4> rectangle = {x1, y1, x2, y2};
    fill_surface_solid_rectangle_47dc50(rectangle);
  } else {
    draw_surface_rectangle_47dbc3(
        x1, y1, x2, y2, std::bit_cast<std::int32_t>(vector["draw_mode"]));
  }

  const auto state = surface_update_snapshot();
  std::ostringstream output;
  output << "name=" << vector.name << " input="
         << hex8(vector["x1"]) << ',' << hex8(vector["y1"]) << ','
         << hex8(vector["x2"]) << ',' << hex8(vector["y2"]) << " rect="
         << hex8(static_cast<std::uint32_t>(state.rectangle_x_4b7dc8)) << ','
         << hex8(static_cast<std::uint32_t>(state.rectangle_y_4b7f58)) << ','
         << hex8(static_cast<std::uint32_t>(state.rectangle_width_4b7a90)) << ','
         << hex8(static_cast<std::uint32_t>(state.rectangle_height_4b7c20))
         << " buffer=" << hex8(crc32(buffer.data(), buffer.size()));
  return output.str();
}

}  // namespace surface_rectangle_test_support
