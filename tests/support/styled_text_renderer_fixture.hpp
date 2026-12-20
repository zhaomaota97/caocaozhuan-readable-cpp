#pragma once

#include <caocao/native/styled_text_renderer.hpp>

#include <array>
#include <bit>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace styled_text_renderer_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t mode = 0;
  std::int32_t ratio = 0;
  std::int32_t split_numerator = 0;
  std::int32_t split_denominator = 0;
  std::uint32_t flags = 0;
  std::int32_t field10 = 0;
  std::uint32_t field14 = 0;
  std::int32_t field18 = 0;
  std::uint32_t field1c = 0;
  StyledTextRectangle rectangle{};
  std::string text;
  std::uint32_t sys18 = 0;
  std::uint32_t sys15 = 0;
  std::uint32_t sys8 = 0;
  std::int32_t device_caps = 0;
  std::int32_t initialize_result = 0;
  std::int32_t render_result = 0;
};

inline constexpr std::uint32_t kDeviceContext = 0x00DC0001U;
inline constexpr std::uint32_t kBrush = 0x00B70001U;
inline constexpr std::uint32_t kRegion = 0x00A70001U;
inline constexpr std::uint32_t kFont = 0x00F00001U;
inline constexpr std::uint32_t kPreviousFont = 0x0B0B0001U;
inline constexpr std::uint32_t kRestoredFont = 0x0B0B0002U;

inline const Vector* current = nullptr;
inline std::string events;

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::int32_t parse_signed(const std::string& text) {
  return std::bit_cast<std::int32_t>(parse_word(text));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::string signed_hex(std::int32_t value) {
  return hex32(std::bit_cast<std::uint32_t>(value));
}

inline std::string rectangle_text(const StyledTextRectangle& rectangle) {
  return signed_hex(rectangle.left) + ':' + signed_hex(rectangle.top) + ':' +
         signed_hex(rectangle.right) + ':' + signed_hex(rectangle.bottom);
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline void store_u32(void* object, std::size_t offset,
                      std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

inline std::uint32_t load_u32(const void* object, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

inline std::string surface_words(const void* surface) {
  std::string result;
  for (std::size_t index = 0; index < 7; ++index) {
    if (index != 0) result += ',';
    result += hex32(load_u32(surface, index * 4U));
  }
  return result;
}

inline std::uint32_t __stdcall get_sys_color(std::int32_t index) noexcept {
  std::uint32_t value = 0;
  if (index == 0x12) value = current->sys18;
  else if (index == 0x0F) value = current->sys15;
  else if (index == 0x08) value = current->sys8;
  events += "sys=" + hex32(static_cast<std::uint32_t>(index)) + ':' +
            hex32(value) + ';';
  return value;
}

inline void* __stdcall create_solid_brush(std::uint32_t color) noexcept {
  events += "brush=" + hex32(color) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(kBrush));
}

inline std::int32_t __stdcall fill_rect(
    void* device_context, const StyledTextRectangle* rectangle,
    void* brush) noexcept {
  events += "fill=" + hex32(pointer_value(device_context)) + ':' +
            rectangle_text(*rectangle) + ':' + hex32(pointer_value(brush)) +
            ';';
  return 1;
}

inline std::int32_t __stdcall delete_object(void* object) noexcept {
  events += "delete=" + hex32(pointer_value(object)) + ';';
  return 1;
}

inline void* __stdcall create_rectangle_region(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom) noexcept {
  events += "region=" + signed_hex(left) + ':' + signed_hex(top) + ':' +
            signed_hex(right) + ':' + signed_hex(bottom) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(kRegion));
}

inline std::int32_t __stdcall select_clip_region(
    void* device_context, void* region) noexcept {
  events += "clip=" + hex32(pointer_value(device_context)) + ':' +
            hex32(pointer_value(region)) + ';';
  return 1;
}

inline std::int32_t __stdcall set_rectangle_region(
    void* region, std::int32_t left, std::int32_t top,
    std::int32_t right, std::int32_t bottom) noexcept {
  events += "set-region=" + hex32(pointer_value(region)) + ':' +
            signed_hex(left) + ':' + signed_hex(top) + ':' +
            signed_hex(right) + ':' + signed_hex(bottom) + ';';
  return 1;
}

inline std::int32_t __stdcall set_background_mode(
    void* device_context, std::int32_t mode) noexcept {
  events += "bk=" + hex32(pointer_value(device_context)) + ':' +
            signed_hex(mode) + ';';
  return 2;
}

inline std::int32_t __stdcall get_device_caps(
    void* device_context, std::int32_t index) noexcept {
  events += "caps=" + hex32(pointer_value(device_context)) + ':' +
            signed_hex(index) + '=' + signed_hex(current->device_caps) + ';';
  return current->device_caps;
}

inline std::int32_t __stdcall mul_div(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept {
  const auto quotient = static_cast<std::int64_t>(number) * numerator /
                        denominator;
  const auto result = std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(quotient));
  events += "muldiv=" + signed_hex(number) + ':' + signed_hex(numerator) +
            ':' + signed_hex(denominator) + '=' + signed_hex(result) + ';';
  return result;
}

inline void* __stdcall create_font(
    std::int32_t height, std::int32_t width, std::int32_t escapement,
    std::int32_t orientation, std::int32_t weight, std::uint32_t italic,
    std::uint32_t underline, std::uint32_t strike_out,
    std::uint32_t character_set, std::uint32_t output_precision,
    std::uint32_t clip_precision, std::uint32_t quality,
    std::uint32_t pitch_and_family, const char* face_name) noexcept {
  events += "font=" + signed_hex(height) + ':' + signed_hex(width) + ':' +
            signed_hex(escapement) + ':' + signed_hex(orientation) + ':' +
            signed_hex(weight) + ':' + hex32(italic) + ':' +
            hex32(underline) + ':' + hex32(strike_out) + ':' +
            hex32(character_set) + ':' + hex32(output_precision) + ':' +
            hex32(clip_precision) + ':' + hex32(quality) + ':' +
            hex32(pitch_and_family) + ':';
  for (std::size_t index = 0; index < 5; ++index) {
    events += hex32(static_cast<std::uint8_t>(face_name[index]));
  }
  events += ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(kFont));
}

inline void* __stdcall select_object(
    void* device_context, void* object) noexcept {
  const auto object_value = pointer_value(object);
  const auto result = object_value == kFont ? kPreviousFont : kRestoredFont;
  events += "select=" + hex32(pointer_value(device_context)) + ':' +
            hex32(object_value) + '=' + hex32(result) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(result));
}

