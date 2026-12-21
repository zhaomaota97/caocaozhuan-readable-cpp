#pragma once

#include <caocao/native/map_region_helpers.hpp>

#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace map_region_helpers_test_support {

struct Vector {
  std::string name;
  std::string operation;
  std::uint8_t initial_marker{};
  std::uint8_t marker{};
  std::uint32_t x{};
  std::uint32_t y{};
  std::uint8_t mode{};
  std::uint8_t selected_x{};
  std::uint8_t selected_y{};
  std::uint8_t overlay{};
  std::uint8_t seed{};
};

struct Context {
  const Vector* vector{};
  std::string trace;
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

inline std::uint32_t parse_u32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::uint8_t parse_u8(const std::string& value) {
  return static_cast<std::uint8_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open map helper vectors");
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
    if (columns.size() != 11) throw std::runtime_error("bad helper vector");
    Vector value;
    value.name = columns[0];
    value.operation = columns[1];
    value.initial_marker = parse_u8(columns[2]);
    value.marker = parse_u8(columns[3]);
    value.x = parse_u32(columns[4]);
    value.y = parse_u32(columns[5]);
    value.mode = parse_u8(columns[6]);
    value.selected_x = parse_u8(columns[7]);
    value.selected_y = parse_u8(columns[8]);
    value.overlay = parse_u8(columns[9]);
    value.seed = parse_u8(columns[10]);
    result.push_back(value);
  }
  return result;
}

inline std::uint8_t filled_byte(std::uint32_t offset, std::uint32_t index) {
  return static_cast<std::uint8_t>(
      context().vector->seed + offset * 3U + index * 0x11U);
}

inline std::uintptr_t __fastcall lookup(
    void*, void*, std::uint32_t offset, std::uint32_t,
    std::uint32_t) noexcept {
  context().trace += "lookup=" + hex32(offset) + ';';
  std::vector<std::uint8_t> buffer(0x10000U);
  for (std::uint32_t index = 0; index < buffer.size(); ++index) {
    buffer[index] = filled_byte(offset, index);
  }
  context().buffers.push_back(std::move(buffer));
  return reinterpret_cast<std::uintptr_t>(context().buffers.back().data());
}

inline std::uint8_t __cdecl mode() noexcept {
  return context().vector->mode;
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

inline void __cdecl configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  context().trace += "configure=" + hex32(state) + ':' + hex32(color) +
      ':' + hex32(tail_color) + ';';
}

inline void __cdecl draw_marker_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  std::uint32_t sample = 0;
  std::memcpy(&sample, bitmap, sizeof(sample));
  context().trace += "marker-bitmap=" +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(width) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' + hex32(sample) + ';';
}

inline std::uint32_t checksum(const std::uint8_t* bytes,
                              std::size_t count) {
  std::uint32_t result = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    result ^= bytes[index];
    result *= 0x01000193U;
  }
  return result;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.buffers.clear();
  std::vector<std::uint8_t> object(0x1b90U);
  std::memset(object.data() + 0x126fU, 0xa5, 0x900U);
  object[0x54U] = vector.selected_x;
  object[0x55U] = vector.selected_y;
  object[0x61U] = vector.mode;
  object[0x6eU] = vector.initial_marker;

  caocao::native::map_marker_dependencies() = {
      &configure_surface, &draw_marker_bitmap};
  caocao::native::map_overlay_dependencies() = {&lookup, &mode, &draw_bitmap};
  std::uint32_t result = 0U;
  if (vector.operation == "marker") {
    caocao::native::draw_map_marker_451dbd(
        object.data(), nullptr, static_cast<std::int32_t>(vector.x),
        static_cast<std::int32_t>(vector.y), vector.marker);
  } else if (vector.operation == "selection") {
    result = caocao::native::select_map_cursor_451ecd(
        object.data(), nullptr, vector.x, vector.y);
  } else {
    caocao::native::draw_map_overlay_452744(
        static_cast<std::int32_t>(vector.x),
        static_cast<std::int32_t>(vector.y), vector.overlay);
  }
  caocao::native::reset_map_marker_dependencies();
  caocao::native::reset_map_overlay_dependencies();
  return "name=" + vector.name + " trace=" + current.trace +
      " marker=" + hex32(object[0x6eU]) +
      " pattern=" + hex32(checksum(object.data() + 0x126fU, 0x900U)) +
      " result=" + hex32(result);
}

}  // namespace map_region_helpers_test_support
