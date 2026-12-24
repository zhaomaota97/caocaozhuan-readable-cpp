#pragma once

#include <caocao/native/autodll_runtime_heap.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct AutoDllRuntimeHeapVector {
  std::string name;
  std::string operation;
  std::uint32_t heap_argument = 0;
  std::uint32_t heap_create_succeeds = 0;
  std::uint32_t selected_mode = 0;
  std::uint32_t record_init_succeeds = 0;
  std::uint32_t region_count = 0;
  std::string entries;
  std::uint32_t memory_mode = 0;
  std::uint32_t record_found = 0;
  std::uint32_t stored_size = 0;
  std::uint32_t heap_size = 0;
  std::uint32_t block_offset = 0;
  std::string expected;
};

namespace autodll_runtime_heap_test_support {

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<AutoDllRuntimeHeapVector> load_vectors(
    const std::string& path);

inline std::vector<std::uint32_t> parse_words(const std::string& text) {
  std::vector<std::uint32_t> words;
  std::istringstream stream(text);
  std::string value;
  while (std::getline(stream, value, ',')) {
    if (!value.empty()) words.push_back(parse_word(value));
  }
  return words;
}

inline std::vector<AutoDllRuntimeHeapVector> load_vectors(
    const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open AutoDLL heap vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<AutoDllRuntimeHeapVector> vectors;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty() || line[0] == '#') continue;
    std::array<std::string, 14> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    AutoDllRuntimeHeapVector vector;
    vector.name = fields[0];
    vector.operation = fields[1];
    vector.heap_argument = parse_word(fields[2]);
    vector.heap_create_succeeds = parse_word(fields[3]);
    vector.selected_mode = parse_word(fields[4]);
    vector.record_init_succeeds = parse_word(fields[5]);
    vector.region_count = parse_word(fields[6]);
    vector.entries = fields[7];
    vector.memory_mode = parse_word(fields[8]);
    vector.record_found = parse_word(fields[9]);
    vector.stored_size = parse_word(fields[10]);
    vector.heap_size = parse_word(fields[11]);
    vector.block_offset = parse_word(fields[12]);
    vector.expected = fields[13];
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

namespace detail {

inline constexpr std::uint32_t kStorageSize = 0x10000U;
inline constexpr std::uint32_t kDescriptorsOffset = 0x400U;
inline constexpr std::uint32_t kHeapOffset = 0x1000U;
inline std::array<std::uint8_t, kStorageSize> storage{};
inline std::string events;
inline const AutoDllRuntimeHeapVector* active = nullptr;
inline caocao::native::AutoDllRecordArenaState arena{};

inline std::string hex32(std::uint32_t value) {
  std::ostringstream text;
  text << std::hex << std::setfill('0') << std::setw(8) << value;
  return text.str();
}

inline std::uint32_t offset(const void* pointer) {
  if (pointer == nullptr) return 0xFFFFFFFFU;
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(storage.data()));
}

inline void* __stdcall create_heap(
    std::uint32_t exclusive, std::uint32_t reserve,
    std::uint32_t commit) noexcept {
  events += "create:" + hex32(exclusive) + ':' + hex32(reserve) + ':' +
            hex32(commit) + ':' +
            (active->heap_create_succeeds != 0U ? "1;" : "0;");
  return active->heap_create_succeeds != 0U
             ? storage.data() + kHeapOffset : nullptr;
}

inline std::int32_t __stdcall destroy_heap(void* heap) noexcept {
  events += "destroy:" + hex32(offset(heap)) + ';';
  return 1;
}

inline std::int32_t __stdcall virtual_free(
    void* address, std::uint32_t size, std::uint32_t free_type) noexcept {
  events += "vfree:" + hex32(offset(address)) + ':' + hex32(size) + ':' +
            hex32(free_type) + ';';
  return 1;
}

inline std::int32_t __stdcall free_heap(
    void* heap, std::uint32_t flags, void* block) noexcept {
  events += "free:" + hex32(offset(heap)) + ':' + hex32(flags) + ':' +
            hex32(offset(block)) + ';';
  return 1;
}

inline std::uint32_t __stdcall heap_size(
    void* heap, std::uint32_t flags, const void* block) noexcept {
  events += "size:" + hex32(offset(heap)) + ':' + hex32(flags) + ':' +
            hex32(offset(block)) + ';';
  return active->heap_size;
}

inline std::uint32_t __cdecl select_mode() noexcept {
  events += "mode;";
  return active->selected_mode;
}

inline std::uint32_t __cdecl initialize_records(
    std::uint32_t size) noexcept {
  events += "records:" + hex32(size) + ':' +
            (active->record_init_succeeds != 0U ? "1;" : "0;");
  return active->record_init_succeeds;
}

inline void __cdecl enter_lock(std::uint32_t index) noexcept {
  events += "enter:" + hex32(index) + ';';
}

inline void __cdecl release_lock(std::uint32_t index) noexcept {
  events += "leave:" + hex32(index) + ';';
}

inline void* __cdecl find_record(std::uint32_t address) noexcept {
  events += "find:" + hex32(offset(reinterpret_cast<void*>(
                static_cast<std::uintptr_t>(address)))) + ':' +
            (active->record_found != 0U ? "1;" : "0;");
  return active->record_found != 0U
             ? reinterpret_cast<void*>(&arena) : nullptr;
}

}  // namespace detail

