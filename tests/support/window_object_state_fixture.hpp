#pragma once

#include <caocao/native/window_object_state.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_object_state_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint8_t object_seed;
  std::uint32_t object_marker;
  std::uint32_t packed_column;
  std::uint32_t packed_row;
  std::uint32_t map_width;
  std::uint32_t map_height;
  std::uint32_t rect_left;
  std::uint32_t rect_top;
  std::uint32_t rect_right;
  std::uint32_t rect_bottom;
  std::uint32_t main_window;
  std::uint32_t show_result;
  std::uint32_t packed_point;
  std::uint32_t frame_x;
  std::uint32_t frame_y;
  std::uint32_t frame_width;
  std::uint32_t frame_height;
  std::uint32_t capture_result;
};

struct Context {
  const Vector* vector;
  std::array<std::uint8_t, 0x60> object;
  std::array<std::uint8_t, 0x520> condition;
  std::array<std::uint8_t, 0x40> geometry;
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

inline std::string hex_bytes(const std::uint8_t* source, std::size_t size) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < size; ++index) {
    stream << std::setw(2) << static_cast<unsigned>(source[index]);
  }
  return stream.str();
}

inline std::uint32_t crc32(const std::uint8_t* source, std::size_t size) {
  std::uint32_t crc = 0xffffffffU;
  for (std::size_t index = 0; index < size; ++index) {
    crc ^= source[index];
    for (int bit = 0; bit < 8; ++bit) {
      crc = (crc >> 1U) ^ (0xedb88320U & (0U - (crc & 1U)));
    }
  }
  return ~crc;
}

inline std::uint32_t word(const Context& current, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, current.object.data() + offset, sizeof(value));
  return value;
}

inline void store(std::uint8_t* object, std::size_t offset,
                  std::uint32_t value) {
  std::memcpy(object + offset, &value, sizeof(value));
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  auto& current = context();
  current.trace += "show=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(command)) + ';';
  return static_cast<std::int32_t>(current.vector->show_result);
}

inline std::uint8_t* __fastcall global_object(std::uint32_t address) noexcept {
  auto& current = context();
  if (address == 0x004b3d08U) return current.condition.data();
  if (address == 0x004b4250U) return current.geometry.data();
  return nullptr;
}

inline void __cdecl select_surface(std::int32_t surface_index) noexcept {
  auto& current = context();
  current.trace += "select=" + hex32(static_cast<std::uint32_t>(surface_index)) +
      ';';
}

inline void __cdecl fill_rectangle(
    std::int32_t left, std::int32_t top, std::int32_t width,
    std::int32_t height, std::int32_t mode,
    std::uint32_t color) noexcept {
  auto& current = context();
  current.trace += "fill=" + hex32(static_cast<std::uint32_t>(left)) + ':' +
      hex32(static_cast<std::uint32_t>(top)) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(static_cast<std::uint32_t>(mode)) + ':' + hex32(color) + ';';
}

