#pragma once

#include <caocao/native/session_hover_release.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace session_hover_release_test_support {

struct Vector {
  std::string name;
  std::uint32_t captured = 0;
  std::uint32_t region = 0;
  std::uint32_t active = 0;
  std::uint32_t build = 0;
  std::uint32_t initial_hover = 0;
  std::array<std::uint32_t, 4> modes{};
  std::string expected_trace;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 12> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    vectors.push_back({
        text[0], parse_hex(text[1]), parse_hex(text[2]), parse_hex(text[3]),
        parse_hex(text[4]), parse_hex(text[5]),
        {parse_hex(text[6]), parse_hex(text[7]), parse_hex(text[8]),
         parse_hex(text[9])}, text[10]});
  }
  return vectors;
}

namespace detail {

inline const Vector* current = nullptr;
inline void* object = nullptr;
inline void* hover_window = reinterpret_cast<void*>(0x004B5FE8U);
inline std::string trace;

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::string yes(bool value) { return value ? "1" : "0"; }
inline void event(const std::string& text) { trace += text + ';'; }

inline void* __stdcall get_capture() noexcept {
  return current->captured ? hover_window : nullptr;
}

inline std::int32_t __stdcall release_capture() noexcept {
  event("release");
  return 1;
}

inline std::uint8_t __cdecl resolve_region(const void*) noexcept {
  event("hover=" + hex8(current->region));
  return static_cast<std::uint8_t>(current->region);
}

inline void __fastcall refresh_order(void* value) noexcept {
  event("refresh=" + yes(value == object));
}

inline void __fastcall render_items(void* value) noexcept {
  event("render=" + yes(value == object));
}

inline void __fastcall paint_status(void* value) noexcept {
  event("paint=" + yes(value == object));
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::current = &vector;
  detail::trace.clear();
  std::array<std::uint8_t, 0x108> storage;
  storage.fill(0xA5U);
  storage[0x104] = static_cast<std::uint8_t>(vector.initial_hover);
  detail::object = storage.data();
  auto modes = vector.modes;
  modes[1] = vector.build;
  auto active = vector.active;
  const caocao::native::SessionHoverReleaseDependencies hooks = {
      &detail::get_capture,
      &detail::release_capture,
      &detail::resolve_region,
      &detail::refresh_order,
      &detail::render_items,
      &detail::paint_status,
      &active,
      modes.data() + 1U,
      modes.data(),
      &detail::hover_window,
  };
  const auto result =
      caocao::native::release_session_hover_selection_with_hooks(
          storage.data(), nullptr,
          reinterpret_cast<const void*>(static_cast<std::uintptr_t>(0x1234U)),
          hooks);
  std::ostringstream output;
  output << "name=" << vector.name << " result="
         << static_cast<std::uint32_t>(result) << " hover="
         << static_cast<std::uint32_t>(storage[0x104]) << " active="
         << detail::hex8(active) << " build=" << detail::hex8(modes[1])
         << " events=" << detail::trace;
  detail::current = nullptr;
  detail::object = nullptr;
  return output.str();
}

}  // namespace session_hover_release_test_support
