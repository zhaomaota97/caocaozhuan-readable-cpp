#include "support/autodll_runtime_heap_fixture.hpp"

#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <iostream>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {

constexpr std::uintptr_t kMappedStateBase = 0x10000000U;
constexpr std::uintptr_t kMappedStateSize = 0x20000U;
constexpr std::uintptr_t kNativeArenaRegionCount = 0x1000A5CCU;
constexpr std::uintptr_t kNativeArenaAllocation = 0x1000A5D0U;
constexpr std::uintptr_t kNativeHeap = 0x1000A820U;
constexpr std::uintptr_t kNativeHeapMode = 0x1000A824U;

std::uint32_t created_exclusive = 0;
std::uint32_t created_reserve = 0;
std::uint32_t created_commit = 0;
std::uint32_t virtual_free_count = 0;
std::array<void*, 2> virtual_free_addresses{};
std::array<std::uint32_t, 2> virtual_free_sizes{};
std::array<std::uint32_t, 2> virtual_free_types{};
std::uint32_t free_heap_count = 0;
std::array<void*, 2> free_heap_heaps{};
std::array<std::uint32_t, 2> free_heap_flags{};
std::array<void*, 2> free_heap_blocks{};
std::uint32_t destroyed_heap_count = 0;
void* destroyed_heap = nullptr;
void* sized_heap = nullptr;
std::uint32_t sized_flags = 0;
const void* sized_block = nullptr;

template <typename T>
void write_mapped_value(std::uintptr_t address, T value) noexcept {
  std::memcpy(reinterpret_cast<void*>(address), &value, sizeof(value));
}

template <typename T>
T read_mapped_value(std::uintptr_t address) noexcept {
  T value{};
  std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(value));
  return value;
}

void* __stdcall mapped_create_heap(
    std::uint32_t exclusive, std::uint32_t reserve,
    std::uint32_t commit) noexcept {
  created_exclusive = exclusive;
  created_reserve = reserve;
  created_commit = commit;
  return reinterpret_cast<void*>(std::uintptr_t{0x10006000U});
}

std::int32_t __stdcall mapped_destroy_heap(void* heap) noexcept {
  ++destroyed_heap_count;
  destroyed_heap = heap;
  return 1;
}

std::int32_t __stdcall mapped_virtual_free(
    void* address, std::uint32_t size, std::uint32_t free_type) noexcept {
  if (virtual_free_count < virtual_free_addresses.size()) {
    virtual_free_addresses[virtual_free_count] = address;
    virtual_free_sizes[virtual_free_count] = size;
    virtual_free_types[virtual_free_count] = free_type;
  }
  ++virtual_free_count;
  return 1;
}

std::int32_t __stdcall mapped_free_heap(
    void* heap, std::uint32_t flags, void* block) noexcept {
  if (free_heap_count < free_heap_heaps.size()) {
    free_heap_heaps[free_heap_count] = heap;
    free_heap_flags[free_heap_count] = flags;
    free_heap_blocks[free_heap_count] = block;
  }
  ++free_heap_count;
  return 1;
}

std::uint32_t __stdcall mapped_heap_size(
    void* heap, std::uint32_t flags, const void* block) noexcept {
  sized_heap = heap;
  sized_flags = flags;
  sized_block = block;
  return 0x1234U;
}

std::uint32_t __cdecl mapped_select_mode() noexcept {
  return 3U;
}

std::uint32_t __cdecl mapped_initialize_records(std::uint32_t size) noexcept {
  return size == 0x3F8U ? 1U : 0U;
}

void __cdecl mapped_runtime_lock(std::uint32_t) noexcept {}

void* __cdecl mapped_find_record(std::uint32_t) noexcept {
  return nullptr;
}

