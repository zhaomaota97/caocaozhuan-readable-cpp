#pragma once

#include <caocao/native/action_status_render.hpp>

#include <cstdarg>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_status_render_test_support {

struct Vector {
  std::string name;
  std::uint32_t state = 0;
  std::uint32_t flags = 0;
  std::uint32_t highlighted = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string pointer32(const void* pointer) {
  return hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer)));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 4U) continue;
    vectors.push_back({fields[0], number(fields[1]), number(fields[2]),
                       number(fields[3])});
  }
  return vectors;
}

inline std::uint8_t __fastcall state(const void*, void*) noexcept {
  return static_cast<std::uint8_t>(
      context().vector->state < 4U ? context().vector->state : 0U);
}

inline std::uint32_t __fastcall mask(
    const void*, void*, std::uint32_t value) noexcept {
  const auto result =
      (context().vector->flags & value) == value ? 1U : 0U;
  context().events += "mask=" + hex8(value) + ':' +
                      hex8(result) + '/';
  return result;
}

inline void __fastcall set_surface_state(
    void*, void*, std::uint32_t value) noexcept {
  context().events += "state=" + hex8(value) + '/';
}

inline void __fastcall set_shadow_enabled(
    void*, void*, std::uint32_t value) noexcept {
  context().events += "shadow=" + hex8(value) + '/';
}

inline void __fastcall set_color(
    void*, void*, std::uint32_t value) noexcept {
  context().events += "color=" + hex8(value) + '/';
}

inline void __fastcall set_shadow_index(
    void*, void*, std::uint32_t value) noexcept {
  context().events += "shadowIndex=" + hex8(value) + '/';
}

inline std::uint8_t* __fastcall copy_record(
    const void* object, void*) noexcept {
  (void)object;
  context().events += "copy=object/";
  static std::uint8_t text[] = "RECORD";
  return text;
}

inline void __cdecl draw_formatted(
    const void*, const std::uint8_t* format, ...) noexcept {
  va_list arguments;
  va_start(arguments, format);
  const auto* const record =
      va_arg(arguments, const std::uint8_t*);
  va_end(arguments);
  context().events += "draw=";
  for (const auto* cursor = format; *cursor != 0; ++cursor) {
    context().events += static_cast<char>(*cursor);
  }
  context().events += ':';
  for (const auto* cursor = record; *cursor != 0; ++cursor) {
    context().events += static_cast<char>(*cursor);
  }
  context().events += '/';
}

inline void install_dependencies() {
  caocao::native::action_status_render_dependencies() = {
      &state,
      &mask,
      &set_surface_state,
      &set_shadow_enabled,
      &set_color,
      &set_shadow_index,
      &copy_record,
      &draw_formatted,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  install_dependencies();
  constexpr auto receiver = static_cast<std::uintptr_t>(0x00700000U);
  caocao::native::render_action_status_text_4403aa(
      reinterpret_cast<const void*>(receiver), nullptr,
      vector.highlighted);
  caocao::native::reset_action_status_render_dependencies();
  return "name=" + vector.name + " events=" + current.events;
}

}  // namespace action_status_render_test_support
