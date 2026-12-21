#pragma once

#include <caocao/native/startup_frame_render.hpp>

#include <array>
#include <bit>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_frame_render_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function = 0;
  std::uint32_t x = 0;
  std::uint32_t y = 0;
  std::uint32_t width = 0;
  std::uint32_t height = 0;
  std::uint32_t color = 0;
  std::uint32_t selector = 0;
  std::uint32_t cache_a = 0;
  std::uint32_t cache_b = 0;
  std::uint32_t state = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
  std::array<std::uint8_t, 16> bitmap{};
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
    if (fields.size() != 11U) return {};
    vectors.push_back({
        fields[0], parse_word(fields[1]), parse_word(fields[2]),
        parse_word(fields[3]), parse_word(fields[4]), parse_word(fields[5]),
        parse_word(fields[6]), parse_word(fields[7]), parse_word(fields[8]),
        parse_word(fields[9]), parse_word(fields[10]),
    });
  }
  return vectors;
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline const char* pointer_label(const void* pointer) {
  if (pointer == context().bitmap.data()) return "user";
  switch (pointer_value(pointer)) {
    case 0x004AD0A8U: return "A";
    case 0x004AAB98U: return "B";
    default: return "other";
  }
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

inline void log_bitmap(
    const char* name, std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) {
  auto& current = context();
  current.trace += name;
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(x));
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(y));
  current.trace.push_back(':');
  current.trace += hex32(width);
  current.trace.push_back(':');
  current.trace += hex32(std::bit_cast<std::uint32_t>(height));
  current.trace.push_back(':');
  current.trace += pointer_label(bitmap);
  current.trace.push_back(';');
}

inline void __cdecl select_surface(std::int32_t index) noexcept {
  log("select", {std::bit_cast<std::uint32_t>(index)});
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  log_bitmap("draw", x, y, width, height, bitmap);
}

inline void __cdecl set_surface_mode(std::uint32_t mode) noexcept {
  log("mode", {mode});
}

inline void __cdecl capture_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  log_bitmap("capture", x, y, width, height, bitmap);
}

inline void __cdecl configure_primary(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  log("primary", {state, color, tail_color});
}

inline void __cdecl decode_resource(
    std::uint32_t index, std::uint8_t* destination) noexcept {
  auto& current = context();
  current.trace += "decode:";
  current.trace += hex32(index);
  current.trace.push_back(':');
  current.trace += pointer_label(destination);
  current.trace.push_back(';');
}

inline void install_dependencies() {
  startup_frame_render_dependencies() = {
      &select_surface,
      &draw_bitmap,
      &set_surface_mode,
      &capture_bitmap,
      &configure_primary,
      &decode_resource,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.bitmap.fill(0xA5U);
  startup_image_cache_a_48bad8() = vector.cache_a;
  startup_image_cache_b_48badc() = vector.cache_b;
  startup_image_side_497a74() = vector.state;
  install_dependencies();

  if (vector.function == 0x0041E8BAU) {
    draw_fixed_startup_image_41e8ba(
        std::bit_cast<std::int32_t>(vector.x),
        std::bit_cast<std::int32_t>(vector.y), current.bitmap.data());
  } else if (vector.function == 0x0041E8E1U) {
    draw_cached_startup_image_41e8e1(
        std::bit_cast<std::int32_t>(vector.x),
        std::bit_cast<std::int32_t>(vector.y), vector.selector);
  } else if (vector.function == 0x0041E61FU) {
    capture_mode_seven_bitmap_41e61f(
        std::bit_cast<std::int32_t>(vector.x),
        std::bit_cast<std::int32_t>(vector.y), vector.width,
        std::bit_cast<std::int32_t>(vector.height), current.bitmap.data());
  } else if (vector.function == 0x0041E64AU) {
    draw_configured_bitmap_41e64a(
        std::bit_cast<std::int32_t>(vector.x),
        std::bit_cast<std::int32_t>(vector.y), vector.width,
        std::bit_cast<std::int32_t>(vector.height), vector.color,
        current.bitmap.data());
  }

  reset_startup_frame_render_dependencies();
  return "name=" + vector.name + " trace=" + current.trace +
         " state=" + hex32(startup_image_cache_a_48bad8()) + ':' +
         hex32(startup_image_cache_b_48badc()) + ':' +
         hex32(startup_image_side_497a74());
}

}  // namespace startup_frame_render_test_support
