#pragma once

#include <caocao/native/dialog_action_query.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace dialog_action_query_test_support {

struct Vector {
  std::string name;
  std::uint32_t map_width{0};
  std::uint32_t map_height{0};
  std::uint32_t action_index{0};
  std::uint32_t record_width{0};
  std::uint32_t row_count{0};
  std::uint32_t advance{0};
  std::uint32_t select_row{0};
  std::uint32_t interaction{0};
  std::uint32_t top_layer{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string trace;
  std::uint32_t cursor_calls{0};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string output(8U, '0');
  for (auto index = output.size(); index != 0U; --index) {
    output[index - 1U] = digits[value & 0xFU];
    value >>= 4U;
  }
  return output;
}

inline std::uint32_t bits(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::uint8_t* fake_buffer(std::uint32_t offset) {
  return reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(0x10000000U + offset));
}

inline std::uint32_t panel_x(const Vector& vector) {
  return static_cast<std::uint32_t>(
      caocao::native::dialog_action_query_text_column(
          vector.map_width >> 1U)) << 3U;
}

inline std::uint32_t selected_y(const Vector& vector) {
  const auto window_y = (vector.map_height >> 1U) - 0x30U;
  return caocao::native::dialog_action_query_row_y(
      window_y, 0x1E + static_cast<std::int32_t>(vector.select_row) * 0x14);
}

inline bool has_hittable_selection(const Vector& vector) {
  const auto text_x = caocao::native::dialog_action_query_text_column(
      vector.map_width >> 1U);
  const auto x = static_cast<std::uint32_t>(text_x) << 3U;
  if (x + 0x120U < x) return false;
  const auto cursor_x = x + 5U;
  const auto cursor_y = selected_y(vector) + 3U;
  const auto window_y = (vector.map_height >> 1U) - 0x30U;
  const auto row_y = caocao::native::dialog_action_query_row_y(
      window_y, 0x1E + static_cast<std::int32_t>(vector.select_row) * 0x14);
  return cursor_x >= x && cursor_x < x + 0x120U &&
      cursor_y >= row_y && cursor_y < row_y + 0x12U;
}

inline std::uint32_t __fastcall map_width(
    const void* object, void*) noexcept {
  context().trace += "mw=" + hex32(bits(object)) + ';';
  return context().vector->map_width;
}

inline std::uint32_t __fastcall map_height(
    const void* object, void*) noexcept {
  context().trace += "mh=" + hex32(bits(object)) + ';';
  return context().vector->map_height;
}

inline void __cdecl drain() noexcept {
  context().trace += "drain;";
}

inline void __fastcall set_text_state(
    void*, void*, std::uint32_t value) noexcept {
  context().trace += "state=" + hex32(value) + ';';
}

inline void __fastcall set_text_tail(
    void*, void*, std::uint32_t value) noexcept {
  context().trace += "tail=" + hex32(value) + ';';
}

inline void __cdecl retain_frame() noexcept {
  context().trace += "retain;";
}

inline void __fastcall draw_window(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height,
    std::uint32_t style) noexcept {
  context().trace += "window=" + hex32(bits(object)) + ':' +
      hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
      hex32(height) + ':' + hex32(style) + ';';
}

inline void __cdecl release_frame() noexcept {
  context().trace += "release;";
}

inline void __cdecl configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail) noexcept {
  context().trace += "surface=" + hex32(state) + ':' + hex32(color) +
      ':' + hex32(tail) + ';';
}

inline std::uint32_t __fastcall container(
    void* object, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  context().trace += "container=" + hex32(bits(object)) + ':' +
      hex32(offset) + ':' + hex32(first) + ':' + hex32(count) + ';';
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(fake_buffer(offset)));
}

inline std::int32_t __fastcall record_width(
    const void* record, void*) noexcept {
  context().trace += "record=" + hex32(bits(record)) + ';';
  return static_cast<std::int32_t>(context().vector->record_width);
}

