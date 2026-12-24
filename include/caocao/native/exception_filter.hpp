#pragma once

#include <cstdint>

namespace caocao::native {

using ExceptionHandlerEntry = std::uint32_t(__cdecl*)(
    std::uint32_t signal, std::uint32_t context) noexcept;
using UnhandledExceptionFilterEntry = std::int32_t(__stdcall*)(
    void* exception_pointers) noexcept;

struct ExceptionFilterDependencies {
  UnhandledExceptionFilterEntry unhandled_exception_filter;
  std::uint32_t* active_exception_context;
  std::uint32_t* handler_record_first;
  std::uint32_t* handler_record_count;
  std::uint32_t* floating_point_exception_code;
};

ExceptionFilterDependencies& exception_filter_dependencies() noexcept;
void reset_exception_filter_dependencies() noexcept;

// Implements the native structured-exception filter. Resolve the exception code
// through the fixed registered table. Missing records and zero payloads go to
// UnhandledExceptionFilter. Payload sentinels 5 and 1 short-circuit to 1 and -1.
// Other handlers are cleared before invocation. A secondary selector of 8 first
// clears the configured registered-record range, maps the record primary code to
// the native floating-point selector, and receives the temporary selector while
// the global context is installed. The function always returns -1 after invoking
// a registered handler and restores the mapped code and active context afterward.
std::int32_t __cdecl filter_structured_exception(
    std::uint32_t exception_code, void* exception_pointers) noexcept;

}  // namespace caocao::native
