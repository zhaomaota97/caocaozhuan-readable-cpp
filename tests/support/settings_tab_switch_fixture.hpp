#pragma once

#include <caocao/native/settings_tab_switch.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace settings_tab_switch_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::int32_t previous = 0;
  std::int32_t requested = 0;
  std::uint32_t visible = 0;
};

inline const Vector* current = nullptr;
inline std::string events;
inline std::int32_t selected = 0;
inline std::array<void*, 5> tabs{};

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

inline int __stdcall is_window_visible(const void* window) noexcept {
  events += "visible=" + hex32(pointer_value(window)) + ';';
  return current->visible != 0 ? 1 : 0;
}

inline int __stdcall show_window(void* window, int command) noexcept {
  events += "show=" + hex32(pointer_value(window)) + ':' + hex32(command) +
            ';';
  return 1;
}

inline void __fastcall play_tab_sound(
    void* state, void*, std::int32_t sound) noexcept {
  events += "sound=" + hex32(pointer_value(state)) + ':' + hex32(sound) + ';';
}

inline std::uint32_t __cdecl get_selected_tab() noexcept {
  return static_cast<std::uint32_t>(selected);
}

inline void __cdecl set_selected_tab(std::uint32_t tab) noexcept {
  selected = static_cast<std::int32_t>(tab);
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  selected = vector.previous;
  for (std::size_t index = 0; index < tabs.size(); ++index) {
    tabs[index] = reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(0x005A7000U + index));
  }
  settings_tab_switch_state() = {
      tabs.data(),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004B69B0U)),
  };
  settings_tab_switch_dependencies() = {
      &is_window_visible,
      &show_window,
      &play_tab_sound,
      &get_selected_tab,
      &set_selected_tab,
  };

  select_settings_tab_4790da(vector.requested);

  reset_settings_tab_switch_state();
  reset_settings_tab_switch_dependencies();
  current = nullptr;
  return "name=" + vector.name + " trace=" + events + " selected=" +
         hex32(static_cast<std::uint32_t>(selected));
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
    if (fields.size() != 4U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.previous = static_cast<std::int32_t>(parse_word(fields[1]));
    vector.requested = static_cast<std::int32_t>(parse_word(fields[2]));
    vector.visible = parse_word(fields[3]);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

}  // namespace settings_tab_switch_test_support
