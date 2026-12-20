#pragma once

#include <caocao/native/action_detail_hover.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_detail_hover_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t cursor_x = 0;
  std::uint32_t cursor_y = 0;
  std::uint32_t parent = 0;
  std::uint32_t window = 0;
  std::uint32_t window_parent = 0;
  std::uint32_t hover_index = 0;
  std::uint32_t parameter = 0;
  std::uint32_t state = 0;
  std::uint32_t capture = 0;
};

inline const Vector* current = nullptr;
inline std::string events;

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return stream.str();
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline void event(const std::string& text) {
  events += text + '/';
}

inline int control_index(std::int32_t id) {
  if (id >= 0x56F && id <= 0x575 && (id - 0x56F) % 3 == 0) {
    return (id - 0x56F) / 3;
  }
  if (id == 0x579) return 0;
  if (id == 0x578) return 1;
  if (id == 0x57A) return 2;
  return -1;
}

inline std::uintptr_t control_pointer(std::int32_t id) {
  return 0x700000U + static_cast<std::uint32_t>(id) * 4U;
}

inline std::int32_t control_id(const void* control) {
  return static_cast<std::int32_t>(
      (reinterpret_cast<std::uintptr_t>(control) - 0x700000U) / 4U);
}

inline std::int32_t __stdcall get_cursor_pos(std::int32_t* point) noexcept {
  point[0] = static_cast<std::int32_t>(current->cursor_x);
  point[1] = static_cast<std::int32_t>(current->cursor_y);
  event("cursor=" + hex32(current->cursor_x) + ":" +
        hex32(current->cursor_y));
  return 1;
}

inline void* __stdcall window_from_point(
    std::int32_t x, std::int32_t y) noexcept {
  event("window-from-point=" + hex32(static_cast<std::uint32_t>(x)) + ":" +
        hex32(static_cast<std::uint32_t>(y)));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(current->window));
}

inline void* __stdcall get_parent(void* window) noexcept {
  event("parent=" + hex32(pointer_value(window)));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      current->window_parent));
}

inline void* __stdcall get_dlg_item(
    void*, std::int32_t id) noexcept {
  event("get=" + hex32(static_cast<std::uint32_t>(id)));
  return reinterpret_cast<void*>(control_pointer(id));
}

inline std::int32_t __stdcall get_window_rect(
    void* control, std::int32_t* rectangle) noexcept {
  const auto id = control_id(control);
  const auto row = control_index(id);
  const auto cursor_x = static_cast<std::int32_t>(current->cursor_x);
  const auto cursor_y = static_cast<std::int32_t>(current->cursor_y);
  if (row >= 0 && static_cast<std::uint32_t>(row) == current->hover_index) {
    rectangle[0] = cursor_x - 10;
    rectangle[1] = cursor_y - 10;
    rectangle[2] = cursor_x + 10;
    rectangle[3] = cursor_y + 10;
  } else {
    rectangle[0] = 1000 + row * 20;
    rectangle[1] = 1000 + row * 20;
    rectangle[2] = 1010 + row * 20;
    rectangle[3] = 1010 + row * 20;
  }
  event("rect=" + hex32(static_cast<std::uint32_t>(id)) + ":" +
        hex32(static_cast<std::uint32_t>(rectangle[0])) + ":" +
        hex32(static_cast<std::uint32_t>(rectangle[1])) + ":" +
        hex32(static_cast<std::uint32_t>(rectangle[2])) + ":" +
        hex32(static_cast<std::uint32_t>(rectangle[3])));
  return 1;
}

inline std::int32_t __stdcall point_in_rectangle(
    const std::int32_t* rectangle, std::int32_t x,
    std::int32_t y) noexcept {
  const auto result = x >= rectangle[0] && y >= rectangle[1] &&
      x < rectangle[2] && y < rectangle[3];
  event("point-in-rect=" + hex32(static_cast<std::uint32_t>(x)) + ":" +
        hex32(static_cast<std::uint32_t>(y)) + ":" +
        (result ? "1" : "0"));
  return result ? 1 : 0;
}

inline void* __stdcall set_capture(void* window) noexcept {
  event("capture=" + hex32(pointer_value(window)));
  return nullptr;
}

inline std::int32_t __stdcall redraw_window(
    void* window, const void* rectangle, void* region,
    std::uint32_t flags) noexcept {
  event("redraw=" + hex32(static_cast<std::uint32_t>(
      control_id(window))) + ":" +
      hex32(pointer_value(rectangle)) + ":" +
      hex32(pointer_value(region)) + ":" + hex32(flags));
  return 1;
}

inline void* __stdcall get_capture() noexcept {
  event("get-capture");
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(current->capture));
}

inline std::int32_t __stdcall release_capture() noexcept {
  event("release-capture");
  return 1;
}

inline void install_dependencies() {
  caocao::native::action_detail_hover_dependencies() = {
      &get_cursor_pos,
      &window_from_point,
      &get_parent,
      &get_dlg_item,
      &get_window_rect,
      &point_in_rectangle,
      &set_capture,
      &redraw_window,
      &get_capture,
      &release_capture,
  };
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  install_dependencies();

  std::uint32_t result = 0;
  std::uint8_t state = static_cast<std::uint8_t>(vector.state);
  void* const parent = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.parent));
  if (vector.operation == 0x0047733CU) {
    result = caocao::native::action_detail_hover_index_47733c(parent);
  } else if (vector.operation == 0x00477442U) {
    result = static_cast<std::uint32_t>(
        caocao::native::begin_action_detail_hover_477442(
            parent, vector.parameter));
  } else if (vector.operation == 0x0047748BU) {
    caocao::native::update_action_detail_hover_47748b(parent, &state);
  } else {
    return "unknown-operation";
  }

  return "name=" + vector.name + " events=" + events +
      " result=" + hex32(result) + " state=" + hex32(state);
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 11U) continue;
    auto value = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(
          std::stoul(fields[index], nullptr, 16));
    };
    vectors.push_back({
        fields[0], value(1), value(2), value(3), value(4), value(5),
        value(6), value(7), value(8), value(9), value(10),
    });
  }
  return vectors;
}

}  // namespace action_detail_hover_test_support
