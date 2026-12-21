#pragma once

#include <caocao/native/map_cursor_position.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace map_cursor_position_test_support {

struct Vector {
  std::string name;
  std::uint8_t initialization_flags;
  std::uint8_t coordinate_x;
  std::uint8_t coordinate_y;
  std::uint32_t origin_x;
  std::uint32_t origin_y;
  std::uint32_t extent_x;
  std::uint32_t extent_y;
  std::uint32_t map_left;
  std::uint32_t map_top;
  std::uint32_t mouse_x;
  std::uint32_t mouse_y;
  std::int32_t client_right;
  std::int32_t client_bottom;
  std::uint8_t active_window;
  std::uint8_t cursor_x_54;
};

struct Result {
  std::string trace;
  std::array<std::uint8_t, 2> position{};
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
    std::array<std::string, 15> fields{};
    if (!(row >> vector.name)) continue;
    bool valid = true;
    for (auto& field : fields) valid = valid && static_cast<bool>(row >> field);
    if (!valid) continue;
    vector.initialization_flags = static_cast<std::uint8_t>(parse_hex(fields[0]));
    vector.coordinate_x = static_cast<std::uint8_t>(parse_hex(fields[1]));
    vector.coordinate_y = static_cast<std::uint8_t>(parse_hex(fields[2]));
    vector.origin_x = parse_hex(fields[3]);
    vector.origin_y = parse_hex(fields[4]);
    vector.extent_x = parse_hex(fields[5]);
    vector.extent_y = parse_hex(fields[6]);
    vector.map_left = parse_hex(fields[7]);
    vector.map_top = parse_hex(fields[8]);
    vector.mouse_x = parse_hex(fields[9]);
    vector.mouse_y = parse_hex(fields[10]);
    vector.client_right = static_cast<std::int32_t>(parse_hex(fields[11]));
    vector.client_bottom = static_cast<std::int32_t>(parse_hex(fields[12]));
    vector.active_window = static_cast<std::uint8_t>(parse_hex(fields[13]));
    vector.cursor_x_54 = static_cast<std::uint8_t>(parse_hex(fields[14]));
    result.push_back(vector);
  }
  return result;
}

inline std::string hex2(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2) << (value & 0xFFU);
  return stream.str();
}

inline void store_u32(void* object, std::size_t offset, std::uint32_t value) {
  auto* bytes = static_cast<std::uint8_t*>(object) + offset;
  bytes[0] = static_cast<std::uint8_t>(value);
  bytes[1] = static_cast<std::uint8_t>(value >> 8U);
  bytes[2] = static_cast<std::uint8_t>(value >> 16U);
  bytes[3] = static_cast<std::uint8_t>(value >> 24U);
}

struct Context {
  const Vector* active{};
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uintptr_t __fastcall initialize(void* object) noexcept {
  context().trace += object == caocao::native::map_cursor_position_454003()
      ? "init:static;" : "init:scratch;";
  return reinterpret_cast<std::uintptr_t>(object);
}

inline std::int32_t __cdecl register_exit(std::uint32_t callback) noexcept {
  context().trace += callback == 0x0045418AU ? "exit:45418a;" :
      "exit:other;";
  return 0;
}

inline std::int32_t __stdcall client_rectangle(
    void*, void* rectangle) noexcept {
  auto* rect = static_cast<caocao::native::NativeWindowRectangle*>(rectangle);
  rect->left = 0;
  rect->top = 0;
  rect->right = context().active->client_right;
  rect->bottom = context().active->client_bottom;
  context().trace += "rect:" + std::to_string(rect->right) + ':' +
      std::to_string(rect->bottom) + ';';
  return 1;
}

inline void* __stdcall active_window() noexcept {
  const auto matches = context().active->active_window != 0U;
  context().trace += matches ? "active:match;" : "active:other;";
  return reinterpret_cast<void*>(matches ? 0x12345678U : 0x11111111U);
}

inline std::uint32_t __cdecl equal(
    const void* left, const void* right) noexcept {
  const auto* a = static_cast<const std::uint8_t*>(left);
  const auto* b = static_cast<const std::uint8_t*>(right);
  const auto result = static_cast<std::uint32_t>(
      a[0] == b[0] && a[1] == b[1]);
  context().trace += "equal:" + hex2(a[0]) + ':' + hex2(a[1]) + ':' +
      hex2(b[0]) + ':' + hex2(b[1]) + ':' + hex2(result) + ';';
  return result;
}

inline void __fastcall prepare(void*, void*) noexcept {
  context().trace += "prepare;";
}

inline std::uint8_t* __fastcall copy(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  context().trace += "copy:" + hex2(source[0]) + ':' +
      hex2(source[1]) + ';';
  return destination;
}

inline void __cdecl retain() noexcept {
  context().trace += "retain;";
}

inline void __fastcall resolve(
    void*, void*, const std::uint8_t* position) noexcept {
  context().trace += "resolve:" + hex2(position[0]) + ':' +
      hex2(position[1]) + ';';
}

inline void __cdecl release() noexcept {
  context().trace += "release;";
}

inline Result run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.active = &vector;
  current.trace.clear();
  std::array<std::uint8_t, 0x1B88> object{};
  store_u32(object.data(), 0x04U, vector.origin_x);
  store_u32(object.data(), 0x08U, vector.origin_y);
  store_u32(object.data(), 0x14U, vector.extent_x);
  store_u32(object.data(), 0x18U, vector.extent_y);
  store_u32(object.data(), 0x3CU, vector.map_left);
  store_u32(object.data(), 0x40U, vector.map_top);
  store_u32(object.data(), 0x1B70U, vector.mouse_x);
  store_u32(object.data(), 0x1B74U, vector.mouse_y);
  object[0x54U] = vector.cursor_x_54;

  reset_map_cursor_position_dependencies();
  auto& hooks = map_cursor_position_dependencies();
  hooks.initialize_pair_45f710 = &initialize;
  hooks.register_exit_481100 = &register_exit;
  hooks.get_client_rectangle = &client_rectangle;
  hooks.get_active_window = &active_window;
  hooks.equal_coordinates_43b420 = &equal;
  hooks.prepare_origin_45461c = &prepare;
  hooks.copy_coordinates_4065a0 = &copy;
  hooks.retain_frame_41e5db = &retain;
  hooks.resolve_cursor_4544d3 = &resolve;
  hooks.release_frame_41e5f6 = &release;
  reset_map_cursor_position_state_454003(
      vector.initialization_flags, vector.coordinate_x, vector.coordinate_y);
  set_game_window_handle_4b6a68(0x12345678U);

  (void)update_map_cursor_position_454003(object.data());
  Result result;
  result.trace = current.trace;
  result.position = {
      map_cursor_position_454003()[0], map_cursor_position_454003()[1]};

  reset_map_cursor_position_dependencies();
  reset_map_cursor_position_state_454003(0, 0, 0);
  set_game_window_handle_4b6a68(0);
  current.active = nullptr;
  return result;
}

inline std::string format(const Vector& vector, const Result& result) {
  return "name=" + vector.name + " trace=" + result.trace +
      " state=" + hex2(result.position[0]) + ':' +
      hex2(result.position[1]);
}

}  // namespace map_cursor_position_test_support
