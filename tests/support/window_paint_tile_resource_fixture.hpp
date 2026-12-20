#pragma once

#include <caocao/native/window_paint_runtime.hpp>
#include <caocao/native/window_paint_tile_resource.hpp>
#include <caocao/native/window_paint_tiled.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_paint_tile_resource_test_support {

struct Vector {
  std::string name;
  std::uint32_t resource = 0;
  std::uint32_t dc = 0;
  std::uint32_t color = 0;
  std::int32_t mode = 0;
  std::uint32_t bitmap = 0;
  std::uint32_t stored_color = 0;
  std::uint32_t stored_mode = 0;
  std::uint32_t stored_selector = 0;
  std::uint8_t descriptor_seed = 0;
  std::int32_t width = 0;
  std::int32_t height = 0;
  std::int32_t triplets_result = 0;
  std::uint32_t selector_state = 0;
  std::uint32_t compatible_dc = 0;
  std::uint32_t lookup_result = 0;
  std::int32_t initialize_result = 0;
  std::int32_t shade_result = 0;
  std::uint8_t palette_fill = 0;
  std::uint32_t create_bitmap_result = 0;
  std::uint32_t select_result = 0;
  std::uint32_t brush_result = 0;
  std::int32_t fill_result = 0;
  std::int32_t render_result = 0;
  std::int32_t delete_result = 0;
};

struct Context {
  const Vector* vector = nullptr;
  void* resource = nullptr;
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
  if (pointer == context().resource) return "<resource>";
  return hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer)));
}

inline std::string resource_offset_text(const void* pointer) {
  const auto* byte = static_cast<const std::uint8_t*>(pointer);
  const auto* base = static_cast<const std::uint8_t*>(context().resource);
  if (byte >= base && byte < base + 0x540U) {
    return "<resource+" + hex32(static_cast<std::uint32_t>(byte - base)) +
           ">";
  }
  return pointer_text(pointer);
}

inline std::string rectangle_text(const std::int32_t* rectangle) {
  return hex32(static_cast<std::uint32_t>(rectangle[0])) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle[1])) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle[2])) + ':' +
         hex32(static_cast<std::uint32_t>(rectangle[3]));
}

inline void* resource_pointer(std::uint32_t value) {
  if (value == 0x004b6058U) {
    return caocao::native::window_paint_background_resource();
  }
  if (value == 0x004b6598U) {
    return caocao::native::window_paint_border_resource();
  }
  throw std::runtime_error("unknown tile resource");
}

template <typename Value>
void store_field(void* object, std::size_t offset, Value value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open tile-resource vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("tile-resource vector file is empty");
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
    if (columns.size() != 25U) {
      throw std::runtime_error("tile-resource vector has " +
                               std::to_string(columns.size()) +
                               " columns, expected 25");
    }
    Vector vector;
    vector.name = columns[0];
    vector.resource = parse_hex(columns[1]);
    vector.dc = parse_hex(columns[2]);
    vector.color = parse_hex(columns[3]);
    vector.mode = parse_i32(columns[4]);
    vector.bitmap = parse_hex(columns[5]);
    vector.stored_color = parse_hex(columns[6]);
    vector.stored_mode = parse_hex(columns[7]);
    vector.stored_selector = parse_hex(columns[8]);
    vector.descriptor_seed = static_cast<std::uint8_t>(parse_hex(columns[9]));
    vector.width = parse_i32(columns[10]);
    vector.height = parse_i32(columns[11]);
    vector.triplets_result = parse_i32(columns[12]);
    vector.selector_state = parse_hex(columns[13]);
    vector.compatible_dc = parse_hex(columns[14]);
    vector.lookup_result = parse_hex(columns[15]);
    vector.initialize_result = parse_i32(columns[16]);
    vector.shade_result = parse_i32(columns[17]);
    vector.palette_fill = static_cast<std::uint8_t>(parse_hex(columns[18]));
    vector.create_bitmap_result = parse_hex(columns[19]);
    vector.select_result = parse_hex(columns[20]);
    vector.brush_result = parse_hex(columns[21]);
    vector.fill_result = parse_i32(columns[22]);
    vector.render_result = parse_i32(columns[23]);
    vector.delete_result = parse_i32(columns[24]);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("tile-resource vectors are empty");
  return vectors;
}

inline std::int32_t record_triplets(void* object) {
  context().trace += "triplets=" + pointer_text(object) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->triplets_result)) +
      ';';
  return context().vector->triplets_result;
}

inline std::uint32_t record_lookup(
    void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) {
  context().trace += "lookup=<table>:" + hex32(offset) + ':' +
      hex32(first) + ':' + hex32(count) + ':' +
      hex32(context().vector->lookup_result) + ';';
  return context().vector->lookup_result;
}

inline std::int32_t record_initialize(
    void* surface, const void* source, std::uint32_t width,
    std::uint32_t height) {
  context().trace += "init=" + pointer_text(surface) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(source))) + ':' +
      hex32(width) + ':' + hex32(height) + ':' +
      hex32(static_cast<std::uint32_t>(
          context().vector->initialize_result)) + ';';
  return context().vector->initialize_result;
}

inline std::int32_t record_shade(
    void* surface, std::uint32_t color, std::int32_t mode) {
  context().trace += "shade=" + pointer_text(surface) + ':' +
      hex32(color) + ':' + hex32(static_cast<std::uint32_t>(mode)) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->shade_result)) +
      ';';
  return context().vector->shade_result;
}

