#pragma once

#include <caocao/native/action_unit_tile_advance.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_unit_tile_advance_test_support {

struct Vector {
  std::string name;
  std::uint32_t direction;
  std::uint32_t camera_x;
  std::uint32_t camera_y;
  std::uint32_t viewport_width;
  std::uint32_t viewport_height;
  std::uint32_t map_width;
  std::uint32_t map_height;
  std::uint32_t unit_x;
  std::uint32_t unit_y;
  std::uint32_t unit_class;
  std::uint32_t facing;
  std::uint32_t neighbor_x;
  std::uint32_t neighbor_y;
  std::uint32_t source_occupant;
  std::uint32_t destination_occupant;
  std::uint32_t class_code;
  std::uint32_t physical;
  std::uint32_t step_selector;
  std::uint32_t action_class;
};

struct State {
  const Vector* vector{nullptr};
  std::string trace;
  std::array<std::uint8_t, 0x24> unit{};
  std::array<std::uint8_t, 2> neighbor{};
};

inline State* current = nullptr;

constexpr std::uintptr_t kTextureBase = 0x00200000U;
constexpr std::uintptr_t kSurfaceBase = 0x00500000U;

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::strtoul(text.c_str(), nullptr, 16));
}

inline std::string hex8(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string result(8, '0');
  for (std::size_t index = 0; index < result.size(); ++index) {
    result[result.size() - 1U - index] = digits[value & 0x0FU];
    value >>= 4U;
  }
  return result;
}

inline std::string offset(const void* pointer, std::uintptr_t base) {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
  return hex8(address - static_cast<std::uint32_t>(base));
}

inline void event(const std::string& text) {
  if (!current->trace.empty()) current->trace.push_back('|');
  current->trace += text;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 20> fields{};
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      fields[index] = line.substr(
          start, separator == std::string::npos
                     ? std::string::npos : separator - start);
      start = separator == std::string::npos ? line.size() : separator + 1U;
    }
    result.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        parse_hex(fields[6]), parse_hex(fields[7]), parse_hex(fields[8]),
        parse_hex(fields[9]), parse_hex(fields[10]), parse_hex(fields[11]),
        parse_hex(fields[12]), parse_hex(fields[13]), parse_hex(fields[14]),
        parse_hex(fields[15]), parse_hex(fields[16]), parse_hex(fields[17]),
        parse_hex(fields[18]), parse_hex(fields[19])});
  }
  return result;
}

inline std::uint32_t __fastcall camera_x(const void*, void*) noexcept {
  event("A" + hex8(current->vector->camera_x));
  return current->vector->camera_x;
}

inline std::uint32_t __fastcall camera_y(const void*, void*) noexcept {
  event("B" + hex8(current->vector->camera_y));
  return current->vector->camera_y;
}

inline std::uint32_t __fastcall viewport_width(const void*, void*) noexcept {
  event("W" + hex8(current->vector->viewport_width));
  return current->vector->viewport_width;
}

inline std::uint32_t __fastcall viewport_height(const void*, void*) noexcept {
  event("H" + hex8(current->vector->viewport_height));
  return current->vector->viewport_height;
}

inline const std::uint8_t* __cdecl neighbor(
    const std::uint8_t* coordinates, std::uint32_t direction) noexcept {
  current->neighbor = {
      static_cast<std::uint8_t>(current->vector->neighbor_x),
      static_cast<std::uint8_t>(current->vector->neighbor_y)};
  event("N" + hex8(coordinates[0]) + "," + hex8(coordinates[1]) + "," +
        hex8(direction) + "," + hex8(current->neighbor[0]) + "," +
        hex8(current->neighbor[1]));
  return current->neighbor.data();
}

inline std::uint8_t __cdecl occupant(
    const std::uint8_t* coordinates) noexcept {
  auto value = static_cast<std::uint8_t>(
      current->vector->destination_occupant);
  if (coordinates[0] == current->unit[6] &&
      coordinates[1] == current->unit[7]) {
    value = static_cast<std::uint8_t>(current->vector->source_occupant);
  }
  event("Q" + hex8(coordinates[0]) + "," + hex8(coordinates[1]) + "," +
        hex8(value));
  return value;
}

inline std::uint32_t __cdecl class_code(std::uint32_t input) noexcept {
  event("K" + hex8(input) + "," + hex8(current->vector->class_code));
  return current->vector->class_code;
}

inline void __fastcall refresh_image(
    void*, void*, std::uint32_t requested_state) noexcept {
  event("I" + hex8(requested_state));
}

