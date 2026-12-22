#pragma once

#include <caocao/native/action_dialog_enable_state.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_enable_state_test_support {

struct Vector {
  std::string name;
  std::uint32_t enabled{0};
  std::uint32_t first{0};
  std::uint32_t second{0};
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
    if (row.size() != 0U && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::string enabled;
    std::string first;
    std::string second;
    fields >> vector.name >> enabled >> first >> second;
    vector.enabled = parse_hex(enabled);
    vector.first = parse_hex(first);
    vector.second = parse_hex(second);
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

inline std::int32_t __stdcall enable_window(
    void* window, std::int32_t enabled) noexcept {
  context().events += "enable=" + hex32(offset32(window)) + ':' +
      hex32(static_cast<std::uint32_t>(enabled)) + ';';
  return 1;
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  (void)window;
  context().events += "show=" + hex32(static_cast<std::uint32_t>(command)) +
      ';';
  return 1;
}

inline void __fastcall refresh(void* receiver, void*) noexcept {
  context().events += "refresh=" + hex32(offset32(receiver)) + ';';
}

inline std::int32_t __stdcall send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::int32_t lparam) noexcept {
  context().events += "message=" + hex32(offset32(window)) + ':' +
      hex32(message) + ':' + hex32(wparam) + ':' +
      hex32(static_cast<std::uint32_t>(lparam)) + ';';
  return static_cast<std::int32_t>(message == 0x147U
                                       ? context().vector->first
                                       : context().vector->second);
}

inline void* __cdecl fixed_window() noexcept {
  return nullptr;
}

inline caocao::native::ActionDialogEnableStateDependencies dependencies() {
  return {&get_dialog_item, &enable_window, &show_window, &refresh,
          &send_message, &fixed_window};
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
  action_dialog_enable_state_dependencies() = dependencies();
  set_action_dialog_enabled_4698dd(
      object.data(), nullptr, static_cast<std::int32_t>(vector.enabled));
  reset_action_dialog_enable_state_dependencies();
  return {state.events, fnv1a(object.data() + 0x30U, 0x6d0U)};
}

}  // namespace action_dialog_enable_state_test_support
