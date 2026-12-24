#include <caocao/native/autodll_free.hpp>

#include <caocao/native/autodll_record_arena.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr auto kSmallAllocationLock = 4U;

void* __cdecl default_find_containing_record(
    std::uint32_t address) noexcept {
  return find_autodll_small_block_region(address);
}

void __cdecl default_free_special_block(void* owner, void* block) noexcept {
  release_autodll_small_block(owner, block);
}

std::uint32_t __stdcall default_heap_free(
    void* heap, std::uint32_t flags, void* block) noexcept {
  return ::HeapFree(heap, flags, block);
}

AutoDllFreeDependencies dependencies = {
    &autodll_runtime_allocator_dependencies(),
    &default_find_containing_record,
    &default_free_special_block,
    &default_heap_free,
};

}  // namespace

AutoDllFreeDependencies& autodll_free_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_free_dependencies() noexcept {
  dependencies = {
      &autodll_runtime_allocator_dependencies(),
      &default_find_containing_record,
      &default_free_special_block,
      &default_heap_free,
  };
}

void __cdecl free_autodll_block(void* block) noexcept {
  if (block == nullptr) return;
  auto& hooks = dependencies;
  auto& allocator = *hooks.allocator;
  auto& state = *allocator.state;

  if (state.startup_mode == 3U) {
    allocator.enter_lock(kSmallAllocationLock);
    auto* const owner = hooks.find_containing_record(
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(block)));
    if (owner != nullptr) hooks.free_special_block(owner, block);
    allocator.release_lock(kSmallAllocationLock);
    if (owner != nullptr) return;
  }

  hooks.heap_free(state.heap, 0U, block);
}

}  // namespace caocao::native
