#include "support/autodll_locale_fixture.hpp"

#include <caocao/native/autodll_calloc.hpp>
#include <caocao/native/autodll_free.hpp>
#include <caocao/native/autodll_runtime_support.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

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
constexpr std::uintptr_t kDefaultLocale = 0x1000A4A8U;
constexpr std::uintptr_t kDefaultCodePage = 0x1000A4B8U;
constexpr std::uintptr_t kGetStringTypeMode = 0x1000A4C0U;
constexpr std::uintptr_t kMapStringMode = 0x1000A4E8U;

std::uint32_t observed_locale = 0U;

bool production_allocator_defaults_are_wired() {
  using namespace caocao::native;
  reset_autodll_get_string_type_dependencies();
  reset_autodll_lcmap_string_dependencies();
  reset_autodll_convert_code_page_dependencies();
  const auto& get = autodll_get_string_type_dependencies();
  const auto& map = autodll_lcmap_string_dependencies();
  const auto& convert = autodll_convert_code_page_dependencies();
  return get.calloc_memory == &allocate_autodll_zeroed_block &&
         get.free_memory == &free_autodll_block &&
         map.allocate_memory == &allocate_autodll_with_new_handler &&
         map.free_memory == &free_autodll_block &&
         convert.calloc_memory == &allocate_autodll_zeroed_block &&
         convert.free_memory == &free_autodll_block;
}

std::int32_t __cdecl mapped_ansi_code_page(
    std::uint32_t locale) noexcept {
  observed_locale = locale;
  return 0x3A8;
}

int __stdcall mapped_get_string_type_a(
    std::uint32_t locale, std::uint32_t, const char*, int,
    std::uint16_t*) noexcept {
  observed_locale = locale;
  return 7;
}

int __stdcall mapped_map_string_a(
    std::uint32_t locale, std::uint32_t, const char*, int, char*,
    int) noexcept {
  observed_locale = locale;
  return 11;
}

template <typename T>
void write_mapped_value(std::uintptr_t address, T value) noexcept {
  *reinterpret_cast<T*>(address) = value;
}

bool run_mapped_default_state_test() noexcept {
  auto* const memory = ::VirtualAlloc(
      reinterpret_cast<void*>(kMappedStateBase), kMappedStateSize,
      MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
  if (memory != reinterpret_cast<void*>(kMappedStateBase)) {
    if (memory != nullptr) ::VirtualFree(memory, 0, MEM_RELEASE);
    return false;
  }

  std::memset(memory, 0, kMappedStateSize);
  write_mapped_value<std::uint32_t>(kDefaultLocale, 0x409U);
  write_mapped_value<std::uint32_t>(kDefaultCodePage, 0x3A8U);
  write_mapped_value<std::uint32_t>(kGetStringTypeMode, 2U);
  write_mapped_value<std::uint32_t>(kMapStringMode, 2U);

  caocao::native::set_native_image_mapped(true);
  caocao::native::reset_autodll_get_string_type_dependencies();
  caocao::native::reset_autodll_lcmap_string_dependencies();

  auto& get_hooks = caocao::native::autodll_get_string_type_dependencies();
  const auto saved_get_hooks = get_hooks;
  get_hooks.ansi_code_page = &mapped_ansi_code_page;
  get_hooks.get_string_type_a = &mapped_get_string_type_a;

  observed_locale = 0U;
  std::uint16_t types[2]{};
  const bool get_used_native_defaults =
      caocao::native::get_autodll_string_type_a(
          1U, "A", 1, types, 0U, 0U, 0) == 7 &&
      observed_locale == 0x409U &&
      *reinterpret_cast<std::uint32_t*>(kGetStringTypeMode) == 2U;
  get_hooks = saved_get_hooks;

  auto& map_hooks = caocao::native::autodll_lcmap_string_dependencies();
  const auto saved_map_hooks = map_hooks;
  map_hooks.ansi_code_page = &mapped_ansi_code_page;
  map_hooks.map_string_a = &mapped_map_string_a;

  observed_locale = 0U;
  char output[2]{};
  const bool map_used_native_defaults =
      caocao::native::map_autodll_string_a(
          0U, 0U, "A", 1, output, 2, 0U, 0) == 11 &&
      observed_locale == 0x409U &&
      *reinterpret_cast<std::uint32_t*>(kMapStringMode) == 2U;
  map_hooks = saved_map_hooks;

  if (!get_used_native_defaults || !map_used_native_defaults) {
    std::cerr << "mapped state: get=" << get_used_native_defaults
              << " map=" << map_used_native_defaults
              << " locale=" << std::hex << observed_locale
              << " get-mode="
              << *reinterpret_cast<std::uint32_t*>(kGetStringTypeMode)
              << " map-mode="
              << *reinterpret_cast<std::uint32_t*>(kMapStringMode)
              << std::dec << '\n';
  }

  caocao::native::set_native_image_mapped(false);
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return get_used_native_defaults && map_used_native_defaults;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_locale_test_support;
  for (const auto& vector : load_vectors(argv[1])) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << '\n';
      std::cerr << "actual: " << actual << '\n';
      std::cerr << "expected: " << vector.expected << '\n';
      return 1;
    }
  }
  if (!production_allocator_defaults_are_wired()) return 3;
  if (!run_mapped_default_state_test()) {
    std::cerr << "FAILED: AutoDLL locale mapped defaults"
              << " (last error " << ::GetLastError() << ")\n";
    return 1;
  }
  std::cout << "AutoDLL locale tests passed\n";
  return 0;
}
