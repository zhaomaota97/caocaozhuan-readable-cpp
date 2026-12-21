#pragma once

#include <caocao/native/dialog_tracking_procedures.hpp>
#include <caocao/native/list_control_runtime.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace dialog_tracking_procedures_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t tracker;
  std::uint32_t window;
  std::uint32_t message;
  std::uint32_t wparam;
  std::uint32_t lparam;
  std::uint32_t allocation;
  std::uint32_t lookup_result;
  std::uint32_t receiver;
  std::uint32_t receiver_plus8;
  std::uint32_t vtable_result;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  void* receiver_object = nullptr;
  void* holder_object = nullptr;
};

inline Context& context() {
  static Context state;
  return state;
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
    std::array<std::string, 12> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      fields[index] = line.substr(
          start, separator == std::string::npos
                     ? std::string::npos
                     : separator - start);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        parse_hex(fields[6]), parse_hex(fields[7]), parse_hex(fields[8]),
        parse_hex(fields[9]), parse_hex(fields[10]), parse_hex(fields[11])});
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

inline std::uint32_t normalized_receiver(const void* object) {
  return object == context().receiver_object
             ? context().vector->receiver : value(object);
}

inline std::uint32_t normalized_holder(const void* object) {
  return object == context().holder_object
             ? context().vector->lparam : value(object);
}

inline std::uint32_t normalized_argument(std::uintptr_t argument) {
  return context().holder_object != nullptr &&
                 static_cast<std::uint32_t>(argument) ==
                     value(context().holder_object)
             ? context().vector->lparam
             : static_cast<std::uint32_t>(argument);
}

inline void* __cdecl allocate_receiver_map(std::uint32_t size) noexcept {
  context().events += "allocate:size=" + hex32(size) + ";";
  return pointer(context().vector->allocation);
}

inline void* __fastcall initialize_receiver_map(void* allocation) noexcept {
  context().events += "initialize:allocation=" +
      hex32(value(allocation)) + ";";
  return allocation;
}

inline std::uint32_t __fastcall register_receiver(
    void* map, void*, std::uint32_t window, void* holder) noexcept {
  context().events += "register:map=" + hex32(value(map)) +
      ":window=" + hex32(window) + ":holder=" +
      hex32(normalized_holder(holder)) + ";";
  return 1U;
}

inline std::uint32_t lookup_receiver(
    const void* head, std::uint32_t key,
    std::uint32_t* output) noexcept {
  context().events += "lookup:map=" + hex32(value(head)) +
      ":window=" + hex32(key) + ":result=" +
      hex32(context().vector->lookup_result) + ";";
  *output = context().vector->lookup_result == 0U
                ? 0U : value(context().receiver_object);
  return context().vector->lookup_result == 0U ? 0U : 1U;
}

inline void __cdecl reparent_47252b(void* parent) noexcept {
  context().events += "reparent:parent=" + hex32(value(parent)) + ";";
}

inline void __cdecl repaint_47257e(
    void* window, std::uintptr_t wparam) noexcept {
  context().events += "repaint:window=" + hex32(value(window)) +
      ":wparam=" + hex32(static_cast<std::uint32_t>(wparam)) + ";";
}

inline void __stdcall update_char_bold_746ad(
    void* object, std::uint32_t command) noexcept {
  context().events += "char-bold:object=" + hex32(value(object)) +
      ":command=" + hex32(command) + ";";
}

inline std::uint32_t __cdecl invoke_vtable_no_args(
    void* receiver, std::size_t offset) noexcept {
  context().events += "vtable-noargs:object=" +
      hex32(normalized_receiver(receiver)) + ":offset=" +
      hex32(static_cast<std::uint32_t>(offset)) + ";";
  return 1U;
}

inline std::uint32_t __cdecl invoke_vtable_two_args(
    void* receiver, std::size_t offset, std::uintptr_t first,
    std::uintptr_t second) noexcept {
  context().events += "vtable-two:object=" +
      hex32(normalized_receiver(receiver)) + ":offset=" +
      hex32(static_cast<std::uint32_t>(offset)) + ":first=" +
      hex32(static_cast<std::uint32_t>(first)) + ":second=" +
      hex32(static_cast<std::uint32_t>(second)) + ";";
  return 1U;
}

inline std::uint32_t __cdecl invoke_vtable_three_args(
    void* receiver, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  context().events += "vtable-three:object=" +
      hex32(normalized_receiver(receiver)) + ":message=" +
      hex32(message) + ":wparam=" +
      hex32(static_cast<std::uint32_t>(wparam)) + ":lparam=" +
      hex32(normalized_argument(lparam)) + ";";
  return context().vector->vtable_result;
}

inline caocao::native::DialogTrackingProcedureDependencies test_dependencies() {
  return {
      &allocate_receiver_map,
      &initialize_receiver_map,
      &register_receiver,
      &lookup_receiver,
      &reparent_47252b,
      &repaint_47257e,
      &update_char_bold_746ad,
      &invoke_vtable_no_args,
      &invoke_vtable_two_args,
      &invoke_vtable_three_args,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();

  using namespace caocao::native;
  reset_dialog_tracking_procedure_dependencies();
  dialog_tracking_procedure_dependencies() = test_dependencies();
  set_list_control_tracker_4b68e8(pointer(vector.tracker));

  alignas(8) std::array<std::uint8_t, 0x40> receiver_object{};
  alignas(8) std::array<std::uint8_t, 0x20> holder_object{};
  current.receiver_object = receiver_object.data();
  current.holder_object = holder_object.data();
  *reinterpret_cast<std::uint32_t*>(receiver_object.data() + 4U) =
      vector.window;
  *reinterpret_cast<std::uint32_t*>(receiver_object.data() + 8U) =
      vector.receiver_plus8;

  std::uint32_t result = 0;
  if (vector.operation == 0x0046D0F8U) {
    result = dialog_tracking_window_46d0f8(
        pointer(vector.window), vector.message, vector.wparam,
        reinterpret_cast<std::uintptr_t>(holder_object.data()));
  } else if (vector.operation == 0x0046D22EU) {
    result = dialog_tracking_message_46d22e(
        receiver_object.data(), nullptr, vector.message, vector.wparam,
        vector.lparam);
  }

  const auto tracker = value(list_control_tracker_4b68e8());
  const auto holder = *reinterpret_cast<const std::uint32_t*>(
      holder_object.data() + 4U);
  reset_dialog_tracking_procedure_dependencies();
  set_list_control_tracker_4b68e8(nullptr);
  current.receiver_object = nullptr;
  current.holder_object = nullptr;
  return "name=" + vector.name + " result=" + hex32(result) +
      " tracker=" + hex32(tracker) + " holder=" + hex32(holder) +
      " events=" + current.events;
}

}  // namespace dialog_tracking_procedures_test_support
