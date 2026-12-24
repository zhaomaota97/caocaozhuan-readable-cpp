#pragma once

#include <caocao/native/autodll_thread_record.hpp>

namespace caocao::native {

using AutoDllThreadLocaleGetRecordEntry =
    AutoDllThreadRecord*(__cdecl*)() noexcept;
using AutoDllThreadLocaleReleaseEntry =
    void(__cdecl*)(AutoDllLocaleInfo*) noexcept;

struct AutoDllThreadLocaleDependencies {
  AutoDllThreadLocaleGetRecordEntry get_thread_record;
  AutoDllThreadLocaleReleaseEntry release_locale;
  AutoDllLocaleInfo* default_locale_information;
  AutoDllLocaleInfo* static_locale_information;
};

AutoDllThreadLocaleDependencies&
autodll_thread_locale_dependencies() noexcept;
void reset_autodll_thread_locale_dependencies() noexcept;

// Native entry 0x10002B87. If the thread currently uses a non-default locale,
// decrement its reference tree, install the process default locale, increment
// that default's reference tree, and destroy the old locale when its count
// reaches zero. Return the record's resulting locale pointer.
AutoDllLocaleInfo* __cdecl restore_autodll_thread_locale() noexcept;

}  // namespace caocao::native
