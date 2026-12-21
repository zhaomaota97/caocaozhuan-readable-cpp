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

namespace map_camera_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t window{0};
  std::uint32_t active_window{0};
  std::int32_t send_result{0};
  bool present{false};
  std::uint32_t state_flag{0};
  std::uint32_t wparam{0};
  std::uint32_t lparam{0};
  std::int32_t origin_x{0};
  std::int32_t origin_y{0};
  std::int32_t limit_x{0};
  std::int32_t limit_y{0};
  std::int32_t top_trim{0};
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
        static_cast<std::int32_t>(parse_hex(field(line, 3))),
        parse_hex(field(line, 4)) != 0U, parse_hex(field(line, 5)),
        parse_hex(field(line, 6)), parse_hex(field(line, 7)),
        static_cast<std::int32_t>(parse_hex(field(line, 8))),
        static_cast<std::int32_t>(parse_hex(field(line, 9))),
        static_cast<std::int32_t>(parse_hex(field(line, 10))),
        static_cast<std::int32_t>(parse_hex(field(line, 11))),
        static_cast<std::int32_t>(parse_hex(field(line, 12)))});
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

inline std::int32_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  trace += "send:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) +
           ':' + hex32(message) + ':' +
           hex32(static_cast<std::uint32_t>(wparam)) + ':' +
           hex32(static_cast<std::uint32_t>(lparam)) + '/';
  return current->send_result;
}

inline void __fastcall refresh_state(void* object, void*) noexcept {
  const auto address = object == window_layout_object_4b4250()
                           ? 0x004B4250U
                           : static_cast<std::uint32_t>(
                                 reinterpret_cast<std::uintptr_t>(object));
  trace += "refresh:" + hex32(address) + '/';
}

inline void __fastcall move_camera(
    void* object, void*, std::int32_t x, std::int32_t y,
    std::uint8_t mode) noexcept {
  const auto address = object == window_layout_object_4b4250()
                           ? 0x004B4250U
                           : static_cast<std::uint32_t>(
                                 reinterpret_cast<std::uintptr_t>(object));
  trace += "move:" + hex32(address) + ':' +
           hex32(static_cast<std::uint32_t>(x)) + ':' +
           hex32(static_cast<std::uint32_t>(y)) + ':' +
           hex32(mode) + '/';
}

inline std::int32_t __stdcall invalidate_rect(
    void* window, const void* rectangle, std::int32_t erase) noexcept {
  trace += "invalidate:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
           hex32(static_cast<std::uint32_t>(
               reinterpret_cast<std::uintptr_t>(rectangle))) + ':' +
           hex32(static_cast<std::uint32_t>(erase)) + '/';
  return 1;
}

inline std::int32_t __stdcall update_window(void* window) noexcept {
  trace += "update:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + '/';
  return 1;
}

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

  WindowLayoutSnapshot state{};
  put_word(state.rectangle_4b4250, 0x00, vector.present ? 1U : 0U);
  put_word(state.rectangle_4b4250, 0x04,
           static_cast<std::uint32_t>(vector.origin_x));
  put_word(state.rectangle_4b4250, 0x08,
           static_cast<std::uint32_t>(vector.origin_y));
  put_word(state.rectangle_4b4250, 0x34,
           static_cast<std::uint32_t>(vector.limit_x));
  put_word(state.rectangle_4b4250, 0x38,
           static_cast<std::uint32_t>(vector.limit_y));
  put_word(state.rectangle_4b4250, 0x40,
           static_cast<std::uint32_t>(vector.top_trim));
  put_word(state.rectangle_4b4250, 0x50, vector.state_flag);
  state.game_window_4b6a68 = 0x40000000U;
  state.size_window_4b6a8c = vector.active_window;
  set_window_layout_state(state);

  map_camera_size_dependencies() = {
      &send_message, &refresh_state, &move_camera,
      &invalidate_rect, &update_window};
  handle_window_size_message_47bf83(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.window)),
      vector.wparam, vector.lparam);
  reset_map_camera_size_dependencies();

  const auto actual = window_layout_snapshot().rectangle_4b4250;
  std::ostringstream output;
  output << "name=" << vector.name << " events=" << trace
         << " fields=" << hex32(get_word(actual, 0x00)) << ':'
         << hex32(get_word(actual, 0x04)) << ':'
         << hex32(get_word(actual, 0x08)) << ':'
         << hex32(get_word(actual, 0x14)) << ':'
         << hex32(get_word(actual, 0x18)) << ':'
         << hex32(get_word(actual, 0x34)) << ':'
         << hex32(get_word(actual, 0x38)) << ':'
         << hex32(get_word(actual, 0x40)) << ':'
         << hex32(get_word(actual, 0x50));
  return output.str();
}

}  // namespace map_camera_test_support
