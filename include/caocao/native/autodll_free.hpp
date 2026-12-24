#pragma once

#include <caocao/native/autodll_runtime_allocator.hpp>
#include <caocao/native/autodll_runtime_queries.hpp>

#include <cstdint>

namespace caocao::native {

using AutoDllContainingRecordEntry = AutoDllRuntimeRecord*(__cdecl*)(
    std::uint32_t address) noexcept;
using AutoDllFreeSpecialBlockEntry = void(__cdecl*)(
    AutoDllRuntimeRecord* owner, void* block) noexcept;
using AutoDllHeapFreeEntry = std::uint32_t(__stdcall*)(
    void* heap, std::uint32_t flags, void* block) noexcept;

struct AutoDllFreeDependencies {
  AutoDllRuntimeAllocatorDependencies* allocator;
  AutoDllContainingRecordEntry find_containing_record;
  AutoDllFreeSpecialBlockEntry free_special_block;
  AutoDllHeapFreeEntry heap_free;
};

AutoDllFreeDependencies& autodll_free_dependencies() noexcept;
void reset_autodll_free_dependencies() noexcept;

// Native entry 0x10001A99. Ignore a null block. In startup mode three acquire
// lock four, locate the owning small-allocation record, release the matching
// block while the lock is held and release lock four. Fall through to HeapFree
// with zero flags when no owner exists or when the runtime is not in mode three.
void __cdecl free_autodll_block(void* block) noexcept;

}  // namespace caocao::native
