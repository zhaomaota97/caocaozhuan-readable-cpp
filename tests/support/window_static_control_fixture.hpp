#pragma once

#include <caocao/native/window_static_control.hpp>

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_static_control_test_support {

struct Vector {
  std::string name;
  std::uint32_t dc = 0;
  std::uint32_t window = 0;
  std::string class_name;
  std::int32_t style = 0;
  std::int32_t enabled = 0;
  std::uint32_t primary_color = 0;
  std::uint32_t secondary_color = 0;
  std::int32_t mode = 0;
  std::int32_t point[2]{};
  std::uint32_t point_valid = 0;
  std::uint32_t background_result = 0;
  std::uintptr_t send_zero = 0;
  std::uintptr_t send_three = 0;
  std::uintptr_t send_icon = 0;
  caocao::native::NativeControlRectangle rectangle{};
  std::int32_t bitmap_width = 0;
  std::int32_t bitmap_height = 0;
  std::uint32_t mask_bitmap = 0;
  std::uint32_t color_bitmap = 0;
  std::int32_t global_predicate = 0;
  std::uint32_t system_color = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t parse_hex(const std::string& value) {
  return value.empty()
             ? 0
             : static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::int32_t parse_i32(const std::string& value) {
  return static_cast<std::int32_t>(parse_hex(value));
}

inline std::string pointer_text(const void* pointer) {
  return hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer)));
}

inline std::string point_text(const std::int32_t* point) {
  if (point == nullptr) return "<null>";
  return hex32(static_cast<std::uint32_t>(point[0])) + ':' +
         hex32(static_cast<std::uint32_t>(point[1]));
}

inline std::string rectangle_text(
    const caocao::native::NativeControlRectangle* rectangle) {
  if (rectangle == nullptr) return "<null>";
  return hex32(static_cast<std::uint32_t>(rectangle->left)) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle->top)) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle->right)) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle->bottom));
}

inline std::string bytes_hex(const char* text, std::size_t count) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < count; ++index) {
    output << std::setw(2)
           << static_cast<unsigned>(
                  static_cast<unsigned char>(text[index]));
  }
  return output.str();
}

inline std::int32_t __stdcall get_window_long(
    void* window, std::int32_t index) noexcept {
  context().events += "getlong:" + pointer_text(window) + ':' +
      hex32(static_cast<std::uint32_t>(index)) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->style)) + ';';
  return context().vector->style;
}

inline std::int32_t __stdcall get_class_name(
    void* window, char* name, std::int32_t capacity) noexcept {
  const auto count = std::min<std::size_t>(
      context().vector->class_name.size(), static_cast<std::size_t>(capacity));
  if (name != nullptr && capacity > 0) {
    std::memcpy(name, context().vector->class_name.data(), count);
    if (count < static_cast<std::size_t>(capacity)) name[count] = '\0';
  }
  context().events += "class:" + pointer_text(window) + ':' +
      bytes_hex(name, count) + ':' +
      hex32(static_cast<std::uint32_t>(capacity)) + ';';
  return static_cast<std::int32_t>(count);
}

inline std::int32_t __cdecl compare_class_name(
    const char* left, const char* right) noexcept {
  const auto result = ::_stricmp(left, right);
  const auto normalized = result == 0 ? 0 : 1;
  context().events += "cmp:" + bytes_hex(left, std::strlen(left)) + ':' +
      bytes_hex(right, std::strlen(right)) + ':' +
      hex32(static_cast<std::uint32_t>(normalized)) + ';';
  return normalized;
}

inline std::int32_t __stdcall is_window_enabled(void* window) noexcept {
  context().events += "enabled:" + pointer_text(window) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->enabled)) + ';';
  return context().vector->enabled;
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t) noexcept {
  std::uintptr_t result = 0;
  if (wparam == 0) result = context().vector->send_zero;
  else if (wparam == 3) result = context().vector->send_three;
  else if (wparam == 1) result = context().vector->send_icon;
  context().events += "send:" + pointer_text(window) + ':' +
      hex32(message) + ':' + hex32(static_cast<std::uint32_t>(wparam)) + ':' +
      hex32(static_cast<std::uint32_t>(result)) + ';';
  return static_cast<std::intptr_t>(result);
}

