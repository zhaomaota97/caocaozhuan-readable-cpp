#include "support/autodll_thread_record_fixture.hpp"

#include <caocao/native/autodll_thread_cleanup.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {

constexpr std::uintptr_t kMappedStateBase = 0x10000000U;
constexpr std::uintptr_t kMappedStateSize = 0x20000U;
constexpr std::uintptr_t kNativeFlsIndex = 0x10009068U;

std::array<std::uint8_t, 0x8C> mapped_existing{};
std::string mapped_events;
std::uint32_t mapped_saved_error = 0;
std::uint32_t mapped_restored_error = 0;

template <typename T>
void write_mapped_value(std::uintptr_t address, T value) noexcept {
  std::memcpy(reinterpret_cast<void*>(address), &value, sizeof(value));
}

std::uint32_t __stdcall mapped_get_last_error() noexcept {
  return mapped_saved_error;
}

void* __stdcall mapped_get_tls_value(std::uint32_t index) noexcept {
  mapped_events += "get:" + std::to_string(index) + ';';
  return mapped_existing.data();
}

void __stdcall mapped_set_last_error(std::uint32_t error) noexcept {
  mapped_restored_error = error;
}

bool mapped_record_lookup_is_wired() {
  auto* const memory = ::VirtualAlloc(
      reinterpret_cast<void*>(kMappedStateBase), kMappedStateSize,
      MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
  if (memory != reinterpret_cast<void*>(kMappedStateBase)) {
    if (memory != nullptr) ::VirtualFree(memory, 0, MEM_RELEASE);
    return false;
  }
  std::memset(memory, 0, kMappedStateSize);
  write_mapped_value<std::int32_t>(kNativeFlsIndex, 6);
  caocao::native::reset_autodll_thread_cleanup_dependencies();
  caocao::native::reset_autodll_thread_record_dependencies();
  auto& hooks = caocao::native::autodll_thread_record_dependencies();
  hooks.get_last_error = &mapped_get_last_error;
  hooks.get_tls_value = &mapped_get_tls_value;
  hooks.set_last_error = &mapped_set_last_error;
  caocao::native::set_native_image_mapped(true);

  mapped_events.clear();
  mapped_saved_error = 0x91U;
  mapped_restored_error = 0U;
  auto* const record =
      caocao::native::get_or_create_autodll_thread_record();
  const auto matched = record == reinterpret_cast<
                           caocao::native::AutoDllThreadRecord*>(
                           mapped_existing.data()) &&
      mapped_events == "get:6;" && mapped_restored_error == 0x91U;

  caocao::native::set_native_image_mapped(false);
  caocao::native::reset_autodll_thread_record_dependencies();
  caocao::native::reset_autodll_thread_cleanup_dependencies();
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return matched;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  if (!mapped_record_lookup_is_wired()) return 1;
  using namespace autodll_thread_record_test_support;
  for (const auto& vector : load_vectors(argv[1])) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << "\nactual:   " << actual
                << "\nexpected: " << vector.expected << '\n';
      return 1;
    }
  }
  std::cout << "AutoDLL thread-record tests passed\n";
  return 0;
}
