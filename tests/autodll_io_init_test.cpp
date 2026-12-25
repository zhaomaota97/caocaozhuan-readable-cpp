#include "support/autodll_io_init_fixture.hpp"

#include <caocao/native/native_object_lifecycle.hpp>
#include <array>
#include <cstdint>
#include <cstring>
#include <iostream>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {

constexpr std::uintptr_t kMappedStateBase = 0x10000000U;
constexpr std::uintptr_t kMappedStateSize = 0x20000U;
constexpr std::uintptr_t kNativeCapacity = 0x1000A828U;
constexpr std::uintptr_t kNativeChunks = 0x1000A840U;

std::uint32_t observed_handle_count = 0U;
int freed_chunks = 0;
int deleted_sections = 0;

void __stdcall mapped_startup_information(void* information) noexcept {
  std::memset(information, 0, 0x44U);
}

std::uint32_t __stdcall mapped_file_type(std::uint32_t) noexcept {
  return 0U;
}

std::uint32_t __stdcall mapped_standard_handle(std::uint32_t) noexcept {
  return 0xFFFFFFFFU;
}

std::int32_t __stdcall mapped_set_handle_count(std::uint32_t count) noexcept {
  observed_handle_count = count;
  return 1;
}

void __stdcall mapped_delete_critical_section(void*) noexcept {
  ++deleted_sections;
}

alignas(caocao::native::AutoDllIoHandle)
    std::array<caocao::native::AutoDllIoHandle, 32> mapped_chunk{};

void* __cdecl mapped_allocate_chunk(std::uint32_t size) noexcept {
  return size == caocao::native::kAutoDllIoChunkBytes
             ? static_cast<void*>(mapped_chunk.data())
             : nullptr;
}

void __cdecl mapped_free_chunk(void* chunk) noexcept {
  if (chunk == mapped_chunk.data()) ++freed_chunks;
}

template <typename T>
void write_mapped_value(std::uintptr_t address, T value) noexcept {
  *reinterpret_cast<T*>(address) = value;
}

bool mapped_state_is_wired() {
  auto* const memory = ::VirtualAlloc(
      reinterpret_cast<void*>(kMappedStateBase), kMappedStateSize,
      MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
  if (memory != reinterpret_cast<void*>(kMappedStateBase)) {
    if (memory != nullptr) ::VirtualFree(memory, 0, MEM_RELEASE);
    return false;
  }
  std::memset(memory, 0, kMappedStateSize);
  std::memset(mapped_chunk.data(), 0xA5, sizeof(mapped_chunk));

  caocao::native::set_native_image_mapped(true);
  caocao::native::reset_autodll_io_initialization_dependencies();
  auto& hooks = caocao::native::autodll_io_initialization_dependencies();
  hooks.get_startup_information = &mapped_startup_information;
  hooks.get_file_type = &mapped_file_type;
  hooks.get_standard_handle = &mapped_standard_handle;
  hooks.set_handle_count = &mapped_set_handle_count;
  hooks.allocate_chunk = &mapped_allocate_chunk;
  hooks.delete_critical_section = &mapped_delete_critical_section;
  hooks.free_chunk = &mapped_free_chunk;
  observed_handle_count = 0U;
  freed_chunks = 0;
  deleted_sections = 0;

  const auto initialization_result =
      caocao::native::initialize_autodll_io_handles();
  auto* const stored_chunk =
      *reinterpret_cast<void**>(kNativeChunks);
  const auto stored_capacity =
      *reinterpret_cast<std::uint32_t*>(kNativeCapacity);
  const bool initialized =
      initialization_result == 0 && stored_capacity == 32U &&
      stored_chunk == mapped_chunk.data() && observed_handle_count == 32U;

  caocao::native::destroy_autodll_io_handles();
  const bool destroyed =
      freed_chunks == 1 && deleted_sections == 0 &&
      *reinterpret_cast<void**>(kNativeChunks) == nullptr &&
      *reinterpret_cast<std::uint32_t*>(kNativeCapacity) == 32U;

  caocao::native::reset_autodll_io_initialization_dependencies();
  caocao::native::set_native_image_mapped(false);
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return initialized && destroyed;
}

}  // namespace

int main() {
  using namespace autodll_io_init_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/autodll_io_init.tsv");
  if (vectors.empty()) {
    std::cerr << "FAILED: AutoDLL I/O vectors are empty\n";
    return 1;
  }
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << "\nC++:    " << actual
                << "\nexpected: " << vector.expected << '\n';
      return 1;
    }
  }
  std::cout << "AutoDLL I/O initialization tests passed\n";
  if (!mapped_state_is_wired()) return 2;
  return 0;
}
