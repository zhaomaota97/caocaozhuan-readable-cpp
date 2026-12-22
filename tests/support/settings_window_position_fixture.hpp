#pragma once

#include <caocao/native/settings_window_position.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace settings_window_position_test_support {

struct Vector {
  std::string name;
  std::uint32_t window{0};
  std::uint32_t parent{0};
  std::uint32_t left{0};
  std::uint32_t top{0};
  std::uint32_t right{0};
  std::uint32_t bottom{0};
  std::uint32_t desired_x{0};
  std::uint32_t desired_y{0};
  std::uint32_t screen_width{0};
  std::uint32_t screen_height{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string events;
};

inline Context*& active_context() {
  static Context* context = nullptr;
  return context;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline void* pointer(std::uint32_t value) {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

inline std::uint32_t __fastcall read_width(void*, void*) noexcept {
  return active_context()->vector->screen_width;
}

inline std::uint32_t __fastcall read_height(void*, void*) noexcept {
  return active_context()->vector->screen_height;
}

inline std::int32_t __stdcall get_rectangle(
    void* window,
    caocao::native::SettingsWindowRectangle* rectangle) noexcept {
  auto& current = *active_context();
  current.events += "get-rect:window=" + hex32(pointer_value(window)) + ';';
  rectangle->left = static_cast<std::int32_t>(current.vector->left);
  rectangle->top = static_cast<std::int32_t>(current.vector->top);
  rectangle->right = static_cast<std::int32_t>(current.vector->right);
  rectangle->bottom = static_cast<std::int32_t>(current.vector->bottom);
  return 1;
}

inline void* __stdcall get_parent(void* window) noexcept {
  auto& current = *active_context();
  current.events += "get-parent:window=" + hex32(pointer_value(window)) + ';';
  return pointer(current.vector->parent);
}

inline std::int32_t __stdcall client_to_screen(
    void* window, caocao::native::SettingsWindowPoint* point) noexcept {
  auto& current = *active_context();
  current.events += "client-to-screen:window=" + hex32(pointer_value(window)) +
      ":x=" + hex32(static_cast<std::uint32_t>(point->x)) + ":y=" +
      hex32(static_cast<std::uint32_t>(point->y)) + ';';
  return 1;
}

inline std::int32_t __stdcall set_window_position(
    void* window, void*, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  active_context()->events += "set-pos:window=" + hex32(pointer_value(window)) +
      ":x=" + hex32(static_cast<std::uint32_t>(x)) + ":y=" +
      hex32(static_cast<std::uint32_t>(y)) + ":width=" +
      hex32(static_cast<std::uint32_t>(width)) + ":height=" +
      hex32(static_cast<std::uint32_t>(height)) + ":flags=" +
      hex32(flags) + ';';
  return 1;
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes,
                           std::size_t count) noexcept {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline std::string run(const Vector& vector) {
  Context current{&vector, {}};
  active_context() = &current;
  alignas(8) std::array<std::uint8_t, 0x10> receiver{};
  receiver.fill(0xa5U);
  const auto window = static_cast<std::uintptr_t>(vector.window);
  std::memcpy(receiver.data(), &window, sizeof(window));
  std::memcpy(receiver.data() + 8, &vector.desired_x, sizeof(vector.desired_x));
  std::memcpy(receiver.data() + 12, &vector.desired_y,
              sizeof(vector.desired_y));

  using namespace caocao::native;
  settings_window_position_dependencies() = {
      &read_width,
      &read_height,
      &get_rectangle,
      &get_parent,
      &client_to_screen,
      &set_window_position,
  };
  position_settings_window(receiver.data(), nullptr);
  reset_settings_window_position_dependencies();
  active_context() = nullptr;

  return current.events + "state=" + hex32(
      fnv1a(receiver.data(), receiver.size()));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> result;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::string window;
    std::string parent;
    std::string left;
    std::string top;
    std::string right;
    std::string bottom;
    std::string desired_x;
    std::string desired_y;
    std::string screen_width;
    std::string screen_height;
    fields >> vector.name >> window >> parent >> left >> top >> right >>
        bottom >> desired_x >> desired_y >> screen_width >> screen_height;
    vector.window = parse_hex(window);
    vector.parent = parse_hex(parent);
    vector.left = parse_hex(left);
    vector.top = parse_hex(top);
    vector.right = parse_hex(right);
    vector.bottom = parse_hex(bottom);
    vector.desired_x = parse_hex(desired_x);
    vector.desired_y = parse_hex(desired_y);
    vector.screen_width = parse_hex(screen_width);
    vector.screen_height = parse_hex(screen_height);
    result.push_back(vector);
  }
  return result;
}

}  // namespace settings_window_position_test_support
