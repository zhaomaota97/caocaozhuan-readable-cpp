#pragma once

#include <caocao/native/koeicda_realloc.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace koeicda_realloc_test_support {

struct Vector {
  std::string name;
  bool memory_present;
  std::uint32_t size;
  std::uint32_t heap_mode;
  std::uint32_t old_size;
  std::uint32_t threshold;
  std::uint32_t new_handler_mode;
  bool region_present;
  bool refind_region_present;
  std::int32_t resize_result;
  std::vector<std::uint32_t> heap_realloc_results;
  std::vector<std::uint32_t> heap_alloc_results;
  std::vector<std::uint32_t> small_alloc_results;
  std::vector<std::uint32_t> new_handler_results;
};

struct Context {
  const Vector* vector = nullptr;
  void* memory = nullptr;
  void* heap_handle = reinterpret_cast<void*>(0x00A00000U);
  std::uint32_t heap_mode = 0U;
  std::uint32_t threshold = 0U;
  std::uint32_t new_handler_mode = 0U;
  std::size_t heap_realloc_index = 0U;
  std::size_t heap_alloc_index = 0U;
  std::size_t small_alloc_index = 0U;
  std::size_t new_handler_index = 0U;
  std::size_t find_index = 0U;
  std::array<std::uint8_t, 0x300> memory_storage{};
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uintptr_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << static_cast<std::uint32_t>(value);
  return stream.str();
}

inline std::uint32_t word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<std::uint32_t> sequence(const std::string& value) {
  std::vector<std::uint32_t> result;
  if (value == "-") return result;
  std::istringstream stream(value);
  std::string field;
  while (std::getline(stream, field, ',')) result.push_back(word(field));
  return result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 14> fields;
    std::istringstream row(line);
    for (auto& field : fields) {
      if (!std::getline(row, field, '\t')) return {};
    }
    result.push_back({
        fields[0],
        word(fields[1]) != 0U,
        word(fields[2]),
        word(fields[3]),
        word(fields[4]),
        word(fields[5]),
        word(fields[6]),
        word(fields[7]) != 0U,
        word(fields[8]) != 0U,
        static_cast<std::int32_t>(word(fields[9])),
        sequence(fields[10]),
        sequence(fields[11]),
        sequence(fields[12]),
        sequence(fields[13]),
    });
  }
  return result;
}

inline std::string label(const void* pointer) {
  auto& current = context();
  if (pointer == nullptr) return "null";
  if (pointer == current.memory) return "input";
  switch (reinterpret_cast<std::uintptr_t>(pointer)) {
    case 0x00300000U: return "malloc";
    case 0x00400000U: return "realloc";
    case 0x00500000U: return "heap-alloc";
    case 0x00600000U: return "small-alloc";
    case 0x00700000U: return "region-1";
    case 0x00800000U: return "region-2";
    default: return hex32(reinterpret_cast<std::uintptr_t>(pointer));
  }
}

inline std::uint32_t next(const std::vector<std::uint32_t>& values,
                          std::size_t& index) {
  if (index >= values.size()) return 0U;
  return values[index++];
}

inline void* __cdecl malloc_memory(std::uint32_t size) noexcept {
  auto& current = context();
  current.trace += "malloc=" + hex32(size) + ';';
  return reinterpret_cast<void*>(0x00300000U);
}

inline void __cdecl free_memory(void* memory) noexcept {
  context().trace += "free=" + label(memory) + ';';
}

inline void* __cdecl heap_allocate(
    void* heap, std::uint32_t flags, std::size_t size) noexcept {
  auto& current = context();
  const auto success = next(current.vector->heap_alloc_results,
                            current.heap_alloc_index) != 0U;
  current.trace += "heap-alloc=" + hex32(reinterpret_cast<std::uintptr_t>(heap)) +
                   ':' + hex32(flags) + ':' + hex32(size) + ':' +
                   (success ? "yes" : "no") + ';';
  return success ? reinterpret_cast<void*>(0x00500000U) : nullptr;
}

