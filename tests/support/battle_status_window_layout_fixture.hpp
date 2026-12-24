#pragma once

#include <caocao/native/battle_status_window_layout.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace battle_status_window_layout_test_support {

using caocao::native::BattleStatusWindowPoint;
using caocao::native::BattleStatusWindowRectangle;

struct Vector {
  std::string name;
  std::uint8_t unit_x{};
  std::uint8_t unit_y{};
  std::int32_t count{};
  std::int32_t item_result{};
  BattleStatusWindowRectangle item_rectangle{};
  BattleStatusWindowRectangle client_rectangle{};
  BattleStatusWindowRectangle main_rectangle{};
  BattleStatusWindowRectangle child_rectangle{};
  BattleStatusWindowRectangle list_rectangle{};
  std::int32_t screen_client_dx{};
  std::int32_t screen_client_dy{};
  std::int32_t window_client_dx{};
  std::int32_t window_client_dy{};
  std::uint32_t parent{};
  std::uint32_t map_origin_x{};
  std::uint32_t map_grid_x{};
  std::uint32_t map_origin_y{};
  std::uint32_t map_grid_y{};
  std::uint32_t screen_width{};
  std::uint32_t screen_height{};
};

struct Context {
  const Vector* vector{};
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_u32(const std::string& text) {
  return text.empty() ? 0U
                      : static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::int32_t parse_i32(const std::string& text) {
  return static_cast<std::int32_t>(parse_u32(text));
}

inline std::vector<std::string> split(const std::string& text, char delimiter) {
  std::vector<std::string> fields;
  std::stringstream stream(text);
  std::string field;
  while (std::getline(stream, field, delimiter)) fields.push_back(field);
  return fields;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline void event(const std::string& value) {
  context().events += value;
}

inline BattleStatusWindowRectangle parse_rectangle(
    const std::vector<std::string>& fields, std::size_t offset) {
  return {parse_i32(fields[offset]), parse_i32(fields[offset + 1]),
          parse_i32(fields[offset + 2]), parse_i32(fields[offset + 3])};
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() != 36U) std::abort();
    Vector value;
    value.name = fields[0];
    value.unit_x = static_cast<std::uint8_t>(parse_u32(fields[1]));
    value.unit_y = static_cast<std::uint8_t>(parse_u32(fields[2]));
    value.count = parse_i32(fields[3]);
    value.item_result = parse_i32(fields[4]);
    value.item_rectangle = parse_rectangle(fields, 5);
    value.client_rectangle = parse_rectangle(fields, 9);
    value.main_rectangle = parse_rectangle(fields, 13);
    value.child_rectangle = parse_rectangle(fields, 17);
    value.list_rectangle = parse_rectangle(fields, 21);
    value.screen_client_dx = parse_i32(fields[25]);
    value.screen_client_dy = parse_i32(fields[26]);
    value.window_client_dx = parse_i32(fields[27]);
    value.window_client_dy = parse_i32(fields[28]);
    value.parent = parse_u32(fields[29]);
    value.map_origin_x = parse_u32(fields[30]);
    value.map_grid_x = parse_u32(fields[31]);
    value.map_origin_y = parse_u32(fields[32]);
    value.map_grid_y = parse_u32(fields[33]);
    value.screen_width = parse_u32(fields[34]);
    value.screen_height = parse_u32(fields[35]);
    vectors.push_back(value);
  }
  return vectors;
}

inline std::string rectangle_text(const BattleStatusWindowRectangle& value) {
  return hex8(static_cast<std::uint32_t>(value.left)) + ':' +
         hex8(static_cast<std::uint32_t>(value.top)) + ':' +
         hex8(static_cast<std::uint32_t>(value.right)) + ':' +
         hex8(static_cast<std::uint32_t>(value.bottom));
}

inline void copy_rectangle(BattleStatusWindowRectangle* output,
                           const BattleStatusWindowRectangle& value) {
  std::memcpy(output, &value, sizeof(value));
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  if (message == 0x1004U) {
    if (window != reinterpret_cast<void*>(0x7000U)) std::abort();
    event("c:" + hex8(static_cast<std::uint32_t>(context().vector->count)) + '/');
    return context().vector->count;
  }
  if (message == 0x1007U) {
    if (window != reinterpret_cast<void*>(0x7000U) || wparam != 0U) {
      std::abort();
    }
    const auto* values = reinterpret_cast<const std::uint32_t*>(lparam);
    event("i:");
    for (std::size_t index = 0; index < 9; ++index) {
      event(hex8(values[index]) + (index == 8U ? "/" : ":"));
    }
    return 1;
  }
  if (message == 0x100eU) {
    if (window != reinterpret_cast<void*>(0x7000U) || wparam != 0U) {
      std::abort();
    }
    auto* rectangle = reinterpret_cast<BattleStatusWindowRectangle*>(lparam);
    event("g/");
    copy_rectangle(rectangle, context().vector->item_rectangle);
    event("G:" + rectangle_text(*rectangle) + '/');
    return context().vector->item_result;
  }
  if (message == 0x1008U) {
    if (window != reinterpret_cast<void*>(0x7000U) || wparam != 0U) {
      std::abort();
    }
    event("z/");
    return 1;
  }
  std::abort();
}

inline std::int32_t __stdcall show_scroll_bar(
    void* window, std::int32_t bar, std::int32_t show) noexcept {
  if (window != reinterpret_cast<void*>(0x7000U)) std::abort();
  event("b:" + hex8(static_cast<std::uint32_t>(bar)) + ':' +
        hex8(static_cast<std::uint32_t>(show)) + '/');
  return 1;
}

inline std::int32_t __stdcall get_client_rectangle(
    void* window, BattleStatusWindowRectangle* rectangle) noexcept {
  if (window != reinterpret_cast<void*>(0x7000U)) std::abort();
  copy_rectangle(rectangle, context().vector->client_rectangle);
  event("cc:" + rectangle_text(*rectangle) + '/');
  return 1;
}

inline std::int32_t __stdcall get_window_rectangle(
    void* window, BattleStatusWindowRectangle* rectangle) noexcept {
  const auto* vector = context().vector;
  BattleStatusWindowRectangle value{};
  char label = '?';
  if (window == reinterpret_cast<void*>(0x6000U)) {
    value = vector->main_rectangle;
    label = 'm';
  } else if (window == reinterpret_cast<void*>(0x7000U)) {
    value = vector->list_rectangle;
    label = 'l';
  } else if (window == reinterpret_cast<void*>(0x7100U)) {
    value = vector->child_rectangle;
    label = 'h';
  } else {
    std::abort();
  }
  copy_rectangle(rectangle, value);
  event("w:");
  event(std::string(1, label) + ':' + rectangle_text(value) + '/');
  return 1;
}

inline std::int32_t __stdcall set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept {
  if (insert_after != nullptr) std::abort();
  event("p:" + hex8(reinterpret_cast<std::uintptr_t>(window)) + ':' +
        hex8(static_cast<std::uint32_t>(x)) + ':' +
        hex8(static_cast<std::uint32_t>(y)) + ':' +
        hex8(static_cast<std::uint32_t>(width)) + ':' +
        hex8(static_cast<std::uint32_t>(height)) + ':' + hex8(flags) + '/');
  return 1;
}

inline void* __stdcall get_dialog_item(
    void* dialog, std::int32_t item) noexcept {
  if (dialog != reinterpret_cast<void*>(0x6000U) || item != 2) std::abort();
  event("di:" + hex8(static_cast<std::uint32_t>(item)) + '/');
  return reinterpret_cast<void*>(0x7100U);
}

inline std::int32_t __stdcall screen_to_client(
    void* window, BattleStatusWindowPoint* point) noexcept {
  if (window != reinterpret_cast<void*>(0x6000U)) std::abort();
  event("st:" + hex8(static_cast<std::uint32_t>(point->x)) + ':' +
        hex8(static_cast<std::uint32_t>(point->y)) + '/');
  point->x = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(point->x) +
      static_cast<std::uint32_t>(context().vector->screen_client_dx));
  point->y = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(point->y) +
      static_cast<std::uint32_t>(context().vector->screen_client_dy));
  return 1;
}

