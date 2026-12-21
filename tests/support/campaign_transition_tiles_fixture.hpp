#pragma once

#include <caocao/native/campaign_transition_tiles.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace campaign_transition_tiles_test_support {

constexpr std::size_t kBufferSize = 0x4000U;

struct Vector {
  std::string name;
  std::uint32_t procedure;
  std::uint32_t packed;
  std::uint8_t width;
  std::uint8_t relative_x;
  std::uint8_t relative_y;
};

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, kBufferSize>* buffer = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 6> values;
    for (auto& value : values) std::getline(fields, value, '\t');
    vectors.push_back({
        values[0], parse_hex(values[1]), parse_hex(values[2]),
        static_cast<std::uint8_t>(parse_hex(values[3])),
        static_cast<std::uint8_t>(parse_hex(values[4])),
        static_cast<std::uint8_t>(parse_hex(values[5]))});
  }
  return vectors;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string encode(
    const std::array<std::uint8_t, kBufferSize>& buffer) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (const auto value : buffer) {
    stream << std::setw(2) << static_cast<unsigned>(value);
  }
  return stream.str();
}

inline std::uint16_t* __cdecl relative(
    std::uint16_t* output, std::uint32_t packed) noexcept {
  context().trace += "relative:packed=" + hex32(packed) + ";";
  *output = static_cast<std::uint16_t>(
      context().vector->relative_x |
      static_cast<std::uint16_t>(context().vector->relative_y << 8U));
  return output;
}

inline std::uintptr_t __cdecl container(
    std::uintptr_t object, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  context().trace += "container:object=" +
      hex32(static_cast<std::uint32_t>(object)) +
      ":offset=" + hex32(offset) + ":first=" + hex32(first) +
      ":count=" + hex32(count) + ";";
  return reinterpret_cast<std::uintptr_t>(context().buffer->data());
}

inline void __fastcall refresh(
    void* object, void*, std::uint8_t x, std::uint8_t y,
    std::uint8_t width, std::uint8_t height) noexcept {
  context().trace += "refresh:receiver=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(object))) +
      ":x=" + hex32(x) + ":y=" + hex32(y) +
      ":width=" + hex32(width) + ":height=" + hex32(height) + ";";
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, kBufferSize> buffer{};
  for (std::size_t index = 0U; index < buffer.size(); ++index) {
    buffer[index] = static_cast<std::uint8_t>((index * 13U + 7U) & 0xffU);
  }
  std::uint8_t width = vector.width;
  auto& hooks = caocao::native::campaign_transition_tile_dependencies();
  hooks.relative_coordinates_44fa1f = &relative;
  hooks.container_47fa40 = &container;
  hooks.refresh_453b48 = &refresh;
  hooks.map_width_4b422c = &width;
  context().vector = &vector;
  context().buffer = &buffer;
  context().trace.clear();

  if (vector.procedure == 0x00433726U) {
    caocao::native::mark_campaign_transition_tile_433726(vector.packed);
  } else {
    caocao::native::clear_campaign_transition_tile_43378d(vector.packed);
  }

  caocao::native::reset_campaign_transition_tile_dependencies();
  context().vector = nullptr;
  context().buffer = nullptr;
  return "name=" + vector.name + " buffer=" + encode(buffer) +
         " events=" + context().trace;
}

}  // namespace campaign_transition_tiles_test_support
