#pragma once

#include <caocao/native/session_dialog_procedure.hpp>
#include <caocao/native/window_client_rectangle.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace session_dialog_layout_initialization_test_support {

struct Vector {
  std::string name;
  std::uint32_t window;
  std::uint32_t first_window;
  std::uint32_t second_window;
  std::uint32_t third_window;
  std::int32_t primary_width;
  std::int32_t primary_height;
  std::int32_t secondary_width;
  std::int32_t secondary_height;
  std::int32_t third_width;
  std::int32_t third_height;
  std::int32_t dialog_bottom;
  std::int32_t list_top;
  std::int32_t list_bottom;
  std::int32_t list_right;
  std::int32_t primary_left;
  std::int32_t primary_top;
  std::int32_t primary_right;
  std::int32_t primary_bottom;
  std::int32_t third_left;
  std::int32_t third_top;
  std::int32_t third_right;
  std::int32_t third_bottom;
  std::uint32_t item_count;
  std::uint32_t selected_count;
  bool first_parent_ok;
  bool second_parent_ok;
  bool open_ok;
};

struct State {
  const Vector* vector{nullptr};
  std::string events;
  std::array<std::uint8_t, 0x120> session{};
  std::array<std::uint8_t, 0x104> resource{};
  std::vector<std::uint8_t> container = std::vector<std::uint8_t>(0x0C0000U);
};

inline State* current = nullptr;

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::strtoul(text.c_str(), nullptr, 16));
}

inline std::int32_t parse_i32(const std::string& text) {
  return static_cast<std::int32_t>(parse_hex(text));
}

inline std::string hex8(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string result(8, '0');
  for (std::size_t index = 0; index < result.size(); ++index) {
    result[result.size() - 1U - index] = digits[value & 0x0FU];
    value >>= 4U;
  }
  return result;
}

inline std::string decimal(std::int32_t value) {
  return std::to_string(value);
}

inline std::string value(const void* pointer) {
  return hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer)));
}

inline std::string buffer_offset(const void* pointer) {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
  const auto container_base = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(current->container.data()));
  if (address >= container_base &&
      address < container_base + current->container.size()) {
    return hex8(address - container_base);
  }
  return hex8(0U);
}

inline void event(const std::string& text) {
  if (!current->events.empty()) current->events.push_back('|');
  current->events += text;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error(path);
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 28> fields{};
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      fields[index] = line.substr(
          start, separator == std::string::npos
                     ? std::string::npos : separator - start);
      start = separator == std::string::npos ? line.size() : separator + 1U;
    }
    result.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_i32(fields[5]),
        parse_i32(fields[6]), parse_i32(fields[7]), parse_i32(fields[8]),
        parse_i32(fields[9]), parse_i32(fields[10]), parse_i32(fields[11]),
        parse_i32(fields[12]), parse_i32(fields[13]), parse_i32(fields[14]),
        parse_i32(fields[15]), parse_i32(fields[16]), parse_i32(fields[17]),
        parse_i32(fields[18]), parse_i32(fields[19]), parse_i32(fields[20]),
        parse_i32(fields[21]), parse_i32(fields[22]), parse_hex(fields[23]),
        parse_hex(fields[24]), parse_hex(fields[25]) != 0U,
        parse_hex(fields[26]) != 0U, parse_hex(fields[27]) != 0U});
  }
  return result;
}

inline void* fixed_pointer(std::uintptr_t address) noexcept {
  switch (address) {
    case 0x004B5FE8U:
      return reinterpret_cast<void*>(current->vector->first_window);
    case 0x004B5FECU:
      return reinterpret_cast<void*>(current->vector->second_window);
    case 0x004B600CU:
      return reinterpret_cast<void*>(current->vector->third_window);
    case 0x004B5E84U:
      return current->session.data();
    default:
      std::abort();
  }
}

inline void* fixed_address(std::uintptr_t address) noexcept {
  if (address == 0x004AAB80U) return current->container.data();
  std::abort();
}

