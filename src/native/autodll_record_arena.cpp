#include <caocao/native/autodll_record_arena.hpp>

#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

AutoDllRecordArenaState default_state{};

void* __stdcall default_heap_allocate(
    void* heap, std::uint32_t flags, std::uint32_t bytes) noexcept {
  return ::HeapAlloc(static_cast<HANDLE>(heap), flags, bytes);
}

void* __stdcall default_heap_reallocate(
    void* heap, std::uint32_t flags, void* block,
    std::uint32_t bytes) noexcept {
  return ::HeapReAlloc(static_cast<HANDLE>(heap), flags, block, bytes);
}

std::int32_t __stdcall default_heap_free(
    void* heap, std::uint32_t flags, void* block) noexcept {
  return ::HeapFree(static_cast<HANDLE>(heap), flags, block);
}

void* __stdcall default_virtual_allocate(
    void* address, std::uint32_t bytes, std::uint32_t allocation_type,
    std::uint32_t protection) noexcept {
  return ::VirtualAlloc(address, bytes, allocation_type, protection);
}

std::int32_t __stdcall default_virtual_free(
    void* address, std::uint32_t bytes, std::uint32_t free_type) noexcept {
  return ::VirtualFree(address, bytes, free_type);
}

AutoDllRecordArenaDependencies make_default_dependencies() noexcept {
  return {
      &default_state,
      nullptr,
      &default_heap_allocate,
      &default_heap_reallocate,
      &default_heap_free,
      &default_virtual_allocate,
      &default_virtual_free,
  };
}

AutoDllRecordArenaDependencies dependencies = make_default_dependencies();

}  // namespace

AutoDllRecordArenaDependencies&
autodll_record_arena_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_record_arena_dependencies() noexcept {
  default_state = {};
  dependencies = make_default_dependencies();
}

std::uint32_t __cdecl initialize_autodll_record_arena(
    std::uint32_t allocation_limit) noexcept {
  auto& state = *dependencies.state;
  state.allocation = dependencies.heap_allocate(dependencies.heap, 0, 0x140);
  if (state.allocation == nullptr) return 0;
  state.first_group = nullptr;
  state.region_count = 0;
  state.current_group = state.allocation;
  state.region_size = allocation_limit;
  state.group_capacity = 0x10;
  return 1;
}

void* __cdecl find_autodll_small_block_region(std::uint32_t address) noexcept {
  const auto& heap = *dependencies.state;
  auto* const allocation = static_cast<std::uint8_t*>(heap.allocation);
  for (std::uint32_t index = 0U; index < heap.region_count; ++index) {
    auto* const entry = allocation + index * 0x14U;
    std::uint32_t region = 0U;
    std::memcpy(&region, entry + 0x0CU, sizeof(region));
    if (address - region < 0x100000U) return entry;
  }
  return nullptr;
}

}  // namespace caocao::native
