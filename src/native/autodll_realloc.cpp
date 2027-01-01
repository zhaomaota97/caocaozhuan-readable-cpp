#include <caocao/native/autodll_realloc.hpp>

#include <caocao/native/autodll_crt_memory.hpp>
#include <caocao/native/autodll_free.hpp>
#include <caocao/native/autodll_locks.hpp>
#include <caocao/native/autodll_record_arena.hpp>
#include <caocao/native/autodll_runtime_support.hpp>

#include <algorithm>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kMaximumRequest = 0xFFFFFFE0U;
constexpr std::uint32_t kSmallAllocationLock = 4U;

void* __cdecl default_allocate_memory(std::uint32_t size) noexcept {
  return allocate_autodll_with_new_handler(size);
}

void __cdecl default_free_memory(void* memory) noexcept {
  free_autodll_block(memory);
}

void* __stdcall default_heap_allocate(
    void* heap, std::uint32_t flags, std::uint32_t size) noexcept {
  return ::HeapAlloc(static_cast<HANDLE>(heap), flags, size);
}

void* __stdcall default_heap_reallocate(
    void* heap, std::uint32_t flags, void* memory,
    std::uint32_t size) noexcept {
  return ::HeapReAlloc(static_cast<HANDLE>(heap), flags, memory, size);
}

void* __cdecl default_find_containing_record(
    std::uint32_t address) noexcept {
  return find_autodll_small_block_region(address);
}

int __cdecl default_resize_small_block(
    void* record, void* memory, std::uint32_t size) noexcept {
  return resize_autodll_small_block(record, memory, size);
}

void* __cdecl default_allocate_small_block(std::uint32_t size) noexcept {
  return allocate_autodll_small_block(size);
}

void __cdecl default_release_small_block(
    void* record, void* memory) noexcept {
  release_autodll_small_block(record, memory);
}

AutoDllReallocDependencies make_default_dependencies() noexcept {
  return {
      &autodll_runtime_allocator_dependencies(),
      &default_allocate_memory,
      &default_free_memory,
      &default_heap_allocate,
      &default_heap_reallocate,
      &default_find_containing_record,
      &default_resize_small_block,
      &default_allocate_small_block,
      &default_release_small_block,
      &move_autodll_memory,
      &call_autodll_new_handler,
      autodll_runtime_dependencies().new_handler_mode,
  };
}

AutoDllReallocDependencies dependencies = make_default_dependencies();

std::uint32_t load_word(const void* address) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

std::uint32_t small_block_payload_size(void* memory) noexcept {
  return load_word(static_cast<std::uint8_t*>(memory) - 4U) - 1U;
}

std::uint32_t normalize_size(std::uint32_t size) noexcept {
  if (size == 0U) size = 1U;
  return (size + 0x0FU) & 0xFFFFFFF0U;
}

void* copy_to_replacement(
    AutoDllReallocDependencies& hooks, void* destination, void* source,
    std::uint32_t requested_size) noexcept {
  const auto count = std::min(small_block_payload_size(source), requested_size);
  return hooks.move_memory(destination, source, count);
}

}  // namespace

AutoDllReallocDependencies& autodll_realloc_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_realloc_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

void* __cdecl reallocate_autodll_memory(
    void* memory, std::uint32_t size) noexcept {
  if (memory == nullptr) return dependencies.allocate_memory(size);
  if (size == 0U) {
    dependencies.free_memory(memory);
    return nullptr;
  }

  auto& hooks = dependencies;
  auto& allocator = *hooks.allocator;
  auto& state = *allocator.state;
  auto requested_size = size;

  for (;;) {
    if (state.startup_mode != 3U) {
      for (;;) {
        if (requested_size > kMaximumRequest) return nullptr;
        if (requested_size == 0U) requested_size = 1U;
        void* const result = hooks.heap_reallocate(
            state.heap, 0U, memory, requested_size);
        if (result != nullptr) return result;
        if (resolve_autodll_new_handler_mode(hooks.new_handler_mode) ==
            0U) {
          return nullptr;
        }
        if (hooks.call_new_handler(requested_size) == 0U) return nullptr;
      }
    }

    if (requested_size > kMaximumRequest) {
      if (resolve_autodll_new_handler_mode(hooks.new_handler_mode) == 0U) {
        return nullptr;
      }
      if (hooks.call_new_handler(requested_size) == 0U) return nullptr;
      continue;
    }

    allocator.enter_lock(kSmallAllocationLock);
    auto* record = hooks.find_containing_record(
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(memory)));
    void* result = nullptr;

    if (record != nullptr) {
      if (requested_size <= state.small_allocation_limit) {
        if (hooks.resize_small_block(record, memory, requested_size) != 0) {
          result = memory;
        } else {
          result = hooks.allocate_small_block(requested_size);
          if (result != nullptr) {
            copy_to_replacement(hooks, result, memory, requested_size);
            record = hooks.find_containing_record(
                static_cast<std::uint32_t>(
                    reinterpret_cast<std::uintptr_t>(memory)));
            hooks.release_small_block(record, memory);
          }
        }
      }

      if (result == nullptr) {
        requested_size = normalize_size(requested_size);
        result = hooks.heap_allocate(state.heap, 0U, requested_size);
        if (result != nullptr) {
          copy_to_replacement(hooks, result, memory, requested_size);
          hooks.release_small_block(record, memory);
        }
      }
    }

    allocator.release_lock(kSmallAllocationLock);
    if (record == nullptr) {
      requested_size = normalize_size(requested_size);
      result = hooks.heap_reallocate(
          state.heap, 0U, memory, requested_size);
    }

    if (result != nullptr) return result;
    if (resolve_autodll_new_handler_mode(hooks.new_handler_mode) == 0U) {
      return nullptr;
    }
    if (hooks.call_new_handler(requested_size) == 0U) return nullptr;
  }
}

}  // namespace caocao::native
