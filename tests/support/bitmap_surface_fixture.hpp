#pragma once

#include <caocao/native/bitmap_surface.hpp>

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

namespace bitmap_surface_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t input_dc = 0;
  std::uint32_t header_present = 0;
  std::uint32_t bits_present = 0;
  std::uint32_t old_bitmap = 0;
  std::uint32_t display_dc = 0;
  std::uint32_t depth = 0;
  std::uint32_t header_depth = 0;
  std::uint32_t create_result = 0;
  std::uint32_t rebuild_result = 0;
  std::uint8_t object_seed = 0;
};

struct Context {
  const Vector* vector = nullptr;
  void* surface = nullptr;
  void* header = nullptr;
  void* bits = nullptr;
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

inline std::uint32_t raw(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline void* pointer(std::uint32_t value) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

inline std::uint8_t* bytes(void* object, std::size_t offset = 0) noexcept {
  return static_cast<std::uint8_t*>(object) + offset;
}

inline void store_pointer(void* object, std::size_t offset, void* value) noexcept {
  std::memcpy(bytes(object, offset), &value, sizeof(value));
}

inline void* load_pointer(const void* object, std::size_t offset) noexcept {
  void* value = nullptr;
  std::memcpy(&value, bytes(const_cast<void*>(object), offset), sizeof(value));
  return value;
}

inline void* __cdecl record_create_display_dc() noexcept {
  context().trace += "createdc;";
  return pointer(context().vector->display_dc);
}

inline std::int32_t __stdcall record_delete_display_dc(void* dc) noexcept {
  context().trace += "deletedc=" + hex32(raw(dc)) + ';';
  return 1;
}

inline std::int32_t __stdcall record_get_device_caps(
    void* dc, std::int32_t index) noexcept {
  const char* const prefix =
      context().vector->operation == 0x40a51cU ? "depth4096a0=" : "caps=";
  context().trace += prefix + hex32(raw(dc));
  if (context().vector->operation != 0x40a51cU) {
    context().trace += ':' + std::to_string(index);
  }
  context().trace += ';';
  return static_cast<std::int32_t>(context().vector->depth);
}

inline std::int32_t __stdcall record_delete_object(void* object) noexcept {
  context().trace += "delete=" + hex32(raw(object)) + ';';
  return 1;
}

inline void* __stdcall record_create_dib_bitmap(
    void* dc, const void* header, std::uint32_t init, const void* bits,
    const void* info, std::uint32_t usage) noexcept {
  context().trace += "createdib=" + hex32(raw(dc)) + ':' +
                     std::to_string(init) + ':' +
                     std::to_string(header == context().header ? 1 : 0) + ':' +
                     std::to_string(context().vector->bits_present) + ':' +
                     std::to_string(info == context().header ? 1 : 0) + ':' +
                     std::to_string(usage) + ';';
  return pointer(context().vector->create_result);
}

inline void __cdecl record_rebuild_surface(void* surface) noexcept {
  context().trace += "rebuild=" + hex32(raw(load_pointer(surface, 0x10U))) +
                     ';';
  store_pointer(surface, 0x10U, pointer(context().vector->rebuild_result));
}

inline void* __cdecl record_initialize_surface(
    void* surface, void*) noexcept {
  context().trace += "init=" + hex32(raw(load_pointer(surface, 0x10U))) + ';';
  store_pointer(surface, 0x10U, pointer(context().vector->create_result));
  return pointer(context().vector->create_result);
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open bitmap surface vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("bitmap surface vector file has no header");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 12U) {
      throw std::runtime_error("malformed bitmap surface vector row");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(std::stoul(fields[index], nullptr, 16));
    };
    Vector vector;
    vector.name = fields[0];
    vector.operation = number(1);
    vector.input_dc = number(2);
    vector.header_present = number(3);
    vector.bits_present = number(4);
    vector.old_bitmap = number(5);
    vector.display_dc = number(6);
    vector.depth = number(7);
    vector.header_depth = number(8);
    vector.create_result = number(9);
    vector.rebuild_result = number(10);
    vector.object_seed = static_cast<std::uint8_t>(number(11));
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t crc32(const std::uint8_t* data, std::size_t size) {
  std::uint32_t crc = 0xffffffffU;
  const bool header_present = load_pointer(data, 0) != nullptr;
  const bool bits_present = load_pointer(data, 4) != nullptr;
  for (std::size_t index = 0; index < size; ++index) {
    const auto byte = index < 8U
                          ? ((index == 0U && header_present) ||
                             (index == 4U && bits_present) ? 1U : 0U)
                          : data[index];
    crc ^= byte;
    for (int bit = 0; bit < 8; ++bit) {
      crc = (crc >> 1U) ^ (0xedb88320U & (0U - (crc & 1U)));
    }
  }
  return ~crc;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  std::array<std::uint8_t, 0x40> header{};
  std::array<std::uint8_t, 0x20> surface{};
  for (std::size_t index = 0; index < header.size(); ++index) {
    header[index] = static_cast<std::uint8_t>(
        vector.object_seed + index * 7U + 3U);
  }
  const auto native_depth = static_cast<std::uint16_t>(vector.header_depth);
  std::memcpy(header.data() + 0x0eU, &native_depth, sizeof(native_depth));
  for (std::size_t index = 0; index < surface.size(); ++index) {
    surface[index] = static_cast<std::uint8_t>(
        vector.object_seed + index * 13U + 7U);
  }

  auto& current = context();
  current.vector = &vector;
  current.surface = surface.data();
  current.header = vector.header_present != 0 ? header.data() : nullptr;
  current.bits = vector.bits_present != 0 ? pointer(0x65000000U) : nullptr;
  current.trace.clear();
  store_pointer(surface.data(), 0, current.header);
  store_pointer(surface.data(), 4, current.bits);
  store_pointer(surface.data(), 0x10U, pointer(vector.old_bitmap));

  reset_bitmap_surface_dependencies();
  bitmap_surface_dependencies() = {
      &record_delete_object,
      &record_create_dib_bitmap,
      &record_create_display_dc,
      &record_delete_display_dc,
      &record_get_device_caps,
      &record_rebuild_surface,
      &record_initialize_surface,
  };

  std::uint32_t result = 0;
  if (vector.operation == 0x4096a0U) {
    result = static_cast<std::uint32_t>(display_bit_depth_4096a0(
        vector.input_dc == 0U ? nullptr : pointer(vector.input_dc)));
  } else if (vector.operation == 0x409b08U) {
    result = raw(initialize_surface_bitmap_409b08(
        surface.data(),
        vector.input_dc == 0U ? nullptr : pointer(vector.input_dc)));
  } else if (vector.operation == 0x40a51cU) {
    result = raw(refresh_surface_bitmap_40a51c(surface.data()));
  } else {
    throw std::runtime_error("unknown bitmap surface operation");
  }
  reset_bitmap_surface_dependencies();

  return "name=" + vector.name + " trace=" + current.trace +
         " result=" + hex32(result) + " object=" +
         hex32(crc32(surface.data(), surface.size()));
}

}  // namespace bitmap_surface_test_support
