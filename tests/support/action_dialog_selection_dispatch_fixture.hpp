#pragma once

#include <caocao/native/action_dialog_selection_dispatch.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_dialog_selection_dispatch_test_support {

struct Vector {
  std::string name;
  std::string operation;
  std::int32_t argument{0};
  std::array<std::uint8_t, 3> selected{};
  std::uint32_t gate{0};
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
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < count; ++index) {
    stream << std::setw(2) << static_cast<std::uint32_t>(bytes[index]);
  }
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::vector<Vector> vectors;
  std::string row;
  std::getline(stream, header);
  while (std::getline(stream, row)) {
    if (row.size() != 0U && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::string argument;
    std::string selected;
    std::string gate;
    fields >> vector.name >> vector.operation >> argument >> selected >> gate;
    vector.argument = static_cast<std::int32_t>(parse_hex(argument));
    for (std::size_t index = 0; index < vector.selected.size(); ++index) {
      vector.selected[index] = static_cast<std::uint8_t>(
          parse_hex(selected.substr(index * 2U, 2U)));
    }
    vector.gate = parse_hex(gate);
    vectors.push_back(vector);
  }
  return vectors;
}
inline void* __fastcall select_entry(
    void* receiver, void*, std::int32_t index) noexcept {
  (void)receiver;
  context().events += "select=" +
      hex32(static_cast<std::uint32_t>(index)) + ';';
  return const_cast<std::uint8_t*>(context().vector->selected.data());
}

inline std::uint32_t __fastcall gate_entry(
    void* receiver, void*, std::int32_t index) noexcept {
  (void)receiver;
  context().events += "gate=" +
      hex32(static_cast<std::uint32_t>(index)) + ':' +
      hex32(context().vector->gate) + ';';
  return context().vector->gate;
}

inline void __cdecl sound_entry() noexcept {
  context().events += "sound;";
}

inline void __fastcall affordability_entry(
    void* receiver, void*, const std::uint8_t* selected) noexcept {
  (void)receiver;
  context().events += "affordability=" + hex_bytes(selected, 3U) + ';';
}

inline void __fastcall quantity_entry(
    void* receiver, void*, const std::uint8_t* selected) noexcept {
  (void)receiver;
  context().events += "quantity=" + hex_bytes(selected, 3U) + ';';
}

inline caocao::native::ActionDialogSelectionDependencies dependencies() {
  return {&select_entry, &gate_entry, &sound_entry, &affordability_entry,
          &quantity_entry};
}

inline std::string run(const Vector& vector) {
  std::array<std::uintptr_t, 16> vtable{};
  alignas(8) std::array<std::uint8_t, 0x100> object;
  object.fill(0xa5U);
  *reinterpret_cast<std::uintptr_t*>(object.data()) =
      reinterpret_cast<std::uintptr_t>(vtable.data());
  vtable[0x20U / sizeof(std::uintptr_t)] =
      reinterpret_cast<std::uintptr_t>(&gate_entry);
  auto& current = context();
  current.vector = &vector;
  current.events.clear();

  using namespace caocao::native;
  action_dialog_selection_dependencies() = dependencies();
  if (vector.operation == "gate") {
    dispatch_action_dialog_selection_46b3da(
        object.data(), nullptr, vector.argument);
  } else {
    dispatch_action_dialog_quantity_46b671(
        object.data(), nullptr, vector.argument);
  }
  reset_action_dialog_selection_dependencies();
  return current.events;
}
}  // namespace action_dialog_selection_dispatch_test_support
