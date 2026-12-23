#pragma once

#include <caocao/native/status_record_cursor_selection.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace status_record_cursor_selection_test_support {

struct Vector {
  std::string name;
  std::uint32_t time;
  std::uint16_t cursor_x;
  std::uint16_t cursor_y;
  std::uint32_t gate;
  std::uint16_t count;
  std::uint16_t status[3];
  std::uint16_t x[3];
  std::uint16_t y[3];
  std::uint16_t lookup;
  std::uint32_t source;
};

struct Context {
  const Vector* vector = nullptr;
  std::uint32_t stored_time = 0U;
  std::uint32_t stored_source = 0xffffffffU;
  std::uint16_t stored_cursor = 0U;
  std::uint32_t count_reads = 0U;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint64_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << static_cast<std::uint32_t>(value);
  return stream.str();
}

inline std::string hex16(std::uint16_t value) {
  return hex32(value).substr(4U);
}

inline std::uint32_t hex_value(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0U;
    while (true) {
      const auto separator = line.find('\t', start);
      fields.push_back(line.substr(start, separator - start));
      if (separator == std::string::npos) break;
      start = separator + 1U;
    }
    if (fields.size() != 19U) return {};
    Vector value{};
    value.name = fields[0];
    value.time = hex_value(fields[1]);
    value.cursor_x = static_cast<std::uint16_t>(hex_value(fields[2]));
    value.cursor_y = static_cast<std::uint16_t>(hex_value(fields[3]));
    value.gate = hex_value(fields[4]);
    value.count = static_cast<std::uint16_t>(hex_value(fields[5]));
    for (std::size_t index = 0; index < 3U; ++index) {
      value.status[index] = static_cast<std::uint16_t>(
          hex_value(fields[6U + index * 3U]));
      value.x[index] = static_cast<std::uint16_t>(
          hex_value(fields[7U + index * 3U]));
      value.y[index] = static_cast<std::uint16_t>(
          hex_value(fields[8U + index * 3U]));
    }
    value.lookup = static_cast<std::uint16_t>(hex_value(fields[15]));
    value.source = hex_value(fields[16]);
    // Fields 17 and 18 reserve a stable schema for future record variants.
    result.push_back(value);
  }
  return result;
}

inline std::uint32_t __cdecl read_time() noexcept {
  context().trace += "time;";
  return context().vector->time;
}

inline void __cdecl store_time(std::uint32_t value) noexcept {
  auto& current = context();
  current.stored_time = value;
}

inline std::uint16_t __fastcall read_cursor_x(
    const void*, void*) noexcept {
  context().trace += "cursor-x;";
  return context().vector->cursor_x;
}

inline std::uint16_t __fastcall read_cursor_y(
    const void*, void*) noexcept {
  context().trace += "cursor-y;";
  return context().vector->cursor_y;
}

inline std::uint32_t __cdecl scene_gate_is_zero() noexcept {
  context().trace += "gate;";
  return context().vector->gate;
}

inline std::uint16_t __cdecl read_record_count() noexcept {
  auto& current = context();
  current.count_reads += 1U;
  return current.vector->count;
}

inline std::uint16_t record_index(const void* record) noexcept {
  return static_cast<std::uint16_t>(
      (reinterpret_cast<std::uintptr_t>(record) - 0x00200000U) >> 6U);
}

inline void* __cdecl resolve_selected_record(std::uint16_t index) noexcept {
  if (index == 0U || index > 3U) return nullptr;
  const auto address = 0x00200000U + static_cast<std::uint32_t>(index) * 0x40U;
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(address));
}

inline std::uint16_t __fastcall read_record_flag(
    const void* record, void*) noexcept {
  const auto index = record_index(record);
  const auto value = static_cast<std::uint16_t>(0x8000U | index);
  context().trace += "flag=" + hex16(index) + ':' + hex16(value) + ';';
  return value;
}

inline std::uint16_t __fastcall read_record_status(
    const void* record, void*) noexcept {
  const auto index = record_index(record);
  const auto value = context().vector->status[index - 1U];
  context().trace += "status=" + hex16(index) + ':' + hex16(value) + ';';
  return value;
}

inline std::uint32_t __cdecl classify_status(std::uint16_t value) noexcept {
  const auto result = static_cast<std::uint32_t>(value & 0xf000U);
  context().trace += "classify=" + hex16(value) + ':' + hex16(result) + ';';
  return result;
}

inline void __fastcall read_coordinates(
    const void* record, void*, std::uint16_t* x,
    std::uint16_t* y) noexcept {
  const auto index = record_index(record);
  *x = context().vector->x[index - 1U];
  *y = context().vector->y[index - 1U];
  context().trace += "coordinates=" + hex16(index) + ':' +
                     hex16(*x) + ':' + hex16(*y) + ';';
}

inline std::uint16_t __cdecl lookup_status_record(
    std::int16_t identifier) noexcept {
  const auto value = context().vector->lookup;
  context().trace += "lookup=" +
                     hex16(static_cast<std::uint16_t>(identifier)) + ':' +
                     hex16(value) + ';';
  return value;
}

inline std::uint32_t __cdecl release_status_source(
    std::uint16_t identifier) noexcept {
  const auto value = context().vector->source;
  context().trace += "release=" + hex16(identifier) + ':' +
                     hex32(value) + ';';
  return value;
}

inline void __cdecl store_cursor_record(std::uint16_t index) noexcept {
  auto& current = context();
  current.stored_cursor = index;
}

inline void __cdecl store_resource_source(std::uint32_t source) noexcept {
  auto& current = context();
  current.stored_source = source;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.stored_time = 0U;
  current.stored_source = 0xffffffffU;
  current.stored_cursor = 0U;
  current.count_reads = 0U;
  current.trace.clear();

  status_record_cursor_selection_dependencies() = {
      &read_time,
      &store_time,
      &read_cursor_x,
      &read_cursor_y,
      &scene_gate_is_zero,
      &read_record_count,
      &resolve_selected_record,
      &read_record_flag,
      &read_record_status,
      &classify_status,
      &read_coordinates,
      &lookup_status_record,
      &release_status_source,
      &store_cursor_record,
      &store_resource_source,
  };
  refresh_status_record_under_cursor();
  reset_status_record_cursor_selection_dependencies();

  return vector.name + '|' + current.trace + "state=" +
         hex32(current.stored_time) + ':' +
         hex32(current.stored_source) + ':' +
         hex16(current.stored_cursor) + ';';
}

}  // namespace status_record_cursor_selection_test_support
