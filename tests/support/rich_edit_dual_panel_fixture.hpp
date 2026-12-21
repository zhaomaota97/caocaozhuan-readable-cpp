#pragma once

#include <caocao/native/rich_edit_dual_panel.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace rich_edit_dual_panel_test_support {

struct Vector {
  std::string name;
  std::uint32_t receiver;
  std::uint32_t window;
  std::uint32_t anchor;
  std::uint32_t first_control;
  std::uint32_t second_control;
  std::uint32_t list_control;
  std::uint32_t first_editor;
  std::uint32_t second_editor;
  std::uint32_t nested1_result;
  std::uint32_t nested2_result;
  std::uint32_t send_result;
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
    if (fields.size() != 12U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.receiver = parse_hex(fields[1]);
    vector.window = parse_hex(fields[2]);
    vector.anchor = parse_hex(fields[3]);
    vector.first_control = parse_hex(fields[4]);
    vector.second_control = parse_hex(fields[5]);
    vector.list_control = parse_hex(fields[6]);
    vector.first_editor = parse_hex(fields[7]);
    vector.second_editor = parse_hex(fields[8]);
    vector.nested1_result = parse_hex(fields[9]);
    vector.nested2_result = parse_hex(fields[10]);
    vector.send_result = parse_hex(fields[11]);
    result.push_back(vector);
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

inline std::uint32_t normalize_receiver(const void* pointer) {
  return pointer == context().receiver ? context().vector->receiver
                                       : value(pointer);
}

inline void __cdecl center_window(void* window, void* anchor) noexcept {
  context().events += "center:window=" + hex32(value(window)) +
      ":anchor=" + hex32(value(anchor)) + ";";
}

inline void* __stdcall get_dlg_item(void* window, std::int32_t id) noexcept {
  std::uint32_t resolved = 0;
  if (id == 0x402) resolved = context().vector->first_control;
  else if (id == 0x403) resolved = context().vector->second_control;
  else if (id == 0x405) resolved = context().vector->list_control;
  context().events += "control:id=" + hex32(static_cast<std::uint32_t>(id)) +
      ":window=" + hex32(resolved) + ";";
  (void)window;
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(resolved));
}

inline void __fastcall install_tracker(
    void* holder, void*, std::uint32_t window) noexcept {
  auto& current = context();
  const auto object = holder == static_cast<std::uint8_t*>(current.receiver) + 0x0cU
      ? current.vector->receiver : value(holder);
  current.events += "tracker:object=" + hex32(object) + ":window=" +
      hex32(window) + ";";
}

inline std::int32_t __cdecl format_item(
    char* output, std::uint32_t index) noexcept {
  context().events += "format:index=" + hex32(index) + ";";
  return std::snprintf(output, 16, "label-%u", index);
}

inline std::uint32_t load_u32(const void* pointer, std::size_t offset) {
  std::uint32_t result = 0;
  std::memcpy(&result, static_cast<const std::uint8_t*>(pointer) + offset,
              sizeof(result));
  return result;
}

inline std::int32_t __stdcall send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  auto& current = context();
  current.events += "send:window=" + hex32(value(window)) +
      ":message=" + hex32(message) + ":wparam=" + hex32(wparam);
  if (message == 0x1307U) {
    const auto* format = reinterpret_cast<const void*>(
        static_cast<std::uintptr_t>(lparam));
    const auto text_pointer = load_u32(format, 0x0cU);
    const auto* text = reinterpret_cast<const char*>(
        static_cast<std::uintptr_t>(text_pointer));
    current.events += ":size=" + hex32(load_u32(format, 0)) +
        ":text=" + std::string(text ? text : "");
  }
  current.events += ";";
  return static_cast<std::int32_t>(current.vector->send_result);
}

inline void __fastcall switch_mode(
    void* receiver, void*, std::uint32_t mode) noexcept {
  context().events += "switch:object=" + hex32(normalize_receiver(receiver)) +
      ":mode=" + hex32(mode) + ";";
}

inline std::uint32_t __fastcall record_nested(
    void* object, void*, std::uint32_t window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  auto& current = context();
  const auto first = object == static_cast<std::uint8_t*>(current.receiver) + 0x18U;
  const auto index = first ? 1U : 2U;
  current.events += "editor:index=" + hex32(index) + ":object=" +
      hex32(current.vector->receiver) + ":window=" + hex32(window) +
      ":message=" + hex32(message) + ":wparam=" + hex32(wparam) +
      ":lparam=" + hex32(lparam) + ";";
  return first ? current.vector->nested1_result
               : current.vector->nested2_result;
}

inline caocao::native::DualPanelDependencies test_dependencies() {
  return {&center_window, &get_dlg_item, &install_tracker, &format_item,
          &send_message, &switch_mode};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  alignas(8) std::array<std::uint8_t, 0x80> receiver{};
  alignas(8) std::array<std::uint8_t, 0x30> first_table{};
  alignas(8) std::array<std::uint8_t, 0x30> second_table{};
  const auto first_table_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(first_table.data()));
  const auto second_table_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(second_table.data()));
  auto method = reinterpret_cast<std::uintptr_t>(&record_nested);
  std::memcpy(first_table.data() + 0x24U, &method, sizeof(method));
  std::memcpy(second_table.data() + 0x24U, &method, sizeof(method));
  const auto window = static_cast<std::uintptr_t>(vector.window);
  std::memcpy(receiver.data() + 0x04U, &window, sizeof(window));
  std::memcpy(receiver.data() + 0x18U, &first_table_address,
              sizeof(first_table_address));
  std::memcpy(receiver.data() + 0x28U, &vector.first_editor,
              sizeof(vector.first_editor));
  std::memcpy(receiver.data() + 0x68U, &second_table_address,
              sizeof(second_table_address));
  std::memcpy(receiver.data() + 0x78U, &vector.second_editor,
              sizeof(vector.second_editor));
  current.receiver = receiver.data();

  using namespace caocao::native;
  set_game_window_handle_4b6a68(vector.anchor);
  reset_dual_panel_dependencies();
  dual_panel_dependencies() = test_dependencies();
  initialize_dual_panel_dialog_46ec96(receiver.data(), nullptr);
  reset_dual_panel_dependencies();
  set_game_window_handle_4b6a68(0);

  current.receiver = nullptr;
  current.vector = nullptr;
  return "name=" + vector.name + " events=" + current.events;
}

}  // namespace rich_edit_dual_panel_test_support
