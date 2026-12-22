#pragma once

#include <caocao/native/action_dialog_reset.hpp>

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_reset_test_support {

struct Vector {
  std::string name;
  std::uint32_t overlay{0};
  std::uint32_t game_window{0};
};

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
    std::string overlay;
    std::string game_window;
    fields >> vector.name >> overlay >> game_window;
    vector.overlay = parse_hex(overlay);
    vector.game_window = parse_hex(game_window);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string& events() {
  static std::string value;
  return value;
}

inline const Vector*& current_vector() {
  static const Vector* value{nullptr};
  return value;
}

inline void event(const std::string& text) {
  events() += text + ';';
}

inline std::uintptr_t __cdecl load_overlay_window() noexcept {
  return static_cast<std::uintptr_t>(current_vector()->overlay);
}

inline std::uintptr_t __cdecl load_game_window() noexcept {
  return static_cast<std::uintptr_t>(current_vector()->game_window);
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  event("show=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(command)));
  return 1;
}

inline void __cdecl select_surface(std::int32_t surface) noexcept {
  event("surface=" + hex32(static_cast<std::uint32_t>(surface)));
}

inline void __cdecl refresh_surface() noexcept {
  event("refresh");
}

inline void __cdecl configure_surface(
    std::uint32_t state, std::uint32_t first_color,
    std::uint32_t second_color) noexcept {
  event("configure=" + hex32(state) + ':' + hex32(first_color) + ':' +
        hex32(second_color));
}

inline void* __stdcall set_parent(void* child, void* parent) noexcept {
  event("parent=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(child))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(parent))));
  return nullptr;
}

inline caocao::native::ActionDialogResetDependencies dependencies() {
  return {&load_overlay_window, &load_game_window, &show_window,
          &select_surface, &refresh_surface, &configure_surface, &set_parent};
}

inline std::string run(const Vector& vector) {
  current_vector() = &vector;
  events().clear();
  using namespace caocao::native;
  action_dialog_reset_dependencies() = dependencies();
  reset_action_dialog_overlay_469e77();
  reset_action_dialog_reset_dependencies();
  return events();
}

}  // namespace action_dialog_reset_test_support
