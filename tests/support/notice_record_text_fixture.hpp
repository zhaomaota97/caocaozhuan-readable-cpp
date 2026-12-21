#pragma once

#include <caocao/native/notice_record_text.hpp>
#include <caocao/native/startup_notice_control.hpp>

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace notice_record_text_test_support {

struct Vector {
  std::string name;
  std::uint32_t selector{0};
};

inline std::uint32_t parse_hex(const std::string& value) {
  return value.empty()
             ? 0U
             : static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    const auto tab = line.find('\t');
    if (tab == std::string::npos) continue;
    result.push_back({line.substr(0, tab), parse_hex(line.substr(tab + 1))});
  }
  return result;
}

inline std::string hex8(std::uint8_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(2) << static_cast<unsigned>(value);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string bytes_hex(const std::uint8_t* bytes,
                             std::size_t count) {
  std::string result;
  for (std::size_t index = 0; index < count; ++index) {
    result += hex8(bytes[index]);
  }
  return result;
}

inline std::uint32_t checksum(const std::uint8_t* bytes,
                              std::size_t count) {
  std::uint32_t result = 0;
  for (std::size_t index = 0; index < count; ++index) {
    result = result * 33U + bytes[index];
  }
  return result;
}

inline const Vector* current = nullptr;
inline std::string events;

inline void __cdecl load_record(
    void* destination, std::uint32_t record_index) noexcept {
  events += "load:" + hex32(record_index) + ';';
  auto* const bytes = static_cast<std::uint8_t*>(destination);
  for (std::size_t index = 0; index < 200U; ++index) {
    bytes[index] = static_cast<std::uint8_t>(
        record_index * 37U + index * 11U);
  }
  bytes[200] = 0;
}

inline void* __cdecl move_bytes(
    void* destination, const void* source,
    std::uint32_t byte_count) noexcept {
  const auto* const source_bytes = static_cast<const std::uint8_t*>(source);
  events += "move:004b0758:" + hex32(byte_count) + ':' +
            hex32(checksum(source_bytes, byte_count)) + ';';
  return std::memmove(destination, source, byte_count);
}

inline void install_dependencies() {
  caocao::native::notice_record_text_dependencies() = {
      &load_record,
      &move_bytes,
  };
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  auto& buffer = caocao::native::notice_text_buffer_4b0758();
  std::fill(buffer.begin(), buffer.end(), static_cast<char>(0x5A));
  install_dependencies();
  const auto selector = static_cast<std::uint8_t>(vector.selector);
  caocao::native::set_notice_text_from_record_449e52(&selector);
  caocao::native::reset_notice_record_text_dependencies();
  return "name=" + vector.name + " events=" + events + "buffer=" +
         bytes_hex(reinterpret_cast<const std::uint8_t*>(buffer.data()),
                   buffer.size());
}

}  // namespace notice_record_text_test_support
