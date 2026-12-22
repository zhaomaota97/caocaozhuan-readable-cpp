#pragma once

#include <caocao/native/action_dialog_initialization.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_initialization_test_support {

struct Vector {
  std::string name;
  std::uint32_t first{0};
  std::uint32_t second{0};
  std::uint32_t value{0};
};

struct Context {
  const Vector* vector{nullptr};
  const void* receiver{nullptr};
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::string first;
    std::string second;
    std::string value;
    fields >> vector.name >> first >> second >> value;
    vector.first = parse_hex(first);
    vector.second = parse_hex(second);
    vector.value = parse_hex(value);
    vectors.push_back(vector);
  }
  return vectors;
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::uint32_t offset32(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
}

inline void __cdecl center(void* window, void* anchor) noexcept {
  event("center=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(anchor))));
}

inline std::uint32_t __fastcall query(const void* object, void*) noexcept {
  event("query=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))));
  return context().vector->value;
}

inline std::int32_t __stdcall set_int(
    void* dialog, std::int32_t id, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  event("set=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(dialog))) + ':' + hex32(id) + ':' +
      hex32(value) + ':' + hex32(static_cast<std::uint32_t>(signed_value)));
  return 1;
}

inline void* __stdcall get_item(void*, std::int32_t id) noexcept {
  event("get=" + hex32(id));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      0x50000000U + static_cast<std::uint32_t>(id)));
}

inline void __fastcall attach(
    void* subobject, void*, void* window) noexcept {
  event("attachsub=" + hex32(offset32(subobject)) + ':' +
        hex32(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(window))));
}

inline void __cdecl configure(
    void* window, const void* table, const void** handles) noexcept {
  event("configure=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(table))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(handles[0]))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(handles[1]))));
}

inline std::intptr_t __stdcall send(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  event("send=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' + hex32(message) +
      ':' + hex32(static_cast<std::uint32_t>(wparam)) + ':' +
      hex32(static_cast<std::uint32_t>(lparam)));
  return 1;
}

inline caocao::native::ActionDialogInitializationDependencies dependencies() {
  return {&center, &query, &set_int, &get_item, &attach, &configure, &send};
}

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x800> object;
  object.fill(0xa5U);
  *reinterpret_cast<std::uint32_t*>(object.data()) = vector.first;
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x04) = vector.second;
  auto& state = context();
  state.vector = &vector;
  state.receiver = object.data();
  state.events.clear();
  using namespace caocao::native;
  action_dialog_initialization_dependencies() = dependencies();
  initialize_action_dialog_default_initialize(object.data(), nullptr);
  reset_action_dialog_initialization_dependencies();
  return state.events;
}

}  // namespace action_dialog_initialization_test_support
