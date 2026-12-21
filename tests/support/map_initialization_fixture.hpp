#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace map_initialization_test_support {

struct Vector {
  std::string name;
  std::uint8_t state_x{0};
  std::uint8_t state_y{0};
  std::uint32_t camera_width{0};
  std::uint32_t camera_height{0};
  std::uint32_t canvas{0};
  std::uint32_t active_window{0};
  std::uint32_t saved_flag{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline void store(std::uint8_t* object, std::size_t offset,
                  std::uint32_t value) {
  std::memcpy(object + offset, &value, sizeof(value));
}

inline void __cdecl select_surface(std::int32_t surface) noexcept {
  context().trace += "select=" +
      hex32(static_cast<std::uint32_t>(surface)) + ';';
}

inline void __cdecl set_surface_mode(std::uint32_t mode) noexcept {
  context().trace += "mode=" + hex32(mode) + ';';
}

inline void __cdecl configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail) noexcept {
  context().trace += "configure=" + hex32(state) + ':' + hex32(color) + ':' +
      hex32(tail) + ';';
}

inline void __cdecl retain_frame() noexcept {
  context().trace += "retain;";
}

inline void __cdecl release_frame() noexcept {
  context().trace += "release;";
}

inline void* __fastcall lookup_container(void*, void*) noexcept {
  context().trace += "lookup;";
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->canvas));
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  context().trace += "bitmap=" +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(width) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(bitmap))) + ';';
}

inline void __fastcall draw_reachable(void*, void*) noexcept {
  context().trace += "reachable;";
}

inline void __fastcall refresh_viewport(void*, void*) noexcept {
  context().trace += "viewport;";
}

inline void* __stdcall set_active_window(void* window) noexcept {
  context().trace += "active=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ';';
  return window;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("failed to open initialization vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 8U) {
      throw std::runtime_error("malformed map initialization vector");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(
          std::stoul(fields[index], nullptr, 16));
    };
    result.push_back({
        fields[0], static_cast<std::uint8_t>(number(1)),
        static_cast<std::uint8_t>(number(2)), number(3), number(4),
        number(5), number(6), number(7)});
  }
  return result;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  std::size_t camera_bytes = 0;
  auto* const camera = caocao::native::differential_global_object_4b4250(
      camera_bytes);
  std::fill(camera, camera + camera_bytes, 0U);
  store(camera, 0x34, vector.camera_width);
  store(camera, 0x38, vector.camera_height);
  caocao::native::set_game_window_handle_4b6a68(vector.active_window);

  std::array<std::uint8_t, 0x520> state{};
  state[0x508] = vector.state_x;
  state[0x509] = vector.state_y;
  store(state.data(), 0x51C, vector.saved_flag);
  caocao::native::map_camera_initialization_dependencies() = {
      &select_surface, &set_surface_mode, &configure_surface, &retain_frame,
      &lookup_container, &draw_bitmap, &draw_reachable, &refresh_viewport,
      &release_frame, &set_active_window};
  caocao::native::initialize_map_render_44a88a(state.data(), nullptr);
  caocao::native::reset_map_camera_initialization_dependencies();

  std::uint32_t saved_flag = 0;
  std::memcpy(&saved_flag, state.data() + 0x51C, sizeof(saved_flag));
  return "name=" + vector.name + " trace=" + current.trace +
      " fields=" + hex32(saved_flag);
}

}  // namespace map_initialization_test_support
