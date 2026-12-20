#pragma once

#include <caocao/native/palette_blend.hpp>
#include <caocao/native/window_palette.hpp>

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

namespace window_palette_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t holder = 0;
  std::uint32_t dc = 0;
  std::int32_t foreground = 0;
  std::uint32_t swap_previous = 0;
  std::uint32_t allocation_success = 0;
  std::int32_t depth = 0;
  std::uint32_t create_result = 0;
  std::uint32_t ensure_result = 0;
  std::uint32_t select_result = 0;
  std::uint32_t realize_result = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::uint32_t holder = 0;
  std::array<std::uint8_t, 0x404> palette_buffer{};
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

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open palette vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("palette vector file is empty");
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
    if (columns.size() != 12U) {
      throw std::runtime_error("palette vector has " +
                               std::to_string(columns.size()) +
                               " columns, expected 12");
    }
    Vector vector;
    vector.name = columns[0];
    vector.operation = parse_hex(columns[1]);
    vector.holder = parse_hex(columns[2]);
    vector.dc = parse_hex(columns[3]);
    vector.foreground = parse_i32(columns[4]);
    vector.swap_previous = parse_hex(columns[5]);
    vector.allocation_success = parse_hex(columns[6]);
    vector.depth = parse_i32(columns[7]);
    vector.create_result = parse_hex(columns[8]);
    vector.ensure_result = parse_hex(columns[9]);
    vector.select_result = parse_hex(columns[10]);
    vector.realize_result = parse_hex(columns[11]);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("palette vectors are empty");
  return vectors;
}

inline std::uint32_t checksum(
    const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash ^= bytes[index];
    hash *= 0x01000193U;
  }
  return hash;
}

inline void record_delete(void* holder) {
  context().trace += "delete=<holder>;";
  *static_cast<std::uint32_t*>(holder) = 0;
}

inline std::uint32_t record_swap(std::uint32_t value) {
  const auto previous = context().vector->swap_previous;
  context().trace += "swap=" + hex32(value) + ':' + hex32(previous) + ';';
  return previous;
}

inline std::uint32_t record_allocate(std::uint32_t size) {
  context().trace += "alloc=" + hex32(size) + ':' +
      hex32(context().vector->allocation_success) + ';';
  return context().vector->allocation_success != 0U
             ? static_cast<std::uint32_t>(
                   reinterpret_cast<std::uintptr_t>(
                       context().palette_buffer.data()))
             : 0U;
}

inline void record_free(std::uint32_t block) {
  const auto buffer = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(context().palette_buffer.data()));
  context().trace += "free=" +
      (block == buffer ? std::string("<buffer>") : hex32(block)) + ';';
}

inline std::int32_t record_depth(void* device_context) {
  context().trace += "depth=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->depth)) + ';';
  return context().vector->depth;
}

inline void* __stdcall record_create(const void* log_palette) {
  const auto* bytes = static_cast<const std::uint8_t*>(log_palette);
  context().trace += "create=" + hex32(checksum(bytes, 0x404U)) + ':' +
      hex32(context().vector->create_result) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->create_result));
}

inline std::uint32_t record_prepare(void* holder) {
  context().trace += "prepare=<holder>:" +
      hex32(context().vector->ensure_result) + ';';
  *static_cast<std::uint32_t*>(holder) = context().vector->ensure_result;
  return context().vector->ensure_result;
}

inline void* __stdcall record_select(
    void* dc, void* palette, std::int32_t foreground) {
  context().trace += "select=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(dc))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(palette))) + ':' +
      hex32(static_cast<std::uint32_t>(foreground)) + ':' +
      hex32(context().vector->select_result) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->select_result));
}

inline std::uint32_t __stdcall record_realize(void* dc) {
  context().trace += "realize=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(dc))) + ':' +
      hex32(context().vector->realize_result) + ';';
  return context().vector->realize_result;
}

inline void initialize_palette() {
  auto& state = caocao::native::palette_blend_state();
  for (std::size_t index = 0; index < 0x100U; ++index) {
    for (std::size_t channel = 0; channel < 3U; ++channel) {
      state.palette_497770[index * 3U + channel] =
          static_cast<std::uint8_t>(index + channel * 0x55U);
    }
  }
}

inline std::string run(Vector vector) {
  auto& current = context();
  current.vector = &vector;
  current.holder = vector.holder;
  current.palette_buffer.fill(0);
  current.trace.clear();

  caocao::native::reset_window_palette_state();
  initialize_palette();
  auto& dependencies = caocao::native::window_palette_dependencies();
  dependencies.prepare_palette = &record_prepare;
  dependencies.delete_palette = &record_delete;
  dependencies.swap_heap_retry = &record_swap;
  dependencies.allocate = &record_allocate;
  dependencies.free = &record_free;
  dependencies.display_depth = &record_depth;
  dependencies.create_palette = &record_create;
  dependencies.select_palette = &record_select;
  dependencies.realize_palette = &record_realize;

  std::uint32_t result = 0;
  if (vector.operation == 0x0040b3acU) {
    result = caocao::native::prepare_palette_40b3ac(&current.holder);
  } else if (vector.operation == 0x0040b540U) {
    caocao::native::select_palette_40b540(
        &current.holder,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.dc)),
        vector.foreground);
  } else {
    throw std::runtime_error("unknown palette operation");
  }
  return "name=" + vector.name + " result=" + hex32(result) +
      " holder=" + hex32(current.holder) + " trace=" + current.trace;
}

}  // namespace window_palette_test_support
