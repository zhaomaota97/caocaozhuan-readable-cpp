#pragma once

#include <caocao/native/scene_worker_start.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_worker_start_test_support {

constexpr std::size_t kObjectSize = 0x200U;
constexpr std::size_t kOldTableOffset = 0x100U;
constexpr std::size_t kNewTableOffset = 0x80U;
using Buffer = std::array<std::uint8_t, kObjectSize>;

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::string seed;
  std::uint32_t header_result;
  std::uint32_t table_present;
  std::uint32_t allocation_result;
  std::uint32_t populate_result;
  std::uint32_t begin_result;
  std::uint32_t initial_state;
  std::uint32_t heap_previous;
};

struct Context {
  Buffer* object = nullptr;
  const Vector* vector = nullptr;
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
        fields[0], parse_hex(fields[1]), fields[2], parse_hex(fields[3]),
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

inline std::uint32_t __fastcall restore_header(void*, void*) noexcept {
  auto& current = context();
  current.trace += "restore=" + hex32(current.vector->header_result) + ";";
  return current.vector->header_result;
}

inline void* __fastcall destroy_table(
    void* table, void*, std::uint32_t delete_flag) noexcept {
  auto& current = context();
  current.trace += "destroy=" + hex32(pointer_offset(table)) +
                   ",flag:" + hex32(delete_flag) + ";";
  return table;
}

inline std::uint32_t __cdecl swap_heap_flag(std::uint32_t value) noexcept {
  auto& current = context();
  current.trace += "heap=" + hex32(value) + ";";
  return current.vector->heap_previous;
}

inline std::uint32_t __cdecl allocate_heap(std::uint32_t size) noexcept {
  auto& current = context();
  current.trace += "alloc=" + hex32(size) + ";";
  if (current.vector->allocation_result == 0U) return 0U;
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      current.object->data() + kNewTableOffset));
}

inline std::uint32_t __fastcall populate_resources(void*, void*) noexcept {
  auto& current = context();
  current.trace += "populate=" + hex32(current.vector->populate_result) + ";";
  return current.vector->populate_result;
}

inline std::uint32_t __fastcall begin_load(void*, void*) noexcept {
  auto& current = context();
  current.trace += "begin=" + hex32(current.vector->begin_result) + ";";
  return current.vector->begin_result;
}

inline void __fastcall store_state(void* object, std::uint32_t value) noexcept {
  auto& current = context();
  current.trace += "state=" + hex32(value) + ";";
  std::memcpy(object, &value, sizeof(value));
}

inline void __fastcall reset_scene(void*, void*, std::uint32_t wait) noexcept {
  auto& current = context();
  current.trace += "reset=wait:" + hex32(wait) + ";";
}

inline void __stdcall exit_thread(std::uint32_t value) noexcept {
  context().trace += "exit=" + hex32(value) + ";";
}

inline void store_u32(Buffer& object, std::size_t offset,
                      std::uint32_t value) {
  std::memcpy(object.data() + offset, &value, sizeof(value));
}

inline std::string encode(const Buffer& object) {
  auto normalized = object;
  std::uint32_t table = 0;
  std::memcpy(&table, normalized.data() + 0x0cU, sizeof(table));
  const auto base = reinterpret_cast<std::uintptr_t>(object.data());
  if (table >= base && table < base + kObjectSize) {
    const auto offset = static_cast<std::uint32_t>(table - base);
    std::memcpy(normalized.data() + 0x0cU, &offset, sizeof(offset));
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
  current.trace.clear();
  if (vector.seed == "pattern") {
    for (std::size_t index = 0; index < object.size(); ++index) {
      object[index] = static_cast<std::uint8_t>(index * 37U + 11U);
    }
  } else {
    object.fill(static_cast<std::uint8_t>(parse_hex(vector.seed)));
  }
  std::memset(object.data(), 0, 0x60U);
  store_u32(object, 0, vector.initial_state);
  store_u32(object, 0x10, 0x12345678U);
  store_u32(object, 0x18, 0x50U);
  store_u32(object, 0x24, 0x10U);
  store_u32(object, 0x28, 0x20U);
  if (vector.table_present != 0U) {
    store_u32(object, 0x0c, static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(object.data() + kOldTableOffset)));
  }
  std::memset(object.data() + kNewTableOffset, 0, 0x140U);

  auto& load_hooks = caocao::native::scene_load_dependencies();
  load_hooks.restore_header = &restore_header;
  load_hooks.destroy_table = &destroy_table;
  load_hooks.swap_heap_flag = &swap_heap_flag;
  load_hooks.allocate_heap = &allocate_heap;
  load_hooks.populate_resources = &populate_resources;
  auto& worker_hooks = caocao::native::scene_worker_dependencies();
  worker_hooks.begin_load = &begin_load;
  worker_hooks.store_state = &store_state;
  worker_hooks.reset_scene = &reset_scene;
  worker_hooks.exit_thread = &exit_thread;

  const auto result = vector.operation == 0x004026BAU
      ? caocao::native::begin_scene_load_4026ba(object.data(), nullptr)
      : caocao::native::scene_worker_entry_402574(object.data());

  caocao::native::reset_scene_load_dependencies();
  caocao::native::reset_scene_worker_dependencies();
  const auto row = "name=" + vector.name + " result=" + hex32(result) +
                   " object=" + encode(object) + " events=" + current.trace;
  current.object = nullptr;
  current.vector = nullptr;
  return row;
}

}  // namespace scene_worker_start_test_support
