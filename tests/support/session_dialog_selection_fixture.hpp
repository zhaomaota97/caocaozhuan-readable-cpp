#pragma once

#include <caocao/native/session_dialog_selection.hpp>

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

namespace session_dialog_selection_test_support {

using caocao::native::SessionDialogPoint;
using caocao::native::SessionDialogRectangle;

struct Vector {
  std::string name;
  std::string function;
  std::uint32_t object_seed = 0U;
  std::uint32_t selection = 0U;
  std::uint32_t prior_selection = 0U;
  std::uint32_t item_limit = 0U;
  std::uint32_t selected_count = 0U;
  std::uint32_t maximum_count = 0U;
  std::uint32_t array_seed = 0U;
  std::uint32_t indexed_value = 0U;
  std::uint32_t find_index = 0U;
  std::uint32_t can_grow = 0U;
  std::uint32_t drawable_column = 0U;
  std::uint32_t drawable_row = 0U;
  std::uint32_t string_length = 0U;
  std::uint32_t cursor_x = 0U;
  std::uint32_t cursor_y = 0U;
  std::uint32_t rectangle_left = 0U;
  std::uint32_t rectangle_top = 0U;
  std::uint32_t rectangle_right = 0U;
  std::uint32_t rectangle_bottom = 0U;
  std::uint32_t hit_result = 0U;
  std::uint32_t grid_hit_result = 0U;
};

struct Context {
  const Vector* vector = nullptr;
  const void* dialog = nullptr;
  const void* record = nullptr;
  void* text_renderer = reinterpret_cast<void*>(0x11111111U);
  void* sound_receiver = reinterpret_cast<void*>(0x22222222U);
  void* dialog_window = reinterpret_cast<void*>(0x33333333U);
  void* grid_window = reinterpret_cast<void*>(0x44444444U);
  void* control = reinterpret_cast<void*>(0x55555555U);
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_hex(const std::string& value) {
  if (value.empty()) return 0U;
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 23> columns;
    std::size_t start = 0U;
    for (std::size_t index = 0U; index < columns.size(); ++index) {
      const auto end = line.find('\t', start);
      columns[index] = line.substr(
          start, end == std::string::npos ? std::string::npos : end - start);
      if (end == std::string::npos) break;
      start = end + 1U;
    }
    Vector vector;
    vector.name = columns[0];
    vector.function = columns[1];
    vector.object_seed = parse_hex(columns[2]);
    vector.selection = parse_hex(columns[3]);
    vector.prior_selection = parse_hex(columns[4]);
    vector.item_limit = parse_hex(columns[5]);
    vector.selected_count = parse_hex(columns[6]);
    vector.maximum_count = parse_hex(columns[7]);
    vector.array_seed = parse_hex(columns[8]);
    vector.indexed_value = parse_hex(columns[9]);
    vector.find_index = parse_hex(columns[10]);
    vector.can_grow = parse_hex(columns[11]);
    vector.drawable_column = parse_hex(columns[12]);
    vector.drawable_row = parse_hex(columns[13]);
    vector.string_length = parse_hex(columns[14]);
    vector.cursor_x = parse_hex(columns[15]);
    vector.cursor_y = parse_hex(columns[16]);
    vector.rectangle_left = parse_hex(columns[17]);
    vector.rectangle_top = parse_hex(columns[18]);
    vector.rectangle_right = parse_hex(columns[19]);
    vector.rectangle_bottom = parse_hex(columns[20]);
    vector.hit_result = parse_hex(columns[21]);
    vector.grid_hit_result = parse_hex(columns[22]);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0U; index < count; ++index) {
    output << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return output.str();
}

inline void trace(const std::string& text) {
  context().events += text + ';';
}

inline std::string receiver(const void* pointer) {
  if (pointer == context().dialog) return "dialog";
  if (pointer == context().record) return "record";
  return "other";
}

inline void set_u32(void* object, std::size_t offset, std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value, 4U);
}

inline std::uint32_t get_u32(const void* object, std::size_t offset) {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset, 4U);
  return value;
}

