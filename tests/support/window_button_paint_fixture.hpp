#pragma once

#include <caocao/native/window_button_paint.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_button_paint_test_support {

struct Vector {
  std::string name;
  std::uint32_t dc = 0;
  std::uint32_t window = 0;
  std::int32_t style = 0;
  std::uintptr_t button_state = 0;
  caocao::native::NativeControlRectangle rectangle{};
  std::uint32_t primary_color = 0;
  std::uint32_t secondary_color = 0;
  std::int32_t mode = 0;
  std::int32_t point[2]{};
  std::uint32_t point_valid = 0;
  std::uint32_t focus_window = 0;
  std::uint32_t background_result = 0;
  std::uint32_t image_holder_valid = 0;
  std::uint32_t image_holder = 0;
  std::int32_t enabled = 0;
  std::int32_t global_predicate = 0;
  std::int32_t dpi = 0;
  std::uint32_t base_units = 0;
  std::int32_t caption_width = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::uint32_t region_counter = 0;
  std::uint32_t focus_window = 0;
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

inline std::int32_t __stdcall get_window_long(
    void* window, std::int32_t index) noexcept {
  context().events += "getlong:" + pointer_text(window) + ':' +
      hex32(static_cast<std::uint32_t>(index)) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->style)) + ';';
  return context().vector->style;
}

inline std::int32_t __stdcall get_client_rectangle(
    void* window, caocao::native::NativeControlRectangle* rectangle) noexcept {
  if (rectangle != nullptr) *rectangle = context().vector->rectangle;
  context().events += "client:" + pointer_text(window) + ':' +
      rectangle_text(rectangle) + ';';
  return 1;
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t,
    std::intptr_t) noexcept {
  context().events += "state:" + pointer_text(window) + ':' +
      hex32(message) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->button_state)) + ';';
  return static_cast<std::intptr_t>(context().vector->button_state);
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

inline void* __stdcall create_solid_brush(std::uint32_t color) noexcept {
  constexpr auto brush = std::uintptr_t{0x00ABCDEFU};
  context().events += "brush:" + hex32(color) + ':' +
      hex32(static_cast<std::uint32_t>(brush)) + ';';
  return reinterpret_cast<void*>(brush);
}

inline std::int32_t __stdcall fill_rectangle(
    void* dc, const void* rectangle, void* brush) noexcept {
  context().events += "fill:" + pointer_text(dc) + ':' +
      rectangle_text(static_cast<const caocao::native::NativeControlRectangle*>(
          rectangle)) + ':' + pointer_text(brush) + ';';
  return 1;
}

inline std::int32_t __stdcall delete_object(void* object) noexcept {
  context().events += "delete:" + pointer_text(object) + ';';
  return 1;
}

inline std::int32_t __stdcall is_window_enabled(void* window) noexcept {
  context().events += "enabled:" + pointer_text(window) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->enabled)) + ';';
  return context().vector->enabled;
}

inline void __cdecl draw_image(
    void* dc, void* holder, const std::int32_t* rectangle,
    std::int32_t enabled, std::uint32_t flags) noexcept {
  context().events += "image:" + pointer_text(dc) + ':' +
      pointer_text(holder) + ':' +
      rectangle_text(reinterpret_cast<const caocao::native::NativeControlRectangle*>(
          rectangle)) + ':' +
      hex32(static_cast<std::uint32_t>(enabled)) + ':' + hex32(flags) + ';';
}

inline bool __fastcall global_predicate(const void* state) noexcept {
  context().events += "global:" + pointer_text(state) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->global_predicate)) +
      ';';
  return context().vector->global_predicate != 0;
}

inline std::int32_t __cdecl draw_caption(
    void* dc, void* window, std::uint32_t format, std::uint32_t text_color,
    caocao::native::NativeControlRectangle* rectangle, void* parameters,
    std::int32_t shadow) noexcept {
  context().events += "caption:" + pointer_text(dc) + ':' +
      pointer_text(window) + ':' + hex32(format) + ':' + hex32(text_color) +
      ':' + rectangle_text(rectangle) + ':' + point_text(
          static_cast<const std::int32_t*>(parameters)) + ':' +
      hex32(static_cast<std::uint32_t>(shadow)) + ';';
  return context().vector->caption_width;
}

inline void* __stdcall create_rectangle_region(
    const caocao::native::NativeControlRectangle* rectangle) noexcept {
  ++context().region_counter;
  const auto region = std::uint32_t{0x01010000U} +
                      context().region_counter;
  context().events += "region:" + rectangle_text(rectangle) + ':' +
      hex32(region) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(region));
}

inline std::int32_t __stdcall select_clip_region(
    void* dc, void* region) noexcept {
  context().events += "clip:" + pointer_text(dc) + ':' +
      pointer_text(region) + ';';
  return 1;
}

