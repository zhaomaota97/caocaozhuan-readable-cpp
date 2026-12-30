#include "support/autodll_locale_release_fixture.hpp"

#include <iostream>
#include <caocao/native/autodll_calloc.hpp>
#include <caocao/native/autodll_free.hpp>
#include <caocao/native/autodll_locale_cleanup.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {

int released_subtable_entries = 0;
int mapped_free_entries = 0;
int mapped_time_entries = 0;
constexpr std::uintptr_t kMappedStateBase = 0x10000000U;
constexpr std::uintptr_t kMappedStateSize = 0x20000U;
constexpr std::uintptr_t kNativeDefaultTime = 0x1000A474U;
constexpr std::uintptr_t kNativeDefaultShared = 0x1000A478U;
constexpr std::uintptr_t kNativeDefaultCategory = 0x1000A5BCU;
constexpr std::uintptr_t kNativeDefaultMonetary = 0x1000A5C0U;
constexpr std::uintptr_t kNativeDefaultNumeric = 0x1000A5C4U;

void __cdecl record_release(void*) noexcept {
  ++released_subtable_entries;
}

void __cdecl record_mapped_free(void*) noexcept {
  ++mapped_free_entries;
}

void __cdecl record_mapped_time(
    caocao::native::AutoDllLocaleTimeData*) noexcept {
  ++mapped_time_entries;
}

bool production_defaults_are_wired() {
  using namespace caocao::native;

  reset_autodll_runtime_allocator_dependencies();
  reset_autodll_calloc_dependencies();
  reset_autodll_free_dependencies();
  auto& allocator = autodll_runtime_allocator_dependencies();
  allocator.state->startup_mode = 2U;
  allocator.state->heap = ::GetProcessHeap();
  allocator.state->small_allocation_limit = 0U;

  reset_autodll_locale_cleanup_dependencies();
  autodll_locale_cleanup_dependencies().free_memory = &record_release;
  reset_autodll_locale_release_dependencies();
  if (autodll_locale_release_dependencies().free_memory !=
      &free_autodll_block) return false;

  auto* const info = static_cast<AutoDllLocaleInfo*>(
      allocate_autodll_zeroed_block(1U, sizeof(AutoDllLocaleInfo)));
  auto* const shared =
      allocate_autodll_zeroed_block(1U, 10U * sizeof(void*));
  auto* const marker = static_cast<std::uint32_t*>(
      allocate_autodll_zeroed_block(1U, sizeof(std::uint32_t)));
  auto* const numeric = static_cast<std::uint32_t*>(
      allocate_autodll_zeroed_block(1U, sizeof(std::uint32_t)));
  auto* const monetary = static_cast<std::uint32_t*>(
      allocate_autodll_zeroed_block(1U, sizeof(std::uint32_t)));
  auto* const time = static_cast<AutoDllLocaleTimeData*>(
      allocate_autodll_zeroed_block(1U, sizeof(AutoDllLocaleTimeData)));
  if (info == nullptr || shared == nullptr || marker == nullptr ||
      numeric == nullptr || monetary == nullptr || time == nullptr) {
    free_autodll_block(info);
    free_autodll_block(shared);
    free_autodll_block(marker);
    free_autodll_block(numeric);
    free_autodll_block(monetary);
    free_autodll_block(time);
    return false;
  }

  void* entries[10]{};
  for (std::uintptr_t index = 0; index < 10U; ++index) {
    entries[index] = reinterpret_cast<void*>(index + 1U);
  }
  std::memcpy(shared, entries, sizeof(entries));

  info->marker = marker;
  info->shared = shared;
  info->numeric_marker = numeric;
  info->monetary_marker = monetary;
  info->time = time;
  released_subtable_entries = 0;
  release_autodll_locale_information(info);

  reset_autodll_locale_cleanup_dependencies();
  reset_autodll_locale_release_dependencies();
  reset_autodll_free_dependencies();
  reset_autodll_calloc_dependencies();
  reset_autodll_runtime_allocator_dependencies();
  return released_subtable_entries == 53;
}

template <typename T>
void write_mapped_value(std::uintptr_t address, T value) noexcept {
  *reinterpret_cast<T*>(address) = value;
}

bool mapped_defaults_are_wired() {
  using namespace caocao::native;
  using namespace autodll_locale_release_test_support;

  auto* const memory = ::VirtualAlloc(
      reinterpret_cast<void*>(kMappedStateBase), kMappedStateSize,
      MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
  if (memory != reinterpret_cast<void*>(kMappedStateBase)) {
    if (memory != nullptr) ::VirtualFree(memory, 0, MEM_RELEASE);
    return false;
  }
  std::memset(memory, 0, kMappedStateSize);

  auto& current = context();
  current.info = {};
  current.default_time = {};
  current.shared_marker = 0;
  current.monetary_marker = 0;
  current.numeric_marker = 0;
  current.category_marker = 0;
  current.trace.clear();

  current.info.marker = &current.default_shared_marker;
  current.info.shared = &current.default_shared_marker;
  current.info.monetary_marker = &current.default_monetary_marker;
  current.info.numeric_marker = &current.default_numeric_marker;
  current.info.category_marker = &current.default_category_marker;
  current.info.time = &current.default_time;

  write_mapped_value<const void*>(kNativeDefaultShared,
                                  current.info.shared);
  write_mapped_value<const void*>(kNativeDefaultMonetary,
                                  current.info.monetary_marker);
  write_mapped_value<const void*>(kNativeDefaultNumeric,
                                  current.info.numeric_marker);
  write_mapped_value<const void*>(kNativeDefaultCategory,
                                  current.info.category_marker);
  write_mapped_value<const void*>(kNativeDefaultTime, current.info.time);

  set_native_image_mapped(true);
  reset_autodll_locale_release_dependencies();
  auto& hooks = autodll_locale_release_dependencies();
  hooks.free_memory = &record_mapped_free;
  hooks.release_monetary = &record_release;
  hooks.release_numeric = &record_release;
  hooks.release_time = &record_mapped_time;
  mapped_free_entries = 0;
  mapped_time_entries = 0;
  released_subtable_entries = 0;

  release_autodll_locale_information(&current.info);
  const bool matched = mapped_free_entries == 1 &&
                       mapped_time_entries == 0 &&
                       released_subtable_entries == 0;

  reset_autodll_locale_release_dependencies();
  set_native_image_mapped(false);
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return matched;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       autodll_locale_release_test_support::load_vectors(argv[1])) {
    std::cout << autodll_locale_release_test_support::run(vector) << '\n';
  }
  if (!production_defaults_are_wired()) return 3;
  if (!mapped_defaults_are_wired()) return 4;
  return 0;
}
