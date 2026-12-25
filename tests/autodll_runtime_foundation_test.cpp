#include "support/autodll_runtime_foundation_fixture.hpp"

#include <caocao/native/native_object_lifecycle.hpp>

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
constexpr std::uintptr_t kNativeSmallAllocationLimit = 0x1000A5D4U;
constexpr std::uintptr_t kNativeHeap = 0x1000A820U;
constexpr std::uintptr_t kNativeStartupMode = 0x1000A824U;

std::uint32_t special_size = 0;
std::uint32_t heap_bytes = 0;
std::uint32_t heap_handle = 0;
std::uint32_t lock_index = 0;
std::uint32_t unlock_index = 0;
int lock_count = 0;

void __cdecl mapped_enter_lock(std::uint32_t index) noexcept {
  ++lock_count;
  lock_index = index;
}

void __cdecl mapped_release_lock(std::uint32_t index) noexcept {
  --lock_count;
  unlock_index = index;
}

void* __cdecl mapped_special_allocate(std::uint32_t size) noexcept {
  special_size = size;
  return reinterpret_cast<void*>(0x10010000U);
}

void* __stdcall mapped_heap_allocate(
    void* heap, std::uint32_t, std::uint32_t bytes) noexcept {
  heap_handle = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(heap));
  heap_bytes = bytes;
  return reinterpret_cast<void*>(0x10010100U);
}

template <typename T>
void write_mapped_value(std::uintptr_t address, T value) noexcept {
  std::memcpy(reinterpret_cast<void*>(address), &value, sizeof(value));
}

bool mapped_allocator_is_wired() {
  auto* const memory = ::VirtualAlloc(
      reinterpret_cast<void*>(kMappedStateBase), kMappedStateSize,
      MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
  if (memory != reinterpret_cast<void*>(kMappedStateBase)) {
    if (memory != nullptr) ::VirtualFree(memory, 0, MEM_RELEASE);
    return false;
  }
  std::memset(memory, 0, kMappedStateSize);
  write_mapped_value<std::uint32_t>(kNativeStartupMode, 3U);
  write_mapped_value<void*>(
      kNativeHeap, reinterpret_cast<void*>(std::uintptr_t{0x44440000U}));
  write_mapped_value<std::uint32_t>(kNativeSmallAllocationLimit, 0x20U);
  caocao::native::set_native_image_mapped(true);
  caocao::native::reset_autodll_runtime_allocator_dependencies();
  auto& hooks = caocao::native::autodll_runtime_allocator_dependencies();
  hooks.enter_lock = &mapped_enter_lock;
  hooks.release_lock = &mapped_release_lock;
  hooks.special_allocate = &mapped_special_allocate;
  hooks.heap_allocate = &mapped_heap_allocate;

  const auto special = caocao::native::allocate_autodll_runtime_block(0x20U);
  bool matched = special == reinterpret_cast<void*>(0x10010000U) &&
      special_size == 0x20U && lock_index == 4U && unlock_index == 4U &&
      lock_count == 0;

  write_mapped_value<std::uint32_t>(kNativeStartupMode, 1U);
  const auto direct = caocao::native::allocate_autodll_runtime_block(0x21U);
  matched = matched && direct == reinterpret_cast<void*>(0x10010100U) &&
      heap_handle == 0x44440000U && heap_bytes == 0x21U;

  write_mapped_value<std::uint32_t>(kNativeStartupMode, 2U);
  const auto rounded = caocao::native::allocate_autodll_runtime_block(0x21U);
  matched = matched && rounded == reinterpret_cast<void*>(0x10010100U) &&
      heap_bytes == 0x30U;

  caocao::native::reset_autodll_runtime_allocator_dependencies();
  caocao::native::set_native_image_mapped(false);
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return matched;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  if (!mapped_allocator_is_wired()) return 1;
  using namespace autodll_runtime_foundation_test_support;
  for (const auto& vector : load_vectors(argv[1])) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << '\n';
      std::cerr << "actual: " << actual << '\n';
      std::cerr << "expected: " << vector.expected << '\n';
      return 1;
    }
  }
  std::cout << "AutoDLL runtime foundation tests passed\n";
  return 0;
}
