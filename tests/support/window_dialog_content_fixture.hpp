#pragma once

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_dialog_content.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_dialog_content_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t object_type = 0;
  std::uint32_t window_handle = 0;
  std::uint32_t control_handle = 0;
  std::uint32_t dc = 0;
  std::array<std::int32_t, 4> rectangle{};
  std::uint32_t color = 0;
  std::int32_t mode = 0;
  std::array<std::int32_t, 2> point{};
  std::uint32_t system_color = 0;
  std::uint32_t alternate_system_color = 0;
  std::uint32_t background_result = 0;
  std::uint32_t brush = 0;
  std::uint32_t fill_result = 0;
  std::uint32_t delete_result = 0;
  std::uint32_t text_result = 0;
  std::string text_hex;
  std::array<std::int32_t, 2> extent{};
  std::array<std::int32_t, 4> spacing{};
  std::uint32_t image_list = 0;
  std::int32_t image_index = -1;
  std::uint32_t image_enabled = 0;
  std::uint32_t predicate = 0;
  std::uint32_t global_text = 0;
  std::array<std::int32_t, 4> layout_rectangle{};
  std::uint32_t base_units = 0;
  std::array<std::uint32_t, 2> children{};
  std::array<std::uint32_t, 2> window_valid{};
  std::array<std::string, 2> texts_hex;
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

inline std::uint32_t parse_hex(const std::string& value) {
  if (value.empty()) return 0;
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::int32_t parse_i32(const std::string& value) {
  return static_cast<std::int32_t>(parse_hex(value));
}

inline std::uint8_t* text_storage(const std::string& hex,
                                  std::uint8_t* output,
                                  std::size_t capacity) {
  std::memset(output, 0, capacity);
  if ((hex.size() & 1U) != 0U || hex.size() / 2U >= capacity) {
    throw std::runtime_error("invalid text hex length");
  }
  for (std::size_t index = 0; index < hex.size(); index += 2) {
    output[index / 2] =
        static_cast<std::uint8_t>(parse_hex(hex.substr(index, 2)));
  }
  return output;
}

inline std::string text_bytes(const char* text) {
  std::string output;
  if (text == nullptr) return "<null>";
  for (std::size_t index = 0; index < 0x100 && text[index] != '\0'; ++index) {
    std::ostringstream byte;
    byte << std::hex << std::setfill('0') << std::setw(2)
         << static_cast<unsigned>(
                static_cast<unsigned char>(text[index]));
    output += byte.str();
  }
  return output;
}

inline std::uint32_t load_u32(const void* object, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset, 4);
  return value;
}

inline std::int32_t load_i32(const void* object, std::size_t offset) {
  return static_cast<std::int32_t>(load_u32(object, offset));
}

inline void store_u32(void* object, std::size_t offset, std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value, 4);
}

inline std::uintptr_t load_pointer(const void* object, std::size_t offset) {
  std::uintptr_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

inline std::string rectangle_text(const std::int32_t* rectangle) {
  if (rectangle == nullptr) return "<null>";
  return hex32(static_cast<std::uint32_t>(rectangle[0])) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle[1])) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle[2])) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle[3]));
}

inline void* __cdecl record_fill_memory(void* destination,
                                       std::int32_t value,
                                       std::uintptr_t byte_count) noexcept {
  context().trace += "memset=" + hex32(static_cast<std::uint32_t>(value)) +
                     ':' + hex32(static_cast<std::uint32_t>(byte_count)) + ';';
  return std::memset(destination, value, byte_count);
}

inline std::uint32_t __stdcall record_get_system_color(
    std::int32_t index) noexcept {
  const auto result = index == 8
                          ? context().vector->system_color
                          : context().vector->alternate_system_color;
  context().trace += "sys=" + hex32(static_cast<std::uint32_t>(index)) + ':' +
                     hex32(result) + ';';
  return result;
}

inline void* __stdcall record_create_brush(std::uint32_t color) noexcept {
  context().trace += "brush=" + hex32(color) + ';';
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(context().vector->brush));
}

inline std::int32_t __stdcall record_fill_rectangle(
    void* device_context, const void* rectangle, void* brush) noexcept {
  context().trace += "fill=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      rectangle_text(static_cast<const std::int32_t*>(rectangle)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(brush))) + ';';
  return static_cast<std::int32_t>(context().vector->fill_result);
}

