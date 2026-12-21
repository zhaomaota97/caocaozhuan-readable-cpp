#pragma once

#include <caocao/native/event_scene_helpers.hpp>
#include <caocao/native/runtime_bridge_helpers.hpp>

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace event_scene_helpers_test_support {

struct Vector {
  std::string name;
  std::uint32_t function{0};
  std::uint32_t request{0};
  std::uint32_t center_x{0};
  std::uint32_t center_y{0};
  std::uint32_t load_result{0};
  std::uint32_t palette{0};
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
        field(line, 0), parse_hex(field(line, 1)), parse_hex(field(line, 2)),
        parse_hex(field(line, 3)), parse_hex(field(line, 4)),
        parse_hex(field(line, 5)), parse_hex(field(line, 6))});
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string bytes_hex(const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < count; ++index) {
    stream << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return stream.str();
}

inline const Vector* current = nullptr;
inline std::string events;

inline std::int32_t __cdecl format_mcall(
    char* output, std::uint32_t index) noexcept {
  events += "format:" + bytes_hex(
      reinterpret_cast<const std::uint8_t*>(output), 11) + ':' +
      hex32(index) + ':';
  const auto length = std::snprintf(output, 12, "MCALL%02u.E5", index);
  events += std::string(output) + ';';
  return length;
}

inline std::uint32_t __cdecl lookup_palette(
    void* container, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  events += "palette:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(container))) + ':' + hex32(offset) +
      ':' + hex32(first) + ':' + hex32(count) + ':' +
      hex32(current->palette) + ';';
  return current->palette;
}

inline std::uint32_t __fastcall load_scene(
    void* scene, void*, const char* path, std::uint32_t palette,
    std::uint32_t limit) noexcept {
  events += "scene:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(scene))) + ':' + path + ':' +
      hex32(palette) + ':' + hex32(limit) + ':' +
      hex32(current->load_result) + ';';
  return current->load_result;
}

inline void __fastcall render_event_scene(
    void* scene, void*, std::int32_t center_x,
    std::int32_t center_y) noexcept {
  events += "render:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(scene))) + ':' +
      hex32(static_cast<std::uint32_t>(center_x)) + ':' +
      hex32(static_cast<std::uint32_t>(center_y)) + ';';
}

inline void __fastcall set_deadline(void* timing, void*, std::uint32_t amount) noexcept {
  events += "deadline:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(timing))) + ':' + hex32(amount) + ';';
}

inline void __cdecl pump() noexcept {
  events += "pump;";
}

inline std::uint32_t __fastcall overview_unused(
    void*, void*, const std::uint8_t*) noexcept {
  return 0;
}

inline void install_dependencies() {
  caocao::native::event_scene_helper_dependencies() = {
      &format_mcall,
      &lookup_palette,
      &load_scene,
      &caocao::native::load_event_scene_4217ff,
      &caocao::native::present_scene_event_421879,
  };
  caocao::native::runtime_bridge_helper_dependencies() = {
      &render_event_scene,
      &set_deadline,
      &pump,
      &overview_unused,
  };
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  install_dependencies();
  std::uint32_t result = 0;
  switch (vector.function) {
    case 0x004217FFU:
      events += "entry:load:" + hex32(vector.request) + ';';
      result = caocao::native::load_event_scene_4217ff(
          nullptr, nullptr, vector.request);
      break;
    case 0x004218A9U:
      events += "entry:conditional:" + hex32(vector.request) + ':' +
                hex32(vector.center_x) + ':' + hex32(vector.center_y) + ';';
      caocao::native::conditional_event_scene_4218a9(
          nullptr, nullptr, static_cast<std::int32_t>(vector.center_x),
          static_cast<std::int32_t>(vector.center_y), vector.request);
      break;
    default:
      events += "invalid;";
      break;
  }
  caocao::native::reset_runtime_bridge_helper_dependencies();
  caocao::native::reset_event_scene_helper_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) + " events=" +
         events;
}

}  // namespace event_scene_helpers_test_support
