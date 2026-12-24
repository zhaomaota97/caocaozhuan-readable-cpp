#pragma once

#include <caocao/native/autodll_runtime_allocator.hpp>

#include <cstdint>

namespace caocao::native {

using AutoDllFillMemoryEntry = void*(__cdecl*)(
    void* destination, std::int32_t value, std::uint32_t count) noexcept;
using AutoDllNewHandlerCallEntry = std::uint32_t(__cdecl*)(
    std::uint32_t size) noexcept;

struct AutoDllCallocDependencies {
  AutoDllRuntimeAllocatorDependencies* allocator;
  AutoDllFillMemoryEntry fill_memory;
  AutoDllNewHandlerCallEntry call_new_handler;
};

AutoDllCallocDependencies& autodll_calloc_dependencies() noexcept;
void reset_autodll_calloc_dependencies() noexcept;

// Native entry 0x10001B0A. Multiply the two requested dimensions in 32-bit
// arithmetic, substitute one when the product is zero, prefer AutoDLL's small
// allocator in startup mode three and zero successful small allocations. Heap
// allocation uses HEAP_ZERO_MEMORY and retries only when the CRT new handler
// accepts the request. The returned block is zeroed across the unrounded byte
// count.
void* __cdecl allocate_autodll_zeroed_block(
    std::uint32_t count, std::uint32_t size) noexcept;

}  // namespace caocao::native
