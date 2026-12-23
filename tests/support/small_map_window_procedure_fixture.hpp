#pragma once

#include <caocao/native/small_map_window_procedure.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace small_map_window_procedure_test_support {

struct Vector {
  std::string name;
  std::uint32_t message = 0;
  std::uint32_t wparam = 0;
  std::uint32_t lparam = 0;
  std::uint32_t marker = 0;
  std::uint32_t drag_active = 0;
  std::uint32_t default_result = 0;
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
    std::array<std::string, 9> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    vectors.push_back({text[0], parse_hex(text[1]), parse_hex(text[2]),
                       parse_hex(text[3]), parse_hex(text[4]),
                       parse_hex(text[5]), parse_hex(text[6]), text[7]});
  }
  return vectors;
}

namespace detail {

inline const Vector* current = nullptr;
inline void* window = nullptr;
inline std::string trace;

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::string fixed(void* object, std::uintptr_t expected) {
  return reinterpret_cast<std::uintptr_t>(object) == expected ? "1" : "0";
}

inline std::string same_window(void* value) { return value == window ? "1" : "0"; }
inline void event(const std::string& text) { trace += text + ';'; }

inline std::uint32_t __fastcall marker(void* object, void*) noexcept {
  event("marker=" + fixed(object, 0x004B5F80U) + ':' +
        hex8(current->marker));
  return current->marker;
}

inline std::uint32_t __fastcall drag_active(void* object, void*) noexcept {
  event("active=" + fixed(object, 0x004B3D08U) + ':' +
        hex8(current->drag_active));
  return current->drag_active;
}

inline void __fastcall drag(
    void* object, void*, void* value, std::uint32_t point) noexcept {
  event("drag=" + fixed(object, 0x004B5F80U) + ':' + same_window(value) +
        ':' + hex8(point));
}

inline void __fastcall capture(
    void* object, void*, void* value, std::uint32_t point) noexcept {
  event("capture=" + fixed(object, 0x004B5F80U) + ':' +
        same_window(value) + ':' + hex8(point));
}

inline void __fastcall finish(void* object, void*) noexcept {
  event("finish=" + fixed(object, 0x004B5F80U));
}

inline void __cdecl repaint(void* value, std::uintptr_t extra) noexcept {
  event("repaint=" + same_window(value) + ':' +
        hex8(static_cast<std::uint32_t>(extra)));
}

inline std::int32_t __stdcall show(void* value, std::int32_t command) noexcept {
  event("show=" + same_window(value) + ':' + hex8(command));
  return 1;
}

inline std::uintptr_t __cdecl default_proc(
    void* value, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  event("default=" + same_window(value) + ':' + hex8(message) + ':' +
        hex8(static_cast<std::uint32_t>(wparam)) + ':' +
        hex8(static_cast<std::uint32_t>(lparam)));
  return current->default_result;
}

inline caocao::native::SmallMapWindowProcedureDependencies dependencies() {
  return {&marker, &drag_active, &drag, &capture, &finish, &repaint, &show,
          &default_proc};
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::current = &vector;
  detail::trace.clear();
  std::uint32_t storage = 0;
  detail::window = &storage;
  const auto hooks = detail::dependencies();
  const auto result =
      caocao::native::route_small_map_window_message_with_hooks(
      &storage, vector.message, vector.wparam,
      static_cast<std::intptr_t>(vector.lparam), hooks);
  detail::current = nullptr;
  detail::window = nullptr;
  std::ostringstream output;
  output << "name=" << vector.name << " result="
         << detail::hex8(static_cast<std::uint32_t>(result))
         << " events=" << detail::trace;
  return output.str();
}

}  // namespace small_map_window_procedure_test_support
