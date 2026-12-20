#pragma once

#include <caocao/native/window_paint_runtime.hpp>
#include <caocao/native/window_paint_tiled.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_paint_tiled_test_support {

struct Vector {
  std::string name;
  std::uint32_t resource = 0;
  std::uint32_t dc = 0;
  std::uint32_t color = 0;
  std::array<std::int32_t, 4> rectangle{};
  std::array<std::int32_t, 2> point{};
  std::uint32_t point_valid = 0;
  std::int32_t mode = 0;
  std::uint32_t selector_state = 0;
  std::uint32_t existing_dc = 0;
  std::uint32_t bitmap = 0;
  std::int32_t tile_width = 0;
  std::int32_t tile_height = 0;
  std::uint32_t cache_mode = 0;
  std::uint32_t palette_state = 0;
  std::uint32_t create_dc_result = 0;
  std::int32_t prepare_result = 0;
  std::uint32_t select_result = 0;
  std::int32_t bitblt_result = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t parse_hex(const std::string& value) {
  return value.empty()
             ? 0
             : static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::int32_t parse_i32(const std::string& value) {
  return static_cast<std::int32_t>(parse_hex(value));
}

inline std::string pointer_text(const void* pointer) {
  if (pointer == nullptr) return "<null>";
  if (pointer == caocao::native::window_paint_background_resource()) {
    return "<background>";
  }
  if (pointer == caocao::native::window_paint_border_resource()) {
    return "<border>";
  }
  return hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer)));
}

inline void* resource_pointer(std::uint32_t value) {
  if (value == 0x004b6058U) {
    return caocao::native::window_paint_background_resource();
  }
  if (value == 0x004b6598U) {
    return caocao::native::window_paint_border_resource();
  }
  throw std::runtime_error("unknown tiled resource");
}

template <typename Value>
void store_field(void* object, std::size_t offset, Value value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open tiled-paint vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("tiled-paint vector file is empty");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> columns;
    std::size_t start = 0;
    while (true) {
      const auto tab = line.find('\t', start);
      columns.push_back(line.substr(start, tab == std::string::npos
                                              ? std::string::npos
                                              : tab - start));
      if (tab == std::string::npos) break;
      start = tab + 1;
    }
    if (columns.size() != 23U) {
      throw std::runtime_error("tiled-paint vector has " +
                               std::to_string(columns.size()) +
                               " columns, expected 23");
    }
    Vector vector;
    vector.name = columns[0];
    vector.resource = parse_hex(columns[1]);
    vector.dc = parse_hex(columns[2]);
    vector.color = parse_hex(columns[3]);
    vector.rectangle = {parse_i32(columns[4]), parse_i32(columns[5]),
                        parse_i32(columns[6]), parse_i32(columns[7])};
    vector.point = {parse_i32(columns[8]), parse_i32(columns[9])};
    vector.point_valid = parse_hex(columns[10]);
    vector.mode = parse_i32(columns[11]);
    vector.selector_state = parse_hex(columns[12]);
    vector.existing_dc = parse_hex(columns[13]);
    vector.bitmap = parse_hex(columns[14]);
    vector.tile_width = parse_i32(columns[15]);
    vector.tile_height = parse_i32(columns[16]);
    vector.cache_mode = parse_hex(columns[17]);
    vector.palette_state = parse_hex(columns[18]);
    vector.create_dc_result = parse_hex(columns[19]);
    vector.prepare_result = parse_i32(columns[20]);
    vector.select_result = parse_hex(columns[21]);
    vector.bitblt_result = parse_i32(columns[22]);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("tiled-paint vectors are empty");
  return vectors;
}

inline std::int32_t __cdecl record_prepare(
    void* resource, void* device_context, std::uint32_t color,
    std::int32_t mode) noexcept {
  context().trace += "prepare=" + pointer_text(resource) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(color) + ':' + hex32(static_cast<std::uint32_t>(mode)) + ':' +
      hex32(context().vector->bitmap) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->tile_width)) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->tile_height)) + ':' +
      hex32(context().vector->cache_mode) + ':' +
      hex32(context().vector->palette_state) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->prepare_result)) +
      ';';
  return context().vector->prepare_result;
}

inline void* __stdcall record_create_dc(void* device_context) noexcept {
  context().trace += "createdc=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(context().vector->create_dc_result) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->create_dc_result));
}

inline void* __stdcall record_select(
    void* device_context, void* object) noexcept {
  context().trace += "select=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      pointer_text(object) + ':' + hex32(context().vector->select_result) +
      ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->select_result));
}

inline std::int32_t __stdcall record_bitblt(
    void* destination, std::int32_t destination_x,
    std::int32_t destination_y, std::int32_t width, std::int32_t height,
    void* source, std::int32_t source_x, std::int32_t source_y,
    std::uint32_t raster_operation) noexcept {
  context().trace += "bitblt=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(destination))) + ':' +
      hex32(static_cast<std::uint32_t>(destination_x)) + ':' +
      hex32(static_cast<std::uint32_t>(destination_y)) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(source))) + ':' +
      hex32(static_cast<std::uint32_t>(source_x)) + ':' +
      hex32(static_cast<std::uint32_t>(source_y)) + ':' +
      hex32(raster_operation) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->bitblt_result)) +
      ';';
  return context().vector->bitblt_result;
}

inline std::string run(Vector vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  caocao::native::reset_window_paint_tiled_state();
  caocao::native::set_window_paint_selector_state(vector.selector_state);
  if (vector.existing_dc != 0U) {
    caocao::native::set_window_paint_compatible_dc(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            vector.existing_dc)));
  }
  auto& dependencies = caocao::native::window_paint_tiled_dependencies();
  dependencies.prepare_resource = &record_prepare;
  dependencies.create_compatible_dc = &record_create_dc;
  dependencies.select_object = &record_select;
  dependencies.bit_blt = &record_bitblt;

  auto* const resource = resource_pointer(vector.resource);
  store_field(resource, 0x20U, static_cast<std::uintptr_t>(
      vector.bitmap));
  store_field(resource, 0x24U, vector.tile_width);
  store_field(resource, 0x28U, vector.tile_height);
  store_field(resource, 0x2cU, vector.cache_mode);
  store_field(resource, 0x30U, vector.palette_state);
  auto* const point = vector.point_valid ? vector.point.data() : nullptr;
  const auto result = caocao::native::draw_tiled_background_40ad27(
      resource,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.dc)),
      vector.color, vector.rectangle.data(), point, vector.mode);
  return "name=" + vector.name + " result=" + hex32(result) +
      " selector=" + hex32(
          caocao::native::window_paint_selector_state()) +
      " dc=" + hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(
              caocao::native::window_paint_compatible_dc()))) +
      " trace=" + current.trace;
}

}  // namespace window_paint_tiled_test_support