inline void __fastcall render_item(void* object, void*, std::uint32_t index) noexcept {
  trace("render:" + receiver(object) + ':' + hex32(index));
}
inline void __fastcall refresh_details(void* object, void*) noexcept {
  trace("refresh:" + receiver(object));
}
inline std::uint32_t __fastcall drawable_column(
    void* object, void*, std::uint32_t index) noexcept {
  trace("column:" + receiver(object) + ':' + hex32(index));
  return context().vector->drawable_column;
}
inline std::uint32_t __fastcall drawable_row(
    void* object, void*, std::uint32_t index) noexcept {
  trace("row:" + receiver(object) + ':' + hex32(index));
  return context().vector->drawable_row;
}
inline const char* __fastcall record_text(void* record, void*) noexcept {
  trace("text:" + receiver(record));
  return "AB";
}
inline int __cdecl string_length(const char* text) noexcept {
  trace("length:" + std::string(text));
  return static_cast<int>(context().vector->string_length);
}
inline void __cdecl select_surface(std::uint32_t surface) noexcept {
  trace("surface:" + hex32(surface));
}
inline void __fastcall text_value(void* renderer, void*, std::uint32_t value) noexcept {
  trace("text-config:" + receiver(renderer) + ':' + hex32(value));
}
inline void __fastcall move_text(
    void* renderer, void*, std::int32_t x, std::int32_t y) noexcept {
  trace("move:" + receiver(renderer) + ':' +
        hex32(static_cast<std::uint32_t>(x)) + ':' +
        hex32(static_cast<std::uint32_t>(y)));
}
inline void __cdecl draw_text(void* renderer, const char* text) noexcept {
  trace("draw:" + receiver(renderer) + ':' + text);
}
inline std::uint32_t __fastcall indexed_read(
    void* object, void*, std::uint32_t index) noexcept {
  trace("read-indexed:" + receiver(object) + ':' + hex32(index));
  return context().vector->indexed_value;
}
inline void __fastcall indexed_write(
    void* object, void*, std::uint32_t index, std::uint32_t value) noexcept {
  trace("write-indexed:" + receiver(object) + ':' + hex32(index) + ':' +
        hex32(value));
}
inline std::uint8_t __fastcall indexed_byte(
    void* object, void*, std::uint32_t value) noexcept {
  trace("find:" + receiver(object) + ':' + hex32(value));
  return static_cast<std::uint8_t>(context().vector->find_index);
}
inline std::uint32_t __cdecl subtract(std::uint32_t first,
                                      std::uint32_t second) noexcept {
  trace("subtract:" + hex32(first) + ':' + hex32(second));
  return second < first ? first - second : 0U;
}

inline void __fastcall play_sound(
    void* object, void*, std::uint32_t sound, std::uint32_t reset) noexcept {
  trace("sound:" + receiver(object) + ':' + hex32(sound) + ':' + hex32(reset));
}
inline void __fastcall draw_unit(void* object, void*, std::uint32_t index) noexcept {
  trace("draw-unit:" + receiver(object) + ':' + hex32(index));
}
inline void __fastcall draw_overlay(void* object, void*, std::uint32_t index) noexcept {
  trace("draw-overlay:" + receiver(object) + ':' + hex32(index));
}
inline void __fastcall update_status(void* object, void*) noexcept {
  trace("status:" + receiver(object));
}
inline std::uint32_t __fastcall can_grow(void* object, void*) noexcept {
  trace("can-grow:" + receiver(object));
  return context().vector->can_grow;
}
inline std::uint8_t __fastcall hit_test(
    void* object, void*, std::uint32_t x, std::uint32_t y) noexcept {
  trace("hit:" + receiver(object) + ':' + hex32(x) + ':' + hex32(y));
  return static_cast<std::uint8_t>(context().vector->hit_result);
}
inline std::uint8_t __fastcall grid_hit_test(
    void* object, void*, std::uint32_t x, std::uint32_t y) noexcept {
  trace("grid-hit:" + receiver(object) + ':' + hex32(x) + ':' + hex32(y));
  return static_cast<std::uint8_t>(context().vector->grid_hit_result);
}
inline void __fastcall apply_selection(
    void* object, void*, std::uint32_t selection) noexcept {
  trace("apply:" + receiver(object) + ':' + hex32(selection));
}
inline int __stdcall cursor(SessionDialogPoint* point) noexcept {
  trace("cursor");
  point->x = static_cast<std::int32_t>(context().vector->cursor_x);
  point->y = static_cast<std::int32_t>(context().vector->cursor_y);
  return 1;
}
inline int __stdcall rectangle(void* window, SessionDialogRectangle* value) noexcept {
  trace("rect:" + receiver(window));
  value->left = static_cast<std::int32_t>(context().vector->rectangle_left);
  value->top = static_cast<std::int32_t>(context().vector->rectangle_top);
  value->right = static_cast<std::int32_t>(context().vector->rectangle_right);
  value->bottom = static_cast<std::int32_t>(context().vector->rectangle_bottom);
  return 1;
}
inline int __stdcall screen_to_client(void* window, SessionDialogPoint* point) noexcept {
  trace("screen-to-client:" + receiver(window) + ':' +
        hex32(static_cast<std::uint32_t>(point->x)) + ':' +
        hex32(static_cast<std::uint32_t>(point->y)));
  return 1;
}
inline void* __stdcall get_dialog_item(void* window, int item) noexcept {
  trace("item:" + receiver(window) + ':' +
        hex32(static_cast<std::uint32_t>(item)));
  return context().control;
}
inline int __stdcall enable_window(void* window, int enabled) noexcept {
  trace("enable:" + receiver(window) + ':' +
        hex32(static_cast<std::uint32_t>(enabled)));
  return 1;
}

