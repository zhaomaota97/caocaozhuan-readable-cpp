#pragma once

#include <caocao/native/scene_status_selection_update.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_status_selection_update_test_support {

struct Vector {
  std::string name;
  std::uint32_t query_result;
  std::uint32_t scene_status;
  std::uint32_t previous_scene_status;
  std::uint16_t trigger;
  std::uint16_t selected_index;
  std::uint16_t selected_record;
  std::uint32_t resource_result;
  std::uint16_t pair_result;
  std::uint16_t saved_pair_word;
  std::uint16_t status_word;
};

struct Context {
  const Vector* vector = nullptr;
  std::uint32_t scene_status = 0U;
  std::uint32_t previous_scene_status = 0U;
  std::uint16_t trigger = 0U;
  std::uint16_t selected_index = 0U;
  std::uint16_t selected_record = 0U;
  std::uint16_t pair_word = 0U;
  std::string trace;
  std::uint32_t query_calls = 0U;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint64_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << static_cast<std::uint32_t>(value);
  return stream.str();
}

inline std::string hex16(std::uint16_t value) {
  return hex32(value).substr(4U);
}

inline std::uint32_t hex_value(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0U;
    while (true) {
      const auto separator = line.find('\t', start);
      fields.push_back(line.substr(start, separator - start));
      if (separator == std::string::npos) break;
      start = separator + 1U;
    }
    if (fields.size() != 11U) return {};
    result.push_back({
        fields[0],
        hex_value(fields[1]),
        hex_value(fields[2]),
        hex_value(fields[3]),
        static_cast<std::uint16_t>(hex_value(fields[4])),
        static_cast<std::uint16_t>(hex_value(fields[5])),
        static_cast<std::uint16_t>(hex_value(fields[6])),
        hex_value(fields[7]),
        static_cast<std::uint16_t>(hex_value(fields[8])),
        static_cast<std::uint16_t>(hex_value(fields[9])),
        static_cast<std::uint16_t>(hex_value(fields[10])),
    });
  }
  return result;
}

inline void* __cdecl resolve_record(std::uint32_t index) noexcept {
  const auto value = static_cast<std::uintptr_t>(
      0x00200000U + ((index & 0xffffU) << 6U));
  context().trace += "resolve=" + hex32(index) + ':' + hex32(value) + ';';
  return reinterpret_cast<void*>(value);
}

inline std::uint32_t __cdecl query_scene_status() noexcept {
  auto& current = context();
  current.query_calls += 1U;
  current.trace += "query=" + hex32(current.vector->query_result) + ';';
  return current.vector->query_result;
}

inline std::uint32_t __cdecl update_resource_selection() noexcept {
  const auto value = context().vector->resource_result;
  context().trace += "resource=" + hex32(value) + ';';
  return value;
}

inline void __cdecl update_menu_state() noexcept {
  context().trace += "menu;";
}

inline void* __cdecl resolve_selected_record() noexcept {
  constexpr std::uintptr_t kValue = 0x00300000U;
  context().trace += "selected=" + hex32(kValue) + ';';
  return reinterpret_cast<void*>(kValue);
}

inline std::uint16_t __cdecl classify_pair(
    void* first, void* second) noexcept {
  const auto first_address = reinterpret_cast<std::uintptr_t>(first);
  const auto second_address = reinterpret_cast<std::uintptr_t>(second);
  const auto value = context().vector->pair_result;
  context().trace += "pair=" + hex32(first_address) + ':' +
                     hex32(second_address) + ':' + hex16(value) + ';';
  return value;
}

inline std::uint16_t __fastcall read_pair_word(
    const void* object, void*) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(object);
  const auto value = context().vector->saved_pair_word;
  context().trace += "read2e=" + hex32(address) + ':' + hex16(value) + ';';
  return value;
}

inline void __fastcall store_pair_word(
    void* object, void*, std::uint32_t value) noexcept {
  auto& current = context();
  current.pair_word = static_cast<std::uint16_t>(value);
  current.trace += "store2e=" + hex32(reinterpret_cast<std::uintptr_t>(object)) +
                   ':' + hex16(current.pair_word) + ';';
}

inline void __cdecl render_map_frame() noexcept {
  context().trace += "render;";
}

inline std::uint16_t __fastcall read_status_word(
    const void* object, void*) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(object);
  const auto value = context().vector->status_word;
  context().trace += "read3a=" + hex32(address) + ':' + hex16(value) + ';';
  return value;
}

inline std::uint16_t __cdecl mask_status_word(
    std::uint16_t value) noexcept {
  const auto result = static_cast<std::uint16_t>(value & 0x0fffU);
  context().trace += "mask=" + hex16(value) + ':' + hex16(result) + ';';
  return result;
}

inline void __fastcall hide_main_window(void* object, void*) noexcept {
  context().trace += "hide=" +
                     hex32(reinterpret_cast<std::uintptr_t>(object)) + ';';
}

inline std::uint32_t __cdecl dispatch_transition(
    std::uint16_t mode, std::uint16_t value) noexcept {
  context().trace += "transition=" + hex16(mode) + ':' + hex16(value) + ';';
  return 0U;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.scene_status = vector.scene_status;
  current.previous_scene_status = vector.previous_scene_status;
  current.trigger = vector.trigger;
  current.selected_index = vector.selected_index;
  current.selected_record = vector.selected_record;
  current.pair_word = vector.saved_pair_word;
  current.trace.clear();
  current.query_calls = 0U;

  scene_status_selection_update_dependencies() = {
      &resolve_record,
      &query_scene_status,
      &update_resource_selection,
      &update_menu_state,
      &resolve_selected_record,
      &classify_pair,
      &read_pair_word,
      &store_pair_word,
      &render_map_frame,
      &read_status_word,
      &mask_status_word,
      &hide_main_window,
      &dispatch_transition,
      &current.scene_status,
      &current.previous_scene_status,
      &current.trigger,
      &current.selected_index,
      &current.selected_record,
      0x004b6028U,
  };
  refresh_scene_status_selection();
  reset_scene_status_selection_update_dependencies();

  return vector.name + '|' + current.trace + "state=" +
         hex32(current.scene_status) + ':' +
         hex32(current.previous_scene_status) + ':' +
         hex16(current.trigger) + ':' +
         hex16(current.selected_index) + ':' +
         hex16(current.selected_record) + ':' +
         hex16(current.pair_word) + ';';
}

}  // namespace scene_status_selection_update_test_support
