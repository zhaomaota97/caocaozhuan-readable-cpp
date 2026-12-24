#pragma once

#include <cstdint>

namespace caocao::native {

struct AutoDllRuntimeAllocatorState {
  std::uint32_t startup_mode;
  void* heap;
  std::uint32_t small_allocation_limit;
};

using AutoDllEnterLockEntry = void(__cdecl*)(std::uint32_t) noexcept;
using AutoDllSpecialAllocateEntry = void*(__cdecl*)(std::uint32_t) noexcept;
using AutoDllHeapAllocEntry = void*(__stdcall*)(
    void* heap, std::uint32_t flags, std::uint32_t bytes) noexcept;
using AutoDllReleaseLockEntry = void(__cdecl*)(std::uint32_t) noexcept;

struct AutoDllRuntimeAllocatorDependencies {
  AutoDllRuntimeAllocatorState* state;
  AutoDllEnterLockEntry enter_lock;
  AutoDllSpecialAllocateEntry special_allocate;
  AutoDllHeapAllocEntry heap_allocate;
  AutoDllReleaseLockEntry release_lock;
};

AutoDllRuntimeAllocatorDependencies&
autodll_runtime_allocator_dependencies() noexcept;
void reset_autodll_runtime_allocator_dependencies() noexcept;

void* __cdecl allocate_autodll_runtime_block(std::uint32_t size) noexcept;
void* __cdecl allocate_autodll_block_with_retry(
    std::uint32_t size, std::uint32_t retry_enabled) noexcept;

}  // namespace caocao::native
