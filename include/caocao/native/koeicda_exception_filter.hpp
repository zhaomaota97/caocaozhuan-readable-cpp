#pragma once

#include <cstdint>

namespace caocao::native {

struct KoeicdaExceptionRecord {
  std::uint32_t primary;
  std::uint32_t secondary;
  std::uint32_t payload;
};

static_assert(sizeof(KoeicdaExceptionRecord) == 0x0cU);

using KoeicdaExceptionRecordResolver = KoeicdaExceptionRecord*(__cdecl*)(
    std::uint32_t initializer_address) noexcept;
using KoeicdaUnhandledExceptionFilter = std::int32_t(__stdcall*)(
    void* exception_pointers) noexcept;

struct KoeicdaExceptionFilterDependencies {
  KoeicdaExceptionRecordResolver resolve_records;
  KoeicdaUnhandledExceptionFilter unhandled_exception_filter;
  std::uint32_t* registered_record_count;
  std::uint32_t* floating_clear_first;
  std::uint32_t* floating_clear_count;
};

KoeicdaExceptionFilterDependencies&
koeicda_exception_filter_dependencies() noexcept;
void reset_koeicda_exception_filter_dependencies() noexcept;

// Native entry 0x100021FD. Resolve the thread's fixed exception-record table,
// search its registered count with the native twelve-byte stride, and dispatch
// the selected callback. Missing records or payloads call the unhandled filter;
// payload sentinels 5 and 1 return 1 and -1. Normal callbacks observe the
// exception pointers at thread offset 0x58. Selector 8 clears the configured
// payload range, temporarily publishes the mapped floating-point selector at
// thread offset 0x5C, invokes the two-argument callback with selector 8 and the
// mapped value, restores that selector, then restores the prior exception
// pointers and returns -1. Every other callback is cleared from its record and
// receives its selector as one argument only.
std::int32_t __cdecl filter_koeicda_structured_exception(
    std::uint32_t exception_code, void* exception_pointers) noexcept;

}  // namespace caocao::native