inline std::int32_t __stdcall record_delete_object(void* object) noexcept {
  context().trace += "delete=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(object))) + ';';
  return static_cast<std::int32_t>(context().vector->delete_result);
}

inline void __cdecl record_draw_image(
    void* device_context, void* holder, const std::int32_t* rectangle,
    std::int32_t enabled, std::uint32_t flags) noexcept {
  context().trace += "image=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(load_u32(holder, 0)) + ':' + hex32(load_u32(holder, 4)) + ':' +
      rectangle_text(rectangle) + ':' +
      hex32(static_cast<std::uint32_t>(enabled)) + ':' + hex32(flags) + ';';
}

inline std::uint32_t __cdecl record_draw_background(
    void* device_context, void* window, std::uint32_t color,
    const std::int32_t* rectangle, std::int32_t mode,
    std::int32_t* point) noexcept {
  context().trace += "background=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' + hex32(color) +
      ':' + rectangle_text(rectangle) + ':' +
      hex32(static_cast<std::uint32_t>(mode)) + ':' +
      (point == nullptr ? std::string("<null>")
                        : hex32(static_cast<std::uint32_t>(point[0])) + ':' +
                              hex32(static_cast<std::uint32_t>(point[1]))) +
      ';';
  return context().vector->background_result;
}

inline std::intptr_t __stdcall record_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  const auto handle = hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window)));
  context().trace += "send=" + handle + ':' + hex32(message) + ':' +
                     hex32(static_cast<std::uint32_t>(wparam)) + ';';
  if (message == 0x1305U) {
    auto* state = reinterpret_cast<std::uint8_t*>(lparam);
    auto* text = reinterpret_cast<char*>(load_pointer(state, 12));
    text_storage(context().vector->text_hex,
                 reinterpret_cast<std::uint8_t*>(text), 16);
    store_u32(state, 20,
              static_cast<std::uint32_t>(context().vector->image_index));
    context().trace += "text=" + hex32(load_u32(state, 0)) + ':' +
                       hex32(load_u32(state, 16)) + ':' + text_bytes(text) +
                       ':' + hex32(context().vector->image_index) + ';';
  } else if (message == 0x130aU) {
    std::memcpy(reinterpret_cast<void*>(lparam),
                context().vector->spacing.data(), 16);
    context().trace += "spacing=";
    for (const auto value : context().vector->spacing) {
      context().trace += hex32(static_cast<std::uint32_t>(value)) + ':';
    }
    context().trace += ';';
  } else if (message == 0x1302U) {
    context().trace += "imagelist=" + hex32(context().vector->image_list) + ';';
    return static_cast<std::intptr_t>(context().vector->image_list);
  } else if (message == 0x132bU) {
    context().trace += "flags=" + hex32(static_cast<std::uint32_t>(lparam)) +
                       ';';
  } else if (message == 0x1303U) {
    context().trace += "global=" + hex32(static_cast<std::uint32_t>(wparam)) +
                       ':' + hex32(static_cast<std::uint32_t>(lparam)) + ';';
  } else if (message == 0x1307U) {
    const auto* state = reinterpret_cast<const void*>(lparam);
    const auto* text = reinterpret_cast<const char*>(load_pointer(state, 12));
    context().trace += "column=" +
        hex32(static_cast<std::uint32_t>(wparam)) + ':' +
        hex32(load_u32(state, 0)) + ':' + text_bytes(text) + ':' +
        hex32(load_u32(state, 20)) + ';';
  } else if (message == 0x1328U) {
    context().trace += "layout=" +
        rectangle_text(reinterpret_cast<const std::int32_t*>(lparam)) + ';';
  }
  return message == 0x1305U
             ? static_cast<std::intptr_t>(context().vector->text_result)
             : 1;
}

inline std::int32_t __stdcall record_text_extent(
    void* device_context, const char* text, std::int32_t length,
    std::int32_t* size) noexcept {
  *size = context().vector->extent[0];
  size[1] = context().vector->extent[1];
  context().trace += "extent=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      std::to_string(length) + ':' + text_bytes(text) + ':' +
      hex32(static_cast<std::uint32_t>(size[0])) + ':' +
      hex32(static_cast<std::uint32_t>(size[1])) + ';';
  return 1;
}

inline void* __fastcall record_image_holder(
    void* holder, void*, std::uint32_t image_list,
    std::uint32_t image_index) noexcept {
  return caocao::native::initialize_u32_pair_40b73e(
      holder, image_list, image_index);
}

