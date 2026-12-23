#pragma once

#include <caocao/native/scene_resource_selection.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_resource_selection_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t query_result = 0U;
  std::uint32_t scene_mode = 0U;
  std::uint16_t resource_word = 0U;
  std::uint16_t selected_word = 0U;
  std::uint16_t selection_flag = 0U;
  std::uint32_t menu_result = 0U;
  std::uint32_t lookup_pointer = 0U;
  std::uint32_t record_result = 0U;
  std::uint32_t action_result = 0U;
};

inline const Vector* active_vector = nullptr;
inline std::string trace;
inline std::uint32_t scene_mode = 0U;
inline volatile std::uint16_t resource_word = 0U;
inline volatile std::uint16_t selected_word = 0U;
inline volatile std::uint16_t selection_flag = 0U;

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::string hex4(std::uint16_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(4) << std::hex
         << value;
  return output.str();
}

inline void append(const std::string& value) {
  if (!trace.empty()) trace.push_back(',');
  trace += value;
}

inline std::uint32_t __cdecl query_status() noexcept {
  append("q=" + hex8(active_vector->query_result));
  return active_vector->query_result;
}

inline std::uint32_t __cdecl update_menu(std::uint32_t selected) noexcept {
  append("m=" + hex8(selected) + '/' + hex8(active_vector->menu_result));
  return active_vector->menu_result;
}

inline void* __cdecl look_up_record(std::uint32_t index) noexcept {
  append("l=" + hex8(index));
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(active_vector->lookup_pointer));
}

inline std::uint32_t __fastcall read_record_field(void*) noexcept {
  append("r=" + hex8(active_vector->lookup_pointer) + '/' +
         hex8(active_vector->record_result));
  return active_vector->record_result;
}

inline std::uint32_t __cdecl mask_record_field(
    std::uint32_t value) noexcept {
  const auto result = value & 0xffff0fffU;
  append("k=" + hex8(value) + '/' + hex8(result));
  return result;
}

inline std::uint32_t __cdecl perform_selection(
    std::uint32_t field) noexcept {
  append("a=" + hex8(field) + '/' + hex8(active_vector->action_result));
  return active_vector->action_result;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 10U) return {};
    vectors.push_back({
        fields[0],
        parse_hex(fields[1]),
        parse_hex(fields[2]),
        static_cast<std::uint16_t>(parse_hex(fields[3])),
        static_cast<std::uint16_t>(parse_hex(fields[4])),
        static_cast<std::uint16_t>(parse_hex(fields[5])),
        parse_hex(fields[6]),
        parse_hex(fields[7]),
        parse_hex(fields[8]),
        parse_hex(fields[9]),
    });
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  active_vector = &vector;
  trace.clear();
  scene_mode = vector.scene_mode;
  resource_word = vector.resource_word;
  selected_word = vector.selected_word;
  selection_flag = vector.selection_flag;

  reset_scene_resource_selection_dependencies();
  auto& hooks = scene_resource_selection_dependencies();
  hooks.query_status = &query_status;
  hooks.update_menu = &update_menu;
  hooks.look_up_record = &look_up_record;
  hooks.read_record_field = &read_record_field;
  hooks.mask_record_field = &mask_record_field;
  hooks.perform_selection = &perform_selection;
  hooks.scene_mode = &scene_mode;
  hooks.resource_word = &resource_word;
  hooks.selected_word = &selected_word;
  hooks.selection_flag = &selection_flag;

  const auto result = update_scene_resource_selection();
  reset_scene_resource_selection_dependencies();
  const auto observed_trace = trace;
  active_vector = nullptr;

  std::ostringstream output;
  output << vector.name << " result=" << hex8(result)
         << " mode=" << hex8(scene_mode)
         << " resource=" << hex4(resource_word)
         << " selected=" << hex4(selected_word)
         << " flag=" << hex4(selection_flag)
         << " trace=" << observed_trace;
  return output.str();
}

}  // namespace scene_resource_selection_test_support
