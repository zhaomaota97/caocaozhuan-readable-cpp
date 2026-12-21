#pragma once

#include <caocao/native/status_ui_toggle.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace status_ui_toggle_test_support {

struct Vector {
  std::string name;
  std::uint32_t enabled = 0;
  std::uint32_t initial_value = 0;
  std::uint32_t border_mutation = 0xffffffffU;
  std::uint32_t menu_mutation = 0xffffffffU;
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
    if (!(row >> vector.name >> std::hex >> vector.enabled >>
          vector.initial_value >> vector.border_mutation >>
          vector.menu_mutation)) {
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
  std::uint32_t field_value = 0;
  std::uint32_t stored_value = 0;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t __fastcall read_field(const void*, void*) noexcept {
  context().events += "read:" + hex32(context().field_value) + ';';
  return context().field_value;
}

inline void __cdecl set_border(
    std::uint32_t enabled, std::uint32_t unused) noexcept {
  context().events += "border:" + hex32(enabled) + ':' + hex32(unused) + ';';
  if (context().vector->border_mutation != 0xffffffffU) {
    context().field_value = context().vector->border_mutation;
  }
}

inline void __cdecl set_menu(std::uint32_t value) noexcept {
  context().events += "menu:" + hex32(value) + ';';
  if (context().vector->menu_mutation != 0xffffffffU) {
    context().field_value = context().vector->menu_mutation;
  }
}

inline void __fastcall store_value(
    void* object, void*, std::uint32_t value) noexcept {
  context().events += "store:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ':' + hex32(value) + ';';
  context().stored_value = value;
}

inline caocao::native::StatusUiToggleDependencies dependencies() {
  return {&read_field, &set_border, &set_menu, &store_value};
}

inline std::string run(const Vector& input) {
  auto& current = context();
  current.vector = &input;
  current.field_value = input.initial_value;
  current.stored_value = 0;
  current.events.clear();
  caocao::native::reset_status_ui_toggle_dependencies();
  caocao::native::status_ui_toggle_dependencies() = dependencies();
  caocao::native::toggle_status_ui_449de6(input.enabled);
  caocao::native::reset_status_ui_toggle_dependencies();
  return "name=" + input.name + " events=" + current.events + "stored=" +
      hex32(current.stored_value);
}

}  // namespace status_ui_toggle_test_support
