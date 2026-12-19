#pragma once

#include <caocao/native/character_glyph.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace character_glyph_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t character = 0;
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
    row >> vector.name >> std::hex >> vector.character;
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

namespace detail {

const Vector* active_vector = nullptr;
std::string events;

inline void __cdecl build_glyph(std::uint32_t character,
                                void* output) noexcept {
  auto* bytes = static_cast<std::uint8_t*>(output);
  for (std::size_t index = 0; index < 0x20; ++index) {
    bytes[index] = static_cast<std::uint8_t>(character + index * 3U);
  }
  events += "glyph:" + hex8(character) + '/';
}

inline void install_callbacks() noexcept {
  set_build_glyph_bitmap_entry(&build_glyph);
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::active_vector = &vector;
  detail::events.clear();
  detail::install_callbacks();
  std::array<std::uint8_t, 0x20> output{};
  dispatch_double_byte_glyph_47e698(vector.character, output.data());
  std::ostringstream bytes;
  bytes << std::hex << std::nouppercase << std::setfill('0');
  for (const auto value : output) {
    bytes << std::setw(2) << static_cast<unsigned>(value);
  }
  return "name=" + vector.name + " output=" + bytes.str() +
         " events=" + detail::events;
}

}  // namespace character_glyph_test_support
