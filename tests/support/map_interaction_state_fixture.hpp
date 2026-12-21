#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_interaction_state.hpp>
#include <caocao/native/map_selection_interaction.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace map_interaction_state_test_support {

struct Vector {
  std::string name;
  std::array<std::int32_t, 4> client{};
  std::array<std::int32_t, 6> object{};
  std::int32_t mouse_x{};
  std::int32_t mouse_y{};
  std::uint8_t map_width{};
  std::uint8_t map_height{};
  std::uint8_t hit_test{};
  std::uint8_t active{};
  std::uint32_t interaction{};
};

struct Result {
  std::string trace;
  std::int32_t value{};
  std::uint8_t edge_state{};
};

inline std::int32_t parse_signed_hex(const std::string& text) {
  return static_cast<std::int32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector{};
    std::array<std::string, 17> fields{};
    if (!(row >> vector.name)) continue;
    bool valid = true;
    for (auto& field : fields) valid = valid && static_cast<bool>(row >> field);
    if (!valid) continue;
    for (std::size_t index = 0; index < vector.client.size(); ++index)
      vector.client[index] = parse_signed_hex(fields[index]);
    for (std::size_t index = 0; index < vector.object.size(); ++index)
      vector.object[index] = parse_signed_hex(fields[4 + index]);
    vector.mouse_x = parse_signed_hex(fields[10]);
    vector.mouse_y = parse_signed_hex(fields[11]);
    vector.map_width = static_cast<std::uint8_t>(
        std::stoul(fields[12], nullptr, 16));
    vector.map_height = static_cast<std::uint8_t>(
        std::stoul(fields[13], nullptr, 16));
    vector.hit_test = static_cast<std::uint8_t>(
        std::stoul(fields[14], nullptr, 16));
    vector.active = static_cast<std::uint8_t>(
        std::stoul(fields[15], nullptr, 16));
    vector.interaction = static_cast<std::uint32_t>(
        std::stoul(fields[16], nullptr, 16));
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string hex2(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2) << (value & 0xFFU);
  return stream.str();
}

struct Context {
  const Vector* active{};
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::int32_t load_i32(const void* object, std::size_t offset) {
  std::int32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

inline void store_i32(void* object, std::size_t offset, std::int32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

inline std::uintptr_t __fastcall initialize(void* object) noexcept {
  context().trace += "init;";
  return reinterpret_cast<std::uintptr_t>(object);
}

inline const std::uint8_t* __fastcall update_cursor(void* object) noexcept {
  context().trace += "update;";
  static constexpr std::array<std::uint8_t, 2> cursor{0x11U, 0x22U};
  (void)object;
  return cursor.data();
}

inline std::uint8_t* __fastcall copy_coordinates(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  context().trace += "copy:" + hex2(source[0]) + ":" + hex2(source[1]) + ';';
  destination[0] = source[0];
  destination[1] = source[1];
  return destination;
}

inline std::int32_t __stdcall get_client_rectangle(
    void* window, void* rectangle) noexcept {
  context().trace += "client:" + std::to_string(
      reinterpret_cast<std::uintptr_t>(window)) + ';';
  auto* const output = static_cast<std::int32_t*>(rectangle);
  const auto& client = context().active->client;
  output[0] = client[0];
  output[1] = client[1];
  output[2] = client[2];
  output[3] = client[3];
  return 1;
}

inline std::int32_t __cdecl cursor_hit_test() noexcept {
  context().trace += "hit;";
  return context().active->hit_test;
}

inline void __cdecl update_cursor_style(std::int32_t style) noexcept {
  context().trace += "style:" + hex2(style) + ';';
}

inline void* __stdcall get_active_window() noexcept {
  context().trace += "active;";
  return reinterpret_cast<void*>(context().active->active
      ? static_cast<std::uintptr_t>(0x11223344U)
      : static_cast<std::uintptr_t>(0x55667788U));
}

inline std::uint32_t __cdecl interaction_code() noexcept {
  context().trace += "query;";
  return context().active->interaction;
}

inline void __fastcall set_deadline(
    void* timing, void*, std::uint32_t amount) noexcept {
  context().trace += "deadline:" + std::to_string(
      amount) + ';';
  (void)timing;
}

inline void __fastcall refresh_state(void*, void*) noexcept {
  context().trace += "refresh;";
}

inline void __fastcall move_camera(
    void*, void*, std::int32_t x, std::int32_t y,
    std::uint8_t mode) noexcept {
  context().trace += "move:" + std::to_string(x) + ':' +
      std::to_string(y) + ':' + hex2(mode) + ';';
}

inline void __cdecl wait_timing() noexcept {
  context().trace += "wait;";
}

inline Result run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.active = &vector;
  current.trace.clear();

  reset_map_interaction_state_dependencies();
  auto& hooks = map_interaction_state_dependencies();
  hooks.initialize_pair_45f710 = &initialize;
  hooks.update_cursor_454003 = &update_cursor;
  hooks.copy_coordinates_4065a0 = &copy_coordinates;
  hooks.get_client_rectangle = &get_client_rectangle;
  hooks.cursor_hit_test_47c156 = &cursor_hit_test;
  hooks.update_cursor_style_42b81b = &update_cursor_style;
  hooks.get_active_window = &get_active_window;
  hooks.interaction_code_42c56b = &interaction_code;
  hooks.set_timing_deadline_403340 = &set_deadline;
  hooks.refresh_map_state_453e32 = &refresh_state;
  hooks.move_map_camera_454b7e = &move_camera;
  hooks.wait_for_timing_42c4e0 = &wait_timing;

  set_game_window_handle_4b6a68(0x11223344U);
  set_map_selection_edge_state_4b4234(0U);
  set_differential_global_value(0x004B422CU, vector.map_width);
  set_differential_global_value(0x004B422DU, vector.map_height);

  std::array<std::uint8_t, 0x1B88> object{};
  store_i32(object.data(), 0x14U, vector.object[2]);
  store_i32(object.data(), 0x18U, vector.object[3]);
  store_i32(object.data(), 0x3CU, vector.object[0]);
  store_i32(object.data(), 0x40U, vector.object[1]);
  store_i32(object.data(), 0x04U, vector.object[4]);
  store_i32(object.data(), 0x08U, vector.object[5]);
  store_i32(object.data(), 0x1B70U, vector.mouse_x);
  store_i32(object.data(), 0x1B74U, vector.mouse_y);

  Result result;
  result.value = update_map_interaction_state_454709(object.data(), nullptr);
  result.trace = current.trace;
  result.edge_state = map_selection_edge_state_4b4234();

  reset_map_interaction_state_dependencies();
  set_game_window_handle_4b6a68(0U);
  set_map_selection_edge_state_4b4234(0U);
  set_differential_global_value(0x004B422CU, 0U);
  set_differential_global_value(0x004B422DU, 0U);
  current.active = nullptr;
  return result;
}

inline std::string format(const Vector& vector, const Result& result) {
  return "name=" + vector.name + " trace=" + result.trace +
      " result=" + std::to_string(result.value) +
      " edge=" + hex2(result.edge_state);
}

}  // namespace map_interaction_state_test_support
