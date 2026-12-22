#pragma once

#include <caocao/native/palette_blend.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace palette_reverse_test_support {

struct Vector {
  std::string name;
  std::uint32_t function = 0;
  std::uint8_t palette_seed = 0;
  std::uint8_t lookup_seed = 0;
  std::uint8_t first = 0;
  std::uint8_t second = 0;
  std::uint8_t third = 0;
};

inline std::uint8_t generated_byte(std::uint8_t seed, std::size_t index,
                                   std::uint32_t stride,
                                   std::uint32_t addend) noexcept {
  return static_cast<std::uint8_t>(
      static_cast<std::uint32_t>(seed) + index * stride + addend);
}

inline void fill_palette(std::uint8_t* palette, std::uint8_t seed) noexcept {
  for (std::size_t index = 0; index < 0x300U; ++index) {
    palette[index] = generated_byte(seed, index, 7U, 3U);
  }
}

inline void fill_lookup(std::uint8_t* lookup, std::uint8_t seed) noexcept {
  for (std::size_t index = 0; index < 0x1000U; ++index) {
    lookup[index] = generated_byte(seed, index, 37U, 11U);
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

inline std::string hex_bytes(
    const std::uint8_t* bytes, std::size_t size) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < size; ++index) {
    output << std::setw(2) << int{bytes[index]};
  }
  return output.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open palette reverse vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("palette reverse vector file has no header");
  }

  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 7U) {
      throw std::runtime_error("malformed palette reverse vector row");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(std::stoul(fields[index], nullptr, 16));
    };
    Vector vector;
    vector.name = fields[0];
    vector.function = number(1);
    vector.palette_seed = static_cast<std::uint8_t>(number(2));
    vector.lookup_seed = static_cast<std::uint8_t>(number(3));
    vector.first = static_cast<std::uint8_t>(number(4));
    vector.second = static_cast<std::uint8_t>(number(5));
    vector.third = static_cast<std::uint8_t>(number(6));
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& state = palette_blend_state();
  reset_palette_blend_state();
  fill_palette(state.palette_run.data(), vector.palette_seed);
  fill_lookup(state.lookup_blend_indexed_bitmap.data(), vector.lookup_seed);

  std::uint8_t result = 0;
  if (vector.function == 0x47fad0U) {
    result = byte_saturating_subtract(vector.first, vector.second);
  } else if (vector.function == 0x42fb10U) {
    const std::uint8_t rgb[3] = {
        vector.first, vector.second, vector.third};
    result = nearest_palette_index(
        rgb, state.palette_run.data());
  } else if (vector.function == 0x42fcc6U) {
    rebuild_reverse_palette(state.palette_run.data());
  } else {
    throw std::runtime_error("unknown palette reverse function");
  }

  const auto lookup = vector.function == 0x42fcc6U
                          ? hex_bytes(state.lookup_blend_indexed_bitmap.data(), 0x1000U)
                          : hex32(crc32(state.lookup_blend_indexed_bitmap.data(), 0x1000U));
  return "name=" + vector.name + " return=" + hex32(result) +
         " palette=" + hex32(crc32(state.palette_run.data(), 0x300U)) +
         " lookup=" + lookup;
}

}  // namespace palette_reverse_test_support
