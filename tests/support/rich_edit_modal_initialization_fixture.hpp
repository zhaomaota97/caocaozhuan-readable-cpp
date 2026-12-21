#pragma once

#include <caocao/native/rich_edit_modal_initialization.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace rich_edit_modal_initialization_test_support {

struct Vector {
  std::string name;
  std::uint32_t receiver;
  std::uint32_t window;
  std::uint32_t level;
  std::uint32_t list_control;
  std::uint32_t shown_control;
  std::uint32_t hidden_control;
  std::uint32_t action_control;
  std::uint32_t menu;
  std::uint32_t parent;
  std::uint32_t nested_result;
  std::uint32_t insert_result;
  std::uint32_t setdlg_result;
  std::uint32_t send_result;
  std::uint32_t enable_result;
  std::uint32_t show_result;
  std::uint32_t menu_result;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> result;
  std::string line;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (row >> field) fields.push_back(field);
    if (fields.size() != 17U) continue;
    Vector v;
    v.name = fields[0];
    v.receiver = parse_hex(fields[1]);
    v.window = parse_hex(fields[2]);
    v.level = parse_hex(fields[3]);
    v.list_control = parse_hex(fields[4]);
    v.shown_control = parse_hex(fields[5]);
    v.hidden_control = parse_hex(fields[6]);
    v.action_control = parse_hex(fields[7]);
    v.menu = parse_hex(fields[8]);
    v.parent = parse_hex(fields[9]);
    v.nested_result = parse_hex(fields[10]);
    v.insert_result = parse_hex(fields[11]);
    v.setdlg_result = parse_hex(fields[12]);
    v.send_result = parse_hex(fields[13]);
    v.enable_result = parse_hex(fields[14]);
    v.show_result = parse_hex(fields[15]);
    v.menu_result = parse_hex(fields[16]);
    result.push_back(v);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

struct Context {
  const Vector* vector = nullptr;
  void* receiver = nullptr;
  std::string events;
};

inline Context& context() {
  static Context storage;
  return storage;
}

inline std::uint32_t normalized_receiver(void* object) {
  auto& current = context();
  return object == current.receiver ||
          object == static_cast<std::uint8_t*>(current.receiver) + 0x14U
      ? current.vector->receiver : value(object);
}

inline std::uint32_t __fastcall read_field(void*, void*) noexcept {
  auto& current = context();
  current.events += "f:" + hex32(current.vector->level) + ";";
  return current.vector->level;
}

inline std::int32_t __stdcall set_dlg_item_int(
    void* window, std::int32_t identifier, std::uint32_t value_to_set,
    std::int32_t signed_value) noexcept {
  auto& current = context();
  current.events += "d:" + hex32(value(window)) + ":" +
      hex32(static_cast<std::uint32_t>(identifier)) + ":" +
      hex32(value_to_set) + ":" +
      hex32(static_cast<std::uint32_t>(signed_value)) + ":" +
      hex32(current.vector->setdlg_result) + ";";
  return static_cast<std::int32_t>(current.vector->setdlg_result);
}

inline void* __stdcall get_dlg_item(
    void* window, std::int32_t identifier) noexcept {
  auto& current = context();
  const auto& v = *current.vector;
  std::uint32_t resolved = 0;
  if (identifier == 0x56e) resolved = v.list_control;
  else if (identifier == 0x5b1) resolved = v.shown_control;
  else if (identifier == 0x3eb) resolved = v.hidden_control;
  else if (identifier == 2) resolved = v.action_control;
  current.events += "g:" + hex32(value(window)) + ":" +
      hex32(static_cast<std::uint32_t>(identifier)) + ":" +
      hex32(resolved) + ";";
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(resolved));
}

inline void __fastcall install_tracker(
    void* holder, void*, std::uint32_t window) noexcept {
  auto& current = context();
  const auto normalized = holder ==
          static_cast<std::uint8_t*>(current.receiver) + 0x6a8U
      ? current.vector->receiver : value(holder);
  current.events += "t:" + hex32(normalized) + ":" + hex32(window) + ";";
}

inline void __cdecl layout_columns(
    void* window, const char* const* texts,
    const void* const* children) noexcept {
  auto& current = context();
  current.events += "l:" + hex32(value(window)) + ":" + hex32(value(texts)) +
      ":" + hex32(value(children[0])) + "," +
      hex32(value(children[1])) + ";";
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  auto& current = context();
  current.events += "m:" + hex32(value(window)) + ":" + hex32(message) +
      ":" + hex32(static_cast<std::uint32_t>(wparam)) + ":" +
      hex32(static_cast<std::uint32_t>(lparam)) + ":" +
      hex32(current.vector->send_result) + ";";
  return current.vector->send_result;
}

