#pragma once

#include <caocao/native/scene_layer_load.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_layer_load_test_support {

constexpr std::size_t kObjectSize = 0xA00U;
constexpr std::size_t kTableOffset = 0x200U;
constexpr std::array<std::size_t, 3> kAllocationOffsets{0x400U, 0x500U, 0x600U};
using Buffer = std::array<std::uint8_t, kObjectSize>;

struct Vector {
  std::string name;
  std::string seed;
  std::uint32_t argument;
  std::uint32_t header_rows;
  std::uint32_t table_present;
  std::uint32_t secondary_present;
  std::uint32_t header_read;
  std::uint32_t primary_read;
  std::uint32_t secondary_read;
  std::uint32_t terrain_read;
  std::uint32_t header_row;
  std::uint32_t secondary_row;
  std::uint32_t terrain_index;
};

struct Context {
  Buffer* object = nullptr;
  const Vector* vector = nullptr;
  std::uint32_t product_reads = 0;
  std::uint32_t allocation_index = 0;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 13> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({
        fields[0], fields[1], parse_hex(fields[2]), parse_hex(fields[3]),
        parse_hex(fields[4]), parse_hex(fields[5]), parse_hex(fields[6]),
        parse_hex(fields[7]), parse_hex(fields[8]), parse_hex(fields[9]),
        parse_hex(fields[10]), parse_hex(fields[11]), parse_hex(fields[12])});
  }
  return vectors;
}

inline std::uint32_t pointer_offset(const void* pointer) {
  const auto numeric = reinterpret_cast<std::uintptr_t>(pointer);
  const auto base = reinterpret_cast<std::uintptr_t>(context().object->data());
  if (numeric >= base && numeric < base + kObjectSize) {
    return static_cast<std::uint32_t>(numeric - base);
  }
  return static_cast<std::uint32_t>(numeric);
}

inline std::uint32_t __fastcall seek(
    void* receiver, void*, std::uint32_t offset,
    std::uint32_t method) noexcept {
  context().trace += "seek=" + hex32(pointer_offset(receiver)) + "," +
                     hex32(offset) + "," + hex32(method) + ";";
  return 0U;
}

inline std::uint32_t __fastcall read(
    void* receiver, void*, std::uint32_t destination,
    std::uint32_t size) noexcept {
  auto& current = context();
  const auto destination_offset = destination -
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          current.object->data()));
  current.trace += "read=" + hex32(pointer_offset(receiver)) + "," +
                   hex32(destination_offset) + "," + hex32(size) + ";";
  auto* const output = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(destination));
  if (size == 0x14U) {
    std::memset(output, 0, 0x14U);
    auto* const header = static_cast<std::uint8_t*>(output);
    header[0] = static_cast<std::uint8_t>(current.vector->header_row);
    header[1] = static_cast<std::uint8_t>(current.vector->terrain_index);
    header[2] = static_cast<std::uint8_t>(current.vector->secondary_row);
    header[4] = static_cast<std::uint8_t>(current.vector->secondary_present);
    return current.vector->header_read;
  }
  if (size == 0x300U) {
    std::memset(output, 0x6b, 0x300U);
    return current.vector->terrain_read;
  }
  std::memset(output, 0x3c, size);
  const auto index = current.product_reads++;
  return index == 0U ? current.vector->primary_read
                     : current.vector->secondary_read;
}

inline std::uint32_t __fastcall advance(
    void*, std::uint32_t amount) noexcept {
  auto& current = context();
  const auto index = current.allocation_index++;
  current.trace += "advance=" + hex32(amount) + "," + hex32(index) + ";";
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      current.object->data() + kAllocationOffsets[index]));
}

inline void store_u32(Buffer& object, std::size_t offset,
                      std::uint32_t value) {
  std::memcpy(object.data() + offset, &value, sizeof(value));
}

inline void normalize_pointer(Buffer& object, std::size_t offset,
                              std::uintptr_t base) {
  std::uint32_t value = 0;
  std::memcpy(&value, object.data() + offset, sizeof(value));
  if (value >= base && value < base + kObjectSize) {
    const auto normalized = static_cast<std::uint32_t>(value - base);
    std::memcpy(object.data() + offset, &normalized, sizeof(normalized));
  }
}

inline std::string encode(const Buffer& object) {
  auto normalized = object;
  const auto base = reinterpret_cast<std::uintptr_t>(object.data());
  for (const auto offset : {0x0cU, 0x44U, 0x48U, 0x4cU}) {
    normalize_pointer(normalized, offset, base);
  }
  std::uint32_t table = 0;
  std::memcpy(&table, object.data() + 0x0cU, sizeof(table));
  if (table >= base && table < base + kObjectSize) {
    const auto table_offset = static_cast<std::size_t>(table - base);
    for (std::size_t slot = 0; slot < 0x28U; ++slot) {
      normalize_pointer(normalized, table_offset + slot * 4U, base);
      normalize_pointer(normalized, table_offset + 0xa0U + slot * 4U, base);
    }
  }
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (const auto byte : normalized) {
    stream << std::setw(2) << static_cast<unsigned>(byte);
  }
  return stream.str();
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  Buffer object{};
  current.object = &object;
  current.vector = &vector;
  current.product_reads = 0;
  current.allocation_index = 0;
  current.trace.clear();
  if (vector.seed == "pattern") {
    for (std::size_t index = 0; index < object.size(); ++index) {
      object[index] = static_cast<std::uint8_t>(index * 37U + 11U);
    }
  } else {
    object.fill(static_cast<std::uint8_t>(parse_hex(vector.seed)));
  }
  std::memset(object.data(), 0, 0x60U);
  object[0x1c] = static_cast<std::uint8_t>(vector.header_rows);
  object[0x1d] = 1U;
  object[0x1e] = 2U;
  object[0x34] = static_cast<std::uint8_t>(vector.secondary_present);
  store_u32(object, 0x24, 2U);
  store_u32(object, 0x28, 2U);
  std::memset(object.data() + kTableOffset, 0, 0x140U);
  if (vector.table_present != 0U) {
    store_u32(object, 0x0c, static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(object.data() + kTableOffset)));
    store_u32(object, kTableOffset + vector.header_row * 4U,
              static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                  object.data() + kAllocationOffsets[0])));
    store_u32(object, kTableOffset + 0xa0U + vector.secondary_row * 4U,
              static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                  object.data() + kAllocationOffsets[1])));
  }

  auto& hooks = caocao::native::scene_layer_load_dependencies();
  hooks.seek = &seek;
  hooks.read = &read;
  hooks.advance = &advance;
  const auto result = caocao::native::load_scene_layer_402a2e(
      object.data(), nullptr, vector.argument);
  caocao::native::reset_scene_layer_load_dependencies();

  const auto row = "name=" + vector.name + " result=" + hex32(result) +
                   " object=" + encode(object) + " events=" + current.trace;
  current.object = nullptr;
  current.vector = nullptr;
  return row;
}

}  // namespace scene_layer_load_test_support
