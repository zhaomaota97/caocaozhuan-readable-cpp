#pragma once

#include <caocao/native/startup_splash.hpp>

#include <bit>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_splash_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function = 0;
  std::uint32_t left = 0;
  std::uint32_t top = 0;
  std::uint32_t right = 0;
  std::uint32_t bottom = 0;
  std::uint32_t width = 0;
  std::uint32_t offset = 0;
  std::uint32_t surface_mode = 0;
  std::uint32_t text_flag = 0;
  std::uint32_t selector = 0;
  std::uint32_t field_value = 0;
  std::uint32_t rect_left = 0;
  std::uint32_t rect_top = 0;
  std::uint32_t rect_right = 0;
  std::uint32_t rect_bottom = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
  char text[2] = {'T', '\0'};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 16U) return {};
    vectors.push_back({
        fields[0], parse_word(fields[1]), parse_word(fields[2]),
        parse_word(fields[3]), parse_word(fields[4]), parse_word(fields[5]),
        parse_word(fields[6]), parse_word(fields[7]), parse_word(fields[8]),
        parse_word(fields[9]), parse_word(fields[10]), parse_word(fields[11]),
        parse_word(fields[12]), parse_word(fields[13]), parse_word(fields[14]),
        parse_word(fields[15]),
    });
  }
  return vectors;
}

inline void log(
    const char* name, const std::vector<std::uint32_t>& values = {}) {
  auto& current = context();
  current.trace += name;
  for (const auto value : values) {
    current.trace.push_back(':');
    current.trace += hex32(value);
  }
  current.trace.push_back(';');
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline const char* text_label(const char* text) {
  if (text == context().text) return "user";
  switch (pointer_value(text)) {
    case 0x0048B204U: return "image0";
    case 0x0048B20CU: return "image1";
    case 0x0048B214U: return "image2";
    case 0x0048B21CU: return "image3";
    case 0x0048B224U: return "image4";
    default: return "unknown";
  }
}

inline void append_text_label(const char* text) {
  context().trace.push_back(':');
  context().trace += text_label(text);
}

inline void __cdecl configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  log("configure", {state, color, tail_color});
}

inline void __cdecl draw_text(
    const std::int32_t* rectangle, std::int32_t half_width,
    std::int32_t width, const char* text, std::uint32_t first_flag,
    std::uint32_t second_flag, std::uint32_t length) noexcept {
  auto& current = context();
  current.trace += "offset-draw:";
  current.trace += hex32(std::bit_cast<std::uint32_t>(rectangle[0]));
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(rectangle[1]));
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(rectangle[2]));
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(rectangle[3]));
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(half_width));
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(width));
  append_text_label(text);
  current.trace.push_back(':');
  current.trace += hex32(first_flag);
  current.trace.push_back(':');
  current.trace += hex32(second_flag);
  current.trace.push_back(':');
  current.trace += hex32(length);
  current.trace.push_back(';');
}

inline std::uint32_t __fastcall surface_field(const void*, void*) noexcept {
  const auto value = context().vector->field_value;
  log("field", {value});
  return value;
}

inline void __cdecl compact_text() noexcept { log("compact-text"); }
inline void __cdecl compact_notice() noexcept { log("compact-notice"); }

inline void __fastcall set_surface_state(
    void*, void*, std::uint32_t value) noexcept {
  log("state", {value});
}

inline void __fastcall set_shadow(void*, void*, std::uint32_t value) noexcept {
  log("shadow", {value});
}

inline void __fastcall set_tail(void*, void*, std::uint32_t value) noexcept {
  log("tail", {value});
}

inline void __fastcall set_color(void*, void*, std::uint32_t value) noexcept {
  log("color", {value});
}

inline std::int32_t __stdcall client_rect(
    void*, std::int32_t* rectangle) noexcept {
  const auto& vector = *context().vector;
  rectangle[0] = std::bit_cast<std::int32_t>(vector.rect_left);
  rectangle[1] = std::bit_cast<std::int32_t>(vector.rect_top);
  rectangle[2] = std::bit_cast<std::int32_t>(vector.rect_right);
  rectangle[3] = std::bit_cast<std::int32_t>(vector.rect_bottom);
  log("client-rect");
  return 1;
}

inline void __cdecl refresh_rectangle() noexcept { log("refresh"); }

inline void __cdecl render_offset(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t width, std::uint32_t offset,
    std::uint32_t surface_mode, const char* text,
    std::uint32_t text_flag) noexcept {
  auto& current = context();
  current.trace += "render:";
  current.trace += hex32(std::bit_cast<std::uint32_t>(left));
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(top));
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(right));
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(bottom));
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(width));
  current.trace.push_back(':');
  current.trace += hex32(offset);
  current.trace.push_back(':');
  current.trace += hex32(surface_mode);
  append_text_label(text);
  current.trace.push_back(':');
  current.trace += hex32(text_flag);
  current.trace.push_back(';');
}

inline void __cdecl restore_palette() noexcept { log("restore"); }

inline void __fastcall set_deadline(
    void*, void*, std::uint32_t amount) noexcept {
  log("deadline", {amount});
}

inline void __cdecl delay(std::uint32_t iterations) noexcept {
  log("delay", {iterations});
}

inline void __cdecl fade_palette() noexcept { log("fade"); }

inline void install_dependencies() {
  offset_text_render_dependencies() = {
      &configure_surface,
      &draw_text,
  };
  startup_splash_dependencies() = {
      &surface_field,
      &compact_text,
      &compact_notice,
      &set_surface_state,
      &set_shadow,
      &set_tail,
      &set_color,
      &client_rect,
      &refresh_rectangle,
      &render_offset,
      &draw_text,
      &restore_palette,
      &set_deadline,
      &delay,
      &fade_palette,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.text[0] = 'T';
  current.text[1] = '\0';
  install_dependencies();

  if (vector.function == 0x0041ECF8U) {
    render_offset_text_41ecf8(
        std::bit_cast<std::int32_t>(vector.left),
        std::bit_cast<std::int32_t>(vector.top),
        std::bit_cast<std::int32_t>(vector.right),
        std::bit_cast<std::int32_t>(vector.bottom),
        std::bit_cast<std::int32_t>(vector.width), vector.offset,
        vector.surface_mode, current.text, vector.text_flag);
  } else if (vector.function == 0x0040B940U) {
    show_startup_splash_40b940(vector.selector, current.text);
  }

  reset_offset_text_render_dependencies();
  reset_startup_splash_dependencies();
  return "name=" + vector.name + " trace=" + current.trace;
}

}  // namespace startup_splash_test_support
