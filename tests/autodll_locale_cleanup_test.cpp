#include "support/autodll_locale_cleanup_fixture.hpp"

#include <caocao/native/autodll_free.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <array>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <vector>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {

constexpr std::uintptr_t kMappedStateBase = 0x10000000U;
constexpr std::uintptr_t kMappedStateSize = 0x20000U;
constexpr std::uintptr_t kNativeDefaultLocale = 0x100097ECU;
constexpr std::uintptr_t kNativeStaticNumeric = 0x100097BCU;
constexpr std::uintptr_t kNativeStaticMonetary = 0x100097C8U;
constexpr std::uintptr_t kMappedDefaultLocale = 0x10001000U;

std::vector<void*> mapped_frees;

bool production_free_default_is_wired() {
  caocao::native::reset_autodll_locale_cleanup_dependencies();
  return caocao::native::autodll_locale_cleanup_dependencies().free_memory ==
         &caocao::native::free_autodll_block;
}

void __cdecl record_mapped_free(void* memory) noexcept {
  mapped_frees.push_back(memory);
}

template <typename T>
void write_mapped_value(std::uintptr_t address, T value) noexcept {
  *reinterpret_cast<T*>(address) = value;
}

bool run_mapped_default_tables_test() noexcept {
  auto* const memory = ::VirtualAlloc(
      reinterpret_cast<void*>(kMappedStateBase), kMappedStateSize,
      MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
  if (memory != reinterpret_cast<void*>(kMappedStateBase)) {
    if (memory != nullptr) ::VirtualFree(memory, 0, MEM_RELEASE);
    return false;
  }
  std::memset(memory, 0, kMappedStateSize);

  std::array<void*, 16> table{};
  for (auto& value : table) value = &value;

  write_mapped_value<const void*>(
      kNativeDefaultLocale, reinterpret_cast<void*>(kMappedDefaultLocale));
  write_mapped_value<const void*>(kMappedDefaultLocale, table[0]);
  write_mapped_value<const void*>(
      kNativeStaticNumeric + sizeof(void*), table[1]);
  write_mapped_value<const void*>(kMappedDefaultLocale + 0x0CU, table[3]);
  write_mapped_value<const void*>(
      kNativeStaticMonetary + 6U * sizeof(void*), table[9]);

  caocao::native::set_native_image_mapped(true);
  caocao::native::reset_autodll_locale_cleanup_dependencies();
  caocao::native::autodll_locale_cleanup_dependencies().free_memory =
      &record_mapped_free;
  mapped_frees.clear();

  caocao::native::release_autodll_locale_numeric_data(table.data());
  caocao::native::release_autodll_locale_monetary_data(
      reinterpret_cast<const std::uint8_t*>(table.data()));

  const std::vector<void*> expected = {
      table[2], table[4], table[5], table[6], table[7], table[8]};
  const bool matched = mapped_frees == expected;

  caocao::native::reset_autodll_locale_cleanup_dependencies();
  caocao::native::set_native_image_mapped(false);
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return matched;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_locale_cleanup_test_support;
  for (const auto& vector : load_vectors(argv[1])) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << '\n';
      std::cerr << "actual: " << actual << '\n';
      std::cerr << "expected: " << vector.expected << '\n';
      return 1;
    }
  }
  std::cout << "AutoDLL locale cleanup tests passed\n";
  if (!production_free_default_is_wired()) return 3;
  if (!run_mapped_default_tables_test()) return 1;
  return 0;
}