inline void install_dependencies() {
  auto& hooks = caocao::native::session_dialog_selection_dependencies();
  hooks = caocao::native::SessionDialogSelectionDependencies{
      context().text_renderer, context().sound_receiver,
      context().dialog_window, context().grid_window,
      &render_item, &refresh_details, &drawable_column, &drawable_row,
      &record_text, &string_length, &select_surface,
      &text_value, &text_value, &text_value, &text_value, &text_value,
      &move_text, &draw_text, &indexed_read, &indexed_write, &indexed_byte,
      &subtract, &play_sound, &draw_unit, &draw_overlay, &update_status,
      &can_grow, &hit_test, &grid_hit_test, &apply_selection, &cursor,
      &rectangle, &screen_to_client, &get_dialog_item, &enable_window,
  };
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 0x300> object{};
  object.fill(static_cast<std::uint8_t>(vector.object_seed));
  std::array<std::uint8_t, 0x40> record{};
  record.fill(static_cast<std::uint8_t>(vector.object_seed ^ 0x5AU));
  std::array<void*, 256> table{};
  table.fill(record.data());
  void* table_pointer = table.data();
  std::memcpy(object.data(), &table_pointer, sizeof(table_pointer));
  set_u32(object.data(), 0x08U, vector.prior_selection & 0xFFU);
  set_u32(object.data(), 0x108U, vector.selected_count);
  set_u32(object.data(), 0x10CU, vector.maximum_count);
  set_u32(object.data(), 0x110U, vector.item_limit);
  void* window = context().dialog_window;
  std::memcpy(object.data() + 0x88U, &window, sizeof(window));
  for (std::uint32_t index = 0U; index < 16U; ++index) {
    object[0x28U + index] = static_cast<std::uint8_t>(vector.array_seed + index);
  }
  context() = Context{};
  context().vector = &vector;
  context().dialog = object.data();
  context().record = record.data();
  install_dependencies();
  if (vector.function == "apply") {
    caocao::native::apply_session_dialog_selection(
        object.data(), nullptr, vector.selection);
  } else {
    caocao::native::toggle_session_dialog_selection(
        object.data(), nullptr, vector.selection);
  }
  caocao::native::reset_session_dialog_selection_dependencies();
  const auto line =
      std::string("name=") + vector.name + " function=" + vector.function +
      " selection=" + hex32(get_u32(object.data(), 0x08U)) +
      " count=" + hex32(get_u32(object.data(), 0x108U)) +
      " items=" + hex_bytes(object.data() + 0x28U, 16U) +
      " events=" + context().events;
  return line;
}

}  // namespace session_dialog_selection_test_support
