#pragma once

#include <caocao/native/action_window_procedures.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_window_procedures_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t procedure = 0;
  std::uint32_t message = 0;
  std::uint32_t selected = 0;
  std::uint32_t record_index = 0;
  std::uint32_t window = 0;
  std::uint32_t terrain_companion = 0;
  std::uint32_t unit_companion = 0;
  std::uint32_t main_window = 0;
  std::uint32_t action_panel = 0;
  std::uint32_t wparam = 0;
  std::uint32_t lparam = 0;
  std::uint32_t panel_return = 0;
};

inline const Vector* current = nullptr;
inline std::string events;
inline const std::uint8_t* records_base = nullptr;

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline void __fastcall refresh_terrain(
    void* record, void*, void* window) noexcept {
  const auto offset = static_cast<std::uint32_t>(
      static_cast<const std::uint8_t*>(record) - records_base);
  events += "terrain=" + hex32(offset) + ':' + hex32(pointer_value(window)) +
            ';';
}

inline void __fastcall refresh_unit(
    void* record, void*, void* window) noexcept {
  const auto offset = static_cast<std::uint32_t>(
      static_cast<const std::uint8_t*>(record) - records_base);
  events += "unit=" + hex32(offset) + ':' + hex32(pointer_value(window)) + ';';
}

inline int __stdcall show_window(void* window, int command) noexcept {
  events += "show=" + hex32(pointer_value(window)) + ':' + hex32(command) +
            ';';
  return 1;
}

inline void* __stdcall set_parent(void* child, void* parent) noexcept {
  events += "parent=" + hex32(pointer_value(child)) + ':' +
            hex32(pointer_value(parent)) + ';';
  return parent;
}

inline void __cdecl draw_default_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  events += "border=" + hex32(pointer_value(device_context)) + ':' +
            hex32(pointer_value(window)) + ':' + hex32(mode) + ':' +
            hex32(pointer_value(rectangle)) + ';';
}

inline void __cdecl draw_styled_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  events += "styled=" + hex32(pointer_value(device_context)) + ':' +
            hex32(pointer_value(window)) + ':' + hex32(mode) + ':' +
            hex32(pointer_value(rectangle)) + ';';
}

inline std::uint32_t __fastcall dispatch_action_panel(
    void* object, void*, void* window, std::uint32_t message,
    std::uintptr_t wparam, std::uintptr_t lparam) noexcept {
  events += "panel=" + hex32(pointer_value(object)) + ':' +
            hex32(pointer_value(window)) + ':' + hex32(message) + ':' +
            hex32(static_cast<std::uint32_t>(wparam)) + ':' +
            hex32(static_cast<std::uint32_t>(lparam)) + ';';
  return current->panel_return;
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  auto selected = vector.selected;
  std::array<std::uint32_t, 8> indexes{};
  indexes.fill(vector.record_index);
  std::array<std::uint8_t, 16U * 0x48U> records{};
  records_base = records.data();
  action_window_procedure_state() = {
      &selected,
      indexes.data(),
      records.data(),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          vector.terrain_companion)),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          vector.unit_companion)),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.main_window)),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.action_panel)),
  };
  action_window_procedure_dependencies() = {
      &refresh_terrain,
      &refresh_unit,
      &show_window,
      &set_parent,
      &draw_default_border,
      &draw_styled_border,
      &dispatch_action_panel,
  };

  auto* const window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.window));
  std::uint32_t result = 0;
  switch (vector.procedure) {
    case 0x004782E6U:
      result = refresh_action_terrain_window_4782e6(
          window, vector.message, vector.wparam, vector.lparam);
      break;
    case 0x00478553U:
      result = refresh_action_unit_window_478553(
          window, vector.message, vector.wparam, vector.lparam);
      break;
    case 0x00478641U:
      result = dispatch_action_panel_dialog_478641(
          window, vector.message, vector.wparam, vector.lparam);
      break;
    default:
      result = 0xFFFFFFFFU;
      break;
  }

  reset_action_window_procedure_state();
  reset_action_window_procedure_dependencies();
  current = nullptr;
  records_base = nullptr;
  return "name=" + vector.name + " trace=" + events + " result=" +
         hex32(result);
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 13U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.procedure = parse_word(fields[1]);
    vector.message = parse_word(fields[2]);
    vector.selected = parse_word(fields[3]);
    vector.record_index = parse_word(fields[4]);
    vector.window = parse_word(fields[5]);
    vector.terrain_companion = parse_word(fields[6]);
    vector.unit_companion = parse_word(fields[7]);
    vector.main_window = parse_word(fields[8]);
    vector.action_panel = parse_word(fields[9]);
    vector.wparam = parse_word(fields[10]);
    vector.lparam = parse_word(fields[11]);
    vector.panel_return = parse_word(fields[12]);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

}  // namespace action_window_procedures_test_support