inline void* __cdecl heap_reallocate(
    void* heap, std::uint32_t flags, void* memory,
    std::size_t size) noexcept {
  auto& current = context();
  const auto success = next(current.vector->heap_realloc_results,
                            current.heap_realloc_index) != 0U;
  current.trace += "heap-realloc=" +
      hex32(reinterpret_cast<std::uintptr_t>(heap)) + ':' + hex32(flags) +
      ':' + label(memory) + ':' + hex32(size) + ':' +
      (success ? "yes" : "no") + ';';
  return success ? reinterpret_cast<void*>(0x00400000U) : nullptr;
}

inline void __cdecl lock(int number) noexcept {
  context().trace += "lock=" + hex32(static_cast<std::uint32_t>(number)) + ';';
}

inline void __cdecl unlock(int number) noexcept {
  context().trace += "unlock=" + hex32(static_cast<std::uint32_t>(number)) + ';';
}

inline void* __cdecl find_small_block(std::uint32_t address) noexcept {
  auto& current = context();
  const bool present = current.find_index++ == 0U
      ? current.vector->region_present
      : current.vector->refind_region_present;
  const auto result = present
      ? (current.find_index == 1U ? 0x00700000U : 0x00800000U)
      : 0U;
  current.trace += "find=" +
      label(reinterpret_cast<const void*>(address)) + ':' + hex32(result) + ';';
  return reinterpret_cast<void*>(result);
}

inline int __cdecl resize_small_block(
    void* region, void* memory, std::uint32_t size) noexcept {
  auto& current = context();
  current.trace += "resize=" + label(region) + ':' + label(memory) + ':' +
                   hex32(size) + ':' +
                   (current.vector->resize_result != 0 ? "yes" : "no") + ';';
  return current.vector->resize_result;
}

inline void* __cdecl allocate_small_block(std::uint32_t size) noexcept {
  auto& current = context();
  const auto success = next(current.vector->small_alloc_results,
                            current.small_alloc_index) != 0U;
  current.trace += "small-alloc=" + hex32(size) + ':' +
                   (success ? "yes" : "no") + ';';
  return success ? reinterpret_cast<void*>(0x00600000U) : nullptr;
}

inline void __cdecl free_small_block(void* region, void* memory) noexcept {
  context().trace += "free-small=" + label(region) + ':' + label(memory) + ';';
}

inline void* __cdecl memory_copy(
    void* destination, const void* source, std::uint32_t count) noexcept {
  context().trace += std::string("copy=") + label(destination) + "<-" + label(source) +
                     ':' + hex32(count) + ';';
  return destination;
}

inline std::uint32_t __cdecl call_new_handler(std::uint32_t size) noexcept {
  auto& current = context();
  const auto result = next(current.vector->new_handler_results,
                           current.new_handler_index);
  current.trace += "new-handler=" + hex32(size) + ':' + hex32(result) + ';';
  return result;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.heap_mode = vector.heap_mode;
  current.threshold = vector.threshold;
  current.new_handler_mode = vector.new_handler_mode;
  current.heap_realloc_index = 0U;
  current.heap_alloc_index = 0U;
  current.small_alloc_index = 0U;
  current.new_handler_index = 0U;
  current.find_index = 0U;
  current.memory_storage.fill(0x5AU);
  current.memory = current.memory_storage.data() + 0x10;
  const auto header = vector.old_size + 1U;
  std::copy_n(reinterpret_cast<const std::uint8_t*>(&header),
              sizeof(header), current.memory_storage.data() + 0x0C);
  current.trace.clear();

  koeicda_realloc_dependencies() = {
      &malloc_memory,
      &free_memory,
      &heap_allocate,
      &heap_reallocate,
      &lock,
      &unlock,
      &find_small_block,
      &resize_small_block,
      &allocate_small_block,
      &free_small_block,
      &memory_copy,
      &call_new_handler,
      &current.heap_handle,
      &current.heap_mode,
      &current.threshold,
      &current.new_handler_mode,
  };
  void* const result = reallocate_memory(
      vector.memory_present ? current.memory : nullptr, vector.size);
  reset_koeicda_realloc_dependencies();

  return vector.name + '|' + current.trace + "result=" + label(result) + ';';
}

}  // namespace koeicda_realloc_test_support
