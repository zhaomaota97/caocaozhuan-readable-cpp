#pragma once

#include <caocao/native/dialog_owner_forwarding.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace dialog_owner_forwarding_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::uint32_t child;
  std::uint32_t active;
  std::uint32_t owner1;
  std::uint32_t owner2;
  std::uint32_t message;
  std::uint32_t wparam;
  std::uint32_t lparam;
  std::uint32_t child_result;
  std::uint32_t vtable_result;
  std::uint32_t chain_count;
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
    std::string name, operation, receiver, child, active, owner1, owner2;
    std::string message, wparam, lparam, child_result, vtable_result, chain_count;
    if (!(row >> name >> operation >> receiver >> child >> active >> owner1 >>
          owner2 >> message >> wparam >> lparam >> child_result >>
          vtable_result >> chain_count)) {
      continue;
    }
    result.push_back({
        name, parse_hex(operation), parse_hex(receiver), parse_hex(child),
        parse_hex(active), parse_hex(owner1), parse_hex(owner2),
        parse_hex(message), parse_hex(wparam), parse_hex(lparam),
        parse_hex(child_result), parse_hex(vtable_result),
        parse_hex(chain_count)});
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

inline void* pointer(std::uint32_t value) {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

struct Context {
  const Vector* vector = nullptr;
  void* receiver = nullptr;
  std::array<std::uint8_t, 0x20> tracker1{};
  std::array<std::uint8_t, 0x20> tracker2{};
  std::string events;
};

inline Context& context() {
  static Context storage;
  return storage;
}

inline std::uint32_t normalize_window(const void* window) {
  const auto& current = context();
  if (window == current.receiver) return current.vector->receiver;
  return value(window);
}

inline std::int32_t __stdcall send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  context().events += "send:window=" + hex32(normalize_window(window)) +
      ":message=" + hex32(message) + ":wparam=" + hex32(wparam) +
      ":lparam=" + hex32(lparam) + ";";
  return static_cast<std::int32_t>(context().vector->child_result);
}

inline void* __stdcall get_active_window() noexcept {
  context().events += "active:window=" +
      hex32(context().vector->active) + ";";
  return pointer(context().vector->active);
}

inline void* __stdcall set_active_window(void* window) noexcept {
  context().events += "set-active:window=" + hex32(normalize_window(window)) +
      ";";
  return nullptr;
}

inline void* __cdecl find_owner(std::int32_t window) noexcept {
  auto& current = context();
  const auto numeric = static_cast<std::uint32_t>(window);
  current.events += "find-owner:window=" + hex32(numeric) + ";";
  if (current.vector->chain_count >= 1U &&
      numeric == current.vector->child) {
    return current.tracker1.data();
  }
  if (current.vector->chain_count >= 2U &&
      numeric == current.vector->owner1) {
    return current.tracker2.data();
  }
  return nullptr;
}

inline void* __fastcall owner_window(void* owner) noexcept {
  auto& current = context();
  if (owner == current.tracker1.data()) {
    current.events += "owner:index=00000001;";
    return pointer(current.vector->owner1);
  }
  if (owner == current.tracker2.data()) {
    current.events += "owner:index=00000002;";
    return pointer(current.vector->owner2);
  }
  current.events += "owner:index=00000000;";
  return nullptr;
}

inline caocao::native::DialogOwnerForwardingDependencies test_dependencies() {
  return {&send_message, &get_active_window, &set_active_window, &find_owner,
          &owner_window};
}

#if defined(_M_IX86)
inline std::uint32_t __fastcall record_dispatch(
    void* object, void*, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
#else
inline std::uint32_t record_dispatch(
    void* object, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
#endif
  context().events += "dispatch:object=" +
      hex32(context().receiver == object ? context().vector->receiver
                                        : value(object)) +
      ":method=00000004:message=" + hex32(message) + ":wparam=" +
      hex32(wparam) + ":lparam=" + hex32(lparam) + ";";
  return context().vector->vtable_result;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  std::memcpy(current.tracker1.data() + 0x10U, &vector.owner1,
              sizeof(vector.owner1));
  std::memcpy(current.tracker2.data() + 0x10U, &vector.owner2,
              sizeof(vector.owner2));

  alignas(8) std::array<std::uint8_t, 0x20> receiver_object{};
  alignas(8) std::array<std::uint8_t, 0x20> receiver_table{};
  const auto table_address = reinterpret_cast<std::uintptr_t>(
      receiver_table.data());
  auto method = reinterpret_cast<std::uintptr_t>(&record_dispatch);
  std::memcpy(receiver_table.data() + 0x04U, &method, sizeof(method));
  std::memcpy(receiver_object.data(), &table_address, sizeof(table_address));
  const auto child = static_cast<std::uintptr_t>(vector.child);
  std::memcpy(receiver_object.data() + 0x10U, &child, sizeof(child));
  current.receiver = receiver_object.data();

  using namespace caocao::native;
  reset_dialog_owner_forwarding_dependencies();
  dialog_owner_forwarding_dependencies() = test_dependencies();
  const auto result = handle_dialog_owner_message_46e3c8(
      receiver_object.data(), nullptr, vector.message, vector.wparam,
      vector.lparam);
  reset_dialog_owner_forwarding_dependencies();

  const auto output = "name=" + vector.name + " result=" + hex32(result) +
      " events=" + current.events;
  current.vector = nullptr;
  current.receiver = nullptr;
  return output;
}

}  // namespace dialog_owner_forwarding_test_support
