#include "support/autodll_code_page_fixture.hpp"

#include <caocao/native/native_object_lifecycle.hpp>

#include <algorithm>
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
constexpr std::uintptr_t kNativeClassification = 0x1000A600U;
constexpr std::uintptr_t kNativeLocale = 0x1000A5E4U;
constexpr std::uintptr_t kNativeMetadata = 0x1000A710U;
constexpr std::uintptr_t kNativeUpperLowerMap = 0x1000A720U;
constexpr std::uintptr_t kNativeMultibyte = 0x1000A5ECU;
constexpr std::uintptr_t kNativeAutomaticCodePage = 0x1000A3FCU;
constexpr std::uintptr_t kNativeProcessCodePage = 0x1000A4B8U;
constexpr std::uintptr_t kNativeCacheBlock = 0x1000A5E8U;
constexpr std::uintptr_t kNativeCodePage = 0x1000A704U;

std::array<std::uint8_t, 0x220> mapped_allocation{};

template <typename T>
void write_mapped_value(std::uintptr_t address, T value) noexcept {
  std::memcpy(reinterpret_cast<void*>(address), &value, sizeof(value));
}

template <typename T>
T read_mapped_value(std::uintptr_t address) noexcept {
  T value{};
  std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(value));
  return value;
}

int __stdcall mapped_get_code_page_info(
    std::uint32_t, caocao::native::KoeicdaCodePageInfo*) noexcept {
  return 0;
}

void* __cdecl mapped_allocate(std::uint32_t) noexcept {
  return mapped_allocation.data();
}

void __cdecl mapped_free(void*) noexcept {}
void __cdecl mapped_lock(std::uint32_t) noexcept {}
void __cdecl mapped_unlock(std::uint32_t) noexcept {}

bool mapped_state_is_wired() {
  auto* const memory = ::VirtualAlloc(
      reinterpret_cast<void*>(kMappedStateBase), kMappedStateSize,
      MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
  if (memory != reinterpret_cast<void*>(kMappedStateBase)) {
    if (memory != nullptr) ::VirtualFree(memory, 0, MEM_RELEASE);
    return false;
  }
  std::memset(memory, 0, kMappedStateSize);
  auto* const classification =
      reinterpret_cast<std::uint8_t*>(kNativeClassification);
  auto* const metadata = reinterpret_cast<std::uint8_t*>(kNativeMetadata);
  auto* const upper_lower =
      reinterpret_cast<std::uint8_t*>(kNativeUpperLowerMap);
  std::fill_n(classification, 0x101, 0xA5U);
  std::fill_n(metadata, 10, 0x5AU);
  std::fill_n(upper_lower, 0x100, 0x77U);
  write_mapped_value<std::uint32_t>(kNativeLocale, 0x11111111U);
  write_mapped_value<std::uint32_t>(kNativeCodePage, 0x22222222U);
  write_mapped_value<std::uint32_t>(kNativeMultibyte, 0x33333333U);
  write_mapped_value<std::uint32_t>(kNativeAutomaticCodePage, 0x44444444U);
  write_mapped_value<std::uint32_t>(kNativeProcessCodePage, 936U);
  auto* const preserved_cache = reinterpret_cast<std::uint8_t*>(
      kMappedStateBase + 0x10000U);
  write_mapped_value<std::uint8_t*>(kNativeCacheBlock, preserved_cache);

  caocao::native::set_native_image_mapped(true);
  caocao::native::reset_autodll_code_page_dependencies();
  auto& hooks = caocao::native::autodll_code_page_dependencies();
  hooks.get_code_page_info = &mapped_get_code_page_info;
  hooks.allocate_memory = &mapped_allocate;
  hooks.free_memory = &mapped_free;
  hooks.acquire_lock = &mapped_lock;
  hooks.release_lock = &mapped_unlock;

  caocao::native::reset_autodll_sbcs_state();
  bool matched =
      std::all_of(classification, classification + 0x101,
                  [](std::uint8_t value) { return value == 0U; }) &&
      std::all_of(metadata, metadata + 10,
                  [](std::uint8_t value) { return value == 0U; }) &&
      read_mapped_value<std::uint32_t>(kNativeLocale) == 0U &&
      read_mapped_value<std::uint32_t>(kNativeCodePage) == 0U &&
      read_mapped_value<std::uint32_t>(kNativeMultibyte) == 0U &&
      read_mapped_value<std::uint8_t*>(kNativeCacheBlock) ==
          preserved_cache &&
      upper_lower[0] == 0x77U;

  write_mapped_value<std::uint32_t>(kNativeCodePage, 0x36U);
  write_mapped_value<std::uint32_t>(kNativeLocale, 0x409U);
  caocao::native::set_autodll_sbcs_upper_lower();
  matched =
      matched && (classification['A' + 1] & 0x10U) == 0x10U &&
      (classification['a' + 1] & 0x20U) == 0x20U &&
      upper_lower['A'] == 'a' && upper_lower['a'] == 'A';

  matched = matched &&
      caocao::native::install_autodll_multibyte_code_page(936U) == 0 &&
      read_mapped_value<std::uint32_t>(kNativeCodePage) == 936U &&
      read_mapped_value<std::uint32_t>(kNativeLocale) == 0x804U &&
      read_mapped_value<std::uint32_t>(kNativeMultibyte) == 1U &&
      read_mapped_value<std::uint32_t>(kNativeMetadata) == 0xA3DAA3C1U &&
      (classification[0x82] & 0x0CU) == 0x0CU;

  write_mapped_value<std::uint8_t*>(kNativeCacheBlock, nullptr);
  write_mapped_value<std::uint32_t>(kNativeCodePage, 0U);
  mapped_allocation.fill(0xA5U);
  matched = matched &&
      caocao::native::set_autodll_multibyte_code_page(-4) == 0 &&
      read_mapped_value<std::uint32_t>(kNativeAutomaticCodePage) == 1U &&
      read_mapped_value<std::uint8_t*>(kNativeCacheBlock) ==
          mapped_allocation.data() &&
      mapped_allocation[0x04] == 0xA8U && mapped_allocation[0x05] == 0x03U &&
      mapped_allocation[0x08] == 1U &&
      mapped_allocation[0x0C] == 0x04U && mapped_allocation[0x0D] == 0x08U;

  caocao::native::reset_autodll_code_page_dependencies();
  caocao::native::set_native_image_mapped(false);
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return matched;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  if (!mapped_state_is_wired()) return 1;
  using namespace autodll_code_page_test_support;
  for (const auto& vector : load_vectors(argv[1])) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << '\n';
      std::cerr << "actual: " << actual << '\n';
      std::cerr << "expected: " << vector.expected << '\n';
      return 1;
    }
  }
  std::cout << "AutoDLL code-page tests passed\n";
  return 0;
}
