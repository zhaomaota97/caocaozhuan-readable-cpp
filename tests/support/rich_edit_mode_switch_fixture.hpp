#pragma once

#include <caocao/native/rich_edit_mode_switch.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace rich_edit_mode_switch_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::uint32_t window;
  std::uint32_t first_editor;
  std::uint32_t second_editor;
  std::uint32_t visible_first;
  std::uint32_t visible_second;
  std::uint32_t mode;
  std::uint32_t message;
  std::uint32_t wparam;
  std::uint32_t notify_code;
  std::uint32_t notify_window;
  std::uint32_t nested1_result;
  std::uint32_t nested2_result;
  std::uint32_t outer_result;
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
    if (fields.size() != 17U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.operation = parse_hex(fields[1]);
    vector.receiver = parse_hex(fields[2]);
    vector.window = parse_hex(fields[3]);
    vector.first_editor = parse_hex(fields[4]);
    vector.second_editor = parse_hex(fields[5]);
    vector.visible_first = parse_hex(fields[6]);
    vector.visible_second = parse_hex(fields[7]);
    vector.mode = parse_hex(fields[8]);
    vector.message = parse_hex(fields[9]);
    vector.wparam = parse_hex(fields[10]);
    vector.notify_code = parse_hex(fields[11]);
    vector.notify_window = parse_hex(fields[12]);
    vector.nested1_result = parse_hex(fields[13]);
    vector.nested2_result = parse_hex(fields[14]);
    vector.outer_result = parse_hex(fields[15]);
    vector.send_result = parse_hex(fields[16]);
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
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

struct Context {
  const Vector* vector = nullptr;
  void* receiver = nullptr;
  void* lparam = nullptr;
  std::string events;
};

inline Context& context() {
  static Context storage;
  return storage;
}

inline std::uint32_t normalize_receiver(const void* object) {
  return object == context().receiver ? context().vector->receiver
                                      : value(object);
}

inline std::uint32_t normalize_lparam(const void* pointer) {
  return pointer == context().lparam ? context().vector->notify_window
                                     : value(pointer);
}

inline std::int32_t __stdcall send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  context().events += "send:window=" + hex32(value(window)) + ":message=" +
      hex32(message) + ":wparam=" + hex32(wparam) + ":lparam=" +
      hex32(lparam) + ";";
  return static_cast<std::int32_t>(context().vector->send_result);
}

inline std::int32_t __stdcall is_window_visible(void* window) noexcept {
  auto& current = context();
  current.events += "visible:window=" + hex32(value(window)) + ";";
  if (value(window) == current.vector->first_editor)
    return static_cast<std::int32_t>(current.vector->visible_first);
  if (value(window) == current.vector->second_editor)
    return static_cast<std::int32_t>(current.vector->visible_second);
  return 0;
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  context().events += "show:window=" + hex32(value(window)) +
      ":command=" + hex32(static_cast<std::uint32_t>(command)) + ";";
  return 0;
}

inline void __cdecl update_char_bold() noexcept {
  context().events += "bold;";
}

inline std::uint32_t __fastcall embedded_window(void* object) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + 0x10U,
              sizeof(value));
  return value;
}

inline caocao::native::RichEditModeDependencies test_dependencies() {
  return {&send_message, &is_window_visible, &show_window, &update_char_bold,
          &embedded_window};
}

