#pragma once

#include <caocao/native/map_camera.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace map_cursor_resolve_test_support {

struct Vector {
  std::string name;
  std::uint32_t origin_x;
  std::uint32_t origin_y;
  std::uint32_t width;
  std::uint32_t height;
  std::uint8_t refresh_mode;
  std::uint8_t position_x;
  std::uint8_t position_y;
};

namespace detail {

inline const Vector* active = nullptr;
inline std::string events;

inline std::uint32_t parse_hex(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size()) {
    throw std::runtime_error("invalid hexadecimal value: " + text);
  }
  return static_cast<std::uint32_t>(value);
}

inline std::array<std::string, 8> split(const std::string& line) {
  std::array<std::string, 8> fields;
  std::size_t start = 0;
  for (auto& field : fields) {
    const auto end = line.find('\t', start);
    field = line.substr(
        start, end == std::string::npos ? std::string::npos : end - start);
    start = end == std::string::npos ? line.size() : end + 1U;
  }
  return fields;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vector file");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line);
    result.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]),
        static_cast<std::uint8_t>(parse_hex(fields[5])),
        static_cast<std::uint8_t>(parse_hex(fields[6])),
        static_cast<std::uint8_t>(parse_hex(fields[7])),
    });
  }
  return result;
}

inline std::uint8_t subtract(std::uint32_t first,
                             std::uint32_t second) noexcept {
  events += "sat:";
  events += std::to_string(first & 0xFFU);
  events += ':';
  events += std::to_string(second & 0xFFU);
  events += ',';
  return caocao::native::byte_saturating_subtract_47fad0(first, second);
}

inline void __fastcall refresh(
    void*, void*, std::uint8_t x, std::uint8_t y, std::uint8_t width,
    std::uint8_t height) noexcept {
  events += "refresh:";
  events += std::to_string(x);
  events += ':';
  events += std::to_string(y);
  events += ':';
  events += std::to_string(width);
  events += ':';
  events += std::to_string(height);
  events += ',';
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::hex << std::setfill('0')
         << std::setw(2) << (value & 0xFFU);
  return output.str();
}

inline void store_u32(void* object, std::size_t offset,
                      std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  detail::active = &vector;
  detail::events.clear();
  reset_map_camera_cursor_dependencies();
  auto& hooks = map_camera_cursor_dependencies();
  hooks.subtract_47fad0 = &detail::subtract;
  hooks.refresh_subregion_453b48 = &detail::refresh;

  std::array<std::uint8_t, 0x62> object{};
  object.fill(0xEEU);
  detail::store_u32(object.data(), 0x04U, vector.origin_x);
  detail::store_u32(object.data(), 0x08U, vector.origin_y);
  detail::store_u32(object.data(), 0x14U, vector.width);
  detail::store_u32(object.data(), 0x18U, vector.height);
  object[0x61U] = vector.refresh_mode;
  const std::array<std::uint8_t, 2> position{
      vector.position_x, vector.position_y};

  resolve_map_cursor_4544d3(object.data(), nullptr, position.data());
  const auto output = vector.name + '\t' + detail::hex8(object[0x54U]) +
      ':' + detail::hex8(object[0x55U]) + '\t' + detail::events;
  reset_map_camera_cursor_dependencies();
  detail::active = nullptr;
  return output;
}

inline std::vector<Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace map_cursor_resolve_test_support
