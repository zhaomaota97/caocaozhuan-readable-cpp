#pragma once

#include <caocao/native/action_dialog_mode_toggle.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_mode_toggle_test_support {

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
inline std::int32_t __stdcall is_window_visible(void* window) noexcept {
  context().events += "visible=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ';';
  return static_cast<std::int32_t>(context().vector->visible);
}

inline void __cdecl play_sound() noexcept {
  context().events += "sound;";
}

inline std::uint32_t __fastcall read_field(
    const void* subobject, void*) noexcept {
  const auto offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(subobject) -
      reinterpret_cast<std::uintptr_t>(context().receiver));
  context().events += "field=" + hex32(offset) + ';';
  return *reinterpret_cast<const std::uint32_t*>(
      static_cast<const std::uint8_t*>(subobject) + 0x10U);
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  context().events += "show=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(command)) + ';';
  return 1;
}

inline caocao::native::ActionDialogModeDependencies dependencies() {
  return {&is_window_visible, &play_sound, &read_field, &show_window};
}
inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 0x700> object;
  object.fill(0xa5U);
  *reinterpret_cast<std::uint32_t*>(object.data()) = 0x33333333U;
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x1cU) = 0x22222222U;
  *reinterpret_cast<std::uint32_t*>(object.data() + 0x6b0U) = 0x11111111U;
  object[0x08] = static_cast<std::uint8_t>(vector.old_mode);
  auto& current = context();
  current.vector = &vector;
  current.receiver = object.data();
  current.events.clear();
  using namespace caocao::native;
  action_dialog_mode_dependencies() = dependencies();
  toggle_action_dialog_mode_46b9dc(
      object.data(), nullptr, vector.next_mode);
  reset_action_dialog_mode_dependencies();
  return current.events + "state=" + hex32(object[0x08]) + ';';
}
}  // namespace action_dialog_mode_toggle_test_support
