#pragma once

#include <caocao/native/action_dialog_entry_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_dialog_entry_helpers_test_support {

constexpr std::uintptr_t kUnitEntryTable4a1140 = 0x004A1140U;
constexpr std::size_t kUnitEntryStride = 0x19U;
constexpr std::size_t kObjectSize = 0x900U;
constexpr std::size_t kSlotOffset = 0x50U;
constexpr std::size_t kSlotStride = 8U;

struct Vector {
  std::string name;
  std::string operation;
  std::uint32_t argument{0};
  std::array<std::uint8_t, 3> selected{};
  std::uint32_t condition{0};
};

struct Context {
  const Vector* vector{nullptr};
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

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open entry vectors");
  std::string header;
  if (!std::getline(stream, header)) throw std::runtime_error("missing header");
  std::vector<Vector> vectors;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::string argument;
    std::string selected;
    std::string condition;
    if (!(fields >> vector.name >> vector.operation >> argument >> selected >>
          condition) || selected.size() != 6U) {
      throw std::runtime_error("malformed entry row");
    }
    vector.argument = parse_hex(argument);
    for (std::size_t index = 0; index < vector.selected.size(); ++index) {
      vector.selected[index] = static_cast<std::uint8_t>(
          parse_hex(selected.substr(index * 2U, 2U)));
    }
    vector.condition = parse_hex(condition);
    vectors.push_back(vector);
  }
  if (vectors.empty()) throw std::runtime_error("entry file is empty");
  return vectors;
}

inline void* __fastcall select_entry(
    void* receiver, void*, std::int32_t index) noexcept {
  (void)receiver;
  context().events += "select=" + hex32(static_cast<std::uint32_t>(index)) + ';';
  return const_cast<std::uint8_t*>(context().vector->selected.data());
}

inline std::uint32_t __cdecl condition_value(
    const std::uint8_t* entry, std::uint32_t modifier) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(entry);
  const auto index = static_cast<std::uint8_t>(
      (address - kUnitEntryTable4a1140) / kUnitEntryStride);
  context().events += "condition=" + hex32(index) + ':' +
      hex32(modifier & 0xffU) + ';';
  return context().vector->condition;
}

inline void __fastcall dispatch_action(
    void* receiver, void*, std::uint32_t action_record) noexcept {
  (void)receiver;
  const auto* const slot = reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(action_record));
  context().events += "dispatch=" + hex_bytes(slot, 8U) + ';';
}

inline caocao::native::ActionDialogEntryDependencies dependencies() {
  return {&select_entry, &condition_value, &dispatch_action};
}

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, kObjectSize> object;
  object.fill(0xa5U);
  auto& current = context();
  current.vector = &vector;
  current.events.clear();

  using namespace caocao::native;
  reset_action_dialog_entry_dependencies();
  action_dialog_entry_dependencies() = dependencies();
  std::uint32_t result = 0U;
  std::string slot_bytes;
  if (vector.operation == "modified") {
    result = action_dialog_modified_entry_available_46b41f(
        object.data(), nullptr, static_cast<std::int32_t>(vector.argument));
  } else if (vector.operation == "plain") {
    result = action_dialog_entry_available_46b742(
        object.data(), nullptr, static_cast<std::int32_t>(vector.argument));
  } else if (vector.operation == "register") {
    register_action_dialog_command_46b6b6(
        object.data(), nullptr, vector.argument);
    const auto command = static_cast<std::uint8_t>(vector.argument);
    const auto slot_index = static_cast<std::uint8_t>(command - 0x57U);
    const auto* const slot = object.data() + kSlotOffset +
        static_cast<std::size_t>(slot_index) * kSlotStride;
    slot_bytes = hex_bytes(slot, 8U);
  }
  reset_action_dialog_entry_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) + " events=" +
      current.events + " slot=" + slot_bytes;
}

}  // namespace action_dialog_entry_helpers_test_support
