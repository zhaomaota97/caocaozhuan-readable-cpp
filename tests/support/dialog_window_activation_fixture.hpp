#pragma once

#include <caocao/native/dialog_window_activation.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace dialog_window_activation_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::uint32_t window;
  std::uint32_t enabled;
  std::uint32_t is_window;
  std::uint32_t lookup_result;
  std::uint32_t virtual_return;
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
    std::string name, operation, receiver, window, enabled;
    std::string is_window, lookup_result, virtual_return;
    if (!(row >> name >> operation >> receiver >> window >> enabled >>
          is_window >> lookup_result >> virtual_return)) {
      continue;
    }
    result.push_back({
        name, parse_hex(operation), parse_hex(receiver), parse_hex(window),
        parse_hex(enabled), parse_hex(is_window), parse_hex(lookup_result),
        parse_hex(virtual_return)});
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
  void* tracked = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline int __stdcall is_window_enabled(void* window) noexcept {
  context().events += "is-enabled:window=" + hex32(value(window)) + ";";
  return static_cast<int>(context().vector->enabled);
}

inline int __stdcall enable_window(void* window, int enable) noexcept {
  context().events += "enable-window:window=" + hex32(value(window)) +
      ":enable=" + hex32(static_cast<std::uint32_t>(enable)) + ";";
  return 1;
}

inline void __fastcall attach_window(
    void* receiver, void*, void* window) noexcept {
  context().events += "attach-window:object=" +
      hex32(receiver == context().receiver ? context().vector->receiver
                                           : value(receiver)) +
      ":window=" + hex32(value(window)) + ";";
}

inline int __stdcall is_window(void* window) noexcept {
  context().events += "is-window:window=" + hex32(value(window)) + ";";
  return static_cast<int>(context().vector->is_window);
}

inline std::uint32_t lookup_tracker(std::uint32_t key) noexcept {
  context().events += "lookup:key=" + hex32(key) + ";";
  return context().vector->lookup_result == 0U
             ? 0U
             : static_cast<std::uint32_t>(
                   reinterpret_cast<std::uintptr_t>(context().tracked));
}

inline std::uint32_t __stdcall record_noargs(void* object) noexcept {
  context().events += "dispatch:object=" +
      hex32(object == context().tracked ? context().vector->lookup_result
                                        : value(object)) +
      ":method=00000024;";
  return context().vector->virtual_return;
}

#if defined(_M_IX86)
__declspec(naked) std::uint32_t __fastcall record_noargs_entry(void*, void*) {
  __asm {
    push ecx
    call record_noargs
    ret
  }
}
#else
using record_noargs_entry = std::uint32_t (__fastcall*)(void*, void*);
#endif

inline caocao::native::DialogWindowActivationDependencies test_dependencies() {
  return {&is_window_enabled, &enable_window, &attach_window, &is_window,
          &lookup_tracker};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();

  using namespace caocao::native;
  reset_dialog_window_activation_dependencies();
  dialog_window_activation_dependencies() = test_dependencies();

  alignas(8) std::array<std::uint8_t, 0x40> receiver_object{};
  alignas(8) std::array<std::uint8_t, 0x40> tracked_object{};
  alignas(8) std::array<std::uint8_t, 0x40> tracked_table{};
  const auto table_address = reinterpret_cast<std::uintptr_t>(
      tracked_table.data());
  std::memcpy(tracked_object.data(), &table_address, sizeof(table_address));
  auto method = reinterpret_cast<std::uintptr_t>(&record_noargs_entry);
  std::memcpy(tracked_table.data() + 0x24U, &method, sizeof(method));
  current.receiver = receiver_object.data();
  current.tracked = tracked_object.data();

  std::uint32_t result = 0;
  switch (vector.operation) {
    case 0x0046E70CU:
      prepare_embedded_window_46e70c(
          receiver_object.data(), nullptr,
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.window)));
      break;
    case 0x0046E9F9U:
      result = probe_tracked_window_46e9f9(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.window)));
      break;
    default:
      break;
  }

  std::uint32_t field14 = 0;
  std::memcpy(&field14, receiver_object.data() + 0x14U, sizeof(field14));
  reset_dialog_window_activation_dependencies();
  current.vector = nullptr;
  current.receiver = nullptr;
  current.tracked = nullptr;
  std::string output = "name=";
  output += vector.name;
  output += " result=";
  output += hex32(result);
  output += " field14=";
  output += hex32(field14);
  output += " events=";
  output += current.events;
  return output;
}

}  // namespace dialog_window_activation_test_support