inline std::uint32_t __fastcall container(
    void*, void*, std::uint32_t container_offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  event("E" + hex8(container_offset) + "," + hex8(first_index) + "," +
        hex8(count));
  return static_cast<std::uint32_t>(kTextureBase + container_offset);
}

inline std::uint32_t __fastcall surface(void*, void*) noexcept {
  event("S");
  return static_cast<std::uint32_t>(kSurfaceBase);
}

inline void __cdecl capture(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  event("C" + std::to_string(x) + "," + std::to_string(y) + "," +
        std::to_string(width) + "," + std::to_string(height) + "," +
        offset(bitmap, kSurfaceBase));
}

inline void __fastcall move_camera(
    void*, void*, std::int32_t x, std::int32_t y,
    std::uint8_t mode) noexcept {
  event("M" + std::to_string(x) + "," + std::to_string(y) + "," +
        hex8(mode));
}

inline void __fastcall deadline(void*, void*, std::uint32_t amount) noexcept {
  event("D" + hex8(amount));
}

inline void __cdecl retain() noexcept { event("R"); }

inline void __cdecl draw_tile(std::int32_t x, std::int32_t y) noexcept {
  event("T" + std::to_string(x) + "," + std::to_string(y));
}

inline void __cdecl draw_unit(
    std::int32_t x, std::int32_t y, std::uint32_t unit_index) noexcept {
  event("U" + std::to_string(x) + "," + std::to_string(y) + "," +
        hex8(unit_index));
}

inline void __cdecl render_unit(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_class,
    const std::uint8_t* pixels) noexcept {
  event("P" + std::to_string(x) + "," + std::to_string(y) + "," +
        std::to_string(width) + "," + std::to_string(height) + "," +
        hex8(unit_class) + "," + offset(pixels, kTextureBase));
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* pixels,
    std::uint32_t state) noexcept {
  event("G" + std::to_string(x) + "," + std::to_string(y) + "," +
        std::to_string(width) + "," + std::to_string(height) + "," +
        offset(pixels, kSurfaceBase) + "," + hex8(state));
}

inline void __cdecl release() noexcept { event("L"); }
inline void __cdecl wait() noexcept { event("F"); }
inline std::uint8_t __cdecl map_width() noexcept {
  return static_cast<std::uint8_t>(current->vector->map_width);
}
inline std::uint8_t __cdecl map_height() noexcept {
  return static_cast<std::uint8_t>(current->vector->map_height);
}
inline std::uint8_t __cdecl step_selector() noexcept {
  return static_cast<std::uint8_t>(current->vector->step_selector);
}
inline std::uint32_t __fastcall physical(const void*, void*) noexcept {
  event("Y" + hex8(current->vector->physical));
  return current->vector->physical;
}
inline std::uint32_t __fastcall action_class(const void*, void*) noexcept {
  event("J" + hex8(current->vector->action_class));
  return current->vector->action_class;
}
inline void __cdecl play_sound(
    std::uint32_t selector, std::uint32_t packed) noexcept {
  event("O" + hex8(selector) + "," + hex8(packed));
}

inline void install_hooks() {
  caocao::native::reset_action_unit_tile_advance_dependencies();
  caocao::native::action_unit_tile_advance_dependencies() = {
      &camera_x,
      &camera_y,
      &viewport_width,
      &viewport_height,
      &neighbor,
      &occupant,
      &class_code,
      &refresh_image,
      &container,
      &surface,
      &capture,
      &move_camera,
      &deadline,
      &retain,
      &draw_tile,
      &draw_unit,
      &render_unit,
      &draw_bitmap,
      &release,
      &wait,
      &map_width,
      &map_height,
      &step_selector,
      &physical,
      &action_class,
      &play_sound,
  };
}

inline std::string run(const Vector& vector) {
  State state;
  current = &state;
  state.vector = &vector;
  state.unit[4] = static_cast<std::uint8_t>(vector.unit_class);
  state.unit[6] = static_cast<std::uint8_t>(vector.unit_x);
  state.unit[7] = static_cast<std::uint8_t>(vector.unit_y);
  state.unit[0x0F] = static_cast<std::uint8_t>(vector.facing);
  install_hooks();
  caocao::native::advance_action_unit_tile(
      state.unit.data(), nullptr, static_cast<std::uint8_t>(vector.direction));
  caocao::native::reset_action_unit_tile_advance_dependencies();
  const auto result = vector.name + '|' + state.trace + "|V" +
      hex8(state.unit[0x0F]);
  current = nullptr;
  return result;
}

}  // namespace action_unit_tile_advance_test_support
