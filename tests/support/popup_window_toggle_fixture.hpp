#pragma once

#include <caocao/native/popup_window_toggle.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace popup_window_toggle_test_support {

struct Vector {
  std::string name;
  std::uint32_t mode = 0;
  std::uint32_t visible = 0;
  std::uint32_t window = 0;
  std::uint32_t mutation = 0;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector{};
    if (!(row >> vector.name >> std::hex >> vector.mode >> vector.visible >>
          vector.window >> vector.mutation)) {
      continue;
    }
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  std::uint32_t window = 0;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t __cdecl query_mode() noexcept {
  context().events += "mode:" + hex32(context().vector->mode) + ';';
  return context().vector->mode;
}

inline void* __cdecl read_window() noexcept {
  context().events += "window:" + hex32(context().window) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(context().window));
}

inline std::int32_t __stdcall is_visible(void* window) noexcept {
  context().events += "visible:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ';';
  if (context().vector->mutation != 0U) {
    context().window = context().vector->mutation;
  }
  return static_cast<std::int32_t>(context().vector->visible);
}

inline void __fastcall render_map(void* object, void*) noexcept {
  context().events += "render:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ';';
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  context().events += "show:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(command)) + ';';
  return 1;
}

inline std::int32_t __stdcall bring_to_top(void* window) noexcept {
  context().events += "bring:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ';';
  return 1;
}

inline caocao::native::PopupWindowToggleDependencies dependencies() {
  return {
      &query_mode,
      &read_window,
      &is_visible,
      &render_map,
      &show_window,
      &bring_to_top,
  };
}

inline std::string run(const Vector& input) {
  auto& current = context();
  current.vector = &input;
  current.window = input.window;
  current.events.clear();
  caocao::native::reset_popup_window_toggle_dependencies();
  caocao::native::popup_window_toggle_dependencies() = dependencies();
  caocao::native::toggle_popup_window_449d96();
  caocao::native::reset_popup_window_toggle_dependencies();
  return "name=" + input.name + " events=" + current.events;
}

}  // namespace popup_window_toggle_test_support
