#pragma once

#include <caocao/native/action_dialog_action_selection.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_action_selection_test_support {

struct Vector {
  std::string name;
  std::uint32_t selection{0};
  std::uint32_t first_lookup{0};
  std::uint32_t second_lookup{0};
  std::uint32_t value_2f{0};
  std::uint32_t value_30{0};
  std::uint32_t controller_offset{0};
};

struct Context {
  const Vector* vector{nullptr};
  const void* receiver{nullptr};
  std::uint32_t lookup_calls{0};
  std::string events;
};

struct Output {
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

inline std::uint32_t offset32(const void* pointer) {
  if (pointer == nullptr) return 0U;
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
}

inline void* pointer_at(std::uint32_t offset) {
  if (offset == 0U) return nullptr;
  return reinterpret_cast<void*>(
      reinterpret_cast<std::uintptr_t>(context().receiver) + offset);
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
    std::array<std::string, 6> values;
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.selection = parse_hex(values[0]);
    vector.first_lookup = parse_hex(values[1]);
    vector.second_lookup = parse_hex(values[2]);
    vector.value_2f = parse_hex(values[3]);
    vector.value_30 = parse_hex(values[4]);
    vector.controller_offset = parse_hex(values[5]);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t __fastcall lookup(
    void* controller, void*, std::uint32_t selection) noexcept {
  auto& state = context();
  const auto call = ++state.lookup_calls;
  const auto result = call == 1U ? state.vector->first_lookup
                                 : state.vector->second_lookup;
  state.events += "lookup=" + hex32(offset32(controller)) + ':' +
      hex32(selection & 0xffU) + ':' + hex32(call) + ':' +
      hex32(result) + ';';
  return result;
}

inline std::uint32_t __fastcall read_2f(
    void* controller, void*, std::uint32_t selection) noexcept {
  const auto& vector = *context().vector;
  context().events += "state-2f=" + hex32(offset32(controller)) + ':' +
      hex32(selection & 0xffU) + ':' + hex32(vector.value_2f) + ';';
  return vector.value_2f;
}

inline std::uint32_t __fastcall read_30(
    void* controller, void*, std::uint32_t selection) noexcept {
  const auto& vector = *context().vector;
  context().events += "state-30=" + hex32(offset32(controller)) + ':' +
      hex32(selection & 0xffU) + ':' + hex32(vector.value_30) + ';';
  return vector.value_30;
}

inline void __cdecl commit(
    void* window, std::uint32_t lookup_value, std::uint32_t value_2f,
    std::uint32_t value_30) noexcept {
  context().events += "commit=" + hex32(offset32(window)) + ':' +
      hex32(lookup_value & 0xffU) + ':' + hex32(value_2f & 0xffU) + ':' +
      hex32(value_30 & 0xffU) + ';';
}

inline caocao::native::ActionDialogActionSelectionDependencies dependencies() {
  return {&lookup, &read_2f, &read_30, &commit};
}

inline std::uint64_t state_digest(const std::uint8_t* data,
                                  std::size_t size) {
  std::uint64_t hash = 1469598103934665603ULL;
  for (std::size_t index = 0; index < size; ++index) {
    hash ^= data[index];
    hash *= 1099511628211ULL;
  }
  return hash;
}

inline Output run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x4000> object;
  object.fill(0xa5U);

  auto& state = context();
  state.vector = &vector;
  state.receiver = object.data();
  state.lookup_calls = 0U;
  state.events.clear();
  *reinterpret_cast<std::uintptr_t*>(object.data() + 0x04U) =
      reinterpret_cast<std::uintptr_t>(object.data()) + 0x300U;
  *reinterpret_cast<std::uintptr_t*>(object.data() + 0x20U) =
      reinterpret_cast<std::uintptr_t>(pointer_at(vector.controller_offset));

  const auto before = state_digest(object.data(), object.size());
  using namespace caocao::native;
  action_dialog_action_selection_dependencies() = dependencies();
  commit_action_dialog_action_selection_46a89e(
      object.data(), nullptr, vector.selection);
  reset_action_dialog_action_selection_dependencies();
  const auto after = state_digest(object.data(), object.size());
  state.events += std::string("unchanged=") + (before == after ? "1" : "0") +
      ';';
  return {state.events};
}

}  // namespace action_dialog_action_selection_test_support