inline std::uint32_t fixed_u32(std::uintptr_t address) noexcept {
  switch (address) {
    case 0x00486858U:
      return static_cast<std::uint32_t>(current->vector->primary_width);
    case 0x0048685CU:
      return static_cast<std::uint32_t>(current->vector->primary_height);
    case 0x00486868U:
      return static_cast<std::uint32_t>(current->vector->secondary_width);
    case 0x0048686CU:
      return static_cast<std::uint32_t>(current->vector->secondary_height);
    case 0x004868E8U:
      return static_cast<std::uint32_t>(current->vector->third_width);
    case 0x004868ECU:
      return static_cast<std::uint32_t>(current->vector->third_height);
    default:
      std::abort();
  }
}

inline int __stdcall show_window(void* window, int command) noexcept {
  event("H" + value(window) + ',' + std::to_string(command));
  return 1;
}

inline int __stdcall get_client_rectangle(
    void* window, void* rectangle_pointer) noexcept {
  auto* const rectangle = static_cast<RECT*>(rectangle_pointer);
  const auto handle = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
  if (handle == 0x4000056CU) {
    *rectangle = {0, current->vector->list_top,
                  current->vector->list_right,
                  current->vector->list_bottom};
  } else if (handle == 0x40000441U) {
    *rectangle = {0, 1, current->vector->secondary_width,
                  current->vector->secondary_height};
  } else if (handle == current->vector->window) {
    *rectangle = {0, 0, 800, current->vector->dialog_bottom};
  } else {
    std::abort();
  }
  event("R" + value(window) + ',' + decimal(rectangle->left) + ',' +
        decimal(rectangle->top) + ',' + decimal(rectangle->right) + ',' +
        decimal(rectangle->bottom));
  return 1;
}

inline void* __stdcall get_dialog_item(void* dialog, int control) noexcept {
  auto* const result = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x40000000U + control));
  event("D" + value(dialog) + ',' + hex8(control) + ',' + value(result));
  return result;
}

inline std::int32_t __cdecl get_parent_rectangle(
    void* window, void* rectangle_pointer) noexcept {
  auto* const rectangle = static_cast<
      caocao::native::NativeClientRectangle*>(rectangle_pointer);
  const auto control = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window)) & 0xFFFFU;
  if (control == 0x43FU) {
    *rectangle = {current->vector->primary_left, current->vector->primary_top,
                  current->vector->primary_right,
                  current->vector->primary_bottom};
  } else if (control == 0x434U) {
    *rectangle = {current->vector->third_left, current->vector->third_top,
                  current->vector->third_right,
                  current->vector->third_bottom};
  } else {
    std::abort();
  }
  event("P" + value(window) + ',' + decimal(rectangle->left) + ',' +
        decimal(rectangle->top) + ',' + decimal(rectangle->right) + ',' +
        decimal(rectangle->bottom));
  return 1;
}

inline int __stdcall move_window(
    void* window, int x, int y, int width, int height,
    int repaint) noexcept {
  event("M" + value(window) + ',' + std::to_string(x) + ',' +
        std::to_string(y) + ',' + std::to_string(width) + ',' +
        std::to_string(height) + ',' + std::to_string(repaint));
  return 1;
}

inline void* __stdcall set_parent(void* child, void* parent) noexcept {
  event("T" + value(child) + ',' + value(parent));
  const auto child_value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(child));
  if (child_value == current->vector->first_window) {
    return current->vector->first_parent_ok
               ? reinterpret_cast<void*>(0x1234U) : nullptr;
  }
  if (child_value == current->vector->second_window) {
    return current->vector->second_parent_ok
               ? reinterpret_cast<void*>(0x1234U) : nullptr;
  }
  return nullptr;
}

inline int __stdcall message_box(
    void* window, const char* text, const char* caption,
    std::uint32_t type) noexcept {
  event("B" + value(window) + ',' + value(text) + ',' + value(caption) + ',' +
        hex8(type));
  return 1;
}

