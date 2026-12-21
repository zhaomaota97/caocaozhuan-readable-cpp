#pragma once

#include <caocao/native/map_unit_camera_focus.hpp>
#include <caocao/native/render_frame_counter.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace map_unit_camera_focus_test_support {

struct Vector {
  std::string name;
  std::uint32_t state;
  std::uint32_t lock_count;
  std::uint8_t coordinate_x;
  std::uint8_t coordinate_y;
  std::uint32_t origin_x;
  std::uint32_t origin_y;
  std::uint32_t extent_x;
  std::uint32_t extent_y;
  std::uint8_t cursor_mode;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector{};
    std::array<std::string, 9> fields{};
    if (!(row >> vector.name)) continue;
    bool valid = true;
    for (auto& field : fields) valid = valid && static_cast<bool>(row >> field);
    if (!valid) continue;
    vector.state = parse_hex(fields[0]);
    vector.lock_count = parse_hex(fields[1]);
    vector.coordinate_x = static_cast<std::uint8_t>(parse_hex(fields[2]));
    vector.coordinate_y = static_cast<std::uint8_t>(parse_hex(fields[3]));
    vector.origin_x = parse_hex(fields[4]);
    vector.origin_y = parse_hex(fields[5]);
    vector.extent_x = parse_hex(fields[6]);
    vector.extent_y = parse_hex(fields[7]);
    vector.cursor_mode = static_cast<std::uint8_t>(parse_hex(fields[8]));
    result.push_back(vector);
  }
  return result;
}

inline std::string hex2(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2) << (value & 0xFFU);
  return stream.str();
}

struct Context {
  const Vector* active{};
  std::string trace;
  std::array<std::uint8_t, 2> coordinates{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uintptr_t __fastcall initialize(
    void* object) noexcept {
  context().trace += "init;";
  return reinterpret_cast<std::uintptr_t>(object);
}

inline std::uint8_t __fastcall record_state(
    void*, void*) noexcept {
  const auto state = context().active->state & 0xFFU;
  context().trace += "state:" + hex2(state) + ";";
  return static_cast<std::uint8_t>(state);
}

inline void __cdecl release_frame() noexcept {
  context().trace += "wait;";
  caocao::native::set_render_frame_lock_count_497a70(
      static_cast<std::uint8_t>(
          caocao::native::render_frame_lock_count_497a70() - 1U));
}

inline std::uintptr_t __fastcall record_coordinates(void*, void*) noexcept {
  context().trace += "coordinates;";
  return reinterpret_cast<std::uintptr_t>(context().coordinates.data());
}

inline std::uint8_t* __fastcall copy_coordinates(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  context().trace += "copy:" + hex2(source[0]) + ':' + hex2(source[1]) + ';';
  return destination;
}

inline void __fastcall prepare(void*, void*) noexcept {
  context().trace += "prepare;";
}

inline void __fastcall center(
    void*, void*, std::uint8_t x, std::uint8_t y) noexcept {
  context().trace += "center:" + hex2(x) + ':' + hex2(y) + ';';
}

inline void __fastcall resolve(
    void*, void*, const std::uint8_t* position) noexcept {
  context().trace += "resolve:" + hex2(position[0]) + ':' +
      hex2(position[1]) + ';';
}

inline void __fastcall reset_panel(void*, void*) noexcept {
  context().trace += "reset;";
}

inline void store_u32(void* object, std::size_t offset,
                      std::uint32_t value) {
  auto* bytes = static_cast<std::uint8_t*>(object) + offset;
  bytes[0] = static_cast<std::uint8_t>(value);
  bytes[1] = static_cast<std::uint8_t>(value >> 8U);
  bytes[2] = static_cast<std::uint8_t>(value >> 16U);
  bytes[3] = static_cast<std::uint8_t>(value >> 24U);
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.active = &vector;
  current.trace.clear();
  current.coordinates = {vector.coordinate_x, vector.coordinate_y};
  std::array<std::uint8_t, 0x62> object{};
  store_u32(object.data(), 0x04U, vector.origin_x);
  store_u32(object.data(), 0x08U, vector.origin_y);
  store_u32(object.data(), 0x14U, vector.extent_x);
  store_u32(object.data(), 0x18U, vector.extent_y);
  object[0x61U] = vector.cursor_mode;

  reset_map_unit_camera_focus_dependencies();
  auto& hooks = map_unit_camera_focus_dependencies();
  hooks.initialize_pair_45f710 = &initialize;
  hooks.record_state_418c90 = &record_state;
  hooks.release_frame_41e5f6 = &release_frame;
  hooks.record_coordinates_403360 = &record_coordinates;
  hooks.copy_coordinates_4065a0 = &copy_coordinates;
  hooks.prepare_origin_45461c = &prepare;
  hooks.center_origin_45503f = &center;
  hooks.resolve_cursor_4544d3 = &resolve;
  hooks.reset_panel_44049e = &reset_panel;
  set_render_frame_lock_count_497a70(
      static_cast<std::uint8_t>(vector.lock_count));

  focus_map_on_unit_455298(object.data(), nullptr, 0U);
  const auto lock_count = render_frame_lock_count_497a70();

  reset_map_unit_camera_focus_dependencies();
  set_render_frame_lock_count_497a70(0);
  current.active = nullptr;
  return "name=" + vector.name + " trace=" + current.trace +
      " lock=" + hex2(lock_count);
}

}  // namespace map_unit_camera_focus_test_support
