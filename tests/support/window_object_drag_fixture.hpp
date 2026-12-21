#pragma once

#include <caocao/native/window_object_state.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_object_drag_test_support {

struct Vector {
  std::string name;
  std::uint8_t seed{0};
  std::uint32_t active{0};
  std::uint32_t new_x{0};
  std::uint32_t new_y{0};
  std::uint32_t old_x{0};
  std::uint32_t old_y{0};
  std::uint32_t current_left{0};
  std::uint32_t current_top{0};
  std::uint32_t current_right{0};
  std::uint32_t current_bottom{0};
  std::uint32_t min_left{0};
  std::uint32_t min_top{0};
  std::uint32_t max_right{0};
  std::uint32_t max_bottom{0};
  std::uint32_t width{0};
  std::uint32_t height{0};
  std::uint32_t window{0};
  std::uint32_t capture_result{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::array<std::uint8_t, 0x60> object{};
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

inline void __cdecl draw_border(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t restore) noexcept {
  context().trace += "border=" +
      hex32(static_cast<std::uint32_t>(left)) + ':' +
      hex32(static_cast<std::uint32_t>(top)) + ':' +
      hex32(static_cast<std::uint32_t>(right)) + ':' +
      hex32(static_cast<std::uint32_t>(bottom)) + ':' +
      hex32(static_cast<std::uint32_t>(restore)) + ';';
}

inline void __fastcall reset_distance(void* object, void*) noexcept {
  auto& current = context();
  current.trace += "reset;";
  auto* bytes = static_cast<std::uint8_t*>(object);
  std::memcpy(bytes + 0x38, bytes + 0x18, 4);
  std::memcpy(bytes + 0x3c, bytes + 0x1c, 4);
  std::memcpy(bytes + 0x40, bytes + 0x20, 4);
  std::memcpy(bytes + 0x44, bytes + 0x24, 4);
}

inline void* __stdcall get_capture() noexcept {
  auto& current = context();
  current.trace += "getcapture;";
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      current.vector->capture_result));
}

inline std::int32_t __stdcall release_capture() noexcept {
  context().trace += "release;";
  return 1;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("failed to open drag vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 19U) throw std::runtime_error("malformed drag vector");
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(
          std::stoul(fields[index], nullptr, 16));
    };
    result.push_back({
        fields[0], static_cast<std::uint8_t>(number(1)), number(2), number(3),
        number(4), number(5), number(6), number(7), number(8), number(9),
        number(10), number(11), number(12), number(13), number(14),
        number(15), number(16), number(17), number(18)});
  }
  return result;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  for (std::size_t index = 0; index < current.object.size(); ++index) {
    current.object[index] = static_cast<std::uint8_t>(
        vector.seed + index * 7U + 3U);
  }
  auto* object = current.object.data();
  store(object, 0x00, vector.active);
  store(object, 0x08, vector.old_x);
  store(object, 0x0c, vector.old_y);
  store(object, 0x18, vector.min_left);
  store(object, 0x1c, vector.min_top);
  store(object, 0x20, vector.max_right);
  store(object, 0x24, vector.max_bottom);
  store(object, 0x28, vector.current_left);
  store(object, 0x2c, vector.current_top);
  store(object, 0x30, vector.current_right);
  store(object, 0x34, vector.current_bottom);
  store(object, 0x38, vector.current_left);
  store(object, 0x3c, vector.current_top);
  store(object, 0x40, vector.current_right);
  store(object, 0x44, vector.current_bottom);
  store(object, 0x48, vector.width);
  store(object, 0x4c, vector.height);

  caocao::native::window_object_control_dependencies() = {
      &select_surface, nullptr, nullptr, 0, 0, 0, 0,
      &draw_border, &reset_distance, &get_capture, &release_capture};
  caocao::native::drag_window_object_460ec2(
      object, nullptr,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.window)),
      vector.new_y << 16U | vector.new_x);
  caocao::native::reset_window_object_control_dependencies();

  std::ostringstream output;
  output << "name=" << vector.name << " trace=" << current.trace
         << " fields=";
  for (std::size_t offset = 0; offset < current.object.size(); offset += 4) {
    std::uint32_t value = 0;
    std::memcpy(&value, object + offset, sizeof(value));
    if (offset != 0) output << ':';
    output << hex32(value);
  }
  return output.str();
}

}  // namespace window_object_drag_test_support
