#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_camera.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace map_viewport_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::string kind;
  std::uint32_t saved_flag{0};
  std::uint32_t existing_left{0};
  std::uint32_t existing_top{0};
  std::uint32_t existing_right{0};
  std::uint32_t existing_bottom{0};
  std::int32_t camera_origin_x{0};
  std::int32_t camera_origin_y{0};
  std::int32_t camera_extent_x{0};
  std::int32_t camera_extent_y{0};
  std::int32_t left{0};
  std::int32_t top{0};
  std::int32_t right{0};
  std::int32_t bottom{0};
  std::int32_t restore{0};
  std::uint32_t visible{0};
  std::uint32_t container_base{0};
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
        field(line, 0), field(line, 1), parse_hex(field(line, 2)),
        parse_hex(field(line, 3)), parse_hex(field(line, 4)),
        parse_hex(field(line, 5)), parse_hex(field(line, 6)),
        static_cast<std::int32_t>(parse_hex(field(line, 7))),
        static_cast<std::int32_t>(parse_hex(field(line, 8))),
        static_cast<std::int32_t>(parse_hex(field(line, 9))),
        static_cast<std::int32_t>(parse_hex(field(line, 10))),
        static_cast<std::int32_t>(parse_hex(field(line, 11))),
        static_cast<std::int32_t>(parse_hex(field(line, 12))),
        static_cast<std::int32_t>(parse_hex(field(line, 13))),
        static_cast<std::int32_t>(parse_hex(field(line, 14))),
        static_cast<std::int32_t>(parse_hex(field(line, 15))),
        parse_hex(field(line, 16)), parse_hex(field(line, 17))});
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

inline void append_hex(std::uint32_t value) { trace += hex32(value); }

inline void __cdecl select_surface(std::int32_t surface) noexcept {
  trace += "surface/";
  append_hex(static_cast<std::uint32_t>(surface));
  trace += '/';
}

inline void __cdecl set_surface_mode(std::uint32_t mode) noexcept {
  trace += "mode/";
  append_hex(mode);
  trace += '/';
}

inline std::int32_t __stdcall is_window_visible(void*) noexcept {
  trace += "visible/";
  return static_cast<std::int32_t>(current->visible);
}

inline void __cdecl retain_frame() noexcept { trace += "frame+/"; }
inline void __cdecl release_frame() noexcept { trace += "frame-/"; }

inline void __cdecl configure_surface(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  trace += "configure/";
  append_hex(first);
  trace += ':';
  append_hex(second);
  trace += ':';
  append_hex(third);
  trace += '/';
}

inline std::uint8_t* __fastcall lookup_container(
    void*, void*, std::uint32_t offset, std::uint32_t second,
    std::uint32_t count) noexcept {
  trace += "lookup/";
  append_hex(offset);
  trace += ':';
  append_hex(second);
  trace += ':';
  append_hex(count);
  trace += '/';
  return reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(current->container_base));
}

inline void append_pixel(
    const char* name, std::int32_t x, std::int32_t y,
    std::uint32_t width, std::int32_t height,
    const std::uint8_t* bitmap) noexcept {
  trace += name;
  trace += '/';
  append_hex(static_cast<std::uint32_t>(x));
  trace += ':';
  append_hex(static_cast<std::uint32_t>(y));
  trace += ':';
  append_hex(width);
  trace += ':';
  append_hex(static_cast<std::uint32_t>(height));
  trace += ':';
  append_hex(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(bitmap)));
  trace += '/';
}

inline void __cdecl capture_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  append_pixel("capture", x, y, width, height, bitmap);
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  append_pixel("bitmap", x, y, width, height, bitmap);
}

inline void __cdecl draw_rectangle(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t mode) noexcept {
  trace += "rectangle/";
  append_hex(static_cast<std::uint32_t>(left));
  trace += ':';
  append_hex(static_cast<std::uint32_t>(top));
  trace += ':';
  append_hex(static_cast<std::uint32_t>(right));
  trace += ':';
  append_hex(static_cast<std::uint32_t>(bottom));
  trace += ':';
  append_hex(static_cast<std::uint32_t>(mode));
  trace += '/';
}

template <std::size_t Size>
inline void put_word(std::array<std::uint8_t, Size>& bytes,
                     std::size_t offset, std::uint32_t value) {
  std::memcpy(bytes.data() + offset, &value, sizeof(value));
}

template <std::size_t Size>
inline std::uint32_t get_word(const std::array<std::uint8_t, Size>& bytes,
                              std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, bytes.data() + offset, sizeof(value));
  return value;
}

template <std::size_t Size>
inline void put_byte(std::array<std::uint8_t, Size>& bytes,
                     std::size_t offset, std::uint8_t value) {
  bytes[offset] = value;
}

inline void prepare_state(const Vector& vector) {
  current = &vector;
  trace.clear();
  WindowLayoutSnapshot camera{};
  put_word(camera.rectangle_4b4250, 0x04,
           static_cast<std::uint32_t>(vector.camera_origin_x));
  put_word(camera.rectangle_4b4250, 0x08,
           static_cast<std::uint32_t>(vector.camera_origin_y));
  put_word(camera.rectangle_4b4250, 0x14,
           static_cast<std::uint32_t>(vector.camera_extent_x));
  put_word(camera.rectangle_4b4250, 0x18,
           static_cast<std::uint32_t>(vector.camera_extent_y));
  set_window_layout_state(camera);
  map_camera_border_dependencies() = {
      &is_window_visible, &retain_frame, &release_frame,
      &configure_surface, &lookup_container, &capture_bitmap,
      &draw_rectangle, &draw_bitmap};
  map_camera_viewport_dependencies() = {
      &select_surface, &set_surface_mode, &draw_map_viewport_border_4611fa};
}

inline std::array<std::uint8_t, 0x520> initial_state(const Vector& vector) {
  std::array<std::uint8_t, 0x520> state{};
  put_byte(state, 0x508, 0x02U);
  put_byte(state, 0x509, 0x03U);
  put_word(state, 0x50C, vector.existing_left);
  put_word(state, 0x510, vector.existing_top);
  put_word(state, 0x514, vector.existing_right);
  put_word(state, 0x518, vector.existing_bottom);
  put_word(state, 0x51C, vector.saved_flag);
  return state;
}

inline std::string run(const Vector& vector) {
  prepare_state(vector);
  auto state = initial_state(vector);
  if (vector.kind == "viewport") {
    refresh_map_viewport_44a6db(state.data(), nullptr);
  } else {
    draw_map_viewport_border_4611fa(
        vector.left, vector.top, vector.right, vector.bottom, vector.restore);
  }
  reset_map_camera_border_dependencies();
  reset_map_camera_viewport_dependencies();
  std::ostringstream output;
  output << "name=" << vector.name << " trace=" << trace << " fields="
         << hex32(state[0x508]) << ':'
         << hex32(state[0x509]) << ':'
         << hex32(get_word(state, 0x50C)) << ':'
         << hex32(get_word(state, 0x510)) << ':'
         << hex32(get_word(state, 0x514)) << ':'
         << hex32(get_word(state, 0x518)) << ':'
         << hex32(get_word(state, 0x51C));
  return output.str();
}

}  // namespace map_viewport_test_support
