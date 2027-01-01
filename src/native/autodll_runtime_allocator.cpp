#include <caocao/native/autodll_runtime_allocator.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_locks.hpp>
#include <caocao/native/autodll_record_arena.hpp>
#include <caocao/native/autodll_runtime_heap.hpp>
#include <caocao/native/autodll_runtime_support.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

AutoDllRuntimeAllocatorState default_state{};

constexpr std::uintptr_t kNativeSmallAllocationLimitPreferredAddress = 0x1000A5D4U;
constexpr std::uintptr_t kNativeHeapPreferredAddress = 0x1000A820U;
constexpr std::uintptr_t kNativeStartupModePreferredAddress = 0x1000A824U;

std::uint32_t& startup_mode_value(
    AutoDllRuntimeAllocatorState* state) noexcept {
  if (state == &default_state) {
    if (native_image_is_mapped()) {
      return *reinterpret_cast<std::uint32_t*>(
          autodll_native_address(kNativeStartupModePreferredAddress));
    }
    return autodll_runtime_heap_mode_fallback();
  }
  return state->startup_mode;
}

void*& heap_value(AutoDllRuntimeAllocatorState* state) noexcept {
  if (state == &default_state) {
    if (native_image_is_mapped()) {
      return *reinterpret_cast<void**>(
          autodll_native_address(kNativeHeapPreferredAddress));
    }
    return autodll_runtime_heap_fallback();
  }
  return state->heap;
}

std::uint32_t& small_allocation_limit_value(
    AutoDllRuntimeAllocatorState* state) noexcept {
  if (state == &default_state) {
    if (native_image_is_mapped()) {
      return *reinterpret_cast<std::uint32_t*>(
          autodll_native_address(kNativeSmallAllocationLimitPreferredAddress));
    }
    return autodll_record_region_size_fallback();
  }
  return state->small_allocation_limit;
}

void* __cdecl default_special_allocate(std::uint32_t size) noexcept {
  return allocate_autodll_small_block(size);
}

void __cdecl default_enter_lock(std::uint32_t index) noexcept {
  acquire_autodll_lock(index);
}

void __cdecl default_release_lock(std::uint32_t index) noexcept {
  release_autodll_lock(index);
}

void* __stdcall default_heap_allocate(
    void* heap, std::uint32_t flags, std::uint32_t bytes) noexcept {
  return ::HeapAlloc(static_cast<HANDLE>(heap), flags, bytes);
}

AutoDllRuntimeAllocatorDependencies make_default_dependencies() noexcept {
  return {&default_state, &default_enter_lock, &default_special_allocate,
          &default_heap_allocate, &default_release_lock};
}

AutoDllRuntimeAllocatorDependencies dependencies = make_default_dependencies();

}  // namespace

AutoDllRuntimeAllocatorDependencies&
autodll_runtime_allocator_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_runtime_allocator_dependencies() noexcept {
  default_state = {};
  dependencies = make_default_dependencies();
}

void* __cdecl allocate_autodll_runtime_block(std::uint32_t size) noexcept {
  auto& state = *dependencies.state;
  if (startup_mode_value(&state) == 3 &&
      size <= small_allocation_limit_value(&state)) {
    dependencies.enter_lock(4);
    void* allocation = dependencies.special_allocate(size);
    dependencies.release_lock(4);
    if (allocation != nullptr) return allocation;
  }
  if (size == 0) size = 1;
  if (startup_mode_value(&state) != 1) size = (size + 0x0FU) & 0xFFFFFFF0U;
  return dependencies.heap_allocate(heap_value(&state), 0, size);
}

void* __cdecl allocate_autodll_block_with_retry(
    std::uint32_t size, std::uint32_t retry_enabled) noexcept {
  if (size > 0xFFFFFFE0U) return nullptr;
  for (;;) {
    void* allocation = allocate_autodll_runtime_block(size);
    if (allocation != nullptr || retry_enabled == 0) return allocation;
    if (call_autodll_new_handler(size) == 0) return nullptr;
  }
}

}  // namespace caocao::native
