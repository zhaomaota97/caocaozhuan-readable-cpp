#pragma once

#include <caocao/native/autodll_realloc.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace autodll_realloc_test_support {

struct Vector {
  std::string name;
  bool memory_present = false;
  std::uint32_t size = 0U;
  std::uint32_t heap_mode = 0U;
  std::uint32_t old_size = 0U;
  std::uint32_t threshold = 0U;
  std::uint32_t new_handler_mode = 0U;
  bool region_present = false;
  bool refind_region_present = false;
  std::int32_t resize_result = 0;
  std::vector<std::uint32_t> heap_realloc_results;
  std::vector<std::uint32_t> heap_alloc_results;
  std::vector<std::uint32_t> small_alloc_results;
  std::vector<std::uint32_t> new_handler_results;
};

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
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::array<std::string, 14> fields{};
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

namespace detail {

struct Context {
  const Vector* vector = nullptr;
  void* memory = nullptr;
  void* heap = reinterpret_cast<void*>(std::uintptr_t{0x00A00000U});
  std::uint32_t heap_mode = 0U;
  std::uint32_t threshold = 0U;
  std::uint32_t new_handler_mode = 0U;
  std::size_t heap_realloc_index = 0U;
  std::size_t heap_alloc_index = 0U;
  std::size_t small_alloc_index = 0U;
  std::size_t new_handler_index = 0U;
  std::size_t find_index = 0U;
  std::array<std::uint8_t, 0x300> storage{};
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

inline std::uint32_t next(
    const std::vector<std::uint32_t>& values, std::size_t& index) {
  return index < values.size() ? values[index++] : 0U;
}

inline void* __cdecl allocate_memory(std::uint32_t size) noexcept {
  context().trace += "malloc=" + hex32(size) + ';';
  return reinterpret_cast<void*>(0x00300000U);
}

inline void __cdecl free_memory(void* memory) noexcept {
  context().trace += "free=" + label(memory) + ';';
}

inline void* __stdcall heap_allocate(
    void* heap, std::uint32_t flags, std::uint32_t size) noexcept {
  auto& current = context();
  const bool success = next(current.vector->heap_alloc_results,
                            current.heap_alloc_index) != 0U;
  current.trace += "heap-alloc=" +
      hex32(reinterpret_cast<std::uintptr_t>(heap)) + ':' + hex32(flags) +
      ':' + hex32(size) + ':' + (success ? "yes" : "no") + ';';
  return success ? reinterpret_cast<void*>(0x00500000U) : nullptr;
}

inline void* __stdcall heap_reallocate(
    void* heap, std::uint32_t flags, void* memory,
    std::uint32_t size) noexcept {
  auto& current = context();
  const bool success = next(current.vector->heap_realloc_results,
                            current.heap_realloc_index) != 0U;
  current.trace += "heap-realloc=" +
      hex32(reinterpret_cast<std::uintptr_t>(heap)) + ':' + hex32(flags) +
      ':' + label(memory) + ':' + hex32(size) + ':' +
      (success ? "yes" : "no") + ';';
  return success ? reinterpret_cast<void*>(0x00400000U) : nullptr;
}

inline void __cdecl enter_lock(std::uint32_t index) noexcept {
  context().trace += "lock=" + hex32(index) + ';';
}

inline void __cdecl release_lock(std::uint32_t index) noexcept {
  context().trace += "unlock=" + hex32(index) + ';';
}

inline void* __cdecl find_record(std::uint32_t address) noexcept {
  auto& current = context();
  const bool present = current.find_index++ == 0U
      ? current.vector->region_present
      : current.vector->refind_region_present;
  const std::uint32_t result = present
      ? (current.find_index == 1U ? 0x00700000U : 0x00800000U) : 0U;
  current.trace += "find=" +
      label(reinterpret_cast<const void*>(address)) + ':' + hex32(result) +
      ';';
  return reinterpret_cast<void*>(result);
}

inline int __cdecl resize_small(
    void* record, void* memory, std::uint32_t size) noexcept {
  auto& current = context();
  current.trace += "resize=" + label(record) + ':' + label(memory) + ':' +
      hex32(size) + ':' +
      (current.vector->resize_result != 0 ? "yes" : "no") + ';';
  return current.vector->resize_result;
}

inline void* __cdecl allocate_small(std::uint32_t size) noexcept {
  auto& current = context();
  const bool success = next(current.vector->small_alloc_results,
                            current.small_alloc_index) != 0U;
  current.trace += "small-alloc=" + hex32(size) + ':' +
      (success ? "yes" : "no") + ';';
  return success ? reinterpret_cast<void*>(0x00600000U) : nullptr;
}

inline void __cdecl release_small(void* record, void* memory) noexcept {
  context().trace += "free-small=" + label(record) + ':' + label(memory) + ';';
}

inline void* __cdecl move_memory(
    void* destination, const void* source, std::uint32_t count) noexcept {
  context().trace += "copy=" + label(destination) + "<-" + label(source) + ':' +
      hex32(count) + ';';
  return destination;
}

inline std::uint32_t __cdecl call_new_handler(std::uint32_t size) noexcept {
  auto& current = context();
  const auto result = next(current.vector->new_handler_results,
                           current.new_handler_index);
  current.trace += "new-handler=" + hex32(size) + ':' + hex32(result) + ';';
  return result;
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = detail::context();
  current.vector = &vector;
  current.heap_mode = vector.heap_mode;
  current.threshold = vector.threshold;
  current.new_handler_mode = vector.new_handler_mode;
  current.heap_realloc_index = 0U;
  current.heap_alloc_index = 0U;
  current.small_alloc_index = 0U;
  current.new_handler_index = 0U;
  current.find_index = 0U;
  current.storage.fill(0x5AU);
  current.memory = current.storage.data() + 0x10U;
  const auto header = vector.old_size + 1U;
  std::copy_n(reinterpret_cast<const std::uint8_t*>(&header),
              sizeof(header), current.storage.data() + 0x0CU);
  current.trace.clear();

  AutoDllRuntimeAllocatorState state{};
  state.startup_mode = current.heap_mode;
  state.heap = current.heap;
  state.small_allocation_limit = current.threshold;
  AutoDllRuntimeAllocatorDependencies allocator{};
  allocator.state = &state;
  allocator.enter_lock = &detail::enter_lock;
  allocator.special_allocate = nullptr;
  allocator.heap_allocate = nullptr;
  allocator.release_lock = &detail::release_lock;

  autodll_realloc_dependencies() = {
      &allocator,
      &detail::allocate_memory,
      &detail::free_memory,
      &detail::heap_allocate,
      &detail::heap_reallocate,
      &detail::find_record,
      &detail::resize_small,
      &detail::allocate_small,
      &detail::release_small,
      &detail::move_memory,
      &detail::call_new_handler,
      &current.new_handler_mode,
  };
  void* const result = reallocate_autodll_memory(
      vector.memory_present ? current.memory : nullptr, vector.size);
  reset_autodll_realloc_dependencies();
  return vector.name + '|' + current.trace + "result=" +
      detail::label(result) + ';';
}

}  // namespace autodll_realloc_test_support
