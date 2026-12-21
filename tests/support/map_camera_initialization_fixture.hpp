#pragma once

#include <caocao/native/map_camera_initialization.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace map_camera_initialization_test_support {

struct Vector {
  std::string name;
  std::uint8_t width;
  std::uint8_t height;
  std::uint32_t origin2c;
  std::uint32_t origin30;
  std::uint32_t field3c;
  std::uint32_t field40;
  std::uint32_t extent14;
  std::uint32_t extent18;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 9> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    result.push_back({
        text[0], static_cast<std::uint8_t>(parse_hex(text[1])),
        static_cast<std::uint8_t>(parse_hex(text[2])),
        parse_hex(text[3]), parse_hex(text[4]), parse_hex(text[5]),
        parse_hex(text[6]), parse_hex(text[7]), parse_hex(text[8])});
  }
  return result;
}

namespace detail {

inline const Vector* current = nullptr;
inline std::array<std::uint8_t, 0x1B86> object{};
inline std::string hook_events;

inline std::uint32_t load_u32(const void* data, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(data) + offset,
              sizeof(value));
  return value;
}

inline void store_u32(void* data, std::size_t offset, std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(data) + offset, &value,
              sizeof(value));
}

inline std::uint8_t map_width() noexcept {
  detail::hook_events += 'w';
  return current->width;
}

inline std::uint8_t map_height() noexcept {
  detail::hook_events += 'h';
  return current->height;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::hex << std::setfill('0') << std::setw(8)
         << value;
  return output.str();
}

inline std::uint32_t crc32(const std::uint8_t* data, std::size_t size) {
  std::uint32_t crc = 0xFFFFFFFFU;
  for (std::size_t index = 0; index < size; ++index) {
    crc ^= data[index];
    for (unsigned bit = 0; bit < 8; ++bit) {
      crc = (crc >> 1U) ^
          (0xEDB88320U & (0U - static_cast<std::uint32_t>(crc & 1U)));
    }
  }
  return ~crc;
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::current = &vector;
  detail::hook_events.clear();
  detail::object.fill(0xA5U);
  detail::store_u32(detail::object.data(), 0x2C, vector.origin2c);
  detail::store_u32(detail::object.data(), 0x30, vector.origin30);
  caocao::native::MapCameraStateInitializationDependencies hooks{
      &detail::map_width, &detail::map_height};
  caocao::native::initialize_map_camera_451ab5_with_dependencies(
      detail::object.data(), nullptr, vector.field3c, vector.field40,
      vector.extent14, vector.extent18, hooks);
  detail::current = nullptr;

  std::ostringstream output;
  output << vector.name << '\t'
         << detail::hex8(detail::load_u32(detail::object.data(), 0x24))
         << '\t'
         << detail::hex8(detail::load_u32(detail::object.data(), 0x28))
         << '\t'
         << detail::hex8(detail::load_u32(detail::object.data(), 0x34))
         << '\t'
         << detail::hex8(detail::load_u32(detail::object.data(), 0x38))
         << '\t'
         << detail::hex8(detail::object[0x1B85])
         << '\t'
         << detail::hex8(detail::crc32(detail::object.data(),
                                      detail::object.size()))
         << '\t' << detail::hook_events;
  return output.str();
}

}  // namespace map_camera_initialization_test_support
