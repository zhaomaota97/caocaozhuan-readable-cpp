#pragma once

#include <caocao/native/map_camera.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace map_state_refresh_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t operation{0};
  std::uint32_t field_14{0};
  std::uint32_t field_18{0};
  std::uint32_t field_50{0};
  std::uint8_t x{0};
  std::uint8_t y{0};
  std::uint8_t width{0};
  std::uint8_t height{0};
};

inline std::string field(const std::string& line, std::size_t index) {
  std::size_t start = 0;
  for (std::size_t current = 0; current < index; ++current) {
    start = line.find('\t', start);
    if (start == std::string::npos) return {};
    ++start;
  }
  const auto end = line.find('\t', start);
  return line.substr(start, end == std::string::npos ? std::string::npos
                                                     : end - start);
}

inline std::uint32_t parse_hex(const std::string& value) {
  return value.empty() ? 0U
                       : static_cast<std::uint32_t>(
                             std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    result.push_back({
        field(line, 0), parse_hex(field(line, 1)), parse_hex(field(line, 2)),
        parse_hex(field(line, 3)), parse_hex(field(line, 4)),
        static_cast<std::uint8_t>(parse_hex(field(line, 5))),
        static_cast<std::uint8_t>(parse_hex(field(line, 6))),
        static_cast<std::uint8_t>(parse_hex(field(line, 7))),
        static_cast<std::uint8_t>(parse_hex(field(line, 8)))});
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string trace;

inline void __fastcall render_region(
    void*, void*, std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height) noexcept {
  trace += "region:" + hex32(x) + ':' + hex32(y) + ':' + hex32(width) +
           ':' + hex32(height) + '/';
}

inline void __cdecl retain_frame() noexcept { trace += "frame+/"; }
inline void __cdecl release_frame() noexcept { trace += "frame-/"; }

inline void put_word(std::array<std::uint8_t, 0x54>& bytes,
                     std::size_t offset, std::uint32_t value) {
  std::memcpy(bytes.data() + offset, &value, sizeof(value));
}

inline std::uint32_t get_word(const std::array<std::uint8_t, 0x54>& bytes,
                              std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, bytes.data() + offset, sizeof(value));
  return value;
}

inline void put_byte(std::array<std::uint8_t, 0x54>& bytes,
                     std::size_t offset, std::uint8_t value) {
  bytes[offset] = value;
}

inline std::string run(const Vector& vector) {
  trace.clear();
  std::array<std::uint8_t, 0x54> object{};
  put_word(object, 0x14, vector.field_14);
  put_word(object, 0x18, vector.field_18);
  put_byte(object, 0x44, vector.x);
  put_byte(object, 0x45, vector.y);
  put_byte(object, 0x46, vector.width);
  put_byte(object, 0x47, vector.height);
  put_word(object, 0x50, vector.field_50);

  map_camera_region_dependencies() = {
      &render_region, &retain_frame, &release_frame};
  if (vector.operation == 0U) {
    refresh_map_region_453b13(object.data(), nullptr);
  } else if (vector.operation == 1U) {
    refresh_map_subregion_453b48(
        object.data(), nullptr, vector.x, vector.y, vector.width,
        vector.height);
  } else {
    refresh_map_state_453e32(object.data(), nullptr);
  }
  reset_map_camera_region_dependencies();

  return "name=" + vector.name + " trace=" + trace + " fields=" +
         hex32(get_word(object, 0x50));
}

}  // namespace map_state_refresh_test_support
