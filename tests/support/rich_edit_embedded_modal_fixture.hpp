#pragma once

#include <caocao/native/rich_edit_embedded_modal.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace rich_edit_embedded_modal_test_support {

struct Vector {
  std::string name;
  std::uint32_t receiver;
  std::uint32_t window;
  std::uint32_t anchor;
  std::uint32_t editor_control;
  std::uint32_t action_control;
  std::uint32_t nested_result;
  std::uint32_t resize_delta;
  std::uint32_t control_left;
  std::uint32_t control_top;
  std::uint32_t control_right;
  std::uint32_t control_bottom;
  std::uint32_t window_left;
  std::uint32_t window_top;
  std::uint32_t window_right;
  std::uint32_t window_bottom;
  std::uint32_t screen_dx;
  std::uint32_t screen_dy;
  std::uint32_t screen_result;
  std::uint32_t rect_result;
  std::uint32_t set_result;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> result;
  std::string line;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (row >> field) fields.push_back(field);
    if (fields.size() != 21U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.receiver = parse_hex(fields[1]);
    vector.window = parse_hex(fields[2]);
    vector.anchor = parse_hex(fields[3]);
    vector.editor_control = parse_hex(fields[4]);
    vector.action_control = parse_hex(fields[5]);
    vector.nested_result = parse_hex(fields[6]);
    vector.resize_delta = parse_hex(fields[7]);
    vector.control_left = parse_hex(fields[8]);
    vector.control_top = parse_hex(fields[9]);
    vector.control_right = parse_hex(fields[10]);
    vector.control_bottom = parse_hex(fields[11]);
    vector.window_left = parse_hex(fields[12]);
    vector.window_top = parse_hex(fields[13]);
    vector.window_right = parse_hex(fields[14]);
    vector.window_bottom = parse_hex(fields[15]);
    vector.screen_dx = parse_hex(fields[16]);
    vector.screen_dy = parse_hex(fields[17]);
    vector.screen_result = parse_hex(fields[18]);
    vector.rect_result = parse_hex(fields[19]);
    vector.set_result = parse_hex(fields[20]);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::int32_t wrapping_add(std::uint32_t first, std::uint32_t second) {
  return static_cast<std::int32_t>(first + second);
}

inline std::int32_t wrapping_subtract(
    std::uint32_t first, std::uint32_t second) {
  return static_cast<std::int32_t>(first - second);
}

struct Context {
  const Vector* vector = nullptr;
  void* receiver = nullptr;
  std::string events;
};

inline Context& context() {
  static Context storage;
  return storage;
}

inline std::uint32_t normalized_object(void* object) {
  auto& current = context();
  return object == static_cast<std::uint8_t*>(current.receiver) + 0x0cU
      ? current.vector->receiver : value(object);
}

inline void __cdecl center_window(void* window, void* anchor) noexcept {
  context().events += "z:" + hex32(value(window)) + ":" +
      hex32(value(anchor)) + ";";
}

inline void* __stdcall get_dlg_item(
    void* window, std::int32_t identifier) noexcept {
  auto& current = context();
  const auto resolved = identifier == 0x5cf
      ? current.vector->editor_control : current.vector->action_control;
  current.events += "c:" + hex32(static_cast<std::uint32_t>(identifier)) +
      ":" + hex32(resolved) + ";";
  (void)window;
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(resolved));
}

inline std::int32_t __fastcall resize_panel(
    void* object, void*, std::int32_t rows) noexcept {
  auto& current = context();
  current.events += "r:" + hex32(normalized_object(object)) + ":" +
      hex32(static_cast<std::uint32_t>(rows)) + ":" +
      hex32(current.vector->resize_delta) + ";";
  return static_cast<std::int32_t>(current.vector->resize_delta);
}

inline std::int32_t __stdcall get_window_rect(
    void* window, void* rectangle_pointer) noexcept {
  auto& current = context();
  const auto& v = *current.vector;
  const auto control = value(window) == v.action_control;
  auto* const rectangle =
      static_cast<caocao::native::EmbeddedModalRectangle*>(rectangle_pointer);
  rectangle->left = static_cast<std::int32_t>(
      control ? v.control_left : v.window_left);
  rectangle->top = static_cast<std::int32_t>(
      control ? v.control_top : v.window_top);
  rectangle->right = static_cast<std::int32_t>(
      control ? v.control_right : v.window_right);
  rectangle->bottom = static_cast<std::int32_t>(
      control ? v.control_bottom : v.window_bottom);
  current.events += "g:" + std::string(control ? "a" : "w") + ":" +
      hex32(control ? v.control_left : v.window_left) + "," +
      hex32(control ? v.control_top : v.window_top) + "," +
      hex32(control ? v.control_right : v.window_right) + "," +
      hex32(control ? v.control_bottom : v.window_bottom) + ":" +
      hex32(v.rect_result) + ";";
  return static_cast<std::int32_t>(v.rect_result);
}

inline std::int32_t __stdcall screen_to_client(
    void* window, void* point_pointer) noexcept {
  auto& current = context();
  auto* const point =
      static_cast<caocao::native::EmbeddedModalPoint*>(point_pointer);
  const auto before_x = point->x;
  const auto before_y = point->y;
  point->x = wrapping_add(static_cast<std::uint32_t>(point->x),
                          current.vector->screen_dx);
  point->y = wrapping_add(static_cast<std::uint32_t>(point->y),
                          current.vector->screen_dy);
  current.events += "s:" + hex32(value(window)) + ":" +
      hex32(static_cast<std::uint32_t>(before_x)) + "," +
      hex32(static_cast<std::uint32_t>(before_y)) + ":" +
      hex32(static_cast<std::uint32_t>(point->x)) + "," +
      hex32(static_cast<std::uint32_t>(point->y)) + ":" +
      hex32(current.vector->screen_result) + ";";
  return static_cast<std::int32_t>(current.vector->screen_result);
}

inline std::int32_t __stdcall set_window_pos(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  auto& current = context();
  const auto control = value(window) == current.vector->action_control;
  current.events += "p:" + std::string(control ? "a" : "w") + ":" +
      hex32(value(insert_after)) + ":" + hex32(static_cast<std::uint32_t>(x)) +
      ":" + hex32(static_cast<std::uint32_t>(y)) + ":" +
      hex32(static_cast<std::uint32_t>(width)) + ":" +
      hex32(static_cast<std::uint32_t>(height)) + ":" + hex32(flags) + ":" +
      hex32(current.vector->set_result) + ";";
  return static_cast<std::int32_t>(current.vector->set_result);
}

inline std::uint32_t __fastcall record_nested(
    void* object, void*, std::uint32_t window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  auto& current = context();
  current.events += "e:" + hex32(normalized_object(object)) + ":" +
      hex32(window) + ":" + hex32(message) + ":" + hex32(wparam) + ":" +
      hex32(lparam) + ":" +
      hex32(current.vector->nested_result) + ";";
  return current.vector->nested_result;
}

inline caocao::native::EmbeddedModalDependencies test_dependencies() {
  return {&get_dlg_item, &resize_panel, &get_window_rect, &screen_to_client,
          &set_window_pos, &center_window};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  alignas(8) std::array<std::uint8_t, 0x20> receiver{};
  alignas(8) std::array<std::uint8_t, 0x30> editor_table{};
  const auto editor_table_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(editor_table.data()));
  auto method = reinterpret_cast<std::uintptr_t>(&record_nested);
  std::memcpy(editor_table.data() + 0x24U, &method, sizeof(method));
  std::memcpy(receiver.data() + 0x04U, &vector.window, sizeof(vector.window));
  std::memcpy(receiver.data() + 0x0cU, &editor_table_address,
              sizeof(editor_table_address));
  current.receiver = receiver.data();

  using namespace caocao::native;
  set_game_window_handle_4b6a68(vector.anchor);
  reset_embedded_modal_dependencies();
  embedded_modal_dependencies() = test_dependencies();
  initialize_embedded_rich_edit_modal_46eee5(receiver.data(), nullptr);
  reset_embedded_modal_dependencies();
  set_game_window_handle_4b6a68(0);
  current.receiver = nullptr;
  current.vector = nullptr;
  return "name=" + vector.name + " events=" + current.events;
}

}  // namespace rich_edit_embedded_modal_test_support