inline std::uint32_t __stdcall set_text_color(
    void* device_context, std::uint32_t color) noexcept {
  events += "text-color=" + hex32(pointer_value(device_context)) + ':' +
            hex32(color) + ';';
  return 0x00ABCDEFU;
}

inline std::int32_t __stdcall draw_text(
    void* device_context, const char* text, std::int32_t length,
    StyledTextRectangle* rectangle, std::uint32_t flags) noexcept {
  events += "draw=" + hex32(pointer_value(device_context)) + ':' + text +
            ':' + std::to_string(length) + ':' +
            rectangle_text(*rectangle) + ':' + hex32(flags) + ';';
  return length;
}

inline void __cdecl format_text(
    char* output, const char* format, ...) noexcept {
  va_list arguments;
  va_start(arguments, format);
  va_list copy;
  va_copy(copy, arguments);
  std::vsnprintf(output, 0x1C, format, copy);
  va_end(copy);

  events += "format=";
  events += format;
  if (std::strcmp(format, "%s ") == 0) {
    const char* const value = va_arg(arguments, const char*);
    events += ':';
    events += value;
  } else {
    const auto first = va_arg(arguments, std::int32_t);
    events += ':' + signed_hex(first);
    if (std::strstr(format, "/") != nullptr) {
      const auto second = va_arg(arguments, std::int32_t);
      events += ':' + signed_hex(second);
    }
  }
  va_end(arguments);
  events += ';';
}

inline std::uint32_t __cdecl string_length(const char* text) noexcept {
  const auto length = static_cast<std::uint32_t>(std::strlen(text));
  events += "length=" + std::string(text) + ':' +
            hex32(length) + ';';
  return length;
}

inline std::uint32_t __cdecl resolve_image(
    void* container, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  const auto source = 0xD0000000U + offset;
  events += "image=" + hex32(pointer_value(container)) + ':' +
            hex32(offset) + ':' + hex32(first_index) + ':' + hex32(count) +
            '=' + hex32(source) + ';';
  return source;
}

inline std::int32_t __cdecl initialize_surface(
    void* surface, const void* source, std::uint32_t width,
    std::uint32_t height) noexcept {
  events += "init-surface=" + surface_words(surface) + ':' +
            hex32(pointer_value(source)) + ':' + hex32(width) + ':' +
            hex32(height) + '=' + signed_hex(current->initialize_result) + ';';
  return current->initialize_result;
}

