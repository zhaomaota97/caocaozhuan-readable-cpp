#pragma once

#include <caocao/native/window_client_rectangle.hpp>

#include <bit>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_client_rectangle_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t window = 0;
  std::uint32_t parent = 0;
  std::int32_t client_to_screen_result = 0;
  std::int32_t client_to_screen_x = 0;
  std::int32_t client_to_screen_y = 0;
  std::int32_t screen_to_client_result = 0;
  std::int32_t screen_to_client_x = 0;
  std::int32_t screen_to_client_y = 0;
  std::int32_t get_client_rect_result = 0;
  NativeClientRectangle rectangle{};
};

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::int32_t parse_signed(const std::string& text) {
  return std::bit_cast<std::int32_t>(parse_word(text));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open client rectangle vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
      const auto tab = line.find('\t', start);
      fields.push_back(line.substr(start, tab == std::string::npos
                                              ? std::string::npos
                                              : tab - start));
      if (tab == std::string::npos) break;
      start = tab + 1;
    }
    if (fields.size() != 14U) {
      throw std::runtime_error("malformed client rectangle vector");
    }
    vectors.push_back({
        fields[0], parse_word(fields[1]), parse_word(fields[2]),
        parse_signed(fields[3]), parse_signed(fields[4]),
        parse_signed(fields[5]), parse_signed(fields[6]),
        parse_signed(fields[7]), parse_signed(fields[8]),
        parse_signed(fields[9]),
        {parse_signed(fields[10]), parse_signed(fields[11]),
         parse_signed(fields[12]), parse_signed(fields[13])},
    });
  }
  return vectors;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::string hex_signed(std::int32_t value) {
  return hex32(std::bit_cast<std::uint32_t>(value));
}

namespace detail {

const Vector* active = nullptr;
std::string events;

inline void* __stdcall get_parent(void* window) noexcept {
  events += "parent:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + "->" +
      hex32(active->parent) + '/';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(active->parent));
}

inline void append_point(const NativeClientPoint& point) {
  events += hex_signed(point.x) + ':' + hex_signed(point.y) + '/';
}

inline std::int32_t __stdcall client_to_screen(
    void* window, NativeClientPoint* point) noexcept {
  events += "client:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':';
  append_point(*point);
  point->x += active->client_to_screen_x;
  point->y += active->client_to_screen_y;
  return active->client_to_screen_result;
}

inline std::int32_t __stdcall screen_to_client(
    void* window, NativeClientPoint* point) noexcept {
  events += "screen:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':';
  append_point(*point);
  point->x += active->screen_to_client_x;
  point->y += active->screen_to_client_y;
  return active->screen_to_client_result;
}

inline std::int32_t __stdcall get_client_rect(
    void* window, NativeClientRectangle* rectangle) noexcept {
  *rectangle = active->rectangle;
  events += "rect:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex_signed(rectangle->left) + ':' + hex_signed(rectangle->top) + ':' +
      hex_signed(rectangle->right) + ':' + hex_signed(rectangle->bottom) + '/';
  return active->get_client_rect_result;
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::active = &vector;
  detail::events.clear();
  auto& hooks = window_client_rectangle_dependencies();
  hooks.get_parent = &detail::get_parent;
  hooks.client_to_screen = &detail::client_to_screen;
  hooks.screen_to_client = &detail::screen_to_client;
  hooks.get_client_rectangle = &detail::get_client_rect;
  NativeClientRectangle rectangle{};
  const auto result = get_client_rectangle_in_parent_461b6a(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.window)),
      &rectangle);
  reset_window_client_rectangle_dependencies();
  return "name=" + vector.name + " result=" + hex_signed(result) +
      " rect=" + hex_signed(rectangle.left) + ':' +
      hex_signed(rectangle.top) + ':' + hex_signed(rectangle.right) + ':' +
      hex_signed(rectangle.bottom) + " events=" + detail::events;
}

}  // namespace window_client_rectangle_test_support
