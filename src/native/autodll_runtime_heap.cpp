#include <caocao/native/autodll_runtime_heap.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_locks.hpp>
#include <caocao/native/autodll_runtime_queries.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

AutoDllRecordArenaState default_arena{};
AutoDllRuntimeHeapState default_state{};

constexpr std::uintptr_t kNativeHeapPreferredAddress = 0x1000A820U;
constexpr std::uintptr_t kNativeHeapModePreferredAddress = 0x1000A824U;
constexpr std::uintptr_t kNativeArenaRegionCountPreferredAddress = 0x1000A5CCU;
constexpr std::uintptr_t kNativeArenaAllocationPreferredAddress = 0x1000A5D0U;
bool uses_native_state(const AutoDllRuntimeHeapState* state) noexcept {
  return state == &default_state && native_image_is_mapped();
}

void*& heap_value(AutoDllRuntimeHeapState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<void**>(autodll_native_address(kNativeHeapPreferredAddress))
             : state->heap;
}

std::uint32_t& heap_mode_value(AutoDllRuntimeHeapState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<std::uint32_t*>(autodll_native_address(kNativeHeapModePreferredAddress))
             : state->heap_mode;
}

void*& arena_allocation_value(AutoDllRecordArenaState* arena) noexcept {
  return autodll_record_arena_uses_native_state(arena)
             ? *reinterpret_cast<void**>(autodll_native_address(kNativeArenaAllocationPreferredAddress))
             : arena->allocation;
}

std::uint32_t& arena_region_count_value(
    AutoDllRecordArenaState* arena) noexcept {
  return autodll_record_arena_uses_native_state(arena)
             ? *reinterpret_cast<std::uint32_t*>(autodll_native_address(kNativeArenaRegionCountPreferredAddress))
             : arena->region_count;
}

void* __stdcall default_create_heap(
    std::uint32_t exclusive, std::uint32_t reserve,
    std::uint32_t commit) noexcept {
  return ::HeapCreate(exclusive, reserve, commit);
}

std::int32_t __stdcall default_destroy_heap(void* heap) noexcept {
  return ::HeapDestroy(static_cast<HANDLE>(heap));
}

std::int32_t __stdcall default_virtual_free(
    void* address, std::uint32_t size, std::uint32_t free_type) noexcept {
  return ::VirtualFree(address, size, free_type);
}

std::int32_t __stdcall default_free_heap(
    void* heap, std::uint32_t flags, void* block) noexcept {
  return ::HeapFree(static_cast<HANDLE>(heap), flags, block);
}

std::uint32_t __stdcall default_heap_size(
    void* heap, std::uint32_t flags, const void* block) noexcept {
  return static_cast<std::uint32_t>(
      ::HeapSize(static_cast<HANDLE>(heap), flags, block));
}

void* __cdecl default_find_record(std::uint32_t address) noexcept {
  return find_autodll_small_block_region(address);
}

const AutoDllRuntimeHeapDependencies kDefaultDependencies = {
    &default_state,
    &default_create_heap,
    &default_destroy_heap,
    &default_virtual_free,
    &default_free_heap,
    &default_heap_size,
    &select_autodll_startup_mode,
    &initialize_autodll_record_arena,
    &acquire_autodll_lock,
    &release_autodll_lock,
    &default_find_record,
};

AutoDllRuntimeHeapDependencies dependencies = kDefaultDependencies;

}  // namespace

AutoDllRuntimeHeapDependencies&
autodll_runtime_heap_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_runtime_heap_dependencies() noexcept {
  default_arena = {};
  default_state = {
      nullptr,
      0U,
      autodll_record_arena_dependencies().state,
  };
  dependencies = kDefaultDependencies;
}

void*& autodll_runtime_heap_fallback() noexcept {
  return default_state.heap;
}

std::uint32_t& autodll_runtime_heap_mode_fallback() noexcept {
  return default_state.heap_mode;
}

std::uint32_t __cdecl initialize_autodll_runtime_heap(
    std::uint32_t heap_argument) noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;
  heap_value(&state) =
      hooks.create_heap(heap_argument == 0U ? 1U : 0U, 0x1000U, 0U);
  if (heap_value(&state) == nullptr) return 0;
  heap_mode_value(&state) = hooks.select_heap_mode();
  autodll_record_arena_dependencies().heap =
      hooks.state == &default_state ? nullptr : heap_value(&state);
  if (heap_mode_value(&state) == 3U &&
      hooks.initialize_small_block_heap(0x3F8U) == 0U) {
    hooks.destroy_heap(heap_value(&state));
    return 0;
  }
  return 1;
}

void __cdecl destroy_autodll_runtime_heap() noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;
  auto& arena = *state.arena;
  if (heap_mode_value(&state) == 3U) {
    auto* allocation = static_cast<std::uint8_t*>(
        arena_allocation_value(&arena));
    const auto region_count = arena_region_count_value(&arena);
    for (std::uint32_t index = 0; index < region_count; ++index) {
      auto* entry = allocation + 0x0CU + index * 0x14U;
      void* region = nullptr;
      void* region_allocation = nullptr;
      std::memcpy(&region, entry, sizeof(region));
      std::memcpy(&region_allocation, entry + 4U,
                  sizeof(region_allocation));
      hooks.virtual_free(region, 0x100000U, 0x4000U);
      hooks.virtual_free(region, 0U, 0x8000U);
      hooks.free_heap(heap_value(&state), 0U, region_allocation);
    }
    hooks.free_heap(heap_value(&state), 0U,
                    arena_allocation_value(&arena));
  }
  hooks.destroy_heap(heap_value(&state));
}

std::uint32_t __cdecl autodll_memory_size(const void* block) noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;
  if (heap_mode_value(&state) == 3U) {
    hooks.enter_lock(4U);
    void* record = hooks.find_record(static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(block)));
    if (record != nullptr) {
      std::uint32_t stored_size = 0;
      std::memcpy(&stored_size,
                  static_cast<const std::uint8_t*>(block) - 4U,
                  sizeof(stored_size));
      hooks.release_lock(4U);
      return stored_size - 9U;
    }
    hooks.release_lock(4U);
  }
  return hooks.heap_size(heap_value(&state), 0U, block);
}

}  // namespace caocao::native