inline bool __fastcall record_global_predicate(const void*) noexcept {
  const auto result = context().vector->predicate != 0U;
  context().trace += std::string("predicate=") + (result ? '1' : '0') + ';';
  return result;
}

inline std::int32_t __cdecl record_draw_text(
    void* device_context, const char* text, std::int32_t count,
    std::uint32_t format, std::uint32_t color,
    const std::int32_t* rectangle, void* parameters,
    std::int32_t highlight) noexcept {
  context().trace += "textdraw=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      text_bytes(text) + ':' + hex32(static_cast<std::uint32_t>(count)) + ':' +
      hex32(format) + ':' + hex32(color) + ':' + rectangle_text(rectangle) +
      ':' + (parameters == nullptr ? '0' : '1') + ':' +
      hex32(static_cast<std::uint32_t>(highlight)) + ';';
  return 1;
}

inline std::uint32_t __fastcall record_read_global(const void*) noexcept {
  context().trace += "readglobal=" + hex32(context().vector->global_text) + ';';
  return context().vector->global_text;
}

inline void* __cdecl record_copy_string(char* destination,
                                       const char* source) noexcept {
  return caocao::native::copy_c_string_481190(
      reinterpret_cast<std::uint8_t*>(destination),
      reinterpret_cast<const std::uint8_t*>(source));
}

inline std::int32_t __cdecl record_client_rectangle(
    void* window, std::int32_t* rectangle) noexcept {
  std::memcpy(rectangle, context().vector->layout_rectangle.data(), 16);
  context().trace += "client=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      rectangle_text(rectangle) + ';';
  return 1;
}

inline std::uint32_t __stdcall record_base_units() noexcept {
  context().trace += "base=" + hex32(context().vector->base_units) + ';';
  return context().vector->base_units;
}

inline std::int32_t __stdcall record_window_enabled(void*) noexcept {
  context().trace += "enabled=" + hex32(context().vector->image_enabled) + ';';
  return static_cast<std::int32_t>(context().vector->image_enabled);
}

inline std::int32_t __stdcall record_is_window(void* window) noexcept {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
  std::uint32_t valid = 0;
  if (value == context().vector->children[0]) valid = context().vector->window_valid[0];
  if (value == context().vector->children[1]) valid = context().vector->window_valid[1];
  context().trace += "iswindow=" + hex32(value) + ':' + hex32(valid) + ';';
  return static_cast<std::int32_t>(valid);
}

inline std::int32_t __stdcall record_set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  context().trace += "setpos=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(insert_after))) + ':' +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' + hex32(flags) + ';';
  return 1;
}

