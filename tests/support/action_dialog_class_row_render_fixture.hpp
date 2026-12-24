#pragma once

#include <caocao/native/action_dialog_class_row_render.hpp>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_class_row_render_test_support {

struct Vector {
  std::string name;
  std::uint32_t columns = 0;
  std::uint32_t action_index = 0;
  std::uint32_t identity = 0;
  std::uint32_t window = 0;
  std::uint32_t device_context = 0;
  std::int32_t width_base = 0;
  std::int32_t width_step = 0;
  std::uint32_t style_base = 0;
  std::uint32_t style_step = 0;
  std::int32_t left = 0;
  std::int32_t top = 0;
  std::int32_t right = 0;
  std::int32_t bottom = 0;
  std::uint32_t column_color = 0;
  std::int32_t dpi = 0;
  std::int32_t font_scale = 0;
  std::uint32_t marker_bits = 0;
  std::uint32_t image_list = 0;
  std::uint32_t marker_image_list = 0;
  std::uint32_t marker_index_base = 0;
  std::uint32_t selection_base = 0;
  std::uint32_t font_handle = 0;
  std::uint32_t old_font = 0;
  std::uint32_t set_color_return = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::uint8_t* object = nullptr;
  std::uint8_t* row = nullptr;
  std::uint32_t style_column = 0;
  std::uint32_t width_column = 0;
  std::uint32_t column_index = 0;
  std::uint32_t select_calls = 0;
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::int32_t parse_signed_hex(const std::string& text) {
  return std::bit_cast<std::int32_t>(parse_hex(text));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string bytes_hex(const char* text) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < 16U && text[index] != '\0'; ++index) {
    stream << std::setw(2)
           << (static_cast<unsigned>(text[index]) & 0xFFU);
  }
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string line;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::istringstream fields(line);
    Vector vector;
    std::string columns;
    std::string action_index;
    std::string identity;
    std::string window;
    std::string device_context;
    std::string width_base;
    std::string width_step;
    std::string style_base;
    std::string style_step;
    std::string left;
    std::string top;
    std::string right;
    std::string bottom;
    std::string column_color;
    std::string dpi;
    std::string font_scale;
    std::string marker_bits;
    std::string image_list;
    std::string marker_image_list;
    std::string marker_index_base;
    std::string selection_base;
    std::string font_handle;
    std::string old_font;
    std::string set_color_return;
    fields >> vector.name >> columns >> action_index >> identity >> window >>
        device_context >> width_base >> width_step >> style_base >> style_step >>
        left >> top >> right >> bottom >> column_color >> dpi >> font_scale >>
        marker_bits >> image_list >> marker_image_list >> marker_index_base >>
        selection_base >> font_handle >> old_font >> set_color_return;
    vector.columns = parse_hex(columns);
    vector.action_index = parse_hex(action_index);
    vector.identity = parse_hex(identity);
    vector.window = parse_hex(window);
    vector.device_context = parse_hex(device_context);
    vector.width_base = parse_signed_hex(width_base);
    vector.width_step = parse_signed_hex(width_step);
    vector.style_base = parse_hex(style_base);
    vector.style_step = parse_hex(style_step);
    vector.left = parse_signed_hex(left);
    vector.top = parse_signed_hex(top);
    vector.right = parse_signed_hex(right);
    vector.bottom = parse_signed_hex(bottom);
    vector.column_color = parse_hex(column_color);
    vector.dpi = parse_signed_hex(dpi);
    vector.font_scale = parse_signed_hex(font_scale);
    vector.marker_bits = parse_hex(marker_bits);
    vector.image_list = parse_hex(image_list);
    vector.marker_image_list = parse_hex(marker_image_list);
    vector.marker_index_base = parse_hex(marker_index_base);
    vector.selection_base = parse_hex(selection_base);
    vector.font_handle = parse_hex(font_handle);
    vector.old_font = parse_hex(old_font);
    vector.set_color_return = parse_hex(set_color_return);
    std::getline(fields, vector.expected);
    if (!vector.expected.empty() && vector.expected.front() == ' ') {
      vector.expected.erase(vector.expected.begin());
    }
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t fnv1a(
    const std::uint8_t* bytes, std::size_t count) noexcept {
  std::uint32_t hash = 0x811C9DC5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline void trace(const std::string& event) {
  context().events += event + ';';
}

template <typename T>
T load_value(const void* object, std::size_t offset) {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

inline std::int32_t wrap_add(std::int32_t left, std::int32_t right) {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) +
      static_cast<std::uint32_t>(right));
}

inline std::uint32_t __fastcall resolve_identity(
    void*, void*, std::int32_t action_index) noexcept {
  trace("resolve=" + hex32(static_cast<std::uint32_t>(action_index)) + ':' +
        hex32(context().vector->identity));
  return context().vector->identity;
}

inline void __fastcall prepare_row(void*, void*, void* row) noexcept {
  trace("prepare=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(row) -
      reinterpret_cast<std::uintptr_t>(context().row))));
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  const auto& vector = *context().vector;
  if (message == 0x1019U) {
    auto* const state = reinterpret_cast<std::uint32_t*>(lparam);
    const auto old_first = state[0];
    const auto old_second = state[1];
    const auto column = context().style_column++;
    state[1] = vector.style_base + column * vector.style_step;
    trace("style=" + hex32(column) + ':' + hex32(old_first) + ':' +
          hex32(old_second) + ':' + hex32(state[1]));
    return 0;
  }
  if (message == 0x101DU) {
    const auto column = context().width_column++;
    const auto value = static_cast<std::uint32_t>(
        vector.width_base + static_cast<std::int32_t>(column) *
            vector.width_step);
    trace("width=" + hex32(column) + ':' + hex32(value));
    return static_cast<std::intptr_t>(value);
  }
  if (message == 0x1002U) {
    trace("image-list=" + hex32(static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(window))) + ':' + hex32(wparam));
    return static_cast<std::intptr_t>(vector.image_list);
  }
  trace("send=" + hex32(message) + ':' + hex32(wparam));
  return 0;
}

