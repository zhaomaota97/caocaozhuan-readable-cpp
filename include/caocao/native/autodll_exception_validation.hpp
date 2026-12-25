#pragma once

#include <caocao/native/autodll_stack_overflow.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

struct AutoDllThreadContext {
  void* exception_registration;
  void* stack_base;
  void* stack_limit;
};

using AutoDllThreadContextEntry = void(__cdecl*)(
    AutoDllThreadContext* context) noexcept;
using AutoDllExceptionValidateQueryEntry = std::size_t(__stdcall*)(
    const void* address, void* information,
    std::size_t information_size) noexcept;
using AutoDllInterlockedExchangeEntry = std::int32_t(__stdcall*)(
    volatile std::int32_t* target, std::int32_t value) noexcept;

struct AutoDllExceptionValidationState {
  std::uint32_t count;
  std::array<std::uint32_t, 16> page_bases;
  volatile std::int32_t lock;
};

struct AutoDllExceptionValidationDependencies {
  AutoDllExceptionValidationState* state;
  AutoDllThreadContextEntry get_thread_context;
  AutoDllExceptionValidateQueryEntry virtual_query;
  AutoDllInterlockedExchangeEntry interlocked_exchange;
};

AutoDllExceptionValidationDependencies&
autodll_exception_validation_dependencies() noexcept;
void reset_autodll_exception_validation_dependencies() noexcept;

// Native entry 0x1000442E. Reject misaligned function tables and tables inside
// the current stack. Accept an all-ones registration count immediately;
// otherwise validate descending scope entries, handler stack containment,
// executable image sections and the native 16-entry validated-page cache.
std::uint32_t __cdecl validate_autodll_exception_registration(
    void* registration) noexcept;

AutoDllExceptionValidationState autodll_exception_validation_state() noexcept;

}  // namespace caocao::native