inline int __stdcall set_window_position(
    void* window, void* insert_after, int x, int y, int width, int height,
    std::uint32_t flags) noexcept {
  event("W" + value(window) + ',' + value(insert_after) + ',' +
        std::to_string(x) + ',' + std::to_string(y) + ',' +
        std::to_string(width) + ',' + std::to_string(height) + ',' +
        hex8(flags));
  return 1;
}

inline void __cdecl select_surface(std::int32_t surface) noexcept {
  event("S" + std::to_string(surface));
}

inline void __cdecl set_surface_mode(std::uint32_t mode) noexcept {
  event("O" + hex8(mode));
}

inline void __cdecl configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  event("C" + hex8(state) + ',' + hex8(color) + ',' + hex8(tail_color));
}

inline void* __cdecl initialize_resource(void* resource) noexcept {
  *static_cast<std::uint32_t*>(resource) = 0U;
  event("I" + buffer_offset(resource));
  return resource;
}

inline bool __cdecl open_resource(void* resource, const char* path) noexcept {
  (void)path;
  event("Q" + buffer_offset(resource) + ",U_SELECT.E5");
  return current->vector->open_ok;
}

inline std::uint32_t __cdecl get_container_extent(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  event("E" + buffer_offset(object) + ',' + hex8(offset) + ',' +
        hex8(first_index) + ',' + hex8(count));
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(current->container.data()) + offset);
}

inline std::uint32_t __cdecl decode_resource(
    void* resource, std::int32_t index, std::uint8_t* output) noexcept {
  event("X" + buffer_offset(resource) + ',' + std::to_string(index) + ',' +
        buffer_offset(output));
  return 0x100U;
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  event("G" + std::to_string(x) + ',' + std::to_string(y) + ',' +
        std::to_string(width) + ',' + std::to_string(height) + ',' +
        buffer_offset(bitmap));
}

inline std::uint32_t __fastcall close_resource(void* resource) noexcept {
  event("K" + buffer_offset(resource));
  return 1;
}

inline std::uint32_t __fastcall release_resource(void* resource) noexcept {
  event("Z" + buffer_offset(resource));
  return 1;
}

inline void put_u32(void* object, std::size_t offset,
                    std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset,
              &value, sizeof(value));
}

inline std::string run(const Vector& vector) {
  State state;
  current = &state;
  state.vector = &vector;
  put_u32(state.session.data(), 0x10CU, vector.item_count);
  put_u32(state.session.data(), 0x110U, vector.selected_count);

  caocao::native::reset_session_dialog_layout_dependencies();
  auto& hooks = caocao::native::session_dialog_layout_dependencies();
  hooks.get_fixed_pointer = &fixed_pointer;
  hooks.get_fixed_address = &fixed_address;
  hooks.get_fixed_u32 = &fixed_u32;
  hooks.show_window = &show_window;
  hooks.get_client_rectangle = &get_client_rectangle;
  hooks.get_dialog_item = &get_dialog_item;
  hooks.get_parent_rectangle = &get_parent_rectangle;
  hooks.move_window = &move_window;
  hooks.set_parent = &set_parent;
  hooks.message_box = &message_box;
  hooks.set_window_position = &set_window_position;
  hooks.select_surface = &select_surface;
  hooks.set_surface_mode = &set_surface_mode;
  hooks.configure_surface = &configure_surface;
  hooks.initialize_resource = &initialize_resource;
  hooks.open_resource = &open_resource;
  hooks.get_container_extent = &get_container_extent;
  hooks.decode_resource = &decode_resource;
  hooks.draw_bitmap = &draw_bitmap;
  hooks.close_resource = &close_resource;
  hooks.release_resource = &release_resource;

  caocao::native::initialize_session_dialog_layout(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.window)));
  caocao::native::reset_session_dialog_layout_dependencies();
  std::uint32_t resource_handle = 0;
  std::memcpy(&resource_handle, state.resource.data(), sizeof(resource_handle));
  const auto result = vector.name + '|' + state.events + "|V" +
      hex8(resource_handle);
  current = nullptr;
  return result;
}

}  // namespace session_dialog_layout_initialization_test_support
