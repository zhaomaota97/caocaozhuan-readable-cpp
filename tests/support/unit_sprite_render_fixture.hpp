#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/unit_sprite_render.hpp>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <deque>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace unit_sprite_render_test_support {

struct Vector {
  std::string name;
  std::string operation;
  std::uint32_t unit_index{};
  std::int32_t x{};
  std::int32_t y{};
  std::uint32_t width{};
  std::uint32_t height{};
  std::uint8_t mode{};
  std::uint8_t record_0d{};
  std::uint8_t record_1e{};
  std::uint8_t record_0f{};
  std::uint32_t field_10{};
  std::uint8_t action{};
  std::uint32_t unit_class{};
  std::uint32_t predicate{};
  std::uint8_t seed{};
};

struct Context {
  const Vector* vector{};
  std::string trace;
  std::deque<std::vector<std::uint8_t>> buffers;
  std::vector<std::uint8_t> pixels;
  std::vector<std::uint8_t> record;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8)
         << static_cast<std::uint32_t>(value);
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
  if (!stream) throw std::runtime_error("cannot open unit sprite vectors");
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
    if (columns.size() != 16) {
      throw std::runtime_error("bad unit sprite vector");
    }
    Vector value;
    value.name = columns[0];
    value.operation = columns[1];
    value.unit_index = parse_u32(columns[2]);
    value.x = static_cast<std::int32_t>(parse_u32(columns[3]));
    value.y = static_cast<std::int32_t>(parse_u32(columns[4]));
    value.width = parse_u32(columns[5]);
    value.height = parse_u32(columns[6]);
    value.mode = parse_u8(columns[7]);
    value.record_0d = parse_u8(columns[8]);
    value.record_1e = parse_u8(columns[9]);
    value.record_0f = parse_u8(columns[10]);
    value.field_10 = parse_u32(columns[11]);
    value.action = parse_u8(columns[12]);
    value.unit_class = parse_u32(columns[13]);
    value.predicate = parse_u32(columns[14]);
    value.seed = parse_u8(columns[15]);
    result.push_back(value);
  }
  return result;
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

inline std::uint8_t filled_byte(std::uint32_t offset,
                                std::uint32_t index) {
  return static_cast<std::uint8_t>(
      context().vector->seed + offset * 3U + index * 0x11U);
}

inline std::uint32_t __fastcall block_mask(
    const void*, void*, std::uint32_t mask) noexcept {
  context().trace += "mask=" + hex32(mask) + ';';
  const auto byte = context().vector->record_0d;
  return (byte & mask) == mask ? 1U : 0U;
}

inline std::uint32_t __fastcall predicate(
    const void*, void*) noexcept {
  context().trace += "predicate;";
  return context().vector->predicate;
}

inline std::uint32_t __cdecl unit_class(
    std::uint32_t index) noexcept {
  context().trace += "class=" + hex32(index) + ';';
  return context().vector->unit_class;
}

inline std::uint8_t __cdecl mode() noexcept {
  return context().vector->mode;
}

inline std::uint32_t __fastcall record_mask(
    const void*, void*, std::uint32_t mask) noexcept {
  return context().vector->record_1e & mask;
}

inline std::uintptr_t __fastcall lookup(
    void*, void*, std::uint32_t offset, std::uint32_t,
    std::uint32_t) noexcept {
  auto& current = context();
  auto& buffer = current.buffers.emplace_back(0x10000U);
  for (std::uint32_t index = 0; index < buffer.size(); ++index) {
    buffer[index] = filled_byte(offset, index);
  }
  current.trace += "lookup=" + hex32(offset) + ':' +
      hex32(checksum(buffer.data(), 0x20U)) + ';';
  return reinterpret_cast<std::uintptr_t>(buffer.data());
}

inline std::uintptr_t __fastcall record_coordinates(
    const void* record, void*) noexcept {
  (void)record;
  return reinterpret_cast<std::uintptr_t>(context().record.data() + 6U);
}

inline std::uint8_t __cdecl action_code(
    const std::uint8_t*) noexcept {
  context().trace += "action;";
  return context().vector->action;
}

inline std::uint8_t __cdecl class_byte(const void*) noexcept {
  context().trace += "class-byte;";
  return context().vector->record_0f;
}

inline void __cdecl copy(const void* source, void* destination,
                         std::uint32_t bytes) noexcept {
  std::memmove(destination, source, bytes);
  context().trace += "copy=" + hex32(bytes) + ':' +
      hex32(checksum(static_cast<const std::uint8_t*>(destination), bytes)) +
      ';';
}

inline void __cdecl masked_copy(
    std::uint8_t* destination, const std::uint8_t* source,
    std::uint32_t width, std::uint32_t rows,
    std::uint32_t replacement) noexcept {
  const auto bytes = width * rows;
  for (std::uint32_t index = 0; index < bytes; ++index) {
    destination[index] = static_cast<std::uint8_t>(
        source[index] + replacement + index);
  }
  context().trace += "masked=" + hex32(width) + ':' + hex32(rows) + ':' +
      hex32(replacement) + ':' +
      hex32(checksum(destination, std::min<std::uint32_t>(bytes, 0x20U))) +
      ';';
}