inline std::string run(const AutoDllRuntimeHeapVector& vector) {
  using namespace caocao::native;
  detail::storage.fill(0x5A);
  detail::events.clear();
  detail::active = &vector;
  detail::arena = {};
  detail::arena.allocation = detail::storage.data() + detail::kDescriptorsOffset;
  detail::arena.region_count = vector.region_count;

  auto& hooks = autodll_runtime_heap_dependencies();
  hooks.state->arena = &detail::arena;
  hooks.create_heap = &detail::create_heap;
  hooks.destroy_heap = &detail::destroy_heap;
  hooks.virtual_free = &detail::virtual_free;
  hooks.free_heap = &detail::free_heap;
  hooks.heap_size = &detail::heap_size;
  hooks.select_heap_mode = &detail::select_mode;
  hooks.initialize_small_block_heap = &detail::initialize_records;
  hooks.enter_lock = &detail::enter_lock;
  hooks.release_lock = &detail::release_lock;
  hooks.find_record = &detail::find_record;

  std::uint32_t result = 0;
  if (vector.operation == "init") {
    result = initialize_autodll_runtime_heap(vector.heap_argument);
  } else if (vector.operation == "destroy") {
    hooks.state->heap_mode = vector.selected_mode;
    hooks.state->heap = detail::storage.data() + detail::kHeapOffset;
    const auto entries = parse_words(vector.entries);
    auto* base = detail::arena.allocation;
    for (std::uint32_t index = 0; index < vector.region_count; ++index) {
      auto* record = static_cast<std::uint8_t*>(base) + 0xCU + index * 0x14U;
      void* region = detail::storage.data() + entries[index * 2U];
      void* allocation = detail::storage.data() + entries[index * 2U + 1U];
      std::memcpy(record, &region, sizeof(region));
      std::memcpy(record + 4U, &allocation, sizeof(allocation));
    }
    destroy_autodll_runtime_heap();
  } else if (vector.operation == "msize") {
    hooks.state->heap_mode = vector.memory_mode;
    hooks.state->heap = detail::storage.data() + detail::kHeapOffset;
    auto* block = detail::storage.data() + vector.block_offset;
    std::memcpy(block - 4U, &vector.stored_size, sizeof(vector.stored_size));
    result = autodll_memory_size(block);
  } else {
    throw std::runtime_error("unknown AutoDLL heap operation");
  }

  std::ostringstream output;
  output << vector.name << " returns=" << detail::hex32(result)
         << " events=" << detail::events << " heap="
         << detail::hex32(detail::offset(hooks.state->heap)) << " mode="
         << detail::hex32(hooks.state->heap_mode) << " count="
         << detail::hex32(detail::arena.region_count);
  reset_autodll_runtime_heap_dependencies();
  detail::active = nullptr;
  return output.str();
}

}  // namespace autodll_runtime_heap_test_support
