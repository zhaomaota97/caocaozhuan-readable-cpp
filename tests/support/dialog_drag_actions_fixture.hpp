#pragma once

#include <caocao/native/dialog_drag_actions.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace dialog_drag_actions_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::uint32_t window;
  std::uint32_t capture;
  std::uint32_t saved_cursor;
  std::uint32_t origin_x;
  std::uint32_t origin_y;
  std::uint32_t message;
  std::uint32_t wparam;
  std::uint32_t lparam;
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
    std::string name, operation, receiver, window, capture, saved_cursor;
    std::string origin_x, origin_y, message, wparam, lparam;
    if (!(row >> name >> operation >> receiver >> window >> capture >>
          saved_cursor >> origin_x >> origin_y >> message >> wparam >>
          lparam)) {
      continue;
    }
    result.push_back({
        name, parse_hex(operation), parse_hex(receiver), parse_hex(window),
        parse_hex(capture), parse_hex(saved_cursor), parse_hex(origin_x),
        parse_hex(origin_y), parse_hex(message), parse_hex(wparam),
        parse_hex(lparam)});
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t value(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

struct Context {
  const Vector* vector = nullptr;
  void* receiver = nullptr;
  std::string events;
};

inline Context& context_storage() {
  static Context storage;
  return storage;
}

inline Context& context() {
  return context_storage();
}

inline void* pointer(std::uint32_t address) {
  if (address == 0U) return nullptr;
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address));
}

inline void* __stdcall get_capture() noexcept {
  context().events += "get-capture:result=" + hex32(context().vector->capture) +
      ";";
  return pointer(context().vector->capture);
}

inline int __stdcall client_to_screen(
    void* window, caocao::native::DialogScreenPoint* point) noexcept {
  context().events += "client-to-screen:window=" + hex32(value(window)) +
      ":point=" + hex32(static_cast<std::uint32_t>(point->x)) + "," +
      hex32(static_cast<std::uint32_t>(point->y)) + ";";
  return 1;
}

inline int __stdcall set_window_pos(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept {
  context().events += "set-window-pos:window=" + hex32(value(window)) +
      ":after=" + hex32(value(insert_after)) + ":x=" +
      hex32(static_cast<std::uint32_t>(x)) + ":y=" +
      hex32(static_cast<std::uint32_t>(y)) + ":width=" +
      hex32(static_cast<std::uint32_t>(width)) + ":height=" +
      hex32(static_cast<std::uint32_t>(height)) + ":flags=" + hex32(flags) +
      ";";
  return 1;
}

inline int __stdcall send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  context().events += "send-message:window=" + hex32(value(window)) +
      ":message=" + hex32(message) + ":wparam=" + hex32(wparam) +
      ":lparam=" + hex32(lparam) + ";";
  return 0;
}

inline void* __stdcall set_capture(void* window) noexcept {
  context().events += "set-capture:window=" + hex32(value(window)) + ";";
  return window;
}

inline void* __stdcall load_cursor(
    void* instance, std::uint32_t resource) noexcept {
  context().events += "load-cursor:instance=" + hex32(value(instance)) +
      ":resource=" + hex32(resource) + ";";
  return pointer(0x7f860001U);
}

inline void* __stdcall set_cursor(void* cursor) noexcept {
  context().events += "set-cursor:cursor=" + hex32(value(cursor)) + ";";
  return pointer(0xcf000001U);
}

inline int __stdcall release_capture() noexcept {
  context().events += "release-capture;";
  return 1;
}

inline caocao::native::DialogDragDependencies test_dependencies() {
  return {&get_capture, &client_to_screen, &set_window_pos, &send_message,
          &set_capture, &load_cursor, &set_cursor, &release_capture};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();

  using namespace caocao::native;
  reset_dialog_drag_dependencies();
  dialog_drag_dependencies() = test_dependencies();
  dialog_drag_state().saved_cursor = pointer(vector.saved_cursor);
  dialog_drag_state().origin_x = vector.origin_x;
  dialog_drag_state().origin_y = vector.origin_y;

  alignas(8) std::array<std::uint8_t, 0x40> receiver_object{};
  const auto window = static_cast<std::uintptr_t>(vector.window);
  std::memcpy(receiver_object.data() + 0x04U, &window, sizeof(window));
  current.receiver = receiver_object.data();

  const auto result = handle_dialog_drag_message_46e81f(
      receiver_object.data(), nullptr, vector.message, vector.wparam,
      vector.lparam);
  const auto state = dialog_drag_state();
  reset_dialog_drag_dependencies();
  current.vector = nullptr;
  current.receiver = nullptr;

  std::string output = "name=";
  output += vector.name;
  output += " result=";
  output += hex32(result);
  output += " state=cursor=";
  output += hex32(value(state.saved_cursor));
  output += ":origin-x=";
  output += hex32(state.origin_x);
  output += ":origin-y=";
  output += hex32(state.origin_y);
  output += " events=";
  output += current.events;
  return output;
}

}  // namespace dialog_drag_actions_test_support
