#pragma once

#include <caocao/native/autodll_thread_record.hpp>

namespace caocao::native {

using AutoDllLocaleReleaseFreeEntry = void(__cdecl*)(void*) noexcept;
using AutoDllLocaleReleaseSubtableEntry = void(__cdecl*)(void*) noexcept;
using AutoDllLocaleReleaseTimeEntry = void(__cdecl*)(AutoDllLocaleTimeData*) noexcept;

struct AutoDllLocaleReleaseDependencies {
  AutoDllLocaleReleaseFreeEntry free_memory;
  AutoDllLocaleReleaseSubtableEntry release_monetary;
  AutoDllLocaleReleaseSubtableEntry release_numeric;
  AutoDllLocaleReleaseTimeEntry release_time;
  void* default_shared;
  void* default_numeric;
  void* default_monetary;
  void* default_category;
  void* default_time;
};

AutoDllLocaleReleaseDependencies&
autodll_locale_release_dependencies() noexcept;
void reset_autodll_locale_release_dependencies() noexcept;

// Native entry 0x10002AB7. Release a locale record in native dependency order:
// shared monetary/numeric subtables under their shared marker, category and
// time storage under independent markers, then the locale record itself.
void __cdecl release_autodll_locale_information(AutoDllLocaleInfo* info) noexcept;

}  // namespace caocao::native
