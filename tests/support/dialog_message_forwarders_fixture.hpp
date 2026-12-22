#pragma once

#include <caocao/native/dialog_message_forwarders.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace dialog_message_forwarders_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::uint32_t window;
  std::uint32_t control;
  std::uint32_t message;
  std::uint32_t wparam;
  std::uint32_t lparam;
  std::uint32_t virtual_return;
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
    std::string name, operation, receiver, window, control, message;
    std::string wparam, lparam, virtual_return, end_result;
    if (!(row >> name >> operation >> receiver >> window >> control >>
          message >> wparam >> lparam >> virtual_return >> end_result)) {
      continue;
    }
    result.push_back({
        name, parse_hex(operation), parse_hex(receiver), parse_hex(window),
        parse_hex(control), parse_hex(message), parse_hex(wparam),
        parse_hex(lparam), parse_hex(virtual_return), parse_hex(end_result)});
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  void* receiver = nullptr;
  void* nested = nullptr;
  void* control = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t value(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::uint32_t normalized_object(const void* pointer) {
  if (pointer == context().receiver) return context().vector->receiver;
  if (pointer == context().nested) {
    return context().vector->receiver + 0x24U;
  }
  return value(pointer);
}

inline std::uint32_t normalized_control(std::uint32_t pointer) {
  return pointer == value(context().control)
             ? context().vector->control : pointer;
}

inline void* __stdcall get_dlg_item(
    void* dialog, std::int32_t identifier) noexcept {
  context().events +=
      "get-dlg-item:dialog=" + hex32(value(dialog)) +
      ":id=" + hex32(static_cast<std::uint32_t>(identifier)) + ";";
  return context().control;
}

inline int __stdcall end_dialog(
    void* dialog, std::int32_t result) noexcept {
  context().events +=
      "end-dialog:dialog=" + hex32(value(dialog)) +
      ":result=" + hex32(static_cast<std::uint32_t>(result)) + ";";
  return static_cast<int>(context().vector->end_result);
}

inline std::uint32_t __stdcall record_nested_dispatch(
    void* object, std::uint32_t window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  context().events +=
      "dispatch:object=" + hex32(normalized_object(object)) +
      ":window=" + hex32(window) + ":message=" + hex32(message) +
      ":wparam=" + hex32(normalized_control(wparam)) +
      ":lparam=" + hex32(lparam) + ";";
  return context().vector->virtual_return;
}

inline std::uint32_t __stdcall record_dialog_dispatch(
    void* object, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  context().events +=
      "dispatch:object=" + hex32(normalized_object(object)) +
      ":message=" + hex32(message) + ":wparam=" + hex32(wparam) +
      ":lparam=" + hex32(lparam) + ";";
  return context().vector->virtual_return;
}

#if defined(_M_IX86)
__declspec(naked) std::uint32_t __fastcall record_nested_dispatch_entry(
    void*, void*) {
  __asm {
    push dword ptr [esp + 16]
    push dword ptr [esp + 16]
    push dword ptr [esp + 16]
    push dword ptr [esp + 16]
    push ecx
    call record_nested_dispatch
    ret 16
  }
}

__declspec(naked) std::uint32_t __fastcall record_dialog_dispatch_entry(
    void*, void*) {
  __asm {
    push dword ptr [esp + 12]
    push dword ptr [esp + 12]
    push dword ptr [esp + 12]
    push ecx
    call record_dialog_dispatch
    ret 12
  }
}
#else
using record_nested_dispatch_entry = std::uint32_t (__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t);
using record_dialog_dispatch_entry = std::uint32_t (__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
#endif

inline caocao::native::DialogMessageForwarderDependencies test_dependencies() {
  return {&get_dlg_item, &end_dialog};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();

  using namespace caocao::native;
  reset_dialog_message_forwarder_dependencies();
  dialog_message_forwarder_dependencies() = test_dependencies();

  alignas(8) std::array<std::uint8_t, 0x80> receiver_object{};
  alignas(8) std::array<std::uint8_t, 0x40> receiver_table{};
  alignas(8) std::array<std::uint8_t, 0x40> nested_table{};
  const auto receiver_table_address =
      reinterpret_cast<std::uintptr_t>(receiver_table.data());
  const auto nested_table_address =
      reinterpret_cast<std::uintptr_t>(nested_table.data());
  auto* const receiver = receiver_object.data();
  auto* const nested = receiver_object.data() + 0x24U;
  auto receiver_method = reinterpret_cast<std::uintptr_t>(
      &record_dialog_dispatch_entry);
  auto nested_method = reinterpret_cast<std::uintptr_t>(
      &record_nested_dispatch_entry);
  std::memcpy(receiver_table.data() + 0x04U, &receiver_method,
              sizeof(receiver_method));
  std::memcpy(nested_table.data() + 0x24U, &nested_method,
              sizeof(nested_method));
  std::memcpy(receiver_object.data(), &receiver_table_address,
              sizeof(receiver_table_address));
  const auto window = static_cast<std::uintptr_t>(vector.window);
  std::memcpy(receiver_object.data() + 0x04U, &window, sizeof(window));
  std::memcpy(receiver_object.data() + 0x24U, &nested_table_address,
              sizeof(nested_table_address));

  std::array<std::uint8_t, 4> control_storage{};
  current.receiver = receiver;
  current.nested = nested;
  current.control = control_storage.data();

  std::uint32_t result = 0;
  switch (vector.operation) {
    case 0x0046EA8EU:
      initialize_nested_dialog_run_slot_1(receiver, nullptr);
      break;
    case 0x0046EB6BU:
      initialize_nested_dialog_run_slot_2(receiver, nullptr);
      break;
    case 0x0046F2E7U:
      result = forward_dialog_message(
          receiver, nullptr, vector.message, vector.wparam, vector.lparam);
      break;
    default:
      break;
  }

  reset_dialog_message_forwarder_dependencies();
  current.vector = nullptr;
  current.receiver = nullptr;
  current.nested = nullptr;
  current.control = nullptr;
  std::string output = "name=";
  output += vector.name;
  output += " result=";
  output += hex32(result);
  output += " events=";
  output += current.events;
  return output;
}

}  // namespace dialog_message_forwarders_test_support
