#pragma once

#include <caocao/native/scene_resource_table.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_resource_table_test_support {

constexpr std::size_t kObjectSize = 0x400U;
constexpr std::size_t kTableOffset = 0x100U;
constexpr std::size_t kAllocationOffset = 0x240U;
using Buffer = std::array<std::uint8_t, kObjectSize>;

struct Vector {
  std::string name;
  std::string seed;
  std::uint32_t state;
  std::uint32_t header_rows;
  std::uint32_t primary_count;
  std::uint32_t secondary_count;
  std::uint32_t allocation_fail;
  std::uint32_t short_read;
  std::uint32_t change_state_on_read;
  std::uint32_t heap_previous;
};

struct Context {
  Buffer* object = nullptr;
  const Vector* vector = nullptr;
  std::uint32_t allocation_index = 0;
  std::uint32_t read_index = 0;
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
    std::array<std::string, 10> fields;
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
        parse_hex(fields[7]), parse_hex(fields[8]), parse_hex(fields[9])});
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
    void* receiver, void*, std::uint32_t first, std::uint32_t second) noexcept {
  context().trace += "seek=" + hex32(pointer_offset(receiver)) + "," +
                     hex32(first) + "," + hex32(second) + ";";
  return 0U;
}

inline std::uint32_t __fastcall read(
    void* receiver, void*, std::uint32_t block, std::uint32_t size) noexcept {
  auto& current = context();
  const auto index = current.read_index++;
  current.trace += "read=" + hex32(pointer_offset(receiver)) + "," +
                   hex32(pointer_offset(reinterpret_cast<void*>(block))) +
                   "," + hex32(size) + ";";
  if (current.vector->change_state_on_read != 0U) {
    const std::uint32_t zero = 0U;
    std::memcpy(current.object->data(), &zero, sizeof(zero));
  }
  return index == current.vector->short_read ? size - 1U : size;
}

inline std::uint32_t __cdecl swap_heap_flag(std::uint32_t value) noexcept {
  context().trace += "heap=" + hex32(value) + ";";
  return context().vector->heap_previous;
}

inline std::uint32_t __cdecl allocate_heap(std::uint32_t size) noexcept {
  auto& current = context();
  const auto index = current.allocation_index++;
  current.trace += "alloc=" + hex32(size) + "," + hex32(index) + ";";
  if (index == current.vector->allocation_fail) return 0U;
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      current.object->data() + kAllocationOffset));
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
  std::uint32_t table = 0;
  std::memcpy(&table, object.data() + 0x0cU, sizeof(table));
  normalize_pointer(normalized, 0x0cU, base);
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
  current.allocation_index = 0;
  current.read_index = 0;
  current.trace.clear();
  if (vector.seed == "pattern") {
    for (std::size_t index = 0; index < object.size(); ++index) {
      object[index] = static_cast<std::uint8_t>(index * 37U + 11U);
    }
  } else {
    object.fill(static_cast<std::uint8_t>(parse_hex(vector.seed)));
  }
  std::memset(object.data(), 0, 0x60U);
  store_u32(object, 0, vector.state);
  object[0x1c] = static_cast<std::uint8_t>(vector.header_rows);
  object[0x1d] = static_cast<std::uint8_t>(vector.primary_count);
  object[0x1e] = static_cast<std::uint8_t>(vector.secondary_count);
  store_u32(object, 0x24, 3U);
  store_u32(object, 0x28, 2U);
  store_u32(object, 0x0c, static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object.data() + kTableOffset)));
  std::memset(object.data() + kTableOffset, 0, 0x140U);

  auto& hooks = caocao::native::scene_resource_table_dependencies();
  hooks.seek = &seek;
  hooks.read = &read;
  hooks.swap_heap_flag = &swap_heap_flag;
  hooks.allocate_heap = &allocate_heap;
  const auto result =
      caocao::native::populate_scene_resource_table_4028a6(
          object.data(), nullptr);
  caocao::native::reset_scene_resource_table_dependencies();

  const auto row = "name=" + vector.name + " result=" + hex32(result) +
                   " object=" + encode(object) + " events=" + current.trace;
  current.object = nullptr;
  current.vector = nullptr;
  return row;
}

}  // namespace scene_resource_table_test_support
