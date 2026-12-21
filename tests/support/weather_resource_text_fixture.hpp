#pragma once

#include <caocao/native/weather_resource_text.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace weather_resource_text_test_support {

struct Vector {
  std::string name;
  std::uint32_t weather{0};
  std::uint32_t close_result{0};
  std::uint32_t destroy_result{0};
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
    if (line.empty()) continue;
    result.push_back({
        field(line, 0), parse_hex(field(line, 1)),
        parse_hex(field(line, 2)), parse_hex(field(line, 3))});
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline const Vector* current = nullptr;
inline std::string events;

inline void __fastcall initialize(void*, void*) noexcept {
  events += "init:object;";
}

inline void __fastcall open_resource(
    void*, void*, const char* path) noexcept {
  events += "open:object:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(path))) + ';';
}

inline std::uint32_t __cdecl lookup_palette(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  events += "lookup:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ':' + hex32(offset) +
      ':' + hex32(first_index) + ':' + hex32(count) + ';';
  return 0xCAFE1000U + current->weather;
}

inline std::uint32_t __fastcall weather_index(
    const void* receiver, void*) noexcept {
  events += "weather:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver))) + ':' +
      hex32(current->weather) + ';';
  return current->weather;
}

inline void __fastcall decode(
    void*, void*, std::int32_t index, std::uint8_t* output) noexcept {
  events += "decode:object:" + hex32(static_cast<std::uint32_t>(index)) +
            ':' + hex32(static_cast<std::uint32_t>(
                reinterpret_cast<std::uintptr_t>(output))) + ';';
}

inline std::uint32_t __fastcall close_resource(void*, void*) noexcept {
  events += "close:object:" + hex32(current->close_result) + ';';
  return current->close_result;
}

inline std::uint32_t __fastcall destroy_resource(void*, void*) noexcept {
  events += "destroy:object:" + hex32(current->destroy_result) + ';';
  return current->destroy_result;
}

inline void install_dependencies() {
  caocao::native::weather_resource_text_dependencies() = {
      &initialize,
      &open_resource,
      &lookup_palette,
      &weather_index,
      &decode,
      &close_resource,
      &destroy_resource,
  };
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  install_dependencies();
  auto* const receiver = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x00450000U));
  caocao::native::load_weather_resource_449ef0(receiver);
  caocao::native::reset_weather_resource_text_dependencies();
  return "name=" + vector.name + " events=" + events;
}

}  // namespace weather_resource_text_test_support