inline std::int32_t __stdcall client_to_screen(
    void* window, BattleStatusWindowPoint* point) noexcept {
  if (window != reinterpret_cast<void*>(0x8000U)) std::abort();
  event("ct:" + hex8(static_cast<std::uint32_t>(point->x)) + ':' +
        hex8(static_cast<std::uint32_t>(point->y)) + '/');
  point->x = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(point->x) +
      static_cast<std::uint32_t>(context().vector->window_client_dx));
  point->y = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(point->y) +
      static_cast<std::uint32_t>(context().vector->window_client_dy));
  return 1;
}

inline void* __stdcall get_parent(void* window) noexcept {
  if (window != reinterpret_cast<void*>(0x6000U)) std::abort();
  event("pa:" + hex8(context().vector->parent) + '/');
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(context().vector->parent));
}

inline void* __fastcall unit_coordinates(const void* record, void*) noexcept {
  if (record != reinterpret_cast<void*>(0x5000U)) std::abort();
  static std::array<std::uint8_t, 2> coordinates;
  coordinates[0] = context().vector->unit_x;
  coordinates[1] = context().vector->unit_y;
  event("u:" + hex8(coordinates[0]) + ':' + hex8(coordinates[1]) + '/');
  return coordinates.data();
}

inline std::uint32_t __fastcall map_origin_x(const void*, void*) noexcept {
  event("x0:" + hex8(context().vector->map_origin_x) + '/');
  return context().vector->map_origin_x;
}

