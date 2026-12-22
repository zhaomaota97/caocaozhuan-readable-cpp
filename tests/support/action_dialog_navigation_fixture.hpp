#pragma once

#include <caocao/native/action_dialog_navigation.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_navigation_test_support {

struct Vector {
  std::string name;
  std::uint32_t first{0};
  std::uint32_t second{0};
  std::uint32_t delta{0};
};

struct Context {
  const Vector* vector{nullptr};
  const void* receiver{nullptr};
  std::string events;
};

struct Output {
  std::string events;
  std::uint32_t state{0};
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
    std::string delta;
    fields >> vector.name >> first >> second >> delta;
    vector.first = parse_hex(first);
    vector.second = parse_hex(second);
    vector.delta = parse_hex(delta);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t offset32(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
}

inline void* __stdcall get_dialog_item(
    void* dialog, std::int32_t control) noexcept {
  context().events += "item=" + hex32(offset32(dialog)) + ':' +
      hex32(static_cast<std::uint32_t>(control)) + ';';
  return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(
      context().receiver) + 0x1000U +
      static_cast<std::uint32_t>(control) * 4U);
}

inline std::int32_t __stdcall send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::int32_t lparam) noexcept {
  context().events += "message=" + hex32(offset32(window)) + ':' +
      hex32(message) + ':' + hex32(wparam) + ':' +
      hex32(static_cast<std::uint32_t>(lparam)) + ';';
  if (message == 0x147U) {
    return static_cast<std::int32_t>(context().vector->first);
  }
  if (message == 0x146U) {
    return static_cast<std::int32_t>(context().vector->second);
  }
  return 0;
}

inline void __fastcall notify(
    void* receiver, void*, std::int16_t code, void* window) noexcept {
  const auto window_offset = window == nullptr ? 0U : offset32(window);
  context().events += "notify=" + hex32(offset32(receiver)) + ':' +
      hex32(static_cast<std::uint32_t>(static_cast<std::uint16_t>(code))) +
      ':' + hex32(window_offset) + ';';
}

inline caocao::native::ActionDialogNavigationDependencies dependencies() {
  return {&get_dialog_item, &send_message, &notify};
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline Output run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x4000> object;
  object.fill(0xa5U);
  const auto dialog = reinterpret_cast<std::uintptr_t>(object.data()) + 0x300U;
  *reinterpret_cast<std::uintptr_t*>(object.data() + 0x04U) = dialog;
  auto& state = context();
  state.vector = &vector;
  state.receiver = object.data();
  state.events.clear();
  using namespace caocao::native;
  action_dialog_navigation_dependencies() = dependencies();
  scroll_action_dialog_selection_469adc(
      object.data(), nullptr, static_cast<std::int32_t>(vector.delta));
  reset_action_dialog_navigation_dependencies();
  return {state.events, fnv1a(object.data() + 0x30U, 0x2d0U)};
}

}  // namespace action_dialog_navigation_test_support
