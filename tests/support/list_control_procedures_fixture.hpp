#pragma once

#include <caocao/native/list_control_procedures.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace list_control_procedures_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t global;
  std::uint32_t hwnd;
  std::uint32_t message;
  std::uint32_t wparam;
  std::uint32_t lparam;
  std::uint32_t value0;
  std::uint32_t value1;
  std::uint32_t result0;
  std::uint32_t result1;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  const void* object_base = nullptr;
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
    std::array<std::string, 11> fields;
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
        parse_hex(fields[9]), parse_hex(fields[10])});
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
  return raw >= base ? context().vector->global + (raw - base) : raw;
}

inline std::uint32_t __fastcall table_byte(
    void* object, void*, std::uint32_t index) noexcept {
  context().events += "table-byte:object=" + hex32(value(object)) +
      ":index=" + hex32(index & 0xFFU) + ";";
  return context().vector->value0;
}

inline std::uint32_t __fastcall table_value(
    void* object, void*, std::uint32_t index) noexcept {
  context().events += "table-value:object=" + hex32(value(object)) +
      ":index=" + hex32(index & 0xFFU) + ";";
  return context().vector->value1;
}

inline std::int32_t __fastcall query_vtable(
    void* object, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  const auto normalized = normalized_object(object);
  const auto normalized_first =
      (normalized & 0xFFFFFF00U) | (first & 0xFFU);
  context().events += "query:object=" + hex32(normalized) +
      ":first=" + hex32(normalized_first) +
      ":second=" + hex32(second) + ";";
  return static_cast<std::int32_t>(context().vector->result0);
}

inline int __cdecl format_number(
    void* output, const char* format, std::uint32_t number) noexcept {
  context().events += "format-number:output=" + hex32(value(output)) +
      ":format=" + hex32(value(format)) + ":value=" + hex32(number) + ";";
  return 0;
}

inline int __cdecl format_literal(
    void* output, const char* format) noexcept {
  context().events += "format-literal:output=" + hex32(value(output)) +
      ":format=" + hex32(value(format)) + ";";
  return 0;
}

inline void __fastcall store_list_control_window(
    void* object, void*, std::uintptr_t stored) noexcept {
  context().events += "bind=45f650:object=" + hex32(value(object)) +
      ":value=" + hex32(static_cast<std::uint32_t>(stored)) + ";";
}

inline void __fastcall store_action_dialog_constructor_dependencies_slot_1(
    void* object, void*, std::uintptr_t stored) noexcept {
  context().events += "bind=472a30:object=" + hex32(value(object)) +
      ":value=" + hex32(static_cast<std::uint32_t>(stored)) + ";";
}

template <std::uint32_t kAddress>
std::uint32_t __fastcall dispatch(
    void* object, void*, void* window, std::uint32_t message,
    std::uintptr_t wparam, std::uintptr_t lparam) noexcept {
  context().events += "dispatch=" + hex32(kAddress) +
      ":object=" + hex32(value(object)) +
      ":window=" + hex32(value(window)) +
      ":message=" + hex32(message) +
      ":wparam=" + hex32(static_cast<std::uint32_t>(wparam)) +
      ":lparam=" + hex32(static_cast<std::uint32_t>(lparam)) + ";";
  return context().vector->result1;
}

inline caocao::native::ListControlProcedureDependencies test_dependencies() {
  return {
      &table_byte,
      &table_value,
      &query_vtable,
      &format_number,
      &format_literal,
      &store_list_control_window,
      &store_action_dialog_constructor_dependencies_slot_1,
      &dispatch<0x0046AA02U>,
      &dispatch<0x0046B7CEU>,
      &dispatch<0x0046C065U>,
      &dispatch<0x004680E7U>,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.object_base = nullptr;

  using namespace caocao::native;
  reset_list_control_procedure_state();
  reset_list_control_procedure_dependencies();
  list_control_procedure_dependencies() = test_dependencies();
  auto& state = list_control_procedure_state();
  state.receiver_list_control_procedure_state_slot_1 = pointer(vector.global);
  state.receiver_list_control_procedure_state_slot_2 = pointer(vector.global);
  state.receiver_list_control_procedure_state_slot_3 = pointer(vector.global);
  state.receiver_list_control_procedure_state_slot_4 = pointer(vector.global);

  std::array<std::uint8_t, 0x80> object{};
  current.object_base = object.data();
  std::uint32_t result = 0;
  switch (vector.operation) {
    case 0x0046CC12U:
      result = list_control_table_value(
          nullptr, nullptr, vector.hwnd, vector.message);
      break;
    case 0x0046CD90U:
      result = format_list_control_value_with_registers(
          object.data(), pointer(vector.hwnd), vector.message,
          vector.wparam, vector.value0, value(object.data()));
      break;
    case 0x0046CE1CU:
      result = list_control_window_run_slot_1(
          pointer(vector.hwnd), vector.message, vector.wparam,
          vector.lparam);
      break;
    case 0x0046CEA9U:
      result = list_control_window_run_slot_2(
          pointer(vector.hwnd), vector.message, vector.wparam,
          vector.lparam);
      break;
    case 0x0046CF36U:
      result = list_control_window_run_slot_3(
          pointer(vector.hwnd), vector.message, vector.wparam,
          vector.lparam);
      break;
    case 0x0046D00BU:
      result = list_control_window_run_slot_4(
          pointer(vector.hwnd), vector.message, vector.wparam,
          vector.lparam);
      break;
    default:
      reset_list_control_procedure_dependencies();
      current.object_base = nullptr;
      return {};
  }

  void* receiver = nullptr;
  switch (vector.operation) {
    case 0x0046CE1CU: receiver = state.receiver_list_control_procedure_state_slot_1; break;
    case 0x0046CEA9U: receiver = state.receiver_list_control_procedure_state_slot_2; break;
    case 0x0046CF36U: receiver = state.receiver_list_control_procedure_state_slot_3; break;
    case 0x0046D00BU: receiver = state.receiver_list_control_procedure_state_slot_4; break;
    default: break;
  }
  const auto final_global = receiver != nullptr ? value(receiver) : 0U;
  reset_list_control_procedure_dependencies();
  current.object_base = nullptr;
  return "name=" + vector.name + " result=" + hex32(result) +
      " global=" + hex32(final_global) + " events=" + current.events;
}

}  // namespace list_control_procedures_test_support
