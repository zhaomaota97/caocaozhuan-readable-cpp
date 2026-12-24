#pragma once

#include <cstdint>

namespace caocao::native {

struct AutoDllRecordArenaState {
  std::uint32_t field_0;
  std::uint32_t record_count;
  void* records;
  std::uint32_t allocation_limit;
  void* allocation_mirror;
  std::uint32_t record_stride;
  void* heap;
  std::uint32_t current_record_index;
};

using AutoDllHeapAllocateEntry = void*(__stdcall*)(
    void* heap, std::uint32_t flags, std::uint32_t bytes) noexcept;

struct AutoDllRecordArenaDependencies {
  AutoDllRecordArenaState* state;
  AutoDllHeapAllocateEntry heap_allocate;
};

AutoDllRecordArenaDependencies& autodll_record_arena_dependencies() noexcept;
void reset_autodll_record_arena_dependencies() noexcept;

std::uint32_t __cdecl initialize_autodll_record_arena(
    std::uint32_t allocation_limit) noexcept;

}  // namespace caocao::native
