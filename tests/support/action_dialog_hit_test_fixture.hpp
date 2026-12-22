#pragma once

#include <caocao/native/action_dialog_hit_test.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_hit_test_test_support {

struct Vector {
  std::string name;
  std::int32_t x{0};
  std::int32_t y{0};
  std::uint32_t initial{0};
  std::uint32_t style{0};
  std::uint32_t parent{0};
  std::uint32_t parent_style{0};
  std::uint32_t grandparent{0};
  std::uint32_t grandparent_style{0};
  bool enabled{false};
  std::array<std::array<std::int32_t, 4>, 3> rectangles{};
};

struct Context {
  const Vector* vector{nullptr};
  const void* receiver{nullptr};
  int rectangle_call{0};
  std::string events;
};

struct Output {
  std::string events;
  std::uint8_t result{0};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::array<std::string, 21> values;
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.x = static_cast<std::int32_t>(parse_hex(values[0]));
    vector.y = static_cast<std::int32_t>(parse_hex(values[1]));
    vector.initial = parse_hex(values[2]);
    vector.style = parse_hex(values[3]);
    vector.parent = parse_hex(values[4]);
    vector.parent_style = parse_hex(values[5]);
    vector.grandparent = parse_hex(values[6]);
    vector.grandparent_style = parse_hex(values[7]);
    vector.enabled = parse_hex(values[8]) != 0U;
    for (std::size_t control = 0; control < 3U; ++control) {
      for (std::size_t edge = 0; edge < 4U; ++edge) {
        vector.rectangles[control][edge] = static_cast<std::int32_t>(
            parse_hex(values[9U + control * 4U + edge]));
      }
    }
    vectors.push_back(vector);
  }
  return vectors;
}

inline void* pointer_at(std::uint32_t offset) {
  if (offset == 0U) return nullptr;
  return reinterpret_cast<void*>(
      reinterpret_cast<std::uintptr_t>(context().receiver) + offset);
}

inline std::uint32_t offset32(const void* pointer) {
  if (pointer == nullptr) return 0U;
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
}

inline std::int32_t __stdcall get_cursor_position(
    caocao::native::ActionDialogPoint* point) noexcept {
  const auto& vector = *context().vector;
  point->x = vector.x;
  point->y = vector.y;
  context().events += "cursor=" +
      hex32(static_cast<std::uint32_t>(vector.x)) + ':' +
      hex32(static_cast<std::uint32_t>(vector.y)) + ';';
  return 1;
}

inline void* __stdcall window_from_point(
    std::int32_t x, std::int32_t y) noexcept {
  context().events += "top-window=" +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ';';
  return pointer_at(context().vector->initial);
}

inline std::int32_t __stdcall get_window_long(
    void* window, std::int32_t index) noexcept {
  const auto& vector = *context().vector;
  const auto offset = offset32(window);
  std::uint32_t style = 0;
  if (offset == vector.initial) {
    style = vector.style;
  } else if (offset == vector.parent) {
    style = vector.parent_style;
  } else if (offset == vector.grandparent) {
    style = vector.grandparent_style;
  }
  context().events += "style=" + hex32(offset) + ':' +
      hex32(static_cast<std::uint32_t>(index)) + ':' + hex32(style) + ';';
  return static_cast<std::int32_t>(style);
}

inline void* __stdcall get_parent(void* window) noexcept {
  const auto& vector = *context().vector;
  const auto offset = offset32(window);
  std::uint32_t parent = 0;
  if (offset == vector.initial) {
    parent = vector.parent;
  } else if (offset == vector.parent) {
    parent = vector.grandparent;
  }
  context().events += "parent=" + hex32(offset) + ':' + hex32(parent) + ';';
  return pointer_at(parent);
}

inline void* __stdcall get_dialog_item(
    void* dialog, std::int32_t control) noexcept {
  context().events += "item=" + hex32(offset32(dialog)) + ':' +
      hex32(static_cast<std::uint32_t>(control)) + ';';
  return pointer_at(0x1000U + static_cast<std::uint32_t>(control) * 4U);
}

inline std::int32_t __stdcall is_window_enabled(void* window) noexcept {
  const auto enabled = context().vector->enabled ? 1 : 0;
  context().events += "enabled=" + hex32(offset32(window)) + ':' +
      hex32(static_cast<std::uint32_t>(enabled)) + ';';
  return enabled;
}

inline std::int32_t __stdcall get_window_rectangle(
    void* window, caocao::native::ActionDialogRectangle* rectangle) noexcept {
  auto& state = context();
  const int call = state.rectangle_call++;
  const auto& values = state.vector->rectangles[static_cast<std::size_t>(call)];
  rectangle->left = values[0];
  rectangle->top = values[1];
  rectangle->right = values[2];
  rectangle->bottom = values[3];
  state.events += "rectangle=" + hex32(offset32(window)) + ':' +
      hex32(static_cast<std::uint32_t>(values[0])) + ':' +
      hex32(static_cast<std::uint32_t>(values[1])) + ':' +
      hex32(static_cast<std::uint32_t>(values[2])) + ':' +
      hex32(static_cast<std::uint32_t>(values[3])) + ';';
  return 1;
}

inline std::int32_t __stdcall point_in_rectangle(
    const caocao::native::ActionDialogRectangle* rectangle, std::int32_t x,
    std::int32_t y) noexcept {
  const auto hit = x >= rectangle->left && x < rectangle->right &&
      y >= rectangle->top && y < rectangle->bottom;
  context().events += "contains=" +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' +
      hex32(hit ? 1U : 0U) + ';';
  return hit ? 1 : 0;
}

inline caocao::native::ActionDialogHitTestDependencies dependencies() {
  return {&get_cursor_position, &window_from_point, &get_window_long,
          &get_parent, &get_dialog_item, &is_window_enabled,
          &get_window_rectangle, &point_in_rectangle};
}

inline Output run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x4000> object;
  object.fill(0xa5U);
  const auto dialog = reinterpret_cast<std::uintptr_t>(object.data()) + 0x300U;
  *reinterpret_cast<std::uintptr_t*>(object.data() + 0x04U) = dialog;

  auto& state = context();
  state.vector = &vector;
  state.receiver = object.data();
  state.rectangle_call = 0;
  state.events.clear();
  using namespace caocao::native;
  action_dialog_hit_test_dependencies() = dependencies();
  const auto result = hit_test_action_dialog_controls_469b7e(
      object.data(), nullptr);
  reset_action_dialog_hit_test_dependencies();
  return {state.events, result};
}

}  // namespace action_dialog_hit_test_test_support