inline void __cdecl reverse_rows(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) noexcept {
  const auto* input = reinterpret_cast<const std::uint8_t*>(source);
  auto* output = reinterpret_cast<std::uint8_t*>(destination);
  const auto row_bytes = static_cast<std::size_t>(width);
  for (std::int32_t row = 0; row < rows; ++row) {
    const auto target = static_cast<std::size_t>(rows - 1 - row) * row_bytes;
    std::memcpy(output + target, input +
                    static_cast<std::size_t>(row) * row_bytes, row_bytes);
  }
  context().trace += "reverse=" + hex32(width) + ':' + hex32(rows) + ':' +
      hex32(checksum(output, row_bytes * static_cast<std::size_t>(rows))) +
      ';';
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t state) noexcept {
  context().trace += "bitmap=" + hex32(x) + ':' + hex32(y) + ':' +
      hex32(width) + ':' + hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(state) + ':' +
      hex32(checksum(bitmap,
                     std::min<std::uint32_t>(width *
                         static_cast<std::uint32_t>(height), 0x900U))) +
      ';';
}

inline std::uint32_t __fastcall record_field(
    const void*, void*) noexcept {
  context().trace += "field;";
  return context().vector->field_10;
}

inline void __cdecl tint(std::uint8_t* pixels, std::int32_t width,
                         std::int32_t height,
                         std::uint8_t shade) noexcept {
  const auto bytes = static_cast<std::size_t>(width * height);
  context().trace += "tint=" + hex32(width) + ':' + hex32(height) + ':' +
      hex32(shade) + ':' + hex32(checksum(pixels, bytes)) + ';';
  for (std::size_t index = 0; index < bytes; ++index) {
    pixels[index] = static_cast<std::uint8_t>(pixels[index] + shade + index);
  }
}

inline void __cdecl adjust(std::uint8_t* pixels, std::int32_t width,
                           std::int32_t height, std::uint8_t blue,
                           std::uint8_t green,
                           std::uint8_t red) noexcept {
  const auto bytes = static_cast<std::size_t>(width * height);
  context().trace += "adjust=" + hex32(width) + ':' + hex32(height) + ':' +
      hex32(blue) + ':' + hex32(green) + ':' + hex32(red) + ':' +
      hex32(checksum(pixels, bytes)) + ';';
  for (std::size_t index = 0; index < bytes; ++index) {
    pixels[index] = static_cast<std::uint8_t>(
        pixels[index] + blue + green + red + index);
  }
}

inline std::uintptr_t __cdecl select_sprite(
    std::uint32_t unit_index) noexcept {
  context().trace += "select=" + hex32(unit_index) + ';';
  auto& buffer = context().buffers.emplace_back(0x10000U);
  for (std::uint32_t index = 0; index < 0x900U; ++index) {
    buffer[index] = static_cast<std::uint8_t>(
        context().vector->seed + unit_index * 7U + index * 0x13U);
  }
  return reinterpret_cast<std::uintptr_t>(buffer.data());
}

inline std::uint8_t* __cdecl unit_record(
    std::uint32_t unit_index) noexcept {
  (void)unit_index;
  return context().record.data();
}

inline void __cdecl render_image(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_index,
    const std::uint8_t* pixels) noexcept {
  context().trace += "image=" + hex32(x) + ':' + hex32(y) + ':' +
      hex32(width) + ':' + hex32(height) + ':' + hex32(unit_index) + ':' +
      hex32(checksum(pixels, width * height)) + ';';
}

inline void seed_record(const Vector& vector) {
  auto& record = context().record;
  record.assign(0x24U, 0U);
  record[0x0dU] = vector.record_0d;
  record[0x1eU] = vector.record_1e;
  record[0x0fU] = vector.record_0f;
  record[0x10U] = static_cast<std::uint8_t>(vector.field_10);
  record[0x06U] = 0x12;
  record[0x07U] = 0x34;
  auto* native_record =
      caocao::native::differential_unit_record_4b2c50(vector.unit_index);
  std::memcpy(native_record, record.data(), record.size());
}

inline void configure_dependencies() {
  using namespace caocao::native;
  unit_sprite_selection_dependencies() = {
      &block_mask, &predicate, &unit_class, &mode, &record_mask, &lookup};
  unit_image_render_dependencies() = {
      &record_coordinates, &action_code, &class_byte, &mode, &lookup,
      &copy, &masked_copy, &reverse_rows, &draw_bitmap};
  map_unit_draw_dependencies() = {
      &caocao::native::select_unit_sprite_43e572, &unit_record, &copy,
      &block_mask, &record_field, &tint, &record_mask, &mode, &adjust,
      &caocao::native::render_unit_image_45137c, &lookup, &draw_bitmap};
}

inline void reset_dependencies() {
  caocao::native::reset_unit_sprite_selection_dependencies();
  caocao::native::reset_unit_image_render_dependencies();
  caocao::native::reset_map_unit_draw_dependencies();
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.buffers.clear();
  current.pixels.resize(std::max<std::uint32_t>(vector.width * vector.height,
                                               0x1000U));
  for (std::size_t index = 0; index < current.pixels.size(); ++index) {
    current.pixels[index] = static_cast<std::uint8_t>(
        vector.seed + index * 0x1dU);
  }
  seed_record(vector);
  configure_dependencies();

  std::uint32_t result = 0U;
  if (vector.operation == "select") {
    const auto pointer =
        caocao::native::select_unit_sprite_43e572(vector.unit_index);
    result = checksum(reinterpret_cast<const std::uint8_t*>(pointer), 0x20U);
  } else if (vector.operation == "render") {
    caocao::native::render_unit_image_45137c(
        vector.x, vector.y, vector.width, vector.height, vector.unit_index,
        current.pixels.data());
  } else if (vector.operation == "draw") {
    caocao::native::draw_map_unit_43eb1f(
        vector.x, vector.y, vector.unit_index);
  } else {
    throw std::runtime_error("unknown unit sprite operation");
  }
  reset_dependencies();
  return "name=" + vector.name + " trace=" + current.trace +
      " result=" + hex32(result);
}

}  // namespace unit_sprite_render_test_support