inline std::uint32_t __fastcall map_grid_x(const void*, void*) noexcept {
  event("x1:" + hex8(context().vector->map_grid_x) + '/');
  return context().vector->map_grid_x;
}

inline std::uint32_t __fastcall map_origin_y(const void*, void*) noexcept {
  event("y0:" + hex8(context().vector->map_origin_y) + '/');
  return context().vector->map_origin_y;
}

inline std::uint32_t __fastcall map_grid_y(const void*, void*) noexcept {
  event("y1:" + hex8(context().vector->map_grid_y) + '/');
  return context().vector->map_grid_y;
}

inline std::uint32_t __fastcall screen_width(const void*, void*) noexcept {
  event("sw:" + hex8(context().vector->screen_width) + '/');
  return context().vector->screen_width;
}

inline std::uint32_t __fastcall screen_height(const void*, void*) noexcept {
  event("sh:" + hex8(context().vector->screen_height) + '/');
  return context().vector->screen_height;
}

inline const caocao::native::BattleStatusWindowLayoutDependencies kHooks = {
    &send_message,
    &show_scroll_bar,
    &get_client_rectangle,
    &get_window_rectangle,
    &set_window_position,
    &get_dialog_item,
    &screen_to_client,
    &client_to_screen,
    &get_parent,
    &unit_coordinates,
    &map_origin_x,
    &map_grid_x,
    &map_origin_y,
    &map_grid_y,
    &screen_width,
    &screen_height,
};

inline std::string run(const Vector& vector) {
  auto& state = context();
  state.vector = &vector;
  state.events.clear();
  auto& dependencies =
      caocao::native::battle_status_window_layout_dependencies();
  dependencies = kHooks;
  const auto result = caocao::native::layout_battle_status_window(
      reinterpret_cast<void*>(0x5000U),
      reinterpret_cast<void*>(0x6000U),
      reinterpret_cast<void*>(0x7000U));
  caocao::native::reset_battle_status_window_layout_dependencies();
  const auto result_text = vector.item_result == 0
                               ? std::string("unstable")
                               : hex8(static_cast<std::uint32_t>(result)) +
                                     ':' +
                                     hex8(static_cast<std::uint32_t>(
                                         result >> 32U));
  return "name=" + vector.name + " result=" + result_text +
         " events=" + state.events;
}

}  // namespace battle_status_window_layout_test_support