inline std::int32_t __cdecl render_surface(
    void* surface, void* device_context, std::int32_t x,
    std::int32_t y, std::int32_t width, std::int32_t height) noexcept {
  events += "render-surface=" + surface_words(surface) + ':' +
            hex32(pointer_value(device_context)) + ':' + signed_hex(x) + ':' +
            signed_hex(y) + ':' + signed_hex(width) + ':' + signed_hex(height) +
            '=' + signed_hex(current->render_result) + ';';
  return current->render_result;
}

inline void* __cdecl clear_surface(void* surface) noexcept {
  events += "clear-surface;";
  std::memset(surface, 0, 7U * sizeof(std::uint32_t));
  return surface;
}

inline void __fastcall destroy_surface(
    void* surface, void* unused_edx) noexcept {
  (void)surface;
  (void)unused_edx;
  events += "destroy-surface;";
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  styled_text_dependencies() = {
      &get_sys_color,
      &create_solid_brush,
      &fill_rect,
      &delete_object,
      &create_rectangle_region,
      &select_clip_region,
      &set_rectangle_region,
      &set_background_mode,
      &get_device_caps,
      &mul_div,
      &create_font,
      &select_object,
      &set_text_color,
      &draw_text,
      &format_text,
      &string_length,
      &resolve_image,
      &initialize_surface,
      &render_surface,
      &clear_surface,
      &destroy_surface,
  };

  std::array<std::uint8_t, 0x20> block{};
  block.fill(0xA5U);
  store_u32(block.data(), 0x00U,
            std::bit_cast<std::uint32_t>(vector.ratio));
  store_u32(block.data(), 0x04U,
            std::bit_cast<std::uint32_t>(vector.split_numerator));
  store_u32(block.data(), 0x08U,
            std::bit_cast<std::uint32_t>(vector.split_denominator));
  store_u32(block.data(), 0x0CU, vector.flags);
  store_u32(block.data(), 0x10U,
            std::bit_cast<std::uint32_t>(vector.field10));
  store_u32(block.data(), 0x14U, vector.field14);
  store_u32(block.data(), 0x18U,
            std::bit_cast<std::uint32_t>(vector.field18));
  store_u32(block.data(), 0x1CU, vector.field1c);

  auto rectangle = vector.rectangle;
  const auto* text = vector.text == "<null>" ? nullptr : vector.text.c_str();
  render_styled_text_46146f(
      block.data(), nullptr,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(kDeviceContext)),
      &rectangle, text, vector.mode);
  reset_styled_text_dependencies();
  current = nullptr;

  return "name=" + vector.name + " trace=" + events +
         " object=" + hex32(load_u32(block.data(), 0x00U)) + ':' +
         hex32(load_u32(block.data(), 0x04U)) + ':' +
         hex32(load_u32(block.data(), 0x08U)) + ':' +
         hex32(load_u32(block.data(), 0x0CU)) + ':' +
         hex32(load_u32(block.data(), 0x10U)) + ':' +
         hex32(load_u32(block.data(), 0x14U)) + ':' +
         hex32(load_u32(block.data(), 0x18U)) + ':' +
         hex32(load_u32(block.data(), 0x1CU)) +
         " rect=" + rectangle_text(rectangle);
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 21U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.mode = parse_word(fields[1]);
    vector.ratio = parse_signed(fields[2]);
    vector.split_numerator = parse_signed(fields[3]);
    vector.split_denominator = parse_signed(fields[4]);
    vector.flags = parse_word(fields[5]);
    vector.field10 = parse_signed(fields[6]);
    vector.field14 = parse_word(fields[7]);
    vector.field18 = parse_signed(fields[8]);
    vector.field1c = parse_word(fields[9]);
    vector.rectangle = {
        parse_signed(fields[10]), parse_signed(fields[11]),
        parse_signed(fields[12]), parse_signed(fields[13])};
    vector.text = fields[14];
    vector.sys18 = parse_word(fields[15]);
    vector.sys15 = parse_word(fields[16]);
    vector.sys8 = parse_word(fields[17]);
    vector.device_caps = parse_signed(fields[18]);
    vector.initialize_result = parse_signed(fields[19]);
    vector.render_result = parse_signed(fields[20]);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

}  // namespace styled_text_renderer_test_support