inline std::uint32_t __fastcall decode(
    void* resource, void*, std::int32_t index,
    std::uint8_t* output) noexcept {
  context().trace += "decode=" + hex32(bits(resource)) + ':' +
      hex32(static_cast<std::uint32_t>(index)) + ':' +
      hex32(bits(output)) + ';';
  return 1U;
}

inline void __cdecl capture(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  context().trace += "capture=" +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(width) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(bits(bitmap)) + ';';
}

inline void __cdecl blend(
    std::int32_t width, std::int32_t height,
    const std::uint8_t* source, const std::uint8_t* mask,
    std::uint8_t* output, std::uint8_t frame, std::int32_t mode,
    const std::uint8_t* palette, std::uint8_t palette_mode) noexcept {
  context().trace += "blend=" +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' + hex32(bits(source)) +
      ':' + hex32(bits(mask)) + ':' + hex32(bits(output)) + ':' +
      hex32(frame) + ':' + hex32(static_cast<std::uint32_t>(mode)) + ':' +
      hex32(bits(palette)) + ':' + hex32(palette_mode) + ';';
}

inline void __cdecl draw(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  context().trace += "draw=" +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(width) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(bits(bitmap)) + ';';
}

inline void __cdecl fill(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t mode,
    std::uint32_t color) noexcept {
  context().trace += "fill=" +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(static_cast<std::uint32_t>(mode)) + ':' + hex32(color) + ';';
}

inline void __fastcall set_text_color(
    void*, void*, std::uint32_t value) noexcept {
  context().trace += "color=" + hex32(value) + ';';
}

inline std::int32_t __cdecl render_text(
    std::uint32_t x, std::int32_t y, const std::uint8_t* text,
    std::int32_t interactive) noexcept {
  context().trace += "text=" + hex32(x) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' +
      hex32(text[0]) + ':' + hex32(static_cast<std::uint32_t>(interactive)) +
      ';';
  return static_cast<std::int32_t>(context().vector->advance);
}

inline void* __cdecl clear(
    void* memory, std::int32_t value, std::uint32_t count) noexcept {
  context().trace += "clear=" + hex32(static_cast<std::uint32_t>(value)) +
      ':' + hex32(count) + ';';
  return std::memset(memory, value, count);
}

inline void __cdecl send_mouse_move() noexcept {
  context().trace += "send;";
}

inline void __fastcall show_cursor(void* object) noexcept {
  context().trace += "cursor=" + hex32(bits(object)) + ';';
}

inline void __cdecl pump() noexcept {
  context().trace += "pump;";
}

inline std::uint32_t __fastcall cursor_x(
    const void* object, void*) noexcept {
  const auto value = context().cursor_calls == 0U
      ? panel_x(*context().vector) - 1U
      : panel_x(*context().vector) + 5U;
  context().trace += "x=" + hex32(bits(object)) + ':' + hex32(value) + ';';
  return value;
}

inline std::uint32_t __fastcall cursor_y(
    const void* object, void*) noexcept {
  const auto value = context().cursor_calls == 0U
      ? 0x11111111U : selected_y(*context().vector) + 3U;
  context().trace += "y=" + hex32(bits(object)) + ':' + hex32(value) + ';';
  if (context().cursor_calls < 2U) ++context().cursor_calls;
  return value;
}

inline std::uint32_t __cdecl read_interaction() noexcept {
  context().trace += "interaction;";
  return context().vector->interaction;
}

inline void __cdecl transform(
    std::uint8_t* bytes, std::uint32_t width, std::uint32_t rows,
    std::uint32_t mode) noexcept {
  context().trace += "transform=" + hex32(bits(bytes)) + ':' +
      hex32(width) + ':' + hex32(rows) + ':' + hex32(mode) + ';';
}

inline void __fastcall set_deadline(
    void*, void*, std::uint32_t amount) noexcept {
  context().trace += "deadline=" + hex32(amount) + ';';
}

