#pragma once

#include <caocao/native/map_region_render.hpp>

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace map_region_render_test_support {

struct Vector {
  std::string name;
  std::uint32_t camera_x{};
  std::uint32_t camera_y{};
  std::uint8_t region_x{};
  std::uint8_t region_y{};
  std::uint8_t region_width{};
  std::uint8_t region_height{};
  std::uint8_t map_width{};
  std::uint32_t object_64{};
  std::uint32_t object_68{};
  std::uint8_t visible_1b85{};
  std::uint8_t selection_mode{};
  std::uint8_t selection_x{};
  std::uint8_t selection_y{};
  std::uint8_t marker_6c{};
  std::uint8_t layer_6d{};
  std::uint32_t occupied_mask{};
  std::uint32_t selection_result{};
  std::uint8_t fixed_marker_value{};
  std::uint8_t marker_layer_value{};
  std::uint8_t overlay_layer_value{};
  std::uint8_t unit_index{};
  std::uint8_t seed{};
};

struct Context {
  const Vector* vector{};
  std::string trace;
  std::uint32_t occupancy_call{};
  std::vector<std::vector<std::uint8_t>> buffers;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t parse_hex_u32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::uint8_t parse_hex_u8(const std::string& value) {
  return static_cast<std::uint8_t>(std::stoul(value, nullptr, 16));
}

inline void store_u32(std::uint8_t* object, std::size_t offset,
                      std::uint32_t value) {
  std::memcpy(object + offset, &value, sizeof(value));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vector file");
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> result;
  std::string line;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> columns;
    std::istringstream row(line);
    std::string column;
    while (std::getline(row, column, '\t')) columns.push_back(column);
    if (columns.size() != 23) {
      throw std::runtime_error("invalid map-region vector column count");
    }
    Vector value;
    value.name = columns[0];
    value.camera_x = parse_hex_u32(columns[1]);
    value.camera_y = parse_hex_u32(columns[2]);
    value.region_x = parse_hex_u8(columns[3]);
    value.region_y = parse_hex_u8(columns[4]);
    value.region_width = parse_hex_u8(columns[5]);
    value.region_height = parse_hex_u8(columns[6]);
    value.map_width = parse_hex_u8(columns[7]);
    value.object_64 = parse_hex_u32(columns[8]);
    value.object_68 = parse_hex_u32(columns[9]);
    value.visible_1b85 = parse_hex_u8(columns[10]);
    value.selection_mode = parse_hex_u8(columns[11]);
    value.selection_x = parse_hex_u8(columns[12]);
    value.selection_y = parse_hex_u8(columns[13]);
    value.marker_6c = parse_hex_u8(columns[14]);
    value.layer_6d = parse_hex_u8(columns[15]);
    value.occupied_mask = parse_hex_u32(columns[16]);
    value.selection_result = parse_hex_u32(columns[17]);
    value.fixed_marker_value = parse_hex_u8(columns[18]);
    value.marker_layer_value = parse_hex_u8(columns[19]);
    value.overlay_layer_value = parse_hex_u8(columns[20]);
    value.unit_index = parse_hex_u8(columns[21]);
    value.seed = parse_hex_u8(columns[22]);
    result.push_back(value);
  }
  return result;
}

inline std::uint8_t filled_byte(char container, std::uint32_t offset,
                                std::uint32_t index) {
  const auto& value = *context().vector;
  if (container == 'L' && index >= 0xc80U && index < 0x12c0U) {
    return value.unit_index;
  }
  if (container == 'L' && index >= 0x12c0U && index < 0x1f40U) {
    return value.marker_layer_value;
  }
  if (container == 'L' && index >= 0x1f40U && index < 0x2340U) {
    return value.overlay_layer_value;
  }
  if (container == 'K') return value.fixed_marker_value;
  const auto base = static_cast<std::uint32_t>(value.seed) +
      (static_cast<std::uint32_t>(container) * 0x1dU) +
      offset * 3U + index * 0x11U;
  return static_cast<std::uint8_t>(base);
}

inline std::uintptr_t lookup(void*, char container, std::uint32_t offset) {
  context().trace += std::string("lookup=") + container + ':' + hex32(offset) + ';';
  std::vector<std::uint8_t> buffer(0x10000U);
  for (std::uint32_t index = 0; index < buffer.size(); ++index) {
    buffer[index] = filled_byte(container, offset, index);
  }
  context().buffers.push_back(std::move(buffer));
  return reinterpret_cast<std::uintptr_t>(context().buffers.back().data());
}

inline std::uintptr_t __fastcall lookup_entry(
    void* object, void*, std::uint32_t offset, std::uint32_t,
    std::uint32_t) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(object);
  char container = '?';
  if (address == 0x004ae4a8U) container = 'M';
  if (address == 0x004aeb38U) container = 'L';
  if (address == 0x004af4a8U) container = 'K';
  if (address == 0x004aeb50U) container = 'T';
  return lookup(object, container, offset);
}

