#pragma once

#include <caocao/native/map_picture_overlay.hpp>
#include <caocao/native/scalar_fields.hpp>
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

namespace map_picture_overlay_test_support {

struct Vector {
  std::string name;
  std::string operation;
  std::uint32_t active{0};
  std::uint8_t frame{0};
  std::uint32_t auxiliary_window{0};
  std::uint32_t lookup_result{0};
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

inline std::string hex_bytes(const std::uint8_t* bytes,
                             std::size_t count) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < count; ++index) {
    stream << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return stream.str();
}

inline void store(std::uint8_t* object, std::size_t offset,
                  std::uint32_t value) {
  std::memcpy(object + offset, &value, sizeof(value));
}

inline void __fastcall construct_resource(void*, void*) noexcept {
  context().trace += "construct;";
}

inline void __fastcall destroy_resource(void*, void*) noexcept {
  context().trace += "destroy;";
}

inline void __cdecl pump_message() noexcept {
  context().trace += "pump;";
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
    std::uint32_t tail_color) noexcept {
  context().trace += "configure=" + hex32(state) + ':' + hex32(color) + ':' +
      hex32(tail_color) + ';';
}

inline std::uint32_t __fastcall lookup_container(
    void*, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  context().trace += "lookup=" + hex32(offset) + ':' +
      hex32(first_index) + ':' + hex32(count) + ';';
  return context().vector->lookup_result;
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

inline std::int32_t __stdcall show_window(void* window,
                                         std::int32_t command) noexcept {
  context().trace += "show=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(command)) + ';';
  return 1;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("failed to open overlay vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 6U) {
      throw std::runtime_error("malformed map picture overlay vector");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(
          std::stoul(fields[index], nullptr, 16));
    };
    result.push_back({
        fields[0], fields[1], number(2),
        static_cast<std::uint8_t>(number(3)), number(4), number(5)});
  }
  return result;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();

  std::array<std::uint8_t, 0x20> state;
  state.fill(0xA5U);
  store(state.data(), 0x14U, vector.active);
  state[0x18] = vector.frame;
  caocao::native::set_auxiliary_window_handle_4b5fdc(
      vector.auxiliary_window);

  const auto previous_show = caocao::native::get_show_window_entry();
  caocao::native::set_show_window_entry(&show_window);
  caocao::native::map_picture_overlay_dependencies() = {
      &construct_resource, &destroy_resource, &pump_message,
      &select_surface, &set_surface_mode, &configure_surface,
      &lookup_container, &draw_bitmap};

  if (vector.operation == "draw") {
    caocao::native::draw_map_picture_overlay_44a2fc(state.data(), nullptr);
  } else if (vector.operation == "enable") {
    caocao::native::enable_map_picture_overlay_44a3f6(state.data(), nullptr);
  } else if (vector.operation == "disable") {
    caocao::native::clear_u32_44a421(state.data());
  } else {
    throw std::runtime_error("unknown map picture overlay operation");
  }

  caocao::native::reset_map_picture_overlay_dependencies();
  caocao::native::set_show_window_entry(previous_show);
  return "name=" + vector.name + " trace=" + current.trace +
      " state=" + hex_bytes(state.data(), state.size());
}

}  // namespace map_picture_overlay_test_support
