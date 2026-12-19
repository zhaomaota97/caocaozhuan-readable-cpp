#pragma once

#include <caocao/native/window_state.hpp>

#include <array>
#include <bit>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace cursor_position_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t active_window = 0;
  std::uint32_t game_window = 0;
  std::int32_t cursor_x = 0;
  std::int32_t cursor_y = 0;
  std::int32_t screen_dx = 0;
  std::int32_t screen_dy = 0;
};

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) throw std::runtime_error("cannot open vectors: " + path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    std::uint32_t cursor_x = 0;
    std::uint32_t cursor_y = 0;
    std::uint32_t screen_dx = 0;
    std::uint32_t screen_dy = 0;
    row >> vector.name >> std::hex >> vector.active_window >>
        vector.game_window >> cursor_x >> cursor_y >> screen_dx >> screen_dy;
    if (!row) throw std::runtime_error("malformed vector: " + line);
    vector.cursor_x = std::bit_cast<std::int32_t>(cursor_x);
    vector.cursor_y = std::bit_cast<std::int32_t>(cursor_y);
    vector.screen_dx = std::bit_cast<std::int32_t>(screen_dx);
    vector.screen_dy = std::bit_cast<std::int32_t>(screen_dy);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("vector file is empty");
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::string hex_bytes(const std::uint8_t* data, std::size_t size) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < size; ++index) {
    output << std::setw(2) << static_cast<unsigned>(data[index]);
  }
  return output.str();
}

namespace detail {

const Vector* active_vector = nullptr;
std::string events;

inline std::uint32_t word(std::int32_t value) {
  return std::bit_cast<std::uint32_t>(value);
}

inline void* __stdcall active_window() noexcept {
  events += "active:" + hex8(active_vector->active_window) + '/';
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(active_vector->active_window));
}

inline std::int32_t __stdcall cursor_position(void* point) noexcept {
  auto* output = static_cast<NativeWindowPoint*>(point);
  output->x = active_vector->cursor_x;
  output->y = active_vector->cursor_y;
  events += "cursor:" + hex8(word(output->x)) + ':' +
            hex8(word(output->y)) + '/';
  return 1;
}

inline std::int32_t __stdcall screen_to_client(
    void* window, void* point) noexcept {
  auto* output = static_cast<NativeWindowPoint*>(point);
  events += "screen:" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
            hex8(word(output->x)) + ':' + hex8(word(output->y)) + '/';
  output->x += active_vector->screen_dx;
  output->y += active_vector->screen_dy;
  return 1;
}

inline void install_callbacks() noexcept {
  set_get_active_window_entry(&active_window);
  set_get_cursor_position_entry(&cursor_position);
  set_screen_to_client_entry(&screen_to_client);
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::active_vector = &vector;
  detail::events.clear();
  detail::install_callbacks();
  CursorTrackerSnapshot state{};
  for (std::size_t index = 0; index < state.bytes_497fb0.size(); ++index) {
    state.bytes_497fb0[index] = static_cast<std::uint8_t>(0x40U + index * 7U);
  }
  auto* point = cursor_position_4261dd(
      state.bytes_497fb0.data(),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.game_window)));
  const auto offset = reinterpret_cast<std::uintptr_t>(point) -
      reinterpret_cast<std::uintptr_t>(state.bytes_497fb0.data());

  std::ostringstream output;
  output << "name=" << vector.name << " offset="
         << hex8(static_cast<std::uint32_t>(offset))
         << " point=" << hex8(detail::word(point->x)) << ':'
         << hex8(detail::word(point->y)) << " tracker="
         << hex_bytes(state.bytes_497fb0.data(), state.bytes_497fb0.size())
         << " events=" << detail::events;
  return output.str();
}

}  // namespace cursor_position_test_support