inline std::uint32_t __cdecl draw_background(
    void* dc, void* window, std::uint32_t color, const std::int32_t* rectangle,
    std::int32_t mode, std::int32_t* point) noexcept {
  context().events += "background:" + pointer_text(dc) + ':' +
      pointer_text(window) + ':' + hex32(color) + ':' +
      rectangle_text(reinterpret_cast<const caocao::native::NativeControlRectangle*>(
          rectangle)) + ':' + hex32(static_cast<std::uint32_t>(mode)) + ':' +
      point_text(point) + ';';
  return context().vector->background_result;
}

inline void __cdecl draw_button(
    void* dc, void* window, std::uint32_t primary_color,
    std::uint32_t secondary_color, std::int32_t mode, void* parameters,
    std::int32_t* point) noexcept {
  context().events += "button:" + pointer_text(dc) + ':' +
      pointer_text(window) + ':' + hex32(primary_color) + ':' +
      hex32(secondary_color) + ':' + hex32(static_cast<std::uint32_t>(mode)) +
      ':' + point_text(static_cast<const std::int32_t*>(parameters)) + ':' +
      point_text(point) + ';';
}

inline std::int32_t __stdcall get_client_rectangle(
    void* window, caocao::native::NativeControlRectangle* rectangle) noexcept {
  if (rectangle != nullptr) *rectangle = context().vector->rectangle;
  context().events += "client:" + pointer_text(window) + ':' +
      rectangle_text(rectangle) + ';';
  return 1;
}

inline std::int32_t __stdcall get_icon_info(
    void* icon, caocao::native::NativeIconInfo* information) noexcept {
  if (information != nullptr) {
    information->icon = 1;
    information->hotspot_x = 0;
    information->hotspot_y = 0;
    information->mask_bitmap = reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(context().vector->mask_bitmap));
    information->color_bitmap = reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(context().vector->color_bitmap));
  }
  context().events += "iconinfo:" + pointer_text(icon) + ':' +
      hex32(context().vector->mask_bitmap) + ':' +
      hex32(context().vector->color_bitmap) + ';';
  return 1;
}

inline std::int32_t __stdcall get_object(
    void* object, std::int32_t size, void* output) noexcept {
  auto* const bitmap = static_cast<caocao::native::NativeBitmapHeader*>(output);
  if (bitmap != nullptr) {
    bitmap->type = 0;
    bitmap->width = context().vector->bitmap_width;
    bitmap->height = context().vector->bitmap_height;
    bitmap->width_bytes = 0;
    bitmap->planes = 1;
    bitmap->bits_per_pixel = 32;
    bitmap->bits = nullptr;
  }
  context().events += "object:" + pointer_text(object) + ':' +
      hex32(static_cast<std::uint32_t>(size)) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->bitmap_width)) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->bitmap_height)) + ';';
  return size;
}

inline std::int32_t __stdcall delete_object(void* object) noexcept {
  context().events += "delete:" + pointer_text(object) + ';';
  return 1;
}

inline std::int32_t __stdcall draw_state(
    void* dc, void* brush, void* callback, std::intptr_t data,
    std::uintptr_t data_parameter, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  context().events += "drawstate:" + pointer_text(dc) + ':' +
      pointer_text(brush) + ':' + pointer_text(callback) + ':' +
      hex32(static_cast<std::uint32_t>(data)) + ':' +
      hex32(static_cast<std::uint32_t>(data_parameter)) + ':' +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' + hex32(flags) + ';';
  return 1;
}

inline std::int32_t __stdcall draw_icon(
    void* dc, std::int32_t x, std::int32_t y, void* icon) noexcept {
  context().events += "drawicon:" + pointer_text(dc) + ':' +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + pointer_text(icon) + ';';
  return 1;
}

inline bool __fastcall global_predicate(const void* state) noexcept {
  context().events += "global:" + pointer_text(state) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->global_predicate)) +
      ';';
  return context().vector->global_predicate != 0;
}

inline std::uint32_t __stdcall get_system_color(std::int32_t index) noexcept {
  context().events += "sys:" + hex32(static_cast<std::uint32_t>(index)) + ':' +
      hex32(context().vector->system_color) + ';';
  return context().vector->system_color;
}

