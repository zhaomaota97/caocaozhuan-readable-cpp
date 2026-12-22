#pragma once

#include <caocao/native/window_control_text.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_control_text_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t dc = 0;
  std::uint32_t window = 0;
  std::string text;
  std::int32_t text_count = 0;
  std::uint32_t format = 0;
  std::uint32_t text_color = 0;
  caocao::native::NativeControlRectangle rectangle{};
  std::uint32_t rectangle_valid = 0;
  std::int32_t params[2]{};
  std::uint32_t params_valid = 0;
  std::int32_t shadow = 0;
  std::uint32_t system_color = 0;
  std::int32_t enabled = 0;
  std::int32_t dpi = 0;
  std::uint32_t font = 0;
  std::uint32_t previous_font = 0;
  std::int32_t extent_width = 0;
  std::int32_t extent_height = 0;
  std::int32_t caption_result = 0;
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

inline std::string rectangle_text(
    const caocao::native::NativeControlRectangle* rectangle) {
  if (rectangle == nullptr) return "<null>";
  return hex32(static_cast<std::uint32_t>(rectangle->left)) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle->top)) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle->right)) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle->bottom));
}

inline std::string point_text(const void* pointer) {
  if (pointer == nullptr) return "<null>";
  const auto* values = static_cast<const std::int32_t*>(pointer);
  return hex32(static_cast<std::uint32_t>(values[0])) + ':' +
         hex32(static_cast<std::uint32_t>(values[1]));
}

inline std::int32_t __stdcall get_device_caps(
    void* device_context, std::int32_t index) noexcept {
  context().events += "caps:" + hex32(static_cast<std::uint32_t>(
                                      reinterpret_cast<std::uintptr_t>(
                                          device_context))) +
                      ':' + hex32(static_cast<std::uint32_t>(index)) + ':' +
                      hex32(static_cast<std::uint32_t>(context().vector->dpi)) +
                      ';';
  return context().vector->dpi;
}

inline std::int32_t __stdcall mul_div(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept {
  const auto result = static_cast<std::int32_t>(
      (static_cast<std::int64_t>(number) * numerator) / denominator);
  context().events += "mul:" +
      hex32(static_cast<std::uint32_t>(number)) + ':' +
      hex32(static_cast<std::uint32_t>(numerator)) + ':' +
      hex32(static_cast<std::uint32_t>(denominator)) + ':' +
      hex32(static_cast<std::uint32_t>(result)) + ';';
  return result;
}

inline void* __stdcall create_font(
    std::int32_t height, std::int32_t width, std::int32_t escapement,
    std::int32_t orientation, std::int32_t weight, std::uint32_t italic,
    std::uint32_t underline, std::uint32_t strike_out,
    std::uint32_t character_set, std::uint32_t output_precision,
    std::uint32_t clip_precision, std::uint32_t quality,
    std::uint32_t pitch_and_family, const char* face_name) noexcept {
  context().events += "font:" +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(escapement)) + ':' +
      hex32(static_cast<std::uint32_t>(orientation)) + ':' +
      hex32(static_cast<std::uint32_t>(weight)) + ':' + hex32(italic) + ':' +
      hex32(underline) + ':' + hex32(strike_out) + ':' +
      hex32(character_set) + ':' + hex32(output_precision) + ':' +
      hex32(clip_precision) + ':' + hex32(quality) + ':' +
      hex32(pitch_and_family) + ':' + bytes_hex(face_name, 4) + ';';
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(context().vector->font));
}

inline void* __stdcall select_object(
    void* device_context, void* object) noexcept {
  context().events += "select:" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(object))) + ':' +
      hex32(context().vector->previous_font) + ';';
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(context().vector->previous_font));
}

inline std::uint32_t __stdcall get_system_color(
    std::int32_t index) noexcept {
  context().events += "sys:" + hex32(static_cast<std::uint32_t>(index)) + ':' +
                      hex32(context().vector->system_color) + ';';
  return context().vector->system_color;
}

inline void __cdecl draw_native_text(
    void* device_context, const char* text, std::int32_t count,
    caocao::native::NativeTextRectangle* rectangle, std::uint32_t format,
    std::uint32_t text_color, std::uint32_t shadow_color,
    void* parameters) noexcept {
  context().events += "text:" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      bytes_hex(text, static_cast<std::size_t>(count)) + ':' +
      hex32(static_cast<std::uint32_t>(count)) + ':' + hex32(format) + ':' +
      hex32(text_color) + ':' + hex32(shadow_color) + ':' +
      rectangle_text(reinterpret_cast<caocao::native::NativeControlRectangle*>(
          rectangle)) + ':' + point_text(parameters) + ';';
}

inline std::int32_t __stdcall get_text_extent(
    void* device_context, const char* text, std::int32_t count,
    std::int32_t* size) noexcept {
  if (size != nullptr) {
    size[0] = context().vector->extent_width;
    size[1] = context().vector->extent_height;
  }
  context().events += "extent:" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      bytes_hex(text, static_cast<std::size_t>(count)) + ':' +
      hex32(static_cast<std::uint32_t>(count)) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->extent_width)) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->extent_height)) + ';';
  return 1;
}

