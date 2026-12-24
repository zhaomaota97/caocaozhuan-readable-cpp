#pragma once

#include <cstdint>

namespace caocao::native {

using AutoDllLocaleLockEntry = void(__cdecl*)(std::uint32_t index) noexcept;
using AutoDllLocaleUpdateEntry = std::uintptr_t(__cdecl*)() noexcept;

struct AutoDllLocaleUpdateDependencies {
  AutoDllLocaleLockEntry acquire_lock;
  AutoDllLocaleUpdateEntry update_locked;
  AutoDllLocaleLockEntry release_lock;
};

AutoDllLocaleUpdateDependencies&
autodll_locale_update_dependencies() noexcept;
void reset_autodll_locale_update_dependencies() noexcept;

// Native entry 0x10002C48: acquire fixed locale lock 12, invoke the no-argument
// locale update and release lock 12 before returning the update result.
std::uintptr_t __cdecl update_autodll_locale_information() noexcept;

}  // namespace caocao::native