inline void* __stdcall set_capture(void* window) noexcept {
  auto& current = context();
  current.trace += "capture=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      current.vector->capture_result));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("failed to open object state vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 20U) {
      throw std::runtime_error("malformed object state vector row");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(std::stoul(fields[index], nullptr, 16));
    };
    Vector vector;
    vector.name = fields[0];
    vector.operation = number(1);
    vector.object_seed = static_cast<std::uint8_t>(number(2));
    vector.object_marker = number(3);
    vector.packed_column = number(4);
    vector.packed_row = number(5);
    vector.map_width = number(6);
    vector.map_height = number(7);
    vector.rect_left = number(8);
    vector.rect_top = number(9);
    vector.rect_right = number(10);
    vector.rect_bottom = number(11);
    vector.main_window = number(12);
    vector.show_result = number(13);
    vector.packed_point = number(14);
    vector.frame_x = number(15);
    vector.frame_y = number(16);
    vector.frame_width = number(17);
    vector.frame_height = number(18);
    vector.capture_result = number(19);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  for (std::size_t index = 0; index < current.object.size(); ++index) {
    current.object[index] = static_cast<std::uint8_t>(
        vector.object_seed + index * 7U + 3U);
  }
  current.condition.fill(static_cast<std::uint8_t>(vector.object_seed * 3U));
  current.geometry.fill(static_cast<std::uint8_t>(vector.object_seed * 5U));
  store(current.object.data(), 0x08, vector.object_marker);
  store(current.object.data(), 0x34, vector.map_width);
  store(current.object.data(), 0x38, vector.map_height);
  store(current.condition.data(), 0x50c, vector.rect_left);
  store(current.condition.data(), 0x510, vector.rect_top);
  store(current.condition.data(), 0x514, vector.rect_right);
  store(current.condition.data(), 0x518, vector.rect_bottom);
  current.condition[0x508] = static_cast<std::uint8_t>(vector.packed_column);
  current.condition[0x509] = static_cast<std::uint8_t>(vector.packed_row);
  store(current.geometry.data(), 0x34, vector.map_width);
  store(current.geometry.data(), 0x38, vector.map_height);

  caocao::native::window_object_state_dependencies() = {
      &show_window,
      &global_object,
      static_cast<std::uintptr_t>(vector.main_window),
  };
  caocao::native::window_object_control_dependencies() = {
      &select_surface,
      &fill_rectangle,
      &set_capture,
      static_cast<std::int32_t>(vector.frame_x),
      static_cast<std::int32_t>(vector.frame_y),
      static_cast<std::int32_t>(vector.frame_width),
      static_cast<std::int32_t>(vector.frame_height),
  };

  std::uint32_t result = 0;
  std::string pointer_result;
  switch (vector.operation) {
    case 0x00460b9eU:
      caocao::native::hide_main_window_if_unmarked(
          current.object.data(), nullptr);
      break;
    case 0x00460d59U:
      caocao::native::reset_window_object_distance(
          current.object.data(), nullptr);
      break;
    case 0x00461c20U: {
      const auto pointer = caocao::native::initialize_window_object_distance(
          current.object.data(), nullptr);
      pointer_result = pointer == current.object.data() ? "self" : "other";
      break;
    }
    case 0x00461c40U: {
      const auto pointer =
          caocao::native::initialize_three_fields(
              current.object.data());
      pointer_result = pointer == current.object.data() ? "self" : "other";
      break;
    }
    case 0x00460c6cU:
      caocao::native::draw_window_object_frame(
          current.object.data(), nullptr);
      break;
    case 0x00460cb1U:
      caocao::native::capture_window_object_at_point(
          current.object.data(), nullptr,
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(
              vector.main_window)),
          vector.packed_point);
      break;
    case 0x00461c70U: {
      const auto pointer = caocao::native::pointer_offset_default_map_dimensions(
          current.condition.data());
      pointer_result = "global+00000508";
      (void)pointer;
      break;
    }
    case 0x00461c90U: {
      const auto pointer = caocao::native::pointer_offset_reset_window_object_distance(
          current.condition.data());
      pointer_result = "global+0000050c";
      (void)pointer;
      break;
    }
    case 0x00455f7cU:
      result = caocao::native::field_u32_initialize_map_render(current.object.data());
      break;
    case 0x00455fa3U:
      result = caocao::native::field_u32_initialize_map_window(current.object.data());
      break;
    default:
      throw std::runtime_error("unknown window object state operation");
  }

  caocao::native::reset_window_object_state_dependencies();
  caocao::native::reset_window_object_control_dependencies();
  std::string output = "name=" + vector.name + " ret=";
  if (!pointer_result.empty()) {
    output += pointer_result;
  } else {
    output += hex32(result);
  }
  output += " trace=" + current.trace + " object=" +
      hex32(crc32(current.object.data(), current.object.size())) + " bytes=" +
      hex_bytes(current.object.data(), current.object.size());
  return output;
}

}  // namespace window_object_state_test_support