inline const char* __cdecl name_from_identity(std::uint32_t identity) noexcept {
  static std::string name;
  name = "unit-" + hex32(identity & 0xFFU).substr(6);
  return name.c_str();
}

inline int __cdecl format_name(
    char* output, const char*, const char* name) noexcept {
  std::strcpy(output, name);
  trace("format-name=" + bytes_hex(name) + ':' + bytes_hex(output));
  return static_cast<int>(std::strlen(output));
}

inline std::uint32_t __cdecl first_marker(std::uint32_t identity) noexcept {
  const auto result = context().vector->marker_bits & 1U;
  trace("marker-first=" + hex32(identity & 0xFFU) + ':' + hex32(result));
  return result;
}

inline std::uint32_t __cdecl editable_marker(std::uint32_t identity) noexcept {
  const auto result = (context().vector->marker_bits >> 1U) & 1U;
  trace("marker-editable=" + hex32(identity & 0xFFU) + ':' + hex32(result));
  return result;
}

inline std::uint32_t __cdecl selection_marker(std::uint32_t identity) noexcept {
  const auto result = (context().vector->marker_bits >> 2U) & 1U;
  trace("marker-selection=" + hex32(identity & 0xFFU) + ':' + hex32(result));
  return result;
}

inline std::uint32_t __cdecl second_marker(std::uint32_t identity) noexcept {
  const auto result = (context().vector->marker_bits >> 3U) & 1U;
  trace("marker-second=" + hex32(identity & 0xFFU) + ':' + hex32(result));
  return result;
}

inline std::uint8_t __fastcall marker_index(
    const void* record, void*) noexcept {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record));
  const auto index = static_cast<std::uint8_t>(
      context().vector->marker_index_base + ((address >> 8U) & 3U));
  trace("marker-index=" + hex32(address) + ':' + hex32(index));
  return index;
}

