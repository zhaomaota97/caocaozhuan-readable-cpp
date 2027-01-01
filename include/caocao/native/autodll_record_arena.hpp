#pragma once

#include <cstdint>

namespace caocao::native {

struct AutoDllRecordArenaState {
  void* first_group;
  std::uint32_t region_count;
  void* allocation;
  std::uint32_t region_size;
  void* current_group;
  std::uint32_t group_capacity;
  std::uint32_t current_group_index;
};

using AutoDllHeapAllocateEntry = void*(__stdcall*)(
    void* heap, std::uint32_t flags, std::uint32_t bytes) noexcept;
using AutoDllHeapReallocateEntry = void*(__stdcall*)(
    void* heap, std::uint32_t flags, void* block,
    std::uint32_t bytes) noexcept;
using AutoDllSmallBlockHeapFreeEntry = std::int32_t(__stdcall*)(
    void* heap, std::uint32_t flags, void* block) noexcept;
using AutoDllVirtualAllocateEntry = void*(__stdcall*)(
    void* address, std::uint32_t bytes, std::uint32_t allocation_type,
    std::uint32_t protection) noexcept;
using AutoDllVirtualFreeEntry = std::int32_t(__stdcall*)(
    void* address, std::uint32_t bytes, std::uint32_t free_type) noexcept;

struct AutoDllRecordArenaDependencies {
  AutoDllRecordArenaState* state;
  void* heap;
  AutoDllHeapAllocateEntry heap_allocate;
  AutoDllHeapReallocateEntry heap_reallocate;
  AutoDllSmallBlockHeapFreeEntry heap_free;
  AutoDllVirtualAllocateEntry virtual_allocate;
  AutoDllVirtualFreeEntry virtual_free;
};

AutoDllRecordArenaDependencies& autodll_record_arena_dependencies() noexcept;
void reset_autodll_record_arena_dependencies() noexcept;
void*& autodll_record_first_group_fallback() noexcept;
std::uint32_t& autodll_record_region_count_fallback() noexcept;
void*& autodll_record_allocation_fallback() noexcept;
std::uint32_t& autodll_record_region_size_fallback() noexcept;
void*& autodll_record_current_group_fallback() noexcept;
std::uint32_t& autodll_record_group_capacity_fallback() noexcept;
std::uint32_t& autodll_record_current_group_index_fallback() noexcept;

// True only when the supplied state is the default state and the original
// image is mapped. Small-block operations use this to address the same
// globals instead of a host-only shadow copy.
bool autodll_record_arena_uses_native_state(
    const AutoDllRecordArenaState* state) noexcept;

std::uint32_t __cdecl initialize_autodll_record_arena(
    std::uint32_t allocation_limit) noexcept;

// Native entry 0x100031AD: return the stride-0x14 region entry containing the
// requested address, using the native unsigned one-megabyte distance check.
void* __cdecl find_autodll_small_block_region(std::uint32_t address) noexcept;

// Native entry 0x100034F0: append a stride-0x14 small-block region record,
// growing the region table by sixteen entries and releasing partially
// constructed state on allocation failure.
void* __cdecl append_autodll_small_block_region() noexcept;

// Native entry 0x100035A7: commit the first decommitted 32 KiB group in one
// region, initialize its size-class lists and return the group index or -1.
int __cdecl allocate_autodll_small_block_group(
    void* region_entry_pointer) noexcept;

// Native entry 0x100036AD: resize an allocated small block in place, absorbing
// or splitting the adjacent free block and maintaining every bitmap.
int __cdecl resize_autodll_small_block(
    void* region_entry_pointer, void* allocation_pointer,
    std::uint32_t requested_size) noexcept;

// Native entry 0x1000398C: select a suitable small-block region and size
// class, committing a group when needed, then split the selected free block.
void* __cdecl allocate_autodll_small_block(std::uint32_t size) noexcept;

// Native entry 0x100031D8: merge an allocation with adjacent free blocks,
// decommit an emptied group and release a fully empty region.
void __cdecl release_autodll_small_block(
    void* region_entry_pointer, void* allocation_pointer) noexcept;

}  // namespace caocao::native