inline void __cdecl wait() noexcept {
  context().trace += "wait;";
}

inline std::uint32_t __fastcall top_layer(
    void* object, void*) noexcept {
  context().trace += "top=" + hex32(bits(object)) + ';';
  return context().vector->top_layer;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline Vector parse_vector(const std::string& line) {
  std::istringstream row(line);
  Vector vector;
  std::string width;
  std::string height;
  std::string action;
  std::string record;
  std::string rows;
  std::string advance;
  std::string selected;
  std::string interaction;
  std::string top;
  row >> vector.name >> width >> height >> action >> record >> rows >>
      advance >> selected >> interaction >> top;
  if (!row) throw std::runtime_error("invalid vector row: " + line);
  vector.map_width = parse_hex(width);
  vector.map_height = parse_hex(height);
  vector.action_index = parse_hex(action);
  vector.record_width = parse_hex(record);
  vector.row_count = parse_hex(rows);
  vector.advance = parse_hex(advance);
  vector.select_row = parse_hex(selected);
  vector.interaction = parse_hex(interaction);
  vector.top_layer = parse_hex(top);
  if (vector.row_count == 0U || vector.row_count > 3U ||
      vector.advance == 0U || vector.select_row >= vector.row_count) {
    throw std::runtime_error("invalid action query vector: " + line);
  }
  if (!has_hittable_selection(vector)) {
    throw std::runtime_error(
        "action query vector has no deterministic selection: " + line);
  }
  return vector;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open " + path);
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty()) vectors.push_back(parse_vector(line));
  }
  if (vectors.empty()) throw std::runtime_error("empty vector file");
  return vectors;
}

inline std::string run(const Vector& vector) {
  context() = {&vector, std::string(), 0U};
  auto dependencies = caocao::native::dialog_action_query_dependencies();
  dependencies.map_height = &map_height;
  dependencies.map_width = &map_width;
  dependencies.drain_messages = &drain;
  dependencies.set_text_state = &set_text_state;
  dependencies.set_text_tail = &set_text_tail;
  dependencies.retain_frame = &retain_frame;
  dependencies.draw_window = &draw_window;
  dependencies.release_frame = &release_frame;
  dependencies.configure_surface = &configure_surface;
  dependencies.container = &container;
  dependencies.record_width = &record_width;
  dependencies.decode = &decode;
  dependencies.capture = &capture;
  dependencies.blend = &blend;
  dependencies.draw = &draw;
  dependencies.fill = &fill;
  dependencies.set_text_color = &set_text_color;
  dependencies.render_text = &render_text;
  dependencies.clear = &clear;
  dependencies.send_mouse_move = &send_mouse_move;
  dependencies.show_cursor = &show_cursor;
  dependencies.pump = &pump;
  dependencies.cursor_x = &cursor_x;
  dependencies.cursor_y = &cursor_y;
  dependencies.read_interaction = &read_interaction;
  dependencies.transform = &transform;
  dependencies.set_deadline = &set_deadline;
  dependencies.wait = &wait;
  dependencies.draw_top_layer = &top_layer;
  caocao::native::dialog_action_query_dependencies() = dependencies;

  std::vector<std::uint8_t> text(
      static_cast<std::size_t>(vector.row_count * vector.advance + 1U), 0U);
  for (std::uint32_t row = 0; row < vector.row_count; ++row) {
    for (std::uint32_t column = 0; column < vector.advance; ++column) {
      text[static_cast<std::size_t>(row) * vector.advance + column] =
          static_cast<std::uint8_t>('A' + row);
    }
  }
  const auto result = caocao::native::query_dialog_action(
      reinterpret_cast<const std::uint16_t*>(text.data()),
      static_cast<std::int32_t>(vector.action_index));
  caocao::native::reset_dialog_action_query_dependencies();
  return "case=" + vector.name + " trace=" + context().trace +
      " result=" + hex32(result);
}

}  // namespace dialog_action_query_test_support