inline std::int32_t __stdcall delete_object(void* object) noexcept {
  context().events += "delete:" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(object))) + ';';
  return 1;
}

inline std::int32_t __stdcall get_client_rectangle(
    void* window, caocao::native::NativeControlRectangle* rectangle) noexcept {
  if (rectangle != nullptr) *rectangle = context().vector->rectangle;
  context().events += "client:" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      rectangle_text(rectangle) + ';';
  return 1;
}

inline std::int32_t __stdcall get_window_text(
    void* window, char* text, std::int32_t capacity) noexcept {
  const auto copied = std::min<std::size_t>(
      context().vector->text.size(),
      capacity == 0 ? 0U : static_cast<std::size_t>(capacity - 1));
  if (text != nullptr && capacity > 0) {
    std::memcpy(text, context().vector->text.data(), copied);
    text[copied] = '\0';
  }
  context().events += "caption:" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      bytes_hex(text, copied) + ':' +
      hex32(static_cast<std::uint32_t>(capacity)) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->caption_result)) + ';';
  return context().vector->caption_result;
}

inline std::int32_t __stdcall is_window_enabled(void* window) noexcept {
  context().events += "enabled:" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->enabled)) + ';';
  return context().vector->enabled;
}

inline std::int32_t __cdecl draw_window_control_text_dependencies(
    void* device_context, const char* text, std::int32_t count,
    std::uint32_t format, std::uint32_t text_color,
    caocao::native::NativeControlRectangle* rectangle, void* parameters,
    std::int32_t shadow) noexcept {
  return caocao::native::draw_window_control_text(
      device_context, text, count, format, text_color, rectangle, parameters,
      shadow);
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open control-text vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("control-text vector file is empty");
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
    if (columns.size() != 25U) {
      throw std::runtime_error("control-text vector has " +
                               std::to_string(columns.size()) +
                               " columns, expected 25");
    }
    Vector vector;
    vector.name = columns[0];
    vector.operation = parse_hex(columns[1]);
    vector.dc = parse_hex(columns[2]);
    vector.window = parse_hex(columns[3]);
    vector.text = columns[4];
    vector.text_count = parse_i32(columns[5]);
    vector.format = parse_hex(columns[6]);
    vector.text_color = parse_hex(columns[7]);
    vector.rectangle = {parse_i32(columns[8]), parse_i32(columns[9]),
                        parse_i32(columns[10]), parse_i32(columns[11])};
    vector.rectangle_valid = parse_hex(columns[12]);
    vector.params[0] = parse_i32(columns[13]);
    vector.params[1] = parse_i32(columns[14]);
    vector.params_valid = parse_hex(columns[15]);
    vector.shadow = parse_i32(columns[16]);
    vector.system_color = parse_hex(columns[17]);
    vector.enabled = parse_i32(columns[18]);
    vector.dpi = parse_i32(columns[19]);
    vector.font = parse_hex(columns[20]);
    vector.previous_font = parse_hex(columns[21]);
    vector.extent_width = parse_i32(columns[22]);
    vector.extent_height = parse_i32(columns[23]);
    vector.caption_result = parse_i32(columns[24]);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("control-text vectors empty");
  return vectors;
}

inline void install_hooks() noexcept {
  auto& hooks = caocao::native::window_control_text_dependencies();
  hooks.get_device_caps = &get_device_caps;
  hooks.mul_div = &mul_div;
  hooks.create_font = &create_font;
  hooks.select_object = &select_object;
  hooks.get_system_color = &get_system_color;
  hooks.draw_native_text = &draw_native_text;
  hooks.get_text_extent = &get_text_extent;
  hooks.delete_object = &delete_object;
  hooks.get_client_rectangle = &get_client_rectangle;
  hooks.get_window_text = &get_window_text;
  hooks.is_window_enabled = &is_window_enabled;
  hooks.draw_window_control_text_dependencies = &draw_window_control_text_dependencies;
}

inline std::string run(Vector vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  install_hooks();

  auto* const device_context = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.dc));
  auto* const window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.window));
  auto* const rectangle = vector.rectangle_valid
                              ? &vector.rectangle
                              : nullptr;
  auto* const parameters = vector.params_valid ? vector.params : nullptr;
  std::int32_t result = 0;
  if (vector.operation == 0x471411U) {
    result = caocao::native::draw_window_control_text(
        device_context, vector.text.data(), vector.text_count, vector.format,
        vector.text_color, rectangle, parameters, vector.shadow);
  } else if (vector.operation == 0x4714e4U) {
    result = caocao::native::draw_window_caption_text(
        device_context, window, vector.format, vector.text_color, rectangle,
        parameters, vector.shadow);
  } else {
    throw std::runtime_error("unknown control-text operation");
  }
  return "name=" + vector.name + " ret=" + hex32(
             static_cast<std::uint32_t>(result)) + " events=" + current.events;
}

}  // namespace window_control_text_test_support