inline std::int32_t __stdcall exclude_clip_rectangle(
    void* dc, std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom) noexcept {
  context().events += "exclude:" + pointer_text(dc) + ':' +
      hex32(static_cast<std::uint32_t>(left)) + ':' +
      hex32(static_cast<std::uint32_t>(top)) + ':' +
      hex32(static_cast<std::uint32_t>(right)) + ':' +
      hex32(static_cast<std::uint32_t>(bottom)) + ';';
  return 1;
}

inline std::int32_t __stdcall get_device_caps(
    void* dc, std::int32_t index) noexcept {
  context().events += "caps:" + pointer_text(dc) + ':' +
      hex32(static_cast<std::uint32_t>(index)) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->dpi)) + ';';
  return context().vector->dpi;
}

inline std::int32_t __stdcall mul_div(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept {
  const auto result = static_cast<std::int32_t>(
      (static_cast<std::int64_t>(number) * numerator) / denominator);
  context().events += "mul:" + hex32(static_cast<std::uint32_t>(number)) +
      ':' + hex32(static_cast<std::uint32_t>(numerator)) + ':' +
      hex32(static_cast<std::uint32_t>(denominator)) + ':' +
      hex32(static_cast<std::uint32_t>(result)) + ';';
  return result;
}

inline std::uint32_t __stdcall get_base_units() noexcept {
  context().events += "base:" + hex32(context().vector->base_units) + ';';
  return context().vector->base_units;
}

inline void __cdecl play_activation_sound() noexcept {
  context().events += "sound:004b69b0;";
}

inline void* __cdecl get_focus_window() noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(context().focus_window));
}

inline void __cdecl set_focus_window(void* window) noexcept {
  context().focus_window = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open button-paint vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("button-paint vector file is empty");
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
    if (columns.size() != 24U) {
      throw std::runtime_error("button-paint vector has " +
                               std::to_string(columns.size()) +
                               " columns, expected 24");
    }
    Vector vector;
    vector.name = columns[0];
    vector.dc = parse_hex(columns[1]);
    vector.window = parse_hex(columns[2]);
    vector.style = parse_i32(columns[3]);
    vector.button_state = parse_hex(columns[4]);
    vector.rectangle = {parse_i32(columns[5]), parse_i32(columns[6]),
                        parse_i32(columns[7]), parse_i32(columns[8])};
    vector.primary_color = parse_hex(columns[9]);
    vector.secondary_color = parse_hex(columns[10]);
    vector.mode = parse_i32(columns[11]);
    vector.point[0] = parse_i32(columns[12]);
    vector.point[1] = parse_i32(columns[13]);
    vector.point_valid = parse_hex(columns[14]);
    vector.focus_window = parse_hex(columns[15]);
    vector.background_result = parse_hex(columns[16]);
    vector.image_holder_valid = parse_hex(columns[17]);
    vector.image_holder = parse_hex(columns[18]);
    vector.enabled = parse_i32(columns[19]);
    vector.global_predicate = parse_i32(columns[20]);
    vector.dpi = parse_i32(columns[21]);
    vector.base_units = parse_hex(columns[22]);
    vector.caption_width = parse_i32(columns[23]);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("button-paint vectors empty");
  return vectors;
}

inline void install_hooks() noexcept {
  auto& hooks = caocao::native::window_button_paint_dependencies();
  hooks.get_window_long = &get_window_long;
  hooks.get_client_rectangle = &get_client_rectangle;
  hooks.send_message = &send_message;
  hooks.draw_background = &draw_background;
  hooks.create_solid_brush = &create_solid_brush;
  hooks.fill_rectangle = &fill_rectangle;
  hooks.delete_object = &delete_object;
  hooks.is_window_enabled = &is_window_enabled;
  hooks.draw_image = &draw_image;
  hooks.global_predicate = &global_predicate;
  hooks.draw_caption = &draw_caption;
  hooks.create_rectangle_region = &create_rectangle_region;
  hooks.select_clip_region = &select_clip_region;
  hooks.exclude_clip_rectangle = &exclude_clip_rectangle;
  hooks.get_device_caps = &get_device_caps;
  hooks.mul_div = &mul_div;
  hooks.get_base_units = &get_base_units;
  hooks.play_activation_sound = &play_activation_sound;
  hooks.get_focus_window = &get_focus_window;
  hooks.set_focus_window = &set_focus_window;
}

inline std::string run(Vector vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.region_counter = 0;
  current.focus_window = vector.focus_window;
  install_hooks();
  auto* const point = vector.point_valid ? vector.point : nullptr;
  auto* const holder = vector.image_holder_valid
                           ? reinterpret_cast<void*>(
                                 static_cast<std::uintptr_t>(
                                     vector.image_holder))
                           : nullptr;
  caocao::native::draw_window_button_4719b4(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.dc)),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.window)),
      vector.primary_color, vector.secondary_color, vector.mode, holder, point);
  return "name=" + vector.name + " focus=" + hex32(current.focus_window) +
         " events=" + current.events;
}

}  // namespace window_button_paint_test_support
