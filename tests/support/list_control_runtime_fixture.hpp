#pragma once

#include <caocao/native/list_control_runtime.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace list_control_runtime_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::uint32_t argument0;
  std::uint32_t argument1;
  std::uint32_t argument2;
  std::uint32_t callee_result;
  std::uint32_t memory_value;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  const void* object_base = nullptr;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 8> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      fields[index] = line.substr(start, separator == std::string::npos
                                             ? std::string::npos
                                             : separator - start);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        parse_hex(fields[6]), parse_hex(fields[7])});
  }
  return vectors;
}

inline std::uint32_t value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline void* pointer(std::uint32_t raw) {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(raw));
}

inline std::uint32_t normalized_object(const void* object) {
  const auto raw = value(object);
  if (context().object_base == nullptr) return raw;
  const auto base = value(context().object_base);
  return raw >= base ? context().vector->receiver + (raw - base) : raw;
}

inline void load_u32(void* object, std::size_t offset,
                     std::uint32_t raw) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset,
              &raw, sizeof(raw));
}

inline void store_u32(void* object, std::size_t offset,
                      std::uint32_t raw) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset,
              &raw, sizeof(raw));
}

inline std::uint32_t __fastcall draw_state(
    void* receiver, void*, std::uint32_t device_context,
    std::uint32_t window) noexcept {
  context().events += "draw=0040e340:object=" +
      hex32(normalized_object(receiver)) + ":dc=" + hex32(device_context) +
      ":window=" + hex32(window) + ";";
  return context().vector->callee_result;
}

inline std::uint32_t __fastcall paint_item(
    void* object, void*, void* device_context, void* window) noexcept {
  context().events += "paint=004663f9:object=" +
      hex32(normalized_object(object)) + ":dc=" +
      hex32(value(device_context)) + ":window=" + hex32(value(window)) + ";";
  return context().vector->callee_result;
}

inline std::uint8_t indexed_byte(
    const void* object, std::uint32_t index) noexcept {
  context().events += "table:object=" + hex32(value(object)) +
      ":index=" + hex32(index) + ";";
  return static_cast<std::uint8_t>(context().vector->callee_result);
}

inline std::uint32_t lookup_value(
    const void* head, std::uint32_t key, std::uint32_t* output) noexcept {
  context().events += "lookup:object=" + hex32(value(head)) +
      ":key=" + hex32(key) + ";";
  const auto found = context().vector->argument1 != 0U;
  if (found) *output = context().vector->callee_result;
  return found ? 1U : 0U;
}

inline int __stdcall show_window(void* window, int command) noexcept {
  context().events += "show-window:window=" + hex32(value(window)) +
      ":command=" + hex32(static_cast<std::uint32_t>(command)) + ";";
  return 1;
}

inline void* __stdcall set_parent(void* window, void* parent) noexcept {
  context().events += "set-parent:window=" + hex32(value(window)) +
      ":parent=" + hex32(value(parent)) + ";";
  return nullptr;
}

inline void __fastcall destroy_window_chain(void* receiver) noexcept {
  context().events += "destroy-chain:object=" +
      hex32(normalized_object(receiver)) + ";";
}

inline void* __stdcall get_parent(void* window) noexcept {
  context().events += "get-parent:window=" + hex32(value(window)) + ";";
  return pointer(context().vector->argument1);
}

inline void* __stdcall set_active_window(void* window) noexcept {
  context().events += "set-active-window:window=" + hex32(value(window)) + ";";
  return nullptr;
}

inline int __stdcall destroy_window(void* window) noexcept {
  context().events += "destroy-window:window=" + hex32(value(window)) + ";";
  return 1;
}

inline int __stdcall destroy_image_list(void* image_list) noexcept {
  context().events += "destroy-image-list:image-list=" +
      hex32(value(image_list)) + ";";
  return 1;
}

inline void __fastcall reset_action_panel(void* object) noexcept {
  context().events += "reset-action-panel:object=" +
      hex32(normalized_object(object)) + ";";
}

inline caocao::native::ListControlRuntimeDependencies test_dependencies() {
  return {
      &draw_state,
      &paint_item,
      &indexed_byte,
      &lookup_value,
      &show_window,
      &set_parent,
      &destroy_window_chain,
      &get_parent,
      &set_active_window,
      &destroy_window,
      &destroy_image_list,
      &reset_action_panel,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();

  std::array<std::uint8_t, 0x80> object{};
  object.fill(static_cast<std::uint8_t>(vector.memory_value));
  current.object_base = object.data();

  using namespace caocao::native;
  reset_list_control_runtime_dependencies();
  list_control_runtime_dependencies() = test_dependencies();
  set_list_control_window_4b601c(pointer(vector.memory_value));
  set_list_control_main_window_4b6a68(pointer(vector.argument2));
  set_list_control_tracker_4b68e8(pointer(vector.memory_value));
  set_list_control_image_list_4b68d0(pointer(vector.memory_value));
  list_control_image_list_count_4b68d4() =
      static_cast<std::int32_t>(vector.argument0);

  std::uint32_t result = 0;
  std::string extra;
  switch (vector.operation) {
    case 0x0046EACCU:
      result = paint_list_control_46eacc(
          object.data(), nullptr, pointer(vector.argument0),
          pointer(vector.argument1));
      break;
    case 0x0046CD5EU:
      result = list_control_table_byte_46cd5e(
          nullptr, nullptr, vector.argument0, vector.argument1);
      break;
    case 0x0046D1D5U:
      result = list_control_lookup_46d1d5(vector.argument0);
      break;
    case 0x0046D96FU:
      hide_reparent_list_control_46d96f(object.data());
      break;
    case 0x0046D3F9U:
      store_u32(object.data(), 4U, vector.argument0);
      store_u32(object.data(), 0x28U, vector.memory_value);
      destroy_list_control_window_46d3f9(object.data());
      extra = " field28=" + hex32(*reinterpret_cast<std::uint32_t*>(
          object.data() + 0x28U));
      break;
    case 0x0046CBC9U:
      release_list_control_image_list_46cbc9(object.data());
      extra = " count=" + hex32(static_cast<std::uint32_t>(
          list_control_image_list_count_4b68d4()));
      break;
    default:
      reset_list_control_runtime_dependencies();
      return {};
  }

  reset_list_control_runtime_dependencies();
  current.object_base = nullptr;
  return "name=" + vector.name + " result=" + hex32(result) + extra +
      " events=" + current.events;
}

}  // namespace list_control_runtime_test_support
