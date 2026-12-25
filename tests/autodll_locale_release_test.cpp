#include "support/autodll_locale_release_fixture.hpp"

#include <iostream>
#include <caocao/native/autodll_locale_cleanup.hpp>
#include <cstdlib>
#include <cstring>

namespace {

int released_subtable_entries = 0;

void __cdecl record_release(void*) noexcept {
  ++released_subtable_entries;
}

bool production_defaults_are_wired() {
  using namespace caocao::native;

  reset_autodll_locale_cleanup_dependencies();
  autodll_locale_cleanup_dependencies().free_memory = &record_release;
  reset_autodll_locale_release_dependencies();

  auto* const info = static_cast<AutoDllLocaleInfo*>(
      std::calloc(1U, sizeof(AutoDllLocaleInfo)));
  auto* const shared = std::calloc(1U, 10U * sizeof(void*));
  auto* const marker = static_cast<std::uint32_t*>(
      std::calloc(1U, sizeof(std::uint32_t)));
  auto* const numeric = static_cast<std::uint32_t*>(
      std::calloc(1U, sizeof(std::uint32_t)));
  auto* const monetary = static_cast<std::uint32_t*>(
      std::calloc(1U, sizeof(std::uint32_t)));
  auto* const time = static_cast<AutoDllLocaleTimeData*>(
      std::calloc(1U, sizeof(AutoDllLocaleTimeData)));
  if (info == nullptr || shared == nullptr || marker == nullptr ||
      numeric == nullptr || monetary == nullptr || time == nullptr) {
    std::free(info);
    std::free(shared);
    std::free(marker);
    std::free(numeric);
    std::free(monetary);
    std::free(time);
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
  return released_subtable_entries == 53;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  for (const auto& vector :
       autodll_locale_release_test_support::load_vectors(argv[1])) {
    std::cout << autodll_locale_release_test_support::run(vector) << '\n';
  }
  if (!production_defaults_are_wired()) return 3;
  return 0;
}