inline std::int32_t __stdcall enable_window(
    void* window, std::int32_t enable) noexcept {
  auto& current = context();
  current.events += "e:" + hex32(value(window)) + ":" +
      hex32(static_cast<std::uint32_t>(enable)) + ":" +
      hex32(current.vector->enable_result) + ";";
  return static_cast<std::int32_t>(current.vector->enable_result);
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  auto& current = context();
  current.events += "h:" + hex32(value(window)) + ":" +
      hex32(static_cast<std::uint32_t>(command)) + ":" +
      hex32(current.vector->show_result) + ";";
  return static_cast<std::int32_t>(current.vector->show_result);
}

inline bool __fastcall insert_action(
    void* object, void*, std::uint32_t action_index,
    const void* action_record) noexcept {
  auto& current = context();
  const auto record = action_record ==
          static_cast<std::uint8_t*>(current.receiver) + 0x0cU
      ? current.vector->receiver : value(action_record);
  current.events += "i:" + hex32(normalized_receiver(object)) + ":" +
      hex32(action_index) + ":" + hex32(record) + ":" +
      hex32(current.vector->insert_result) + ";";
  return current.vector->insert_result != 0U;
}

inline void* __stdcall get_system_menu(
    void* window, std::int32_t revert) noexcept {
  auto& current = context();
  current.events += "s:" + hex32(value(window)) + ":" +
      hex32(static_cast<std::uint32_t>(revert)) + ":" +
      hex32(current.vector->menu) + ";";
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(current.vector->menu));
}

inline std::int32_t __stdcall enable_menu_item(
    void* menu, std::uint32_t item, std::uint32_t enable) noexcept {
  auto& current = context();
  current.events += "n:" + hex32(value(menu)) + ":" + hex32(item) + ":" +
      hex32(enable) + ":" + hex32(current.vector->menu_result) + ";";
  return static_cast<std::int32_t>(current.vector->menu_result);
}

inline void* __stdcall get_parent(void* window) noexcept {
  auto& current = context();
  current.events += "p:" + hex32(value(window)) + ":" +
      hex32(current.vector->parent) + ";";
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(current.vector->parent));
}

inline void __cdecl center_window(void* window, void* anchor) noexcept {
  context().events += "z:" + hex32(value(window)) + ":" +
      hex32(value(anchor)) + ";";
}

inline std::uint32_t __fastcall record_nested(
    void* object, void*, std::uint32_t window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  auto& current = context();
  current.events += "v:" + hex32(normalized_receiver(object)) + ":" +
      hex32(window) + ":" + hex32(message) + ":" + hex32(wparam) + ":" +
      hex32(lparam) + ":" + hex32(current.vector->nested_result) + ";";
  return current.vector->nested_result;
}

inline caocao::native::RichEditModalInitializationDependencies
test_dependencies() {
  return {
      &read_field, &set_dlg_item_int, &get_dlg_item, &install_tracker,
      &layout_columns, &send_message, &enable_window, &show_window,
      &insert_action, &get_system_menu, &enable_menu_item, &get_parent,
      &center_window,
  };
}

inline std::string run(const Vector& v) {
  auto& current = context();
  current.vector = &v;
  current.events.clear();
  alignas(8) std::array<std::uint8_t, 0x6c0> receiver{};
  alignas(8) std::array<std::uint8_t, 0x30> nested_table{};
  const auto nested_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(nested_table.data()));
  auto nested_method = reinterpret_cast<std::uintptr_t>(&record_nested);
  std::memcpy(nested_table.data() + 0x24U, &nested_method,
              sizeof(nested_method));
  std::memcpy(receiver.data() + 0x04U, &v.window, sizeof(v.window));
  std::memcpy(receiver.data() + 0x14U, &nested_address,
              sizeof(nested_address));
  current.receiver = receiver.data();

  using namespace caocao::native;
  reset_rich_edit_modal_initialization_dependencies();
  rich_edit_modal_initialization_dependencies() = test_dependencies();
  initialize_rich_edit_modal_46f161(receiver.data(), nullptr);
  reset_rich_edit_modal_initialization_dependencies();
  current.receiver = nullptr;
  current.vector = nullptr;
  return "name=" + v.name + " events=" + current.events;
}

}  // namespace rich_edit_modal_initialization_test_support
