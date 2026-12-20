#pragma once

#include <caocao/native/window_paint_runtime.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_paint_runtime_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t dc = 0;
  std::uint32_t window = 0;
  std::uint32_t color = 0;
  std::array<std::int32_t, 4> rectangle{};
  std::uint32_t rectangle_valid = 0;
  std::array<std::int32_t, 2> point{};
  std::uint32_t point_valid = 0;
  std::int32_t mode = 0;
  std::uint32_t system_color = 0;
  std::uint8_t initial_flags = 0;
  std::uint32_t window_style = 0;
  std::uint32_t parent_window = 0;
  std::uint32_t parent_style = 0;
  std::uint32_t root_window = 0;
  std::uint32_t root_style = 0;
  std::int32_t client_x = 0;
  std::int32_t client_y = 0;
  std::int32_t screen_x = 0;
  std::int32_t screen_y = 0;
  std::array<std::int32_t, 4> client_rectangle{};
  std::uint32_t draw_result = 0;
  std::uint32_t brush = 0;
  std::int32_t fill_result = 0;
  std::int32_t delete_result = 0;
  std::int32_t registration_result = 0;
  std::uint32_t region = 0;
  std::int32_t select_result = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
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

inline std::string hex8(std::uint8_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(2)
         << static_cast<unsigned int>(value);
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
  if (pointer == nullptr) return "<null>";
  if (pointer == caocao::native::window_paint_palette_object()) {
    return "<palette>";
  }
  if (pointer == caocao::native::window_paint_background_resource()) {
    return "<background>";
  }
  if (pointer == caocao::native::window_paint_border_resource()) {
    return "<border>";
  }
  return hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer)));
}

inline std::string rectangle_text(const std::int32_t* rectangle) {
  if (rectangle == nullptr) return "<null>";
  return hex32(static_cast<std::uint32_t>(rectangle[0])) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle[1])) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle[2])) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle[3]));
}

inline std::string point_text(const std::int32_t* point) {
  if (point == nullptr) return "<null>";
  return hex32(static_cast<std::uint32_t>(point[0])) + ':' +
         hex32(static_cast<std::uint32_t>(point[1]));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open window-paint vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("window-paint vector file is empty");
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
    if (columns.size() != 36U) {
      throw std::runtime_error("window-paint vector has " +
                               std::to_string(columns.size()) +
                               " columns, expected 36");
    }
    Vector vector;
    vector.name = columns[0];
    vector.operation = parse_hex(columns[1]);
    vector.dc = parse_hex(columns[2]);
    vector.window = parse_hex(columns[3]);
    vector.color = parse_hex(columns[4]);
    vector.rectangle = {parse_i32(columns[5]), parse_i32(columns[6]),
                        parse_i32(columns[7]), parse_i32(columns[8])};
    vector.rectangle_valid = parse_hex(columns[9]);
    vector.point = {parse_i32(columns[10]), parse_i32(columns[11])};
    vector.point_valid = parse_hex(columns[12]);
    vector.mode = parse_i32(columns[13]);
    vector.system_color = parse_hex(columns[14]);
    vector.initial_flags = static_cast<std::uint8_t>(
        parse_hex(columns[15]));
    vector.window_style = parse_hex(columns[16]);
    vector.parent_window = parse_hex(columns[17]);
    vector.parent_style = parse_hex(columns[18]);
    vector.root_window = parse_hex(columns[19]);
    vector.root_style = parse_hex(columns[20]);
    vector.client_x = parse_i32(columns[21]);
    vector.client_y = parse_i32(columns[22]);
    vector.screen_x = parse_i32(columns[23]);
    vector.screen_y = parse_i32(columns[24]);
    vector.client_rectangle = {
        parse_i32(columns[25]), parse_i32(columns[26]),
        parse_i32(columns[27]), parse_i32(columns[28])};
    vector.draw_result = parse_hex(columns[29]);
    vector.brush = parse_hex(columns[30]);
    vector.fill_result = parse_i32(columns[31]);
    vector.delete_result = parse_i32(columns[32]);
    vector.registration_result = parse_i32(columns[33]);
    vector.region = parse_hex(columns[34]);
    vector.select_result = parse_i32(columns[35]);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("window-paint vectors are empty");
  return vectors;
}

inline void __cdecl record_palette(
    void* palette, void* device_context, std::int32_t foreground) noexcept {
  context().trace += "palette=" + pointer_text(palette) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(foreground)) + ';';
}

inline std::uint32_t __stdcall record_window_long(
    void* window, std::int32_t index) noexcept {
  const auto handle = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
  std::uint32_t style = 0;
  if (handle == context().vector->window) {
    style = context().vector->window_style;
  } else if (handle == context().vector->parent_window) {
    style = context().vector->parent_style;
  } else if (handle == context().vector->root_window) {
    style = context().vector->root_style;
  }
  context().trace += "windowlong=" + hex32(handle) + ':' +
      hex32(static_cast<std::uint32_t>(index)) + ':' + hex32(style) + ';';
  return style;
}

inline void* __stdcall record_parent(void* window) noexcept {
  const auto handle = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
  std::uint32_t parent = 0;
  if (handle == context().vector->window) {
    parent = context().vector->parent_window;
  } else if (handle == context().vector->parent_window) {
    parent = context().vector->root_window;
  }
  context().trace += "parent=" + hex32(handle) + ':' + hex32(parent) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(parent));
}

inline std::int32_t __stdcall record_client_to_screen(
    void* window, std::int32_t* point) noexcept {
  const auto old_x = point[0];
  const auto old_y = point[1];
  point[0] = context().vector->screen_x;
  point[1] = context().vector->screen_y;
  context().trace += "clienttoscreen=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(old_x)) + ':' +
      hex32(static_cast<std::uint32_t>(old_y)) + ':' +
      hex32(static_cast<std::uint32_t>(point[0])) + ':' +
      hex32(static_cast<std::uint32_t>(point[1])) + ';';
  return 1;
}