inline std::uint32_t __fastcall marker_image_list(
    const void* holder, void*) noexcept {
  const auto value = context().vector->marker_image_list;
  trace("marker-list=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(holder))) + ':' + hex32(value));
  return value;
}

inline std::int32_t __stdcall image_list_draw(
    void* image_list, std::int32_t index, void* device_context,
    std::int32_t x, std::int32_t y, std::uint32_t flags) noexcept {
  trace("draw=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(image_list))) + ':' +
      hex32(static_cast<std::uint32_t>(index)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(flags));
  return 1;
}

inline std::uint32_t __fastcall column_text(
    void*, void*, char* output, std::uint8_t table_value,
    std::uint8_t identity) noexcept {
  const auto column = ++context().column_index;
  std::ostringstream text;
  text << 'c' << column << ':' << std::hex << std::setfill('0')
       << std::setw(2) << static_cast<unsigned>(table_value) << ':'
       << std::setw(2) << static_cast<unsigned>(identity);
  std::strcpy(output, text.str().c_str());
  trace("column=" + hex32(column) + ':' + hex32(table_value) + ':' +
        hex32(identity) + ':' + bytes_hex(output));
  return context().vector->column_color;
}

inline std::uint32_t __stdcall set_text_color(
    void* device_context, std::uint32_t color) noexcept {
  const auto result = context().vector->set_color_return;
  trace("color=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(color) + ':' + hex32(result));
  return result;
}

inline std::int32_t __stdcall get_device_caps(
    void* device_context, std::int32_t index) noexcept {
  trace("caps=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(index)));
  return context().vector->dpi;
}

inline std::int32_t __stdcall mul_div(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept {
  const auto result = context().vector->font_scale;
  trace("muldiv=" + hex32(static_cast<std::uint32_t>(number)) + ':' +
        hex32(static_cast<std::uint32_t>(numerator)) + ':' +
        hex32(static_cast<std::uint32_t>(denominator)) + ':' +
        hex32(static_cast<std::uint32_t>(result)));
  return result;
}

inline void* __stdcall create_font(
    std::int32_t height, std::int32_t width, std::int32_t escapement,
    std::int32_t orientation, std::int32_t weight, std::uint32_t italic,
    std::uint32_t underline, std::uint32_t strike_out,
    std::uint32_t character_set, std::uint32_t output_precision,
    std::uint32_t clip_precision, std::uint32_t quality,
    std::uint32_t pitch_and_family, const char* face_name) noexcept {
  trace("font=" + hex32(static_cast<std::uint32_t>(height)) + ':' +
        hex32(static_cast<std::uint32_t>(width)) + ':' +
        hex32(static_cast<std::uint32_t>(escapement)) + ':' +
        hex32(static_cast<std::uint32_t>(orientation)) + ':' +
        hex32(static_cast<std::uint32_t>(weight)) + ':' + hex32(italic) + ':' +
        hex32(underline) + ':' + hex32(strike_out) + ':' +
        hex32(character_set) + ':' + hex32(output_precision) + ':' +
        hex32(clip_precision) + ':' + hex32(quality) + ':' +
        hex32(pitch_and_family) + ':' + bytes_hex(face_name));
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(context().vector->font_handle));
}

inline void* __stdcall select_object(
    void* device_context, void* object) noexcept {
  auto& current = context();
  const auto result = current.select_calls++ == 0U
      ? current.vector->old_font
      : current.vector->selection_base + current.select_calls;
  trace("select=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(object))) + ':' + hex32(result));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(result));
}

inline std::int32_t __stdcall delete_object(void* object) noexcept {
  trace("delete=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))));
  return 1;
}

inline void __fastcall draw_text(
    void*, void*, void* row, char* text,
    caocao::native::NativeTextRectangle* rectangle,
    std::uint32_t flags) noexcept {
  trace("text=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(row) -
      reinterpret_cast<std::uintptr_t>(context().row))) + ':' +
      bytes_hex(text) + ':' + hex32(static_cast<std::uint32_t>(rectangle->left)) +
      ':' + hex32(static_cast<std::uint32_t>(rectangle->top)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle->right)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle->bottom)) + ':' + hex32(flags));
}

inline caocao::native::ActionDialogClassRowRenderDependencies dependencies() {
  return {
      &resolve_identity,
      &prepare_row,
      &send_message,
      &format_name,
      &name_from_identity,
      &first_marker,
      &editable_marker,
      &selection_marker,
      &second_marker,
      &marker_index,
      &marker_image_list,
      &image_list_draw,
      &column_text,
      &set_text_color,
      &get_device_caps,
      &mul_div,
      &create_font,
      &select_object,
      &delete_object,
      &draw_text,
  };
}

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x40> object;
  alignas(8) std::array<std::uint8_t, 0x30> row;
  object.fill(0xA5U);
  row.fill(0xA5U);
  std::array<std::uint8_t, 0x60> vtable{};
  vtable[0x18U] = 0;
  const auto prepare_address = &prepare_row;
  const auto column_text_address = &column_text;
  std::memcpy(vtable.data() + 0x18U, &prepare_address,
              sizeof(prepare_address));
  std::memcpy(vtable.data() + 0x58U, &column_text_address,
              sizeof(column_text_address));
  std::array<std::uint8_t, 64> column_table{};
  for (std::size_t index = 0; index < column_table.size(); ++index) {
    column_table[index] = static_cast<std::uint8_t>(index * 17U + 3U);
  }
  const auto vtable_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(vtable.data()));
  const auto column_table_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(column_table.data()));
  std::memcpy(object.data(), &vtable_address, sizeof(vtable_address));
  std::memcpy(object.data() + 0x10U, &vector.window, sizeof(vector.window));
  object[0x14U] = static_cast<std::uint8_t>(vector.columns);
  std::memcpy(object.data() + 0x18U, &column_table_address,
              sizeof(column_table_address));
  std::memcpy(row.data() + 0x08U, &vector.action_index,
              sizeof(vector.action_index));
  std::memcpy(row.data() + 0x18U, &vector.device_context,
              sizeof(vector.device_context));
  std::memcpy(row.data() + 0x1CU, &vector.left, sizeof(vector.left));
  std::memcpy(row.data() + 0x20U, &vector.top, sizeof(vector.top));
  std::memcpy(row.data() + 0x24U, &vector.right, sizeof(vector.right));
  std::memcpy(row.data() + 0x28U, &vector.bottom, sizeof(vector.bottom));

  auto& current = context();
  current = {};
  current.vector = &vector;
  current.object = object.data();
  current.row = row.data();

  using namespace caocao::native;
  action_dialog_class_row_render_dependencies() = dependencies();
  render_action_dialog_class_row(object.data(), nullptr, row.data());
  reset_action_dialog_class_row_render_dependencies();

  return "name=" + vector.name + " events=" + hex32(fnv1a(
      reinterpret_cast<const std::uint8_t*>(current.events.data()),
      current.events.size())) + " state=" + hex32(fnv1a(
      row.data(), row.size()));
}

}  // namespace action_dialog_class_row_render_test_support
