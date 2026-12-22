#pragma once

#include <caocao/native/palette_blend.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace palette_blend_test_support {

struct Vector {
  std::string name;
  std::int32_t width = 0;
  std::int32_t height = 0;
  std::uint8_t blend_amount = 0;
  std::int32_t mode = 0;
  std::uint8_t factor = 0;
  bool use_optional_palette = false;
  std::uint8_t palette_seed = 0;
  std::uint8_t lookup_seed = 0;
  std::uint8_t mask_seed = 0;
  int mask_pattern = 0;
  std::uint8_t source_seed = 0;
};

inline std::uint8_t generated_byte(std::uint8_t seed, std::size_t index,
                                   std::uint32_t stride,
                                   std::uint8_t addend,
                                   std::uint8_t mask = 0xffU) noexcept {
  return static_cast<std::uint8_t>(
      (static_cast<std::uint32_t>(seed) + index * stride + addend) & mask);
}

inline void fill_palette(std::uint8_t* palette, std::uint8_t seed) noexcept {
  for (std::size_t index = 0; index < 0x300U; ++index) {
    palette[index] = generated_byte(seed, index, 7U, 3U, 0x0fU);
  }
}

inline void fill_lookup(std::uint8_t* lookup, std::uint8_t seed) noexcept {
  for (std::size_t index = 0; index < 0x1000U; ++index) {
    lookup[index] = static_cast<std::uint8_t>(
        (static_cast<std::uint32_t>(seed) + index * 37U + 11U) &
        0xffU);
  }
}

inline std::uint8_t mask_byte(const Vector& vector, std::size_t index) {
  switch (vector.mask_pattern) {
    case 0:
      return 0;
    case 1:
      return index % 3U == 0U
                 ? 0
                 : generated_byte(vector.mask_seed, index, 13U, 0U);
    case 2:
      return generated_byte(vector.mask_seed, index, 13U, 0U);
    case 3:
      return generated_byte(vector.mask_seed, index, 1U, 0U, 0x0fU);
    case 4:
      return index == 0U ? 0U : 0x7fU;
    default:
      throw std::runtime_error("unknown palette blend mask pattern");
  }
}

inline std::uint32_t crc32(
    const std::uint8_t* bytes, std::size_t size) noexcept {
  auto crc = std::uint32_t{0xffffffffU};
  for (std::size_t index = 0; index < size; ++index) {
    crc ^= bytes[index];
    for (int bit = 0; bit < 8; ++bit) {
      crc = (crc >> 1U) ^ (0xedb88320U & (0U - (crc & 1U)));
    }
  }
  return ~crc;
}

inline std::string hex_bytes(const std::vector<std::uint8_t>& bytes) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (const auto byte : bytes) output << std::setw(2) << int{byte};
  return output.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open palette blend vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("palette blend vector file has no header");
  }

  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 12U) {
      throw std::runtime_error("malformed palette blend vector row");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(std::stoul(fields[index], nullptr, 16));
    };
    Vector vector;
    vector.name = fields[0];
    vector.width = static_cast<std::int32_t>(number(1));
    vector.height = static_cast<std::int32_t>(number(2));
    vector.blend_amount = static_cast<std::uint8_t>(number(3));
    vector.mode = static_cast<std::int32_t>(number(4));
    vector.factor = static_cast<std::uint8_t>(number(5));
    vector.use_optional_palette = number(6) != 0U;
    vector.palette_seed = static_cast<std::uint8_t>(number(7));
    vector.lookup_seed = static_cast<std::uint8_t>(number(8));
    vector.mask_seed = static_cast<std::uint8_t>(number(9));
    vector.mask_pattern = static_cast<int>(number(10));
    vector.source_seed = static_cast<std::uint8_t>(number(11));
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  const auto count = static_cast<std::size_t>(
      static_cast<std::uint32_t>(vector.width) *
      static_cast<std::uint32_t>(vector.height));
  std::vector<std::uint8_t> mask(count);
  std::vector<std::uint8_t> source(count);
  std::vector<std::uint8_t> destination(count);
  std::array<std::uint8_t, 0x300> optional_palette{};
  for (std::size_t index = 0; index < count; ++index) {
    mask[index] = mask_byte(vector, index);
    source[index] = generated_byte(vector.source_seed, index, 29U, 3U);
    destination[index] = static_cast<std::uint8_t>(
        vector.palette_seed ^ vector.lookup_seed ^ index ^ 0xa5U);
  }
  fill_palette(optional_palette.data(),
               static_cast<std::uint8_t>(vector.palette_seed ^ 0x5aU));

  auto& state = caocao::native::palette_blend_state();
  caocao::native::reset_palette_blend_state();
  fill_palette(state.palette_run.data(), vector.palette_seed);
  fill_lookup(state.lookup_blend_indexed_bitmap.data(), vector.lookup_seed);

  caocao::native::blend_indexed_bitmap(
      vector.width, vector.height, mask.data(), source.data(), destination.data(),
      vector.blend_amount, vector.mode,
      vector.use_optional_palette ? optional_palette.data() : nullptr,
      vector.factor);

  return "name=" + vector.name + " destination=" + hex_bytes(destination) +
         " palette=" + hex32(crc32(state.palette_run.data(), 0x300U)) +
         " lookup=" + hex32(crc32(state.lookup_blend_indexed_bitmap.data(), 0x1000U));
}

}  // namespace palette_blend_test_support