inline std::int32_t __stdcall record_screen_to_client(
    void* window, std::int32_t* point) noexcept {
  const auto old_x = point[0];
  const auto old_y = point[1];
  point[0] = context().vector->client_x;
  point[1] = context().vector->client_y;
  context().trace += "screentoclient=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(old_x)) + ':' +
      hex32(static_cast<std::uint32_t>(old_y)) + ':' +
      hex32(static_cast<std::uint32_t>(point[0])) + ':' +
      hex32(static_cast<std::uint32_t>(point[1])) + ';';
  return 1;
}

inline std::int32_t __stdcall record_client_rectangle(
    void* window, std::int32_t* rectangle) noexcept {
  for (std::size_t index = 0; index < 4U; ++index) {
    rectangle[index] = context().vector->client_rectangle[index];
  }
  context().trace += "clientrect=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      rectangle_text(rectangle) + ';';
  return 1;
}

inline void __cdecl record_initialize_resource(
    void* resource, std::int32_t width, std::int32_t height) noexcept {
  context().trace += "init=" + pointer_text(resource) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ';';
}

inline std::int32_t __cdecl record_exit_registration(
    std::uint32_t callback) noexcept {
  context().trace += "register=" + hex32(callback) + ':' +
      hex32(static_cast<std::uint32_t>(
          context().vector->registration_result)) + ';';
  return context().vector->registration_result;
}

inline std::uint32_t __cdecl record_tiled_background(
    void* resource, void* device_context, std::uint32_t color,
    const std::int32_t* rectangle, const std::int32_t* point,
    std::int32_t mode) noexcept {
  context().trace += "tile=" + pointer_text(resource) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(color) + ':' + rectangle_text(rectangle) + ':' +
      point_text(point) + ':' +
      hex32(static_cast<std::uint32_t>(mode)) + ':' +
      hex32(context().vector->draw_result) + ';';
  return context().vector->draw_result;
}

inline std::uint32_t __stdcall record_system_color(
    std::int32_t index) noexcept {
  context().trace += "sys=" + hex32(static_cast<std::uint32_t>(index)) +
      ':' + hex32(context().vector->system_color) + ';';
  return context().vector->system_color;
}

inline void* __stdcall record_brush(std::uint32_t color) noexcept {
  context().trace += "brush=" + hex32(color) + ':' +
      hex32(context().vector->brush) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->brush));
}

inline std::int32_t __stdcall record_fill(
    void* device_context, const std::int32_t* rectangle,
    void* brush) noexcept {
  context().trace += "fill=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      rectangle_text(rectangle) + ':' + pointer_text(brush) + ':' +
      hex32(static_cast<std::uint32_t>(
          context().vector->fill_result)) + ';';
  return context().vector->fill_result;
}

inline std::int32_t __stdcall record_delete(void* object) noexcept {
  context().trace += "delete=" + pointer_text(object) + ':' +
      hex32(static_cast<std::uint32_t>(
          context().vector->delete_result)) + ';';
  return context().vector->delete_result;
}

inline void* __stdcall record_create_region(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom) noexcept {
  context().trace += "region=" +
      hex32(static_cast<std::uint32_t>(left)) + ':' +
      hex32(static_cast<std::uint32_t>(top)) + ':' +
      hex32(static_cast<std::uint32_t>(right)) + ':' +
      hex32(static_cast<std::uint32_t>(bottom)) + ':' +
      hex32(context().vector->region) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->region));
}

inline std::int32_t __stdcall record_select_clip(
    void* device_context, void* region) noexcept {
  context().trace += "clip=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      pointer_text(region) + ':' +
      hex32(static_cast<std::uint32_t>(
          context().vector->select_result)) + ';';
  return context().vector->select_result;
}

inline std::string run(Vector vector) {
  caocao::native::set_window_paint_initialization_flags(
      vector.initial_flags);
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  auto& dependencies = caocao::native::window_paint_runtime_dependencies();
  dependencies.select_palette = &record_palette;
  dependencies.get_window_long = &record_window_long;
  dependencies.get_parent = &record_parent;
  dependencies.client_to_screen = &record_client_to_screen;
  dependencies.screen_to_client = &record_screen_to_client;
  dependencies.get_client_rect = &record_client_rectangle;
  dependencies.initialize_resource = &record_initialize_resource;
  dependencies.register_exit = &record_exit_registration;
  dependencies.draw_tiled_background = &record_tiled_background;
  dependencies.get_system_color = &record_system_color;
  dependencies.create_solid_brush = &record_brush;
  dependencies.fill_rectangle = &record_fill;
  dependencies.delete_object = &record_delete;
  dependencies.create_rectangle_region = &record_create_region;
  dependencies.select_clip_region = &record_select_clip;

  auto* rectangle = vector.rectangle_valid
                        ? vector.rectangle.data()
                        : nullptr;
  auto* point = vector.point_valid ? vector.point.data() : nullptr;
  auto* device_context = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.dc));
  auto* window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.window));
  std::uint32_t result = 0;
  if (vector.operation == 0x4710c8U) {
    result = caocao::native::draw_window_background_4710c8(
        device_context, window, vector.color, rectangle, vector.mode, point);
  } else if (vector.operation == 0x4712b1U) {
    caocao::native::draw_window_border_4712b1(
        device_context, window, vector.color, vector.mode, point);
  } else {
    throw std::runtime_error("unknown window-paint operation");
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " flags=" + hex8(
          caocao::native::window_paint_initialization_flags()) +
      " trace=" + current.trace;
}

}  // namespace window_paint_runtime_test_support
