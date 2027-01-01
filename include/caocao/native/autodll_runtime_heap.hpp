#pragma once

#include <cstdint>

#include <caocao/native/autodll_record_arena.hpp>

namespace caocao::native {

struct AutoDllRuntimeHeapState {
  void* heap;
  std::uint32_t heap_mode;
  AutoDllRecordArenaState* arena;
};

using AutoDllHeapCreateEntry = void*(__stdcall*)(
    std::uint32_t exclusive, std::uint32_t reserve,
    std::uint32_t commit) noexcept;
using AutoDllHeapDestroyEntry = std::int32_t(__stdcall*)(void* heap) noexcept;
using AutoDllVirtualFreeEntry = std::int32_t(__stdcall*)(
    void* address, std::uint32_t size, std::uint32_t free_type) noexcept;
using AutoDllRuntimeHeapFreeEntry = std::int32_t(__stdcall*)(
    void* heap, std::uint32_t flags, void* block) noexcept;
using AutoDllHeapSizeEntry = std::uint32_t(__stdcall*)(
    void* heap, std::uint32_t flags, const void* block) noexcept;
using AutoDllSelectHeapModeEntry = std::uint32_t(__cdecl*)() noexcept;
using AutoDllInitializeSmallBlockHeapEntry =
    std::uint32_t(__cdecl*)(std::uint32_t region_size) noexcept;
using AutoDllRuntimeHeapLockEntry = void(__cdecl*)(std::uint32_t) noexcept;
using AutoDllFindRecordEntry = void*(__cdecl*)(std::uint32_t) noexcept;

struct AutoDllRuntimeHeapDependencies {
  AutoDllRuntimeHeapState* state;
  AutoDllHeapCreateEntry create_heap;
  AutoDllHeapDestroyEntry destroy_heap;
  AutoDllVirtualFreeEntry virtual_free;
  AutoDllRuntimeHeapFreeEntry free_heap;
  AutoDllHeapSizeEntry heap_size;
  AutoDllSelectHeapModeEntry select_heap_mode;
  AutoDllInitializeSmallBlockHeapEntry initialize_small_block_heap;
  AutoDllRuntimeHeapLockEntry enter_lock;
  AutoDllRuntimeHeapLockEntry release_lock;
  AutoDllFindRecordEntry find_record;
};

AutoDllRuntimeHeapDependencies& autodll_runtime_heap_dependencies() noexcept;
void reset_autodll_runtime_heap_dependencies() noexcept;
void*& autodll_runtime_heap_fallback() noexcept;
std::uint32_t& autodll_runtime_heap_mode_fallback() noexcept;

// Native entry 0x100022A8: create AutoDLL's private heap, select the allocator
// mode, and initialize the mode-three small-block table. A mode-three table
// failure destroys the just-created heap before returning failure.
std::uint32_t __cdecl initialize_autodll_runtime_heap(
    std::uint32_t heap_argument) noexcept;

// Native entry 0x100022F9: in mode three release every small-block region with
// the two exact VirtualFree operations, free each backing allocation, free the
// descriptor table and finally destroy the runtime heap.
void __cdecl destroy_autodll_runtime_heap() noexcept;

// Native entry 0x10004A69: in mode three locate the containing small-block
// region under lock four and return its stored allocation length minus nine;
// otherwise query HeapSize with the runtime heap and zero flags.
std::uint32_t __cdecl autodll_memory_size(const void* block) noexcept;

}  // namespace caocao::native
