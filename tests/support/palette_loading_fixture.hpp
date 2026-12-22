#pragma once

#include <caocao/native/palette_blend.hpp>
#include <caocao/native/palette_loading.hpp>

#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace palette_loading_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t index = 0;
  std::uint8_t resource_mode = 0;
  std::uint8_t open_success = 0;
  std::uint8_t close_success = 0;
  std::uint8_t palette_seed = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::uint8_t* palette = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint8_t generated_byte(
    std::uint8_t seed, std::size_t index, std::uint32_t stride,
    std::uint32_t addend) noexcept {
  return static_cast<std::uint8_t>(
      static_cast<std::uint32_t>(seed) + index * stride + addend);
}

inline void fill_bytes(
    std::uint8_t* bytes, std::size_t size, std::uint8_t seed,
    std::uint32_t stride, std::uint32_t addend) noexcept {
  for (std::size_t index = 0; index < size; ++index) {
    bytes[index] = generated_byte(seed, index, stride, addend);
  }
}

inline std::uint32_t load_u32(const void* bytes) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, bytes, sizeof(value));
  return value;
}

inline void store_u32(void* bytes, std::uint32_t value) noexcept {
  std::memcpy(bytes, &value, sizeof(value));
}

inline std::uint32_t crc32(
    const std::uint8_t* bytes, std::size_t size) noexcept {
  auto crc = std::uint32_t{0xffffffffU};
  for (std::size_t index = 0; index < size; ++index) {
    crc ^= bytes[index];
    for (int bit = 0; bit < 8; ++bit) {
      crc = (crc >> 1U) ^ (0xedb88320U & (0U - (crc & 1U)));
    }
  }
  return ~crc;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

struct Callbacks {
  static void* __fastcall reset_resource(void* resource) noexcept {
    auto& current = context();
    current.trace += "reset;";
    store_u32(resource, 0);
    return resource;
  }

  static void __cdecl set_surface_mode(std::uint32_t mode) noexcept {
    context().trace += "mode=" + hex32(mode) + ';';
  }

  static bool __fastcall open_resource(
      void* resource, void*, const char* path) noexcept {
    auto& current = context();
    current.trace += "open=";
    current.trace += path;
    current.trace += ';';
    if (current.vector->open_success != 0) {
      store_u32(resource, 0x12345678U);
    }
    return current.vector->open_success != 0;
  }

  static std::uint32_t __fastcall decode_resource(
      void* resource, void*, std::int32_t index,
      std::uint8_t* output) noexcept {
    auto& current = context();
    const auto offset = output - current.palette;
    current.trace += "decode=" + hex32(
        static_cast<std::uint32_t>(index)) + ':' + hex32(
            static_cast<std::uint32_t>(offset)) + ':' +
        hex32(load_u32(resource)) + ';';
    fill_bytes(output, 0x300U, current.vector->palette_seed, 13U, 29U);
    return 0x300U;
  }

  static std::uint32_t __fastcall close_resource(
      std::uint32_t* handle) noexcept {
    auto& current = context();
    const auto value = *handle;
    current.trace += "close=" + hex32(value) + ';';
    if (current.vector->close_success != 0) *handle = 0;
    return current.vector->close_success != 0 ? 1U : 0U;
  }

  static void __cdecl rebuild_reverse(
      const std::uint8_t* palette) noexcept {
    auto& current = context();
    current.trace += "rebuild=" + hex32(static_cast<std::uint32_t>(
        palette - current.palette)) + ';';
    caocao::native::rebuild_reverse_palette(palette);
  }

  static void __cdecl animate_palette(
      std::int32_t first, std::uint32_t count,
      const std::uint8_t* source) noexcept {
    auto& current = context();
    const auto offset = source - current.palette;
    current.trace += "animate=" + hex32(static_cast<std::uint32_t>(first)) +
        ':' + hex32(count) + ':' + hex32(
            static_cast<std::uint32_t>(offset)) + ';';
  }
};

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open palette loading vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("palette loading vector file has no header");
  }

  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 7U) {
      throw std::runtime_error("malformed palette loading vector row");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(std::stoul(fields[index], nullptr, 16));
    };
    Vector vector;
    vector.name = fields[0];
    vector.operation = number(1);
    vector.index = number(2);
    vector.resource_mode = static_cast<std::uint8_t>(number(3));
    vector.open_success = static_cast<std::uint8_t>(number(4));
    vector.close_success = static_cast<std::uint8_t>(number(5));
    vector.palette_seed = static_cast<std::uint8_t>(number(6));
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& state = palette_blend_state();
  reset_palette_blend_state();
  fill_bytes(state.palette_run.data(), state.palette_run.size(),
             vector.palette_seed, 7U, 3U);
  fill_bytes(state.lookup_blend_indexed_bitmap.data(), state.lookup_blend_indexed_bitmap.size(),
             vector.palette_seed, 37U, 11U);

  auto& current = context();
  current.vector = &vector;
  current.palette = state.palette_run.data();
  current.trace.clear();
  reset_palette_load_dependencies();
  palette_load_dependencies() = {
      &Callbacks::reset_resource,
      &Callbacks::set_surface_mode,
      &Callbacks::open_resource,
      &Callbacks::decode_resource,
      &Callbacks::close_resource,
      &Callbacks::rebuild_reverse,
      &Callbacks::animate_palette,
  };

  if (vector.operation == 0x41e050U) {
    load_palette_resource(vector.index, vector.resource_mode);
  } else if (vector.operation == 0x41e1f3U) {
    animate_loaded_palette();
  } else if (vector.operation == 0x41e1e9U) {
    refresh_loaded_palette();
  } else {
    throw std::runtime_error("unknown palette loading operation");
  }
  return "name=" + vector.name + " trace=" + current.trace +
         " palette=" + hex32(crc32(
             state.palette_run.data(), state.palette_run.size())) +
         " lookup=" + hex32(crc32(
             state.lookup_blend_indexed_bitmap.data(), state.lookup_blend_indexed_bitmap.size()));
}

}  // namespace palette_loading_test_support
