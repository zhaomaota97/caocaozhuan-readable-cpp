#pragma once

#include <cstdint>

namespace caocao::native {

using AutoDllCallback = std::uint32_t(__cdecl*)();
using AutoDllThreadNotificationEntry =
    std::uint32_t(__cdecl*)(void*, std::uint32_t, std::uint32_t);
using AutoDllCxxExceptionEntry =
    std::uint32_t(__cdecl*)(std::uint32_t, void*);

struct AutoDllRuntimeDispatchDependencies {
  AutoDllThreadNotificationEntry notify_thread_event;
  AutoDllCxxExceptionEntry handle_cxx_exception;
};

AutoDllRuntimeDispatchDependencies&
autodll_runtime_dispatch_dependencies() noexcept;
void reset_autodll_runtime_dispatch_dependencies() noexcept;

std::uint32_t __cdecl notify_autodll_thread_with_payload(
    void* payload) noexcept;
std::uint32_t __cdecl notify_autodll_empty_thread() noexcept;

// The shipped callback-range iterator receives its start pointer in EAX. This
// readable entry point carries the same inputs as ordinary arguments; callers
// in the recovered runtime bind the register convention at the boundary.
std::uint32_t invoke_autodll_callback_range(
    AutoDllCallback* begin, AutoDllCallback* end) noexcept;

std::uint32_t __cdecl classify_autodll_cxx_exception(
    std::uint32_t exception_code, void* exception_record) noexcept;
std::uint32_t translate_autodll_exception_code(
    std::uint32_t exception_code) noexcept;

}  // namespace caocao::native
