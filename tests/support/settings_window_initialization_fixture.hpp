#pragma once

#include <caocao/native/settings_window_initialization.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace settings_window_initialization_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t initialization_flag = 0;
  std::uint32_t selected_tab = 0;
  std::uint32_t action_record = 0;
  std::uint32_t window = 0;
  std::uint32_t parent = 0;
  std::uint32_t instance = 0;
  std::uint32_t main_action_panel = 0;
  std::array<std::uint32_t, 5> created{};
};

inline const Vector* current = nullptr;
inline std::string events;
inline std::size_t create_index = 0;
inline std::int32_t selected_argument = 0;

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

inline std::string string_bytes(const std::uint8_t* text) {
  std::string result;
  for (std::size_t index = 0; index < 64U && text[index] != 0U; ++index) {
    result += hex32(text[index]).substr(6);
  }
  return result;
}

inline void append_event(const std::string& event) {
  events += event;
  events += ';';
}

inline void* __stdcall get_dlg_item(void*, std::int32_t identifier) noexcept {
  append_event("item=" + hex32(static_cast<std::uint32_t>(identifier)) + ':' +
               hex32(current->parent));
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(current->parent));
}

inline std::intptr_t __stdcall send_dlg_item_message(
    void* window, std::int32_t identifier, std::uint32_t message,
    std::uintptr_t wparam, std::intptr_t lparam) noexcept {
  std::string event = "send=" + hex32(pointer_value(window)) + ':' +
                      hex32(static_cast<std::uint32_t>(identifier)) + ':' +
                      hex32(message) + ':' +
                      hex32(static_cast<std::uint32_t>(wparam)) + ':';
  if (message == 0x1307U) {
    event += "flag=" +
             hex32(*reinterpret_cast<const std::uint32_t*>(lparam));
  } else {
    event += hex32(static_cast<std::uint32_t>(lparam));
  }
  append_event(event);
  return 0;
}

inline std::int32_t __stdcall get_window_long(
    void* window, std::int32_t index) noexcept {
  append_event("long=" + hex32(pointer_value(window)) + ':' +
               hex32(static_cast<std::uint32_t>(index)) + ':' +
               hex32(current->instance));
  return static_cast<std::int32_t>(current->instance);
}

inline void* __stdcall create_dialog(
    void* instance, const void* resource, void* parent, void* procedure,
    void* parameter) noexcept {
  const auto handle = current->created[create_index++];
  append_event(
      "create=" + hex32(pointer_value(instance)) + ':' +
      hex32(pointer_value(resource)) + ':' + hex32(pointer_value(parent)) +
      ':' + hex32(pointer_value(procedure)) + ':' +
      hex32(pointer_value(parameter)) + ':' + hex32(handle));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(handle));
}

inline void* __cdecl initialize_text_object(void* object) noexcept {
  append_event("init=" + hex32(pointer_value(object)));
  return object;
}

inline std::int32_t __cdecl append_exit_callback(
    std::uint32_t callback) noexcept {
  append_event("append=" + hex32(callback));
  return 0;
}

inline void __fastcall install_window_tracker(
    void* holder, void*, void* window) noexcept {
  append_event("install=" + hex32(pointer_value(holder)) + ':' +
               hex32(pointer_value(window)));
}

inline std::uint8_t* __cdecl copy_string(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  auto* const result = destination;
  for (;;) {
    const auto value = *source++;
    *destination++ = value;
    if (value == 0U) break;
  }
  append_event("copy=" + string_bytes(result));
  return result;
}

inline void __cdecl select_tab(std::int32_t tab) noexcept {
  selected_argument = tab;
  append_event("select=" + hex32(static_cast<std::uint32_t>(tab)));
}

inline void __fastcall refresh_panel(
    void* action_record, void*, void* window) noexcept {
  append_event("refresh=" + hex32(pointer_value(action_record)) + ':' +
               hex32(pointer_value(window)));
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  create_index = 0;
  selected_argument = 0;

  auto initialization_flag = static_cast<std::uint8_t>(
      vector.initialization_flag & 0xFFU);
  auto selected = vector.selected_tab;
  std::array<void*, 5> tabs = {
      reinterpret_cast<void*>(0x11111111U),
      reinterpret_cast<void*>(0x22222222U),
      reinterpret_cast<void*>(0x33333333U),
      reinterpret_cast<void*>(0x44444444U),
      reinterpret_cast<void*>(0x55555555U),
  };
  auto* main_action_panel = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.main_action_panel));

  settings_window_initialization_state() = {
      &initialization_flag,
      reinterpret_cast<void*>(0x004B6CC8U),
      tabs.data(),
      &selected,
      &main_action_panel,
  };
  settings_window_initialization_dependencies() = {
      &get_dlg_item,
      &send_dlg_item_message,
      &get_window_long,
      &create_dialog,
      &initialize_text_object,
      &append_exit_callback,
      &install_window_tracker,
      &copy_string,
      &select_tab,
      &refresh_panel,
  };

  initialize_settings_window_478f7b(
      reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(vector.action_record)),
      nullptr,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.window)));

  std::string handles;
  for (const auto* tab : tabs) {
    if (!handles.empty()) handles += ',';
    handles += hex32(pointer_value(tab));
  }
  const auto result = "name=" + vector.name + " trace=" + events +
                      " flag=" + hex32(initialization_flag) +
                      " tabs=" + handles +
                      " selected=" + hex32(selected) +
                      " last-select=" +
                      hex32(static_cast<std::uint32_t>(selected_argument));

  reset_settings_window_initialization_state();
  reset_settings_window_initialization_dependencies();
  current = nullptr;
  return result;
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
    vector.initialization_flag = parse_word(fields[1]);
    vector.selected_tab = parse_word(fields[2]);
    vector.action_record = parse_word(fields[3]);
    vector.window = parse_word(fields[4]);
    vector.parent = parse_word(fields[5]);
    vector.instance = parse_word(fields[6]);
    vector.main_action_panel = parse_word(fields[7]);
    for (std::size_t index = 0; index < vector.created.size(); ++index) {
      vector.created[index] = parse_word(fields[8U + index]);
    }
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

}  // namespace settings_window_initialization_test_support