inline void record_destroy(void* surface) {
  context().trace += "destroy=" + pointer_text(surface) + ';';
}

inline void record_palette(
    std::int32_t first, std::int32_t count, std::uint8_t* output) {
  context().trace += "palette=" + hex32(static_cast<std::uint32_t>(first)) +
      ':' + hex32(static_cast<std::uint32_t>(count)) + ':' +
      resource_offset_text(output) + ':' +
      hex32(context().vector->palette_fill) + ';';
  std::memset(output, context().vector->palette_fill,
              static_cast<std::size_t>(count) * 3U);
}

inline void* __stdcall record_create_bitmap(
    void* dc, std::int32_t width, std::int32_t height) {
  context().trace += "bitmap=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(dc))) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(context().vector->create_bitmap_result) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->create_bitmap_result));
}

inline void* __stdcall record_select(void* dc, void* object) {
  context().trace += "select=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(dc))) + ':' +
      pointer_text(object) + ':' + hex32(context().vector->select_result) +
      ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->select_result));
}

inline void* __stdcall record_brush(std::uint32_t color) {
  context().trace += "brush=" + hex32(color) + ':' +
      hex32(context().vector->brush_result) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->brush_result));
}

inline std::int32_t __stdcall record_fill(
    void* dc, const std::int32_t* rectangle, void* brush) {
  context().trace += "fill=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(dc))) + ':' +
      rectangle_text(rectangle) + ':' + pointer_text(brush) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->fill_result)) + ';';
  return context().vector->fill_result;
}

inline std::int32_t record_render(
    void* surface, void* dc, std::int32_t x, std::int32_t y,
    std::uint32_t mask_flag, std::uint32_t draw_flags) {
  context().trace += "render=" + pointer_text(surface) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(dc))) + ':' +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(mask_flag) + ':' +
      hex32(draw_flags) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->render_result)) +
      ';';
  return context().vector->render_result;
}

inline std::int32_t __stdcall record_delete(void* object) {
  context().trace += "delete=" + pointer_text(object) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->delete_result)) +
      ';';
  return context().vector->delete_result;
}

inline std::uint32_t descriptor_sum(const void* resource) {
  const auto* bytes = static_cast<const std::uint8_t*>(resource) + 0x34U;
  std::uint32_t total = 0;
  for (std::size_t index = 0; index < 0x48U * 3U; ++index) {
    total += bytes[index];
  }
  return total;
}

inline std::string run(Vector vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.resource = resource_pointer(vector.resource);
  std::memset(current.resource, 0, 0x540U);
  store_field(current.resource, 0x20U, vector.bitmap);
  store_field(current.resource, 0x1cU, vector.stored_color);
  store_field(current.resource, 0x2cU, vector.stored_mode);
  store_field(current.resource, 0x30U, vector.stored_selector);
  store_field(current.resource, 0x24U, vector.width);
  store_field(current.resource, 0x28U, vector.height);
  std::memset(static_cast<std::uint8_t*>(current.resource) + 0x34U,
              vector.descriptor_seed, 0x48U * 3U);

  caocao::native::reset_window_paint_tile_resource_state();
  caocao::native::reset_window_paint_tiled_state();
  caocao::native::set_window_paint_selector_state(vector.selector_state);
  caocao::native::set_window_paint_compatible_dc(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          vector.compatible_dc)));
  auto& dependencies =
      caocao::native::window_paint_tile_resource_dependencies();
  dependencies.triplets_differ = &record_triplets;
  dependencies.lookup_resource = &record_lookup;
  dependencies.initialize_surface = &record_initialize;
  dependencies.shade_palette = &record_shade;
  dependencies.destroy_surface = &record_destroy;
  dependencies.read_palette = &record_palette;
  dependencies.create_compatible_bitmap = &record_create_bitmap;
  dependencies.select_object = &record_select;
  dependencies.create_solid_brush = &record_brush;
  dependencies.fill_rect = &record_fill;
  dependencies.render_image_list = &record_render;
  dependencies.delete_object = &record_delete;

  const auto result = caocao::native::prepare_tile_resource_40a83b(
      current.resource,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.dc)),
      vector.color, vector.mode);
  const auto* bytes = static_cast<const std::uint8_t*>(current.resource);
  std::uint32_t bitmap = 0;
  std::uint32_t stored_color = 0;
  std::uint32_t stored_mode = 0;
  std::uint32_t stored_selector = 0;
  std::memcpy(&bitmap, bytes + 0x20U, sizeof(bitmap));
  std::memcpy(&stored_color, bytes + 0x1cU, sizeof(stored_color));
  std::memcpy(&stored_mode, bytes + 0x2cU, sizeof(stored_mode));
  std::memcpy(&stored_selector, bytes + 0x30U, sizeof(stored_selector));
  return "name=" + vector.name + " result=" + hex32(result) +
      " bitmap=" + hex32(bitmap) + " color=" + hex32(stored_color) +
      " mode=" + hex32(stored_mode) + " selector=" +
      hex32(stored_selector) + " descriptors=" +
      hex32(descriptor_sum(current.resource)) + " dc=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(
              caocao::native::window_paint_compatible_dc()))) +
      " trace=" + current.trace;
}

}  // namespace window_paint_tile_resource_test_support
