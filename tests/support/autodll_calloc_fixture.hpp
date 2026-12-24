#pragma once

#include <caocao/native/autodll_calloc.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct AutoDllCallocVector {
  std::string name;
  std::uint32_t startup_mode;
  std::uint32_t heap;
  std::uint32_t small_allocation_limit;
  std::uint32_t count;
  std::uint32_t size;
  std::string special_results;
  std::string heap_results;
  std::string handler_results;
  std::uint8_t prefill;
  std::string expected;
};

namespace autodll_calloc_test_support {

inline std::vector<AutoDllCallocVector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open AutoDLL calloc vectors");
  std::vector<AutoDllCallocVector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::array<std::string, 11> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    vectors.push_back({
        fields[0],
        static_cast<std::uint32_t>(std::stoul(fields[1], nullptr, 16)),
        static_cast<std::uint32_t>(std::stoul(fields[2], nullptr, 16)),
        static_cast<std::uint32_t>(std::stoul(fields[3], nullptr, 16)),
        static_cast<std::uint32_t>(std::stoul(fields[4], nullptr, 16)),
        static_cast<std::uint32_t>(std::stoul(fields[5], nullptr, 16)),
        fields[6],
        fields[7],
        fields[8],
        static_cast<std::uint8_t>(std::stoul(fields[9], nullptr, 16)),
        fields[10],
    });
  }
  return vectors;
}

namespace detail {

inline std::array<std::uint8_t, 0x100> special_storage{};
inline std::array<std::uint8_t, 0x100> heap_storage{};
inline std::string events;
inline std::string special_results;
inline std::string heap_results;
inline std::string handler_results;
inline std::size_t special_index = 0;
inline std::size_t heap_index = 0;
inline std::size_t handler_index = 0;

inline std::string hex32(std::uint32_t value) {
  std::ostringstream text;
  text << std::hex << std::setfill('0') << std::setw(8) << value;
  return text.str();
}

inline std::string pointer_tag(void* pointer) {
  if (pointer == special_storage.data()) return "special";
  if (pointer == heap_storage.data()) return "heap";
  if (pointer == nullptr) return "null";
  return "other";
}

inline bool take_result(const std::string& pattern, std::size_t& index,
                        bool final_state) {
  if (pattern.empty()) return final_state;
  std::size_t cursor = 0;
  bool result = false;
  std::istringstream stream(pattern);
  std::string item;
  while (std::getline(stream, item, ':')) {
    if (cursor++ == index) {
      result = item == "success";
      break;
    }
  }
  ++index;
  return result;
}

inline void __cdecl enter_lock(std::uint32_t index) noexcept {
  events += "enter:" + hex32(index) + ';';
}

inline void __cdecl release_lock(std::uint32_t index) noexcept {
  events += "release:" + hex32(index) + ';';
}

inline void* __cdecl special_allocate(std::uint32_t size) noexcept {
  const auto success = take_result(special_results, special_index, false);
  events += "special:" + hex32(size) + ':' +
            (success ? "special" : "null") + ';';
  return success ? special_storage.data() : nullptr;
}

inline void* __stdcall heap_allocate(
    void* heap, std::uint32_t flags, std::uint32_t size) noexcept {
  const auto success = take_result(heap_results, heap_index, false);
  events += "heap:" + hex32(static_cast<std::uint32_t>(
                  reinterpret_cast<std::uintptr_t>(heap))) + ':' +
            hex32(flags) + ':' + hex32(size) + ':' +
            (success ? "heap" : "null") + ';';
  if (!success) return nullptr;
  if ((flags & 8U) != 0U) {
    const auto count = std::min<std::uint32_t>(
        size, static_cast<std::uint32_t>(heap_storage.size()));
    for (std::uint32_t index = 0; index < count; ++index) {
      heap_storage[index] = 0;
    }
  }
  return heap_storage.data();
}

inline void* __cdecl fill_memory(
    void* destination, std::int32_t value, std::uint32_t count) noexcept {
  events += "fill:" + pointer_tag(destination) + ':' + hex32(value) + ':' +
            hex32(count) + ';';
  const auto limited = std::min<std::uint32_t>(
      count, static_cast<std::uint32_t>(special_storage.size()));
  auto* output = static_cast<std::uint8_t*>(destination);
  for (std::uint32_t index = 0; index < limited; ++index) {
    output[index] = static_cast<std::uint8_t>(value);
  }
  return destination;
}

inline std::uint32_t __cdecl call_new_handler(std::uint32_t size) noexcept {
  if (handler_results == "none") return 0U;
  const auto result = handler_index < handler_results.size() &&
      handler_results[handler_index] == '1';
  ++handler_index;
  events += "handler:" + hex32(size) + ':' +
            (result ? "1" : "0") + ';';
  return result ? 1U : 0U;
}

}  // namespace detail

inline std::string run(const AutoDllCallocVector& vector) {
  using namespace caocao::native;
  detail::special_storage.fill(vector.prefill);
  detail::heap_storage.fill(vector.prefill);
  detail::events.clear();
  detail::special_results = vector.special_results;
  detail::heap_results = vector.heap_results;
  detail::handler_results = vector.handler_results;
  detail::special_index = 0;
  detail::heap_index = 0;
  detail::handler_index = 0;

  AutoDllRuntimeAllocatorState state{};
  state.startup_mode = vector.startup_mode;
  state.heap = reinterpret_cast<void*>(std::uintptr_t{vector.heap});
  state.small_allocation_limit = vector.small_allocation_limit;
  AutoDllRuntimeAllocatorDependencies allocator{};
  allocator.state = &state;
  allocator.enter_lock = &detail::enter_lock;
  allocator.special_allocate = &detail::special_allocate;
  allocator.heap_allocate = &detail::heap_allocate;
  allocator.release_lock = &detail::release_lock;

  reset_autodll_calloc_dependencies();
  auto& hooks = autodll_calloc_dependencies();
  hooks.allocator = &allocator;
  hooks.fill_memory = &detail::fill_memory;
  hooks.call_new_handler = &detail::call_new_handler;

  auto* const result = allocate_autodll_zeroed_block(vector.count, vector.size);
  std::ostringstream output;
  output << vector.name << " return=" << detail::pointer_tag(result)
         << " events=" << detail::events << " bytes="
         << detail::hex32(detail::special_storage[0]) << ':'
         << detail::hex32(detail::special_storage[1]) << ':'
         << detail::hex32(detail::heap_storage[0]) << ':'
         << detail::hex32(detail::heap_storage[1]);
  reset_autodll_calloc_dependencies();
  return output.str();
}

}  // namespace autodll_calloc_test_support
