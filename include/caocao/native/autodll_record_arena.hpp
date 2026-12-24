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

struct AutoDllRecordArenaDependencies {
  AutoDllRecordArenaState* state;
  void* heap;
  AutoDllHeapAllocateEntry heap_allocate;
};

AutoDllRecordArenaDependencies& autodll_record_arena_dependencies() noexcept;
void reset_autodll_record_arena_dependencies() noexcept;

std::uint32_t __cdecl initialize_autodll_record_arena(
    std::uint32_t allocation_limit) noexcept;

}  // namespace caocao::native
