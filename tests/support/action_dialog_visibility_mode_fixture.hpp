#pragma once

#include <caocao/native/action_dialog_visibility_mode.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_visibility_mode_test_support {

struct Vector {
  std::string name;
  std::uint32_t old_mode{0};
  std::uint32_t next_mode{0};
  std::uint32_t visible{0};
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
  return stream.str().c_str();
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
    std::string old_mode;
    std::string next_mode;
    std::string visible;
    fields >> vector.name >> old_mode >> next_mode >> visible;
    vector.old_mode = parse_hex(old_mode);
    vector.next_mode = parse_hex(next_mode);
    vector.visible = parse_hex(visible);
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

inline std::int32_t __stdcall is_window_visible(void* window) noexcept {
  event("visible=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))));
  return static_cast<std::int32_t>(context().vector->visible);
}

inline void __cdecl play_sound() noexcept {
  event("sound");
}

inline void __fastcall set_enabled(
    void* receiver, void*, std::int32_t enabled) noexcept {
  event("set=" + hex32(offset32(receiver)) + ':' + hex32(
      static_cast<std::uint32_t>(enabled)));
}

inline std::uint32_t __fastcall read_field(
    const void* subobject, void*) noexcept {
  event("field=" + hex32(offset32(subobject)));
  return *reinterpret_cast<const std::uint32_t*>(
      static_cast<const std::uint8_t*>(subobject) + 0x10U);
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  event("show=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(command)));
  return 1;
}

inline caocao::native::ActionDialogVisibilityDependencies dependencies() {
  return {&is_window_visible, &play_sound, &set_enabled, &read_field,
          &show_window};
}

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x700> object;
  object.fill(0xa5U);
  *reinterpret_cast<std::uint32_t*>(object.data()) = 0x33333333U;
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x1cU) = 0x22222222U;
  *reinterpret_cast<std::uint32_t*>(object.data() + 0xf0U) = 0x11111111U;
  object[0x08] = static_cast<std::uint8_t>(vector.old_mode);
  auto& state = context();
  state.vector = &vector;
  state.receiver = object.data();
  state.events.clear();
  using namespace caocao::native;
  action_dialog_visibility_dependencies() = dependencies();
  set_action_dialog_visibility_mode_46af6e(
      object.data(), nullptr, vector.next_mode);
  reset_action_dialog_visibility_dependencies();
  return state.events + "state=" + hex32(object[0x08]) + ';';
}

}  // namespace action_dialog_visibility_mode_test_support
