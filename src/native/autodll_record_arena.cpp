#include <caocao/native/autodll_record_arena.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_runtime_heap.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

AutoDllRecordArenaState default_state{};

constexpr std::uintptr_t kNativeFirstGroupPreferredAddress = 0x1000A5C8U;
constexpr std::uintptr_t kNativeRegionCountPreferredAddress = 0x1000A5CCU;
constexpr std::uintptr_t kNativeAllocationPreferredAddress = 0x1000A5D0U;
constexpr std::uintptr_t kNativeRegionSizePreferredAddress = 0x1000A5D4U;
constexpr std::uintptr_t kNativeCurrentGroupPreferredAddress = 0x1000A5D8U;
constexpr std::uintptr_t kNativeGroupCapacityPreferredAddress = 0x1000A5DCU;
constexpr std::uintptr_t kNativeCurrentGroupIndexPreferredAddress = 0x1000A5E0U;
constexpr std::uintptr_t kNativeHeapPreferredAddress = 0x1000A820U;
bool uses_native_state(const AutoDllRecordArenaState* state) noexcept {
  return state == &default_state && native_image_is_mapped();
}

void*& first_group_value(AutoDllRecordArenaState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<void**>(autodll_native_address(kNativeFirstGroupPreferredAddress))
             : state->first_group;
}

std::uint32_t& region_count_value(AutoDllRecordArenaState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<std::uint32_t*>(autodll_native_address(kNativeRegionCountPreferredAddress))
             : state->region_count;
}

void*& allocation_value(AutoDllRecordArenaState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<void**>(autodll_native_address(kNativeAllocationPreferredAddress))
             : state->allocation;
}

std::uint32_t& region_size_value(AutoDllRecordArenaState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<std::uint32_t*>(autodll_native_address(kNativeRegionSizePreferredAddress))
             : state->region_size;
}

void*& current_group_value(AutoDllRecordArenaState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<void**>(autodll_native_address(kNativeCurrentGroupPreferredAddress))
             : state->current_group;
}

std::uint32_t& group_capacity_value(
    AutoDllRecordArenaState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<std::uint32_t*>(autodll_native_address(kNativeGroupCapacityPreferredAddress))
             : state->group_capacity;
}

std::uint32_t& current_group_index_value(
    AutoDllRecordArenaState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<std::uint32_t*>(autodll_native_address(kNativeCurrentGroupIndexPreferredAddress))
             : state->current_group_index;
}

void* __stdcall default_heap_allocate(
    void* heap, std::uint32_t flags, std::uint32_t bytes) noexcept {
  return ::HeapAlloc(static_cast<HANDLE>(heap), flags, bytes);
}

void* __stdcall default_heap_reallocate(
    void* heap, std::uint32_t flags, void* block,
    std::uint32_t bytes) noexcept {
  return ::HeapReAlloc(static_cast<HANDLE>(heap), flags, block, bytes);
}

std::int32_t __stdcall default_heap_free(
    void* heap, std::uint32_t flags, void* block) noexcept {
  return ::HeapFree(static_cast<HANDLE>(heap), flags, block);
}

void* __stdcall default_virtual_allocate(
    void* address, std::uint32_t bytes, std::uint32_t allocation_type,
    std::uint32_t protection) noexcept {
  return ::VirtualAlloc(address, bytes, allocation_type, protection);
}

std::int32_t __stdcall default_virtual_free(
    void* address, std::uint32_t bytes, std::uint32_t free_type) noexcept {
  return ::VirtualFree(address, bytes, free_type);
}

AutoDllRecordArenaDependencies make_default_dependencies() noexcept {
  return {
      &default_state,
      nullptr,
      &default_heap_allocate,
      &default_heap_reallocate,
      &default_heap_free,
      &default_virtual_allocate,
      &default_virtual_free,
  };
}

AutoDllRecordArenaDependencies dependencies = make_default_dependencies();

void*& heap_dependency_value() noexcept {
  if (uses_native_state(dependencies.state)) {
    return *reinterpret_cast<void**>(
        autodll_native_address(kNativeHeapPreferredAddress));
  }
  if (dependencies.heap == nullptr) {
    return autodll_runtime_heap_fallback();
  }
  return dependencies.heap;
}

}  // namespace

AutoDllRecordArenaDependencies&
autodll_record_arena_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_record_arena_dependencies() noexcept {
  default_state = {};
  dependencies = make_default_dependencies();
}

void*& autodll_record_first_group_fallback() noexcept {
  return default_state.first_group;
}

std::uint32_t& autodll_record_region_count_fallback() noexcept {
  return default_state.region_count;
}

void*& autodll_record_allocation_fallback() noexcept {
  return default_state.allocation;
}

std::uint32_t& autodll_record_region_size_fallback() noexcept {
  return default_state.region_size;
}

void*& autodll_record_current_group_fallback() noexcept {
  return default_state.current_group;
}

std::uint32_t& autodll_record_group_capacity_fallback() noexcept {
  return default_state.group_capacity;
}

std::uint32_t& autodll_record_current_group_index_fallback() noexcept {
  return default_state.current_group_index;
}

bool autodll_record_arena_uses_native_state(
    const AutoDllRecordArenaState* state) noexcept {
  return uses_native_state(state);
}

std::uint32_t __cdecl initialize_autodll_record_arena(
    std::uint32_t allocation_limit) noexcept {
  auto& state = *dependencies.state;
  allocation_value(&state) = dependencies.heap_allocate(
      heap_dependency_value(), 0, 0x140);
  if (allocation_value(&state) == nullptr) return 0;
  first_group_value(&state) = nullptr;
  region_count_value(&state) = 0;
  current_group_value(&state) = allocation_value(&state);
  region_size_value(&state) = allocation_limit;
  group_capacity_value(&state) = 0x10;
  return 1;
}

void* __cdecl find_autodll_small_block_region(std::uint32_t address) noexcept {
  auto& heap = *dependencies.state;
  auto* const allocation =
      static_cast<std::uint8_t*>(allocation_value(&heap));
  for (std::uint32_t index = 0U; index < region_count_value(&heap); ++index) {
    auto* const entry = allocation + index * 0x14U;
    std::uint32_t region = 0U;
    std::memcpy(&region, entry + 0x0CU, sizeof(region));
    if (address - region < 0x100000U) return entry;
  }
  return nullptr;
}

}  // namespace caocao::native
