#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace map_camera_move_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t object_x{0};
  std::uint32_t object_y{0};
  std::uint32_t origin_x{0};
  std::uint32_t origin_y{0};
  std::int32_t x{0};
  std::int32_t y{0};
  std::uint8_t mode{0};
  std::uint8_t map_width{0};
  std::uint8_t map_height{0};
  bool visible{false};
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
        static_cast<std::int32_t>(parse_hex(field(line, 5))),
        static_cast<std::int32_t>(parse_hex(field(line, 6))),
        static_cast<std::uint8_t>(parse_hex(field(line, 7))),
        static_cast<std::uint8_t>(parse_hex(field(line, 8))),
        static_cast<std::uint8_t>(parse_hex(field(line, 9))),
        parse_hex(field(line, 10)) != 0U});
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
inline std::string trace;

inline std::int32_t __stdcall visible(void*) noexcept {
  trace += "visible/";
  return current->visible ? 1 : 0;
}

inline void __fastcall refresh_region(void*, void*) noexcept {
  trace += "region/";
}

inline void __fastcall refresh_viewport(void*, void*) noexcept {
  trace += "viewport/";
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

inline std::string run(const Vector& vector) {
  current = &vector;
  trace.clear();
  std::array<std::uint8_t, 0x54> object{};
  put_word(object, 0x04, vector.object_x);
  put_word(object, 0x08, vector.object_y);
  put_word(object, 0x14, vector.origin_x);
  put_word(object, 0x18, vector.origin_y);
  set_differential_global_value(
      0x004B422CU, static_cast<std::uint32_t>(vector.map_width) |
                       (static_cast<std::uint32_t>(vector.map_height) << 8U));
  set_popup_window_handle_4b5fd8(0x004B5FD8U);

  map_camera_move_dependencies() = {
      &visible, &refresh_region, &refresh_viewport,
      &retain_frame, &release_frame};
  move_map_camera_454b7e(
      object.data(), nullptr, vector.x, vector.y, vector.mode);
  reset_map_camera_move_dependencies();

  return "name=" + vector.name + " trace=" + trace + " fields=" +
         hex32(get_word(object, 0x04)) + ':' +
         hex32(get_word(object, 0x08));
}

}  // namespace map_camera_move_test_support
