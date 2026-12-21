#pragma once

#include <caocao/native/dialog_window_positioning.hpp>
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

namespace dialog_window_positioning_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::uint32_t window;
  std::uint32_t parent_window;
  std::uint32_t child_window;
  std::uint32_t parent_left;
  std::uint32_t parent_top;
  std::uint32_t parent_right;
  std::uint32_t parent_bottom;
  std::uint32_t dialog_left;
  std::uint32_t dialog_top;
  std::uint32_t dialog_right;
  std::uint32_t dialog_bottom;
  std::uint32_t child_left;
  std::uint32_t child_top;
  std::uint32_t child_right;
  std::uint32_t child_bottom;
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
    if (fields.size() != 18U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.operation = parse_hex(fields[1]);
    vector.receiver = parse_hex(fields[2]);
    vector.window = parse_hex(fields[3]);
    vector.parent_window = parse_hex(fields[4]);
    vector.child_window = parse_hex(fields[5]);
    vector.parent_left = parse_hex(fields[6]);
    vector.parent_top = parse_hex(fields[7]);
    vector.parent_right = parse_hex(fields[8]);
    vector.parent_bottom = parse_hex(fields[9]);
    vector.dialog_left = parse_hex(fields[10]);
    vector.dialog_top = parse_hex(fields[11]);
    vector.dialog_right = parse_hex(fields[12]);
    vector.dialog_bottom = parse_hex(fields[13]);
    vector.child_left = parse_hex(fields[14]);
    vector.child_top = parse_hex(fields[15]);
    vector.child_right = parse_hex(fields[16]);
    vector.child_bottom = parse_hex(fields[17]);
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
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline void* pointer(std::uint32_t value) {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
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

inline caocao::native::DialogWindowRect vector_rectangle(
    std::uint32_t left, std::uint32_t top, std::uint32_t right,
    std::uint32_t bottom) {
  return {
      static_cast<std::int32_t>(left), static_cast<std::int32_t>(top),
      static_cast<std::int32_t>(right), static_cast<std::int32_t>(bottom)};
}

inline std::int32_t __stdcall get_window_rect(
    void* window, caocao::native::DialogWindowRect* rectangle) noexcept {
  auto& current = context();
  const auto numeric = value(window);
  current.events += "get-rect:window=" + hex32(numeric) + ";";
  if (numeric == current.vector->parent_window) {
    *rectangle = vector_rectangle(
        current.vector->parent_left, current.vector->parent_top,
        current.vector->parent_right, current.vector->parent_bottom);
  } else if (numeric == current.vector->window) {
    *rectangle = vector_rectangle(
        current.vector->dialog_left, current.vector->dialog_top,
        current.vector->dialog_right, current.vector->dialog_bottom);
  } else if (numeric == current.vector->child_window) {
    *rectangle = vector_rectangle(
        current.vector->child_left, current.vector->child_top,
        current.vector->child_right, current.vector->child_bottom);
  }
  return 1;
}

inline std::int32_t __stdcall set_window_pos(
    void* window, void*, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  context().events += "set-pos:window=" + hex32(value(window)) + ":x=" +
      hex32(static_cast<std::uint32_t>(x)) + ":y=" +
      hex32(static_cast<std::uint32_t>(y)) + ":width=" +
      hex32(static_cast<std::uint32_t>(width)) + ":height=" +
      hex32(static_cast<std::uint32_t>(height)) + ":flags=" +
      hex32(flags) + ";";
  return 1;
}

inline caocao::native::DialogWindowPositioningDependencies test_dependencies() {
  return {&get_window_rect, &set_window_pos};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  alignas(8) std::array<std::uint8_t, 0x20> receiver_object{};
  alignas(8) std::array<std::uint8_t, 0x08> nested_object{};
  const auto window = static_cast<std::uintptr_t>(vector.window);
  const auto child = vector.child_window;
  std::memcpy(receiver_object.data() + 0x04U, &window, sizeof(window));
  const auto nested = reinterpret_cast<std::uintptr_t>(nested_object.data());
  std::memcpy(receiver_object.data() + 0x0cU, &nested, sizeof(nested));
  std::memcpy(nested_object.data() + 0x04U, &child, sizeof(child));
  current.receiver = receiver_object.data();

  using namespace caocao::native;
  set_game_window_handle_4b6a68(vector.parent_window);
  reset_dialog_window_positioning_dependencies();
  dialog_window_positioning_dependencies() = test_dependencies();
  position_dialog_over_parent_46db60(receiver_object.data(), nullptr);
  reset_dialog_window_positioning_dependencies();
  set_game_window_handle_4b6a68(0);

  auto output = "name=" + vector.name + " events=" + current.events;
  current.vector = nullptr;
  current.receiver = nullptr;
  return output;
}

}  // namespace dialog_window_positioning_test_support
