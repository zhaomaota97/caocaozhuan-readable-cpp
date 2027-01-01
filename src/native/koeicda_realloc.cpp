#include <caocao/native/koeicda_realloc.hpp>

#include <caocao/native/koeicda_crt.hpp>
#include <caocao/native/koeicda_runtime.hpp>

#include <algorithm>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kMaximumHeapRequest = 0xFFFFFFE0U;

void* __cdecl default_malloc_memory(std::uint32_t size) noexcept {
  return malloc_with_runtime_new_mode(size);
}

void __cdecl default_free_memory(void* memory) noexcept {
  koeicda_free(memory);
}

void* __cdecl default_heap_allocate(
    void* heap, std::uint32_t flags, std::size_t size) noexcept {
  return koeicda_crt_dependencies().heap_allocate(heap, flags, size);
}

void* __cdecl default_heap_reallocate(
    void* heap, std::uint32_t flags, void* memory,
    std::size_t size) noexcept {
  return koeicda_crt_dependencies().heap_reallocate(
      heap, flags, memory, size);
}

void __cdecl default_lock(int lock_number) noexcept {
  koeicda_runtime_dependencies().lock(lock_number);
}

void __cdecl default_unlock(int lock_number) noexcept {
  koeicda_runtime_dependencies().unlock(lock_number);
}

void* __cdecl default_find_small_block(std::uint32_t address) noexcept {
  return find_small_block_containing(address);
}

void* __cdecl default_allocate_small_block(std::uint32_t size) noexcept {
  return koeicda_crt_dependencies().allocate_small_block(size);
}

void __cdecl default_free_small_block(void* block, void* memory) noexcept {
  koeicda_crt_dependencies().free_small_block(block, memory);
}

std::uint32_t __cdecl default_call_new_handler(std::uint32_t size) noexcept {
  return static_cast<std::uint32_t>(call_new_handler(size));
}

KoeicdaReallocDependencies make_default_dependencies() noexcept {
  auto& crt = koeicda_crt_dependencies();
  auto& runtime = koeicda_runtime_dependencies();
  return {
      &default_malloc_memory,
      &default_free_memory,
      &default_heap_allocate,
      &default_heap_reallocate,
      &default_lock,
      &default_unlock,
      &default_find_small_block,
      &resize_small_block,
      &default_allocate_small_block,
      &default_free_small_block,
      &koeicda_memory_copy,
      &default_call_new_handler,
      &crt.heap_handle,
      &crt.heap_mode,
      &crt.small_block_heap.region_size,
      &runtime.new_handler_mode,
  };
}

KoeicdaReallocDependencies dependencies = make_default_dependencies();

std::uint32_t load_word(const void* address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

std::uint32_t small_block_payload_size(void* memory) noexcept {
  return load_word(static_cast<std::uint8_t*>(memory) - 4U) - 1U;
}

std::uint32_t normalized_allocation_size(std::uint32_t size) noexcept {
  if (size == 0U) size = 1U;
  return (size + 15U) & 0xFFFFFFF0U;
}

}  // namespace

KoeicdaReallocDependencies& koeicda_realloc_dependencies() noexcept {
  return dependencies;
}

void reset_koeicda_realloc_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

void* __cdecl reallocate_memory(void* memory, std::uint32_t size) noexcept {
  if (memory == nullptr) return dependencies.malloc_memory(size);
  if (size == 0U) {
    dependencies.free_memory(memory);
    return nullptr;
  }

  auto request_size = size;
  for (;;) {
    void* result = nullptr;
    auto& heap_mode = resolve_koeicda_crt_heap_mode(
        dependencies.heap_mode);
    auto& heap_handle = resolve_koeicda_crt_heap_handle(
        dependencies.heap_handle);
    if (heap_mode == 3U) {
      if (request_size <= kMaximumHeapRequest) {
        dependencies.lock(4);
        void* region = dependencies.find_small_block(
            static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(memory)));
        if (region != nullptr) {
          if (request_size <=
              resolve_koeicda_crt_small_block_region_size(
                  dependencies.small_block_threshold)) {
            if (dependencies.resize_small_block(
                    region, memory, request_size) != 0) {
              result = memory;
            } else {
              result = dependencies.allocate_small_block(request_size);
              if (result != nullptr) {
                const auto count = std::min(
                    small_block_payload_size(memory), request_size);
                dependencies.memory_copy(result, memory, count);
                region = dependencies.find_small_block(
                    static_cast<std::uint32_t>(
                        reinterpret_cast<std::uintptr_t>(memory)));
                dependencies.free_small_block(region, memory);
              }
            }
          }

          if (result == nullptr) {
            request_size = normalized_allocation_size(request_size);
            result = dependencies.heap_allocate(
                heap_handle, 0U, request_size);
            if (result != nullptr) {
              const auto count =
                  std::min(small_block_payload_size(memory), request_size);
              dependencies.memory_copy(result, memory, count);
              dependencies.free_small_block(region, memory);
            }
          }
        }
        dependencies.unlock(4);
        if (region == nullptr) {
          request_size = normalized_allocation_size(request_size);
          result = dependencies.heap_reallocate(
              heap_handle, 0U, memory, request_size);
        }
      }
    } else if (request_size <= kMaximumHeapRequest) {
      result = dependencies.heap_reallocate(
          heap_handle, 0U, memory,
          request_size == 0U ? 1U : request_size);
    }

    if (result != nullptr) return result;
    if (resolve_koeicda_new_handler_mode(dependencies.new_handler_mode) ==
        0U) {
      return nullptr;
    }
    if (dependencies.call_new_handler(request_size) == 0U) return nullptr;
  }
}

}  // namespace caocao::native
