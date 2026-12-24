#include <caocao/native/autodll_runtime_heap.hpp>

#include <caocao/native/autodll_locks.hpp>
#include <caocao/native/autodll_runtime_queries.hpp>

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
  auto& arena = *default_state.arena;
  auto* allocation = static_cast<std::uint8_t*>(arena.allocation);
  for (std::uint32_t index = 0; index < arena.region_count; ++index) {
    auto* entry = allocation + index * 0x14U;
    std::uint32_t region = 0;
    std::memcpy(&region, entry + 0x0CU, sizeof(region));
    if (address - region < 0x100000U) {
      return entry;
    }
  }
  return nullptr;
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
  default_state = {nullptr, 0U, &default_arena};
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl initialize_autodll_runtime_heap(
    std::uint32_t heap_argument) noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;
  state.heap = hooks.create_heap(heap_argument == 0U ? 1U : 0U, 0x1000U, 0U);
  if (state.heap == nullptr) return 0;
  state.heap_mode = hooks.select_heap_mode();
  if (state.heap_mode == 3U &&
      hooks.initialize_small_block_heap(0x3F8U) == 0U) {
    hooks.destroy_heap(state.heap);
    return 0;
  }
  return 1;
}

void __cdecl destroy_autodll_runtime_heap() noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;
  auto& arena = *state.arena;
  if (state.heap_mode == 3U) {
    auto* allocation = static_cast<std::uint8_t*>(arena.allocation);
    for (std::uint32_t index = 0; index < arena.region_count; ++index) {
      auto* entry = allocation + 0x0CU + index * 0x14U;
      void* region = nullptr;
      void* region_allocation = nullptr;
      std::memcpy(&region, entry, sizeof(region));
      std::memcpy(&region_allocation, entry + 4U,
                  sizeof(region_allocation));
      hooks.virtual_free(region, 0x100000U, 0x4000U);
      hooks.virtual_free(region, 0U, 0x8000U);
      hooks.free_heap(state.heap, 0U, region_allocation);
    }
    hooks.free_heap(state.heap, 0U, arena.allocation);
  }
  hooks.destroy_heap(state.heap);
}

std::uint32_t __cdecl autodll_memory_size(const void* block) noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;
  if (state.heap_mode == 3U) {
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
  return hooks.heap_size(state.heap, 0U, block);
}

}  // namespace caocao::native
