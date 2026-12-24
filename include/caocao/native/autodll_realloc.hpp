#pragma once

#include <caocao/native/autodll_runtime_allocator.hpp>

#include <cstdint>

namespace caocao::native {

using AutoDllReallocAllocateEntry = void*(__cdecl*)(std::uint32_t size) noexcept;
using AutoDllReallocFreeEntry = void(__cdecl*)(void* memory) noexcept;
using AutoDllReallocHeapAllocateEntry = void*(__stdcall*)(
    void* heap, std::uint32_t flags, std::uint32_t size) noexcept;
using AutoDllReallocHeapReallocateEntry = void*(__stdcall*)(
    void* heap, std::uint32_t flags, void* memory,
    std::uint32_t size) noexcept;
using AutoDllReallocFindRecordEntry = void*(__cdecl*)(
    std::uint32_t address) noexcept;
using AutoDllReallocResizeSmallEntry = int(__cdecl*)(
    void* record, void* memory, std::uint32_t size) noexcept;
using AutoDllReallocAllocateSmallEntry = void*(__cdecl*)(
    std::uint32_t size) noexcept;
using AutoDllReallocReleaseSmallEntry = void(__cdecl*)(
    void* record, void* memory) noexcept;
using AutoDllReallocMoveEntry = void*(__cdecl*)(
    void* destination, const void* source, std::uint32_t count) noexcept;
using AutoDllReallocNewHandlerEntry = std::uint32_t(__cdecl*)(
    std::uint32_t size) noexcept;

struct AutoDllReallocDependencies {
  AutoDllRuntimeAllocatorDependencies* allocator;
  AutoDllReallocAllocateEntry allocate_memory;
  AutoDllReallocFreeEntry free_memory;
  AutoDllReallocHeapAllocateEntry heap_allocate;
  AutoDllReallocHeapReallocateEntry heap_reallocate;
  AutoDllReallocFindRecordEntry find_containing_record;
  AutoDllReallocResizeSmallEntry resize_small_block;
  AutoDllReallocAllocateSmallEntry allocate_small_block;
  AutoDllReallocReleaseSmallEntry release_small_block;
  AutoDllReallocMoveEntry move_memory;
  AutoDllReallocNewHandlerEntry call_new_handler;
  std::uint32_t* new_handler_mode;
};

AutoDllReallocDependencies& autodll_realloc_dependencies() noexcept;
void reset_autodll_realloc_dependencies() noexcept;

// Native entry 0x100048BC. A null block is allocated through the retrying
// allocator and a zero-size request releases the old block. In small-heap mode
// the function resizes in place or copies into a replacement small block, then
// tries an ordinary-heap replacement while lock four is held. A block outside
// every small-block record goes directly through HeapReAlloc. Failed requests
// retry only when the CRT new-handler mode accepts the request.
void* __cdecl reallocate_autodll_memory(
    void* memory, std::uint32_t size) noexcept;

}  // namespace caocao::native
