#pragma once

#include <caocao/native/rich_edit_choice_dialog.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace rich_edit_choice_dialog_test_support {

struct Vector {
  std::string name;
  std::uint32_t receiver;
  std::uint32_t window;
  std::uint32_t first_selection;
  std::uint32_t second_selection;
  std::uint32_t third_selection;
  std::uint32_t message;
  std::uint32_t wparam;
  std::uint32_t lparam;
  std::uint32_t nested_result;
  std::uint32_t outer_result;
  std::uint32_t insert_result;
  std::uint32_t end_result;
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
    if (fields.size() != 13U) continue;
    Vector v;
    v.name = fields[0];
    v.receiver = parse_hex(fields[1]);
    v.window = parse_hex(fields[2]);
    v.first_selection = parse_hex(fields[3]);
    v.second_selection = parse_hex(fields[4]);
    v.third_selection = parse_hex(fields[5]);
    v.message = parse_hex(fields[6]);
    v.wparam = parse_hex(fields[7]);
    v.lparam = parse_hex(fields[8]);
    v.nested_result = parse_hex(fields[9]);
    v.outer_result = parse_hex(fields[10]);
    v.insert_result = parse_hex(fields[11]);
    v.end_result = parse_hex(fields[12]);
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

inline void __cdecl draw_default_item(
    void* item, std::int32_t mode, std::int32_t* point) noexcept {
  context().events += "d:" + hex32(value(item)) + ":" + hex32(mode) + ":" +
      hex32(value(point)) + ";";
}

inline std::uint32_t __fastcall insert_choice(
    void* object, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  auto& current = context();
  current.events += "i:004b0770:" + hex32(first) + ":" + hex32(second) +
      ":" + hex32(third) + ":" +
      hex32(current.vector->insert_result) + ";";
  (void)object;
  return current.vector->insert_result;
}

inline std::int32_t __stdcall end_dialog(
    void* window, std::int32_t result) noexcept {
  auto& current = context();
  current.events += "x:" + hex32(value(window)) + ":" +
      hex32(static_cast<std::uint32_t>(result)) + ":" +
      hex32(current.vector->end_result) + ";";
  return static_cast<std::int32_t>(current.vector->end_result);
}

inline std::uint32_t __fastcall record_nested(
    void* object, void*, std::uint32_t window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  auto& current = context();
  current.events += "e:" + hex32(normalized_receiver(object)) + ":" +
      hex32(window) + ":" + hex32(message) + ":" + hex32(wparam) + ":" +
      hex32(lparam) + ":" + hex32(current.vector->nested_result) + ";";
  return current.vector->nested_result;
}

inline std::uint32_t __fastcall record_outer(
    void* object, void*, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  auto& current = context();
  current.events += "o:" + hex32(normalized_receiver(object)) + ":" +
      hex32(message) + ":" + hex32(wparam) + ":" + hex32(lparam) + ":" +
      hex32(current.vector->outer_result) + ";";
  return current.vector->outer_result;
}

inline caocao::native::EmbeddedChoiceDialogDependencies test_dependencies() {
  return {&draw_default_item, &insert_choice, &end_dialog};
}

inline std::string run(const Vector& v) {
  auto& current = context();
  current.vector = &v;
  current.events.clear();
  alignas(8) std::array<std::uint8_t, 0x40> receiver{};
  alignas(8) std::array<std::uint8_t, 0x20> outer_table{};
  alignas(8) std::array<std::uint8_t, 0x30> nested_table{};
  const auto outer_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(outer_table.data()));
  const auto nested_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(nested_table.data()));
  auto outer_method = reinterpret_cast<std::uintptr_t>(&record_outer);
  auto nested_method = reinterpret_cast<std::uintptr_t>(&record_nested);
  std::memcpy(outer_table.data() + 0x04U, &outer_method, sizeof(outer_method));
  std::memcpy(nested_table.data() + 0x24U, &nested_method,
              sizeof(nested_method));
  std::memcpy(receiver.data(), &outer_address, sizeof(outer_address));
  std::memcpy(receiver.data() + 0x04U, &v.window, sizeof(v.window));
  receiver[0x0cU] = static_cast<std::uint8_t>(v.first_selection);
  receiver[0x0eU] = static_cast<std::uint8_t>(v.second_selection);
  receiver[0x0fU] = static_cast<std::uint8_t>(v.third_selection);
  std::memcpy(receiver.data() + 0x14U, &nested_address,
              sizeof(nested_address));
  current.receiver = receiver.data();

  using namespace caocao::native;
  reset_embedded_choice_dialog_dependencies();
  embedded_choice_dialog_dependencies() = test_dependencies();
  const auto result = handle_embedded_choice_dialog_message_46f0ac(
      receiver.data(), nullptr, v.message, v.wparam, v.lparam);
  reset_embedded_choice_dialog_dependencies();
  current.receiver = nullptr;
  current.vector = nullptr;
  return "name=" + v.name + " result=" + hex32(result) +
      " events=" + current.events;
}

}  // namespace rich_edit_choice_dialog_test_support
