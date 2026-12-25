#include "support/autodll_small_block_heap_fixture.hpp"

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
constexpr std::uintptr_t kNativeFirstGroup = 0x1000A5C8U;
constexpr std::uintptr_t kNativeRegionCount = 0x1000A5CCU;
constexpr std::uintptr_t kNativeAllocation = 0x1000A5D0U;
constexpr std::uintptr_t kNativeRegionSize = 0x1000A5D4U;
constexpr std::uintptr_t kNativeCurrentGroup = 0x1000A5D8U;
constexpr std::uintptr_t kNativeGroupCapacity = 0x1000A5DCU;
constexpr std::uintptr_t kNativeCurrentGroupIndex = 0x1000A5E0U;
constexpr std::uintptr_t kNativeHeap = 0x1000A820U;

std::array<std::uint8_t, 0x41C4> mapped_descriptor{};
std::array<std::uint8_t, 0x100000> mapped_region{};
std::uint32_t mapped_heap_handle = 0;
std::uint32_t mapped_reallocate_bytes = 0;
std::uint32_t mapped_allocate_bytes = 0;

void* __stdcall mapped_reallocate(
    void* heap, std::uint32_t, void*, std::uint32_t bytes) noexcept {
  mapped_heap_handle = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(heap));
  mapped_reallocate_bytes = bytes;
  return reinterpret_cast<void*>(0x10010140U);
}

void* __stdcall mapped_allocate(
    void*, std::uint32_t, std::uint32_t bytes) noexcept {
  mapped_allocate_bytes = bytes;
  return mapped_descriptor.data();
}

void* __stdcall mapped_virtual_allocate(
    void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept {
  return mapped_region.data();
}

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

bool mapped_append_is_wired() {
  auto* const memory = ::VirtualAlloc(
      reinterpret_cast<void*>(kMappedStateBase), kMappedStateSize,
      MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
  if (memory != reinterpret_cast<void*>(kMappedStateBase)) {
    if (memory != nullptr) ::VirtualFree(memory, 0, MEM_RELEASE);
    return false;
  }
  std::memset(memory, 0, kMappedStateSize);
  mapped_descriptor.fill(0);
  mapped_region.fill(0);
  write_mapped_value<void*>(
      kNativeFirstGroup,
      reinterpret_cast<void*>(std::uintptr_t{0x11111111U}));
  write_mapped_value<std::uint32_t>(kNativeRegionCount, 0U);
  write_mapped_value<void*>(
      kNativeAllocation,
      reinterpret_cast<void*>(std::uintptr_t{0x10010000U}));
  write_mapped_value<std::uint32_t>(kNativeRegionSize, 0x22222222U);
  write_mapped_value<void*>(
      kNativeCurrentGroup,
      reinterpret_cast<void*>(std::uintptr_t{0x33333333U}));
  write_mapped_value<std::uint32_t>(kNativeGroupCapacity, 0U);
  write_mapped_value<std::uint32_t>(kNativeCurrentGroupIndex, 0x44444444U);
  write_mapped_value<void*>(
      kNativeHeap,
      reinterpret_cast<void*>(std::uintptr_t{0x55550000U}));

  caocao::native::set_native_image_mapped(true);
  caocao::native::reset_autodll_record_arena_dependencies();
  auto& hooks = caocao::native::autodll_record_arena_dependencies();
  hooks.heap_reallocate = &mapped_reallocate;
  hooks.heap_allocate = &mapped_allocate;
  hooks.virtual_allocate = &mapped_virtual_allocate;
  mapped_heap_handle = 0;
  mapped_reallocate_bytes = 0;
  mapped_allocate_bytes = 0;

  const auto entry = caocao::native::append_autodll_small_block_region();
  const bool matched =
      entry == reinterpret_cast<void*>(0x10010140U) &&
      mapped_heap_handle == 0x55550000U &&
      mapped_reallocate_bytes == 0x140U && mapped_allocate_bytes == 0x41C4U &&
      read_mapped_value<std::uint32_t>(kNativeRegionCount) == 1U &&
      read_mapped_value<std::uint32_t>(kNativeGroupCapacity) == 0x10U &&
      read_mapped_value<void*>(kNativeAllocation) ==
          reinterpret_cast<void*>(0x10010140U) &&
      read_mapped_value<void*>(0x1001014CU) == mapped_region.data() &&
      read_mapped_value<void*>(0x10010150U) == mapped_descriptor.data() &&
      read_mapped_value<std::uint32_t>(kNativeCurrentGroupIndex) ==
          0x44444444U;

  caocao::native::reset_autodll_record_arena_dependencies();
  caocao::native::set_native_image_mapped(false);
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return matched;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  if (!mapped_append_is_wired()) return 1;
  for (const auto& vector :
       autodll_small_block_heap_test_support::load_vectors(argv[1])) {
    const auto actual = autodll_small_block_heap_test_support::run(vector);
    if (!vector.expected.empty() && actual != vector.expected) {
      std::cerr << "expected:\n" << vector.expected << "\nactual:\n"
                << actual << '\n';
      return 1;
    }
  }
  std::cout << "AutoDLL small-block heap tests passed\n";
  return 0;
}