inline std::int32_t __cdecl draw_caption_text(
    void* dc, void* window, std::uint32_t format, std::uint32_t text_color,
    caocao::native::NativeControlRectangle* rectangle, void* parameters,
    std::int32_t shadow) noexcept {
  context().events += "caption:" + pointer_text(dc) + ':' +
      pointer_text(window) + ':' + hex32(format) + ':' + hex32(text_color) +
      ':' + rectangle_text(rectangle) + ':' + point_text(
          static_cast<const std::int32_t*>(parameters)) + ':' +
      hex32(static_cast<std::uint32_t>(shadow)) + ';';
  return 1;
}

inline void* __stdcall create_rectangle_region(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom) noexcept {
  constexpr auto region = std::uintptr_t{0x01020304U};
  context().events += "region:" +
      hex32(static_cast<std::uint32_t>(left)) + ':' +
      hex32(static_cast<std::uint32_t>(top)) + ':' +
      hex32(static_cast<std::uint32_t>(right)) + ':' +
      hex32(static_cast<std::uint32_t>(bottom)) + ':' +
      hex32(static_cast<std::uint32_t>(region)) + ';';
  return reinterpret_cast<void*>(region);
}

inline std::int32_t __stdcall select_clip_region(
    void* dc, void* region) noexcept {
  context().events += "clip:" + pointer_text(dc) + ':' +
      pointer_text(region) + ';';
  return 1;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open static-control vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("static-control vector file is empty");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> columns;
    std::size_t start = 0;
    while (true) {
      const auto tab = line.find('\t', start);
      columns.push_back(line.substr(start, tab == std::string::npos
                                              ? std::string::npos
                                              : tab - start));
      if (tab == std::string::npos) break;
      start = tab + 1;
    }
    if (columns.size() != 26U) {
      throw std::runtime_error("static-control vector has " +
                               std::to_string(columns.size()) +
                               " columns, expected 26");
    }
    Vector vector;
    vector.name = columns[0];
    vector.dc = parse_hex(columns[1]);
    vector.window = parse_hex(columns[2]);
    vector.class_name = columns[3];
    vector.style = parse_i32(columns[4]);
    vector.enabled = parse_i32(columns[5]);
    vector.primary_color = parse_hex(columns[6]);
    vector.secondary_color = parse_hex(columns[7]);
    vector.mode = parse_i32(columns[8]);
    vector.point[0] = parse_i32(columns[9]);
    vector.point[1] = parse_i32(columns[10]);
    vector.point_valid = parse_hex(columns[11]);
    vector.background_result = parse_hex(columns[12]);
    vector.send_zero = parse_hex(columns[13]);
    vector.send_three = parse_hex(columns[14]);
    vector.send_icon = parse_hex(columns[15]);
    vector.rectangle = {parse_i32(columns[16]), parse_i32(columns[17]),
                        parse_i32(columns[18]), parse_i32(columns[19])};
    vector.bitmap_width = parse_i32(columns[20]);
    vector.bitmap_height = parse_i32(columns[21]);
    vector.mask_bitmap = parse_hex(columns[22]);
    vector.color_bitmap = parse_hex(columns[23]);
    vector.global_predicate = parse_i32(columns[24]);
    vector.system_color = parse_hex(columns[25]);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("static-control vectors empty");
  return vectors;
}

inline void install_hooks() noexcept {
  auto& hooks = caocao::native::window_static_control_dependencies();
  hooks.get_window_long = &get_window_long;
  hooks.get_class_name = &get_class_name;
  hooks.compare_class_name = &compare_class_name;
  hooks.is_window_enabled = &is_window_enabled;
  hooks.send_message = &send_message;
  hooks.draw_background = &draw_background;
  hooks.draw_button = &draw_button;
  hooks.get_client_rectangle = &get_client_rectangle;
  hooks.get_icon_info = &get_icon_info;
  hooks.get_object = &get_object;
  hooks.delete_object = &delete_object;
  hooks.draw_state = &draw_state;
  hooks.draw_icon = &draw_icon;
  hooks.global_predicate = &global_predicate;
  hooks.get_system_color = &get_system_color;
  hooks.draw_caption_text = &draw_caption_text;
  hooks.create_rectangle_region = &create_rectangle_region;
  hooks.select_clip_region = &select_clip_region;
}

inline std::string run(Vector vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  install_hooks();
  auto* const point = vector.point_valid ? vector.point : nullptr;
  caocao::native::draw_window_styled_control_4715ba(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.dc)),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.window)),
      vector.primary_color, vector.secondary_color, vector.mode, point);
  return "name=" + vector.name + " events=" + current.events;
}

}  // namespace window_static_control_test_support