inline std::uint8_t __cdecl map_width() noexcept {
  return context().vector->map_width;
}

inline void __cdecl retain() noexcept { context().trace += "retain;"; }
inline void __cdecl pump() noexcept { context().trace += "pump;"; }
inline void __cdecl release() noexcept { context().trace += "release;"; }

inline std::uint32_t __fastcall occupied(
    void*, void*, std::int32_t x, std::int32_t y) noexcept {
  const auto call = context().occupancy_call++;
  const auto result = (context().vector->occupied_mask >> call) & 1U;
  context().trace += "occupy=" + hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(result) + ';';
  return result;
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t state) noexcept {
  std::uint32_t sample = 0;
  std::memcpy(&sample, bitmap, sizeof(sample));
  context().trace += "bitmap=" + hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(width) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' + hex32(state) + ':' +
      hex32(sample) + ';';
}

inline void __fastcall marker(
    void*, void*, std::int32_t x, std::int32_t y,
    std::uint8_t value) noexcept {
  context().trace += "marker=" + hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(value) + ';';
}

inline std::uint32_t __fastcall selection(
    void*, void*, std::uint32_t x, std::uint32_t y) noexcept {
  context().trace += "selection=" + hex32(x) + ':' + hex32(y) + ';';
  return context().vector->selection_result;
}

inline void __cdecl overlay(
    std::int32_t x, std::int32_t y, std::uint8_t value) noexcept {
  context().trace += "overlay=" + hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(value) + ';';
}

inline void __cdecl unit(
    std::int32_t x, std::int32_t y, std::uint32_t index) noexcept {
  context().trace += "unit=" + hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(index) + ';';
}

inline void set_dependencies() {
  caocao::native::map_region_render_dependencies() = {
      &lookup_entry, &map_width, &retain, &pump, &occupied, &draw_bitmap,
      &marker, &selection, &overlay, &unit, &release};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.occupancy_call = 0U;
  current.buffers.clear();
  std::vector<std::uint8_t> object(0x1b90U);
  store_u32(object.data(), 0x04U, vector.camera_x);
  store_u32(object.data(), 0x08U, vector.camera_y);
  store_u32(object.data(), 0x3cU, 0x100U);
  store_u32(object.data(), 0x40U, 0x200U);
  store_u32(object.data(), 0x64U, vector.object_64);
  store_u32(object.data(), 0x68U, vector.object_68);
  object[0x54U] = vector.selection_x;
  object[0x55U] = vector.selection_y;
  object[0x61U] = vector.selection_mode;
  object[0x6cU] = vector.marker_6c;
  object[0x6dU] = vector.layer_6d;
  object[0x1b85U] = vector.visible_1b85;
  set_dependencies();
  caocao::native::render_map_region_45218f(
      object.data(), nullptr, vector.region_x, vector.region_y,
      vector.region_width, vector.region_height);
  caocao::native::reset_map_region_render_dependencies();
  return "name=" + vector.name + " trace=" + current.trace;
}

}  // namespace map_region_render_test_support
