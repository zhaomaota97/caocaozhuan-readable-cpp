#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

struct AutoDllLocaleCleanupState {
  std::array<const void*, 3> default_numeric{};
  std::array<const void*, 3> static_numeric{};
  std::array<const void*, 7> default_monetary{};
  std::array<const void*, 7> static_monetary{};
};

using AutoDllLocaleFreeEntry = void(__cdecl*)(void*) noexcept;

struct AutoDllLocaleCleanupDependencies {
  AutoDllLocaleCleanupState* state;
  AutoDllLocaleFreeEntry free_memory;
};

AutoDllLocaleCleanupDependencies&
autodll_locale_cleanup_dependencies() noexcept;
void reset_autodll_locale_cleanup_dependencies() noexcept;

// Native entry 0x10004ADF: release all 43 locale-time pointer slots in the
// shipped non-sequential order. Null slots still enter the native free path.
void __cdecl release_autodll_locale_time_data(
    const std::uint8_t* data) noexcept;

// Native entry 0x10004C6F: release three numeric locale strings unless they
// alias the process-default or static-default slot at the same index.
void __cdecl release_autodll_locale_numeric_data(
    const void* const* data) noexcept;

// Native entry 0x10004CCE: release seven monetary strings at allocation
// offsets 0x0C through 0x24 unless they alias either default table.
void __cdecl release_autodll_locale_monetary_data(
    const std::uint8_t* data) noexcept;

}  // namespace caocao::native
