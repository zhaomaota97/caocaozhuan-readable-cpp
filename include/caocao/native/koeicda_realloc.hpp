#pragma once

#include <cstddef>
#include <cstdint>

namespace caocao::native {

using KoeicdaReallocMallocEntry = void*(__cdecl*)(std::uint32_t) noexcept;
using KoeicdaReallocFreeEntry = void(__cdecl*)(void*) noexcept;
using KoeicdaReallocHeapAllocateEntry = void*(__cdecl*)(
    void*, std::uint32_t, std::size_t) noexcept;
using KoeicdaReallocHeapReallocateEntry = void*(__cdecl*)(
    void*, std::uint32_t, void*, std::size_t) noexcept;
using KoeicdaReallocLockEntry = void(__cdecl*)(int) noexcept;
using KoeicdaReallocFindSmallBlockEntry = void*(__cdecl*)(
    std::uint32_t) noexcept;
using KoeicdaReallocResizeSmallBlockEntry = int(__cdecl*)(
    void*, void*, std::uint32_t) noexcept;
using KoeicdaReallocAllocateSmallBlockEntry = void*(__cdecl*)(
    std::uint32_t) noexcept;
using KoeicdaReallocFreeSmallBlockEntry = void(__cdecl*)(void*, void*) noexcept;
using KoeicdaReallocCopyEntry = void*(__cdecl*)(
    void*, const void*, std::uint32_t) noexcept;
using KoeicdaReallocNewHandlerEntry = std::uint32_t(__cdecl*)(
    std::uint32_t) noexcept;

struct KoeicdaReallocDependencies {
  KoeicdaReallocMallocEntry malloc_memory;
  KoeicdaReallocFreeEntry free_memory;
  KoeicdaReallocHeapAllocateEntry heap_allocate;
  KoeicdaReallocHeapReallocateEntry heap_reallocate;
  KoeicdaReallocLockEntry lock;
  KoeicdaReallocLockEntry unlock;
  KoeicdaReallocFindSmallBlockEntry find_small_block;
  KoeicdaReallocResizeSmallBlockEntry resize_small_block;
  KoeicdaReallocAllocateSmallBlockEntry allocate_small_block;
  KoeicdaReallocFreeSmallBlockEntry free_small_block;
  KoeicdaReallocCopyEntry memory_copy;
  KoeicdaReallocNewHandlerEntry call_new_handler;
  void** heap_handle;
  std::uint32_t* heap_mode;
  std::uint32_t* small_block_threshold;
  std::uint32_t* new_handler_mode;
};

KoeicdaReallocDependencies& koeicda_realloc_dependencies() noexcept;
void reset_koeicda_realloc_dependencies() noexcept;

// Native entry 0x100046FC: resize a heap block through the runtime's small-block
// allocator in heap mode three, or directly through HeapReAlloc otherwise.
// Failed attempts retry only while the new-handler mode is enabled and the
// registered handler asks for another attempt.
void* __cdecl reallocate_memory(void* memory, std::uint32_t size) noexcept;

}  // namespace caocao::native