bool mapped_state_is_wired() {
  auto* const memory = ::VirtualAlloc(
      reinterpret_cast<void*>(kMappedStateBase), kMappedStateSize,
      MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
  if (memory != reinterpret_cast<void*>(kMappedStateBase)) {
    if (memory != nullptr) ::VirtualFree(memory, 0, MEM_RELEASE);
    return false;
  }
  std::memset(memory, 0, kMappedStateSize);
  caocao::native::reset_autodll_record_arena_dependencies();
  caocao::native::reset_autodll_runtime_heap_dependencies();
  caocao::native::set_native_image_mapped(true);

  auto& hooks = caocao::native::autodll_runtime_heap_dependencies();
  hooks.create_heap = &mapped_create_heap;
  hooks.destroy_heap = &mapped_destroy_heap;
  hooks.virtual_free = &mapped_virtual_free;
  hooks.free_heap = &mapped_free_heap;
  hooks.heap_size = &mapped_heap_size;
  hooks.select_heap_mode = &mapped_select_mode;
  hooks.initialize_small_block_heap = &mapped_initialize_records;
  hooks.enter_lock = &mapped_runtime_lock;
  hooks.release_lock = &mapped_runtime_lock;
  hooks.find_record = &mapped_find_record;

  const auto initialized =
      caocao::native::initialize_autodll_runtime_heap(0U);
  bool matched = initialized == 1U && created_exclusive == 1U &&
      created_reserve == 0x1000U && created_commit == 0U &&
      read_mapped_value<void*>(kNativeHeap) ==
          reinterpret_cast<void*>(std::uintptr_t{0x10006000U}) &&
      read_mapped_value<std::uint32_t>(kNativeHeapMode) == 3U;
  if (!matched) std::cerr << "mapped runtime heap initialization failed\n";

  write_mapped_value<void*>(kNativeArenaAllocation,
                            reinterpret_cast<void*>(std::uintptr_t{
                                kMappedStateBase + 0x400U}));
  write_mapped_value<std::uint32_t>(kNativeArenaRegionCount, 1U);
  write_mapped_value<void*>(kMappedStateBase + 0x40CU,
                            reinterpret_cast<void*>(std::uintptr_t{
                                kMappedStateBase + 0x8000U}));
  write_mapped_value<void*>(kMappedStateBase + 0x410U,
                            reinterpret_cast<void*>(std::uintptr_t{
                                kMappedStateBase + 0x9000U}));

  caocao::native::destroy_autodll_runtime_heap();
  const bool destruction_matched = virtual_free_count == 2U &&
      virtual_free_addresses[0] ==
          reinterpret_cast<void*>(std::uintptr_t{
              kMappedStateBase + 0x8000U}) &&
      virtual_free_sizes[0] == 0x100000U &&
      virtual_free_types[0] == 0x4000U &&
      virtual_free_addresses[1] == virtual_free_addresses[0] &&
      virtual_free_sizes[1] == 0U && virtual_free_types[1] == 0x8000U &&
      free_heap_count == 2U &&
      free_heap_heaps[0] == reinterpret_cast<void*>(std::uintptr_t{
                               0x10006000U}) &&
      free_heap_flags[0] == 0U &&
      free_heap_blocks[0] == reinterpret_cast<void*>(std::uintptr_t{
                               kMappedStateBase + 0x9000U}) &&
      free_heap_heaps[1] == free_heap_heaps[0] && free_heap_flags[1] == 0U &&
      free_heap_blocks[1] == reinterpret_cast<void*>(std::uintptr_t{
                               kMappedStateBase + 0x400U}) &&
      destroyed_heap_count == 1U && destroyed_heap == free_heap_heaps[1];
  matched = matched && destruction_matched;
  if (!destruction_matched) {
    std::cerr << "mapped runtime heap destruction failed: vfree="
              << virtual_free_count << " free=" << free_heap_count
              << " destroy=" << destroyed_heap_count << " heap=" << std::hex
              << reinterpret_cast<std::uintptr_t>(destroyed_heap)
              << " vfree0="
              << reinterpret_cast<std::uintptr_t>(virtual_free_addresses[0])
              << " free0heap="
              << reinterpret_cast<std::uintptr_t>(free_heap_heaps[0])
              << " free0block="
              << reinterpret_cast<std::uintptr_t>(free_heap_blocks[0])
              << " free1heap="
              << reinterpret_cast<std::uintptr_t>(free_heap_heaps[1])
              << " free1block="
              << reinterpret_cast<std::uintptr_t>(free_heap_blocks[1])
              << std::dec << '\n';
  }

  write_mapped_value<std::uint32_t>(kNativeHeapMode, 0U);
  auto* const block = reinterpret_cast<void*>(kMappedStateBase + 0x1800U);
  const bool size_matched =
      caocao::native::autodll_memory_size(block) == 0x1234U &&
      sized_heap == reinterpret_cast<void*>(std::uintptr_t{0x10006000U}) &&
      sized_flags == 0U && sized_block == block;
  matched = matched && size_matched;
  if (!size_matched) {
    std::cerr << "mapped runtime heap size query failed: heap=" << std::hex
              << reinterpret_cast<std::uintptr_t>(sized_heap) << " flags="
              << sized_flags << " block="
              << reinterpret_cast<std::uintptr_t>(sized_block) << std::dec
              << '\n';
  }

  caocao::native::reset_autodll_runtime_heap_dependencies();
  caocao::native::reset_autodll_record_arena_dependencies();
  caocao::native::set_native_image_mapped(false);
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return matched;
}

}  // namespace

int main() {
  using namespace autodll_runtime_heap_test_support;
  if (!mapped_state_is_wired()) return 1;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/autodll_runtime_heap.tsv");
  if (vectors.empty()) {
    std::cerr << "FAILED: AutoDLL heap vectors are empty\n";
    return 1;
  }
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << "\nC++:    " << actual
                << "\nexpected: " << vector.expected << '\n';
      return 1;
    }
  }
  std::cout << "AutoDLL runtime heap tests passed\n";
  return 0;
}