inline void install_dependencies() {
  auto& dependencies = caocao::native::window_dialog_content_dependencies();
  dependencies.get_system_color = &record_get_system_color;
  dependencies.create_solid_brush = &record_create_brush;
  dependencies.fill_rectangle = &record_fill_rectangle;
  dependencies.delete_object = &record_delete_object;
  dependencies.draw_image = &record_draw_image;
  dependencies.get_text_extent = &record_text_extent;
  dependencies.global_predicate = &record_global_predicate;
  dependencies.draw_text = &record_draw_text;
  dependencies.fill_memory = &record_fill_memory;
  dependencies.draw_background = &record_draw_background;
  dependencies.send_message = &record_send_message;
  dependencies.string_length = [](const char* text) noexcept {
    return static_cast<std::int32_t>(
        caocao::native::string_length_47fc5a(text));
  };
  dependencies.initialize_image_holder = &record_image_holder;
  dependencies.is_window_enabled = &record_window_enabled;
  dependencies.read_global = &record_read_global;
  dependencies.copy_string = &record_copy_string;
  dependencies.get_client_rectangle = &record_client_rectangle;
  dependencies.get_dialog_base_units = &record_base_units;
  dependencies.is_window = &record_is_window;
  dependencies.set_window_position = &record_set_window_position;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open window-dialog vectors");
  std::string header;
  if (!std::getline(stream, header)) {
    throw std::runtime_error("window-dialog vector file is empty");
  }
  const std::array<std::string, 40> fields{
      "case", "operation", "object_type", "window_handle", "control_handle",
      "dc", "rect_left", "rect_top", "rect_right", "rect_bottom", "color",
      "mode", "point_x", "point_y", "system_color",
      "alternate_system_color", "background_result", "brush", "fill_result",
      "delete_result", "text_result", "text_hex", "extent_width",
      "extent_height", "spacing0", "spacing1", "spacing2", "spacing3",
      "image_list", "image_index", "image_enabled", "predicate",
      "global_text", "layout_left", "layout_top", "layout_right",
      "layout_bottom", "base_units", "child0", "child1"};
  (void)fields;
  std::vector<Vector> vectors;
  std::string line;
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
    if (columns.size() != 44U) {
      throw std::runtime_error("window-dialog vector has " +
                               std::to_string(columns.size()) +
                               " columns, expected 44");
    }
    Vector vector;
    vector.name = columns[0];
    vector.operation = parse_hex(columns[1]);
    vector.object_type = parse_hex(columns[2]);
    vector.window_handle = parse_hex(columns[3]);
    vector.control_handle = parse_hex(columns[4]);
    vector.dc = parse_hex(columns[5]);
    vector.rectangle = {parse_i32(columns[6]), parse_i32(columns[7]),
                        parse_i32(columns[8]), parse_i32(columns[9])};
    vector.color = parse_hex(columns[10]);
    vector.mode = parse_i32(columns[11]);
    vector.point = {parse_i32(columns[12]), parse_i32(columns[13])};
    vector.system_color = parse_hex(columns[14]);
    vector.alternate_system_color = parse_hex(columns[15]);
    vector.background_result = parse_hex(columns[16]);
    vector.brush = parse_hex(columns[17]);
    vector.fill_result = parse_hex(columns[18]);
    vector.delete_result = parse_hex(columns[19]);
    vector.text_result = parse_hex(columns[20]);
    vector.text_hex = columns[21];
    vector.extent = {parse_i32(columns[22]), parse_i32(columns[23])};
    vector.spacing = {parse_i32(columns[24]), parse_i32(columns[25]),
                      parse_i32(columns[26]), parse_i32(columns[27])};
    vector.image_list = parse_hex(columns[28]);
    vector.image_index = parse_i32(columns[29]);
    vector.image_enabled = parse_hex(columns[30]);
    vector.predicate = parse_hex(columns[31]);
    vector.global_text = parse_hex(columns[32]);
    vector.layout_rectangle = {
        parse_i32(columns[33]), parse_i32(columns[34]),
        parse_i32(columns[35]), parse_i32(columns[36])};
    vector.base_units = parse_hex(columns[37]);
    vector.children = {parse_hex(columns[38]), parse_hex(columns[39])};
    vector.window_valid = {parse_hex(columns[40]), parse_hex(columns[41])};
    vector.texts_hex = {columns[42], columns[43]};
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("window-dialog vectors are empty");
  return vectors;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  install_dependencies();
  std::array<std::uint8_t, 0x40> object{};
  object.fill(0xa5);
  store_u32(object.data(), 0, vector.object_type);
  store_u32(object.data(), 8, 0x12345678U);
  store_u32(object.data(), 0x14, vector.window_handle);
  store_u32(object.data(), 0x18, vector.dc);
  for (std::size_t index = 0; index < vector.rectangle.size(); ++index) {
    store_u32(object.data(), 0x1c + index * 4,
              static_cast<std::uint32_t>(vector.rectangle[index]));
  }

  std::uint32_t result = 0;
  if (vector.operation == 0x472000U) {
    result = caocao::native::draw_window_list_item_472000(
        object.data(), vector.color, vector.mode,
        const_cast<std::int32_t*>(vector.point.data()));
  } else if (vector.operation == 0x471fdeU) {
    caocao::native::draw_window_list_item_default_471fde(
        object.data(), vector.mode,
        const_cast<std::int32_t*>(vector.point.data()));
  } else if (vector.operation == 0x472281U) {
    std::array<std::array<std::uint8_t, 0x40>, 2> texts{};
    const std::array<const char*, 2> text_pointers{
        reinterpret_cast<const char*>(text_storage(
            vector.texts_hex[0], texts[0].data(), texts[0].size())),
        reinterpret_cast<const char*>(text_storage(
            vector.texts_hex[1], texts[1].data(), texts[1].size()))};
    const std::array<const void*, 2> children{
        reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
            vector.children[0])),
        reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
            vector.children[1]))};
    caocao::native::layout_window_columns_472281(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            vector.control_handle)),
        text_pointers.data(), children.data());
  } else {
    throw std::runtime_error("unknown window-dialog operation");
  }
  return "name=" + vector.name + " result=" + hex32(result) +
         " trace=" + current.trace;
}

}  // namespace window_dialog_content_test_support
