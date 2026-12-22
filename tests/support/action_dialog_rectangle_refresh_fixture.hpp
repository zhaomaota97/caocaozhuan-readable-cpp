#pragma once

#include <caocao/native/action_dialog_rectangle_refresh.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_rectangle_refresh_test_support {

struct Vector {
  std::string name;
  std::uint32_t dialog{0};
  std::array<std::uint32_t, 4> first{};
  std::array<std::uint32_t, 4> second{};
};

struct Context {
  const Vector* vector{nullptr};
  const void* receiver{nullptr};
  int rectangle_call{0};
  std::string events;
};

struct Output {
  std::string events;
  std::uint32_t state{0};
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
    std::array<std::string, 9> values;
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.dialog = parse_hex(values[0]);
    for (std::size_t index = 0; index < 4; ++index) {
      vector.first[index] = parse_hex(values[index + 1]);
      vector.second[index] = parse_hex(values[index + 5]);
    }
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t offset32(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
}

inline void* __stdcall get_dialog_item(
    void* dialog, std::int32_t control) noexcept {
  context().events += "item=" + hex32(offset32(dialog)) + ':' +
      hex32(static_cast<std::uint32_t>(control)) + ';';
  return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(
      context().receiver) + 0x1000U +
      static_cast<std::uint32_t>(control) * 4U);
}

inline std::int32_t __cdecl query_rectangle(
    void* window, caocao::native::NativeClientRectangle* rectangle) noexcept {
  auto& state = context();
  const int call = state.rectangle_call++;
  state.events += "rect=" + hex32(static_cast<std::uint32_t>(call)) + ':' +
      hex32(offset32(window)) + ';';
  const auto& values = call == 0 ? state.vector->first : state.vector->second;
  rectangle->left = static_cast<std::int32_t>(values[0]);
  rectangle->top = static_cast<std::int32_t>(values[1]);
  rectangle->right = static_cast<std::int32_t>(values[2]);
  rectangle->bottom = static_cast<std::int32_t>(values[3]);
  return 1;
}

inline std::int32_t __stdcall invalidate_rect(
    void* window, const caocao::native::NativeClientRectangle* rectangle,
    std::int32_t erase) noexcept {
  context().events += "invalidate=" + hex32(offset32(window)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle->left)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle->top)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle->right)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle->bottom)) + ':' +
      hex32(static_cast<std::uint32_t>(erase)) + ';';
  return 1;
}

inline std::int32_t __stdcall update_window(void* window) noexcept {
  context().events += "update=" + hex32(offset32(window)) + ';';
  return 1;
}

inline caocao::native::ActionDialogRectangleRefreshDependencies dependencies() {
  return {&get_dialog_item, &query_rectangle, &invalidate_rect,
          &update_window};
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline Output run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x4000> object;
  object.fill(0xa5U);
  const auto dialog = reinterpret_cast<std::uintptr_t>(object.data()) +
      vector.dialog;
  *reinterpret_cast<std::uintptr_t*>(object.data() + 0x04U) = dialog;

  auto& state = context();
  state.vector = &vector;
  state.receiver = object.data();
  state.rectangle_call = 0;
  state.events.clear();
  using namespace caocao::native;
  action_dialog_rectangle_refresh_dependencies() = dependencies();
  refresh_action_dialog_control_rectangles_469a5e(object.data(), nullptr);
  reset_action_dialog_rectangle_refresh_dependencies();
  return {state.events, fnv1a(object.data() + 0x30U, 0x2d0U)};
}

}  // namespace action_dialog_rectangle_refresh_test_support