#if defined(_M_IX86)
inline std::uint32_t __fastcall record_nested(
    void* object, void*, std::uint32_t window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
#else
inline std::uint32_t record_nested(
    void* object, std::uint32_t window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
#endif
  auto& current = context();
  const auto offset = static_cast<std::uint8_t*>(object) -
      static_cast<std::uint8_t*>(current.receiver);
  if (offset == 0x18) {
    current.events += "editor:index=00000001:object=" +
        hex32(current.vector->receiver) + ":window=" + hex32(window) +
        ":message=" + hex32(message) + ":wparam=" + hex32(wparam) +
        ":lparam=" + hex32(normalize_lparam(
            reinterpret_cast<const void*>(
                static_cast<std::uintptr_t>(lparam)))) + ";";
    return current.vector->nested1_result;
  }
  current.events += "editor:index=00000002:object=" +
      hex32(current.vector->receiver) + ":window=" + hex32(window) +
      ":message=" + hex32(message) + ":wparam=" + hex32(wparam) +
      ":lparam=" + hex32(normalize_lparam(
          reinterpret_cast<const void*>(
              static_cast<std::uintptr_t>(lparam)))) + ";";
  return current.vector->nested2_result;
}

#if defined(_M_IX86)
inline std::uint32_t __fastcall record_outer(
    void* object, void*, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
#else
inline std::uint32_t record_outer(
    void* object, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
#endif
  context().events += "outer:object=" + hex32(normalize_receiver(object)) +
      ":message=" + hex32(message) + ":wparam=" + hex32(wparam) +
      ":lparam=" + hex32(normalize_lparam(
          reinterpret_cast<const void*>(
              static_cast<std::uintptr_t>(lparam)))) + ";";
  return context().vector->outer_result;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  alignas(8) std::array<std::uint8_t, 0x80> receiver_object{};
  alignas(8) std::array<std::uint8_t, 0x30> outer_table{};
  alignas(8) std::array<std::uint8_t, 0x30> nested1_table{};
  alignas(8) std::array<std::uint8_t, 0x30> nested2_table{};
  const auto outer_table_address = reinterpret_cast<std::uintptr_t>(
      outer_table.data());
  const auto nested1_table_address = reinterpret_cast<std::uintptr_t>(
      nested1_table.data());
  const auto nested2_table_address = reinterpret_cast<std::uintptr_t>(
      nested2_table.data());
  auto outer_method = reinterpret_cast<std::uintptr_t>(&record_outer);
  auto nested_method = reinterpret_cast<std::uintptr_t>(&record_nested);
  std::memcpy(outer_table.data() + 0x04U, &outer_method, sizeof(outer_method));
  std::memcpy(nested1_table.data() + 0x24U, &nested_method,
              sizeof(nested_method));
  std::memcpy(nested2_table.data() + 0x24U, &nested_method,
              sizeof(nested_method));
  std::memcpy(receiver_object.data(), &outer_table_address,
              sizeof(outer_table_address));
  const auto window = static_cast<std::uintptr_t>(vector.window);
  std::memcpy(receiver_object.data() + 0x04U, &window, sizeof(window));
  std::memcpy(receiver_object.data() + 0x18U, &nested1_table_address,
              sizeof(nested1_table_address));
  std::memcpy(receiver_object.data() + 0x28U, &vector.first_editor,
              sizeof(vector.first_editor));
  std::memcpy(receiver_object.data() + 0x68U, &nested2_table_address,
              sizeof(nested2_table_address));
  std::memcpy(receiver_object.data() + 0x78U, &vector.second_editor,
              sizeof(vector.second_editor));
  current.receiver = receiver_object.data();

  alignas(8) std::array<std::uint8_t, 0x10> notification{};
  std::memcpy(notification.data(), &vector.notify_window,
              sizeof(vector.notify_window));
  std::memcpy(notification.data() + 0x08U, &vector.notify_code,
              sizeof(vector.notify_code));
  current.lparam = notification.data();
  const auto notification_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(notification.data()));

  using namespace caocao::native;
  reset_rich_edit_mode_dependencies();
  rich_edit_mode_dependencies() = test_dependencies();
  std::uint32_t result = 0;
  if (vector.operation == 0x0046EDBAU) {
    switch_rich_edit_mode_46edba(receiver_object.data(), nullptr, vector.mode);
  } else {
    result = handle_rich_edit_message_46ebc7(
        receiver_object.data(), nullptr, vector.message, vector.wparam,
        notification_address);
  }
  reset_rich_edit_mode_dependencies();

  const auto output = "name=" + vector.name + " result=" + hex32(result) +
      " events=" + current.events;
  current.vector = nullptr;
  current.receiver = nullptr;
  current.lparam = nullptr;
  return output;
}

}  // namespace rich_edit_mode_switch_test_support
