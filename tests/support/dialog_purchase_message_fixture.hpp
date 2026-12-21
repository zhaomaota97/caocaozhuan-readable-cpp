#pragma once

#include <caocao/native/dialog_purchase_message.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace dialog_purchase_message_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t receiver;
  std::uint32_t mode;
  std::uint32_t index;
  std::uint32_t quantity;
  std::uint32_t condition_value;
  std::uint32_t scaled_value;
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
    std::string name, operation, receiver, mode, index, quantity;
    std::string condition_value, scaled_value;
    if (!(row >> name >> operation >> receiver >> mode >> index >> quantity >>
          condition_value >> scaled_value)) {
      continue;
    }
    result.push_back({
        name, parse_hex(operation), parse_hex(receiver), parse_hex(mode),
        parse_hex(index), parse_hex(quantity), parse_hex(condition_value),
        parse_hex(scaled_value)});
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < count; ++index) {
    stream << std::setw(2) << static_cast<std::uint32_t>(bytes[index]);
  }
  return stream.str();
}

inline std::uint32_t value(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

struct Context {
  const Vector* vector = nullptr;
  void* receiver = nullptr;
  std::uint8_t* entry = nullptr;
  std::string events;
};

inline Context& context() {
  static Context storage;
  return storage;
}

inline std::uint32_t normalized_index(const void* pointer) {
  return pointer == context().entry ? context().vector->index : value(pointer);
}

inline std::uint8_t* __cdecl lookup_entry(std::uint32_t index) noexcept {
  (void)index;
  return context().entry;
}

inline std::uint32_t __cdecl condition_value(
    const std::uint8_t* entry, std::uint32_t modifier) noexcept {
  context().events += "condition:entry=" + hex32(normalized_index(entry)) +
      ":modifier=" + hex32(modifier) + ";";
  return context().vector->condition_value;
}

inline std::uint32_t __cdecl scaled_value(const std::uint8_t* entry) noexcept {
  context().events += "scaled:entry=" + hex32(normalized_index(entry)) + ";";
  return context().vector->scaled_value;
}

inline std::uintptr_t __fastcall entry_identity(
    const std::uint8_t* entry) noexcept {
  context().events += "identity:entry=" + hex32(normalized_index(entry)) + ";";
  return reinterpret_cast<std::uintptr_t>(context().entry);
}

inline void __fastcall format_message(
    void* receiver, void*, const char* format, std::uint32_t quantity,
    std::uint32_t entry_address, std::uint32_t amount) noexcept {
  context().events += "format:object=" + hex32(
      receiver == context().receiver ? context().vector->receiver
                                     : value(receiver)) +
      ":format=" + hex_bytes(reinterpret_cast<const std::uint8_t*>(format), 25) +
      ":quantity=" + hex32(quantity) + ":entry=" + hex32(normalized_index(
          reinterpret_cast<const void*>(
              static_cast<std::uintptr_t>(entry_address)))) + ":amount=" +
      hex32(amount) + ";";
}

inline caocao::native::DialogPurchaseMessageDependencies test_dependencies() {
  return {&lookup_entry, &condition_value, &scaled_value, &entry_identity,
          &format_message};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  alignas(8) std::array<std::uint8_t, 0x80> receiver_object{};
  alignas(8) std::array<std::uint8_t, 0x40> entry_object{};
  std::memcpy(receiver_object.data() + 0x3cU, &vector.mode, sizeof(vector.mode));
  const auto quantity = static_cast<std::uint8_t>(vector.quantity);
  std::memcpy(receiver_object.data() + 0x40U, &quantity, sizeof(quantity));
  std::memcpy(receiver_object.data() + 0x44U, &vector.index, sizeof(vector.index));
  current.receiver = receiver_object.data();
  current.entry = entry_object.data();

  using namespace caocao::native;
  reset_dialog_purchase_message_dependencies();
  dialog_purchase_message_dependencies() = test_dependencies();
  render_purchase_message_46dde0(receiver_object.data(), nullptr);
  reset_dialog_purchase_message_dependencies();
  current.vector = nullptr;
  current.receiver = nullptr;
  current.entry = nullptr;
  return "name=" + vector.name + " events=" + current.events;
}

}  // namespace dialog_purchase_message_test_support
