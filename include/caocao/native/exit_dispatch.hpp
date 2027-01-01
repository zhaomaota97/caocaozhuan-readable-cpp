#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

using ExitCallback = std::uint32_t(__cdecl*)() noexcept;
using ExitCurrentProcessEntry = std::uintptr_t(__stdcall*)() noexcept;
using ExitTerminateProcessEntry = std::uint32_t(__stdcall*)(
    std::uintptr_t process, std::uint32_t code) noexcept;
using ExitProcessEntry = std::uint32_t(__stdcall*)(
    std::uint32_t code) noexcept;

struct ExitDispatchState {
  std::uint32_t exit_initialized = 0;
  std::uint32_t shutdown_started = 0;
  std::uint8_t shutdown_mode = 0;
  std::array<std::uintptr_t, 16> dynamic_callbacks{};
  std::uintptr_t dynamic_storage_begin = 0;
  std::uintptr_t dynamic_storage_end = 0;
  std::array<std::uintptr_t, 1> first_registered_callbacks{};
  std::array<std::uintptr_t, 2> second_registered_callbacks{};
};

struct ExitDispatchDependencies {
  ExitCurrentProcessEntry get_current_process;
  ExitTerminateProcessEntry terminate_process;
  ExitProcessEntry exit_process;
};

ExitDispatchState& exit_dispatch_state() noexcept;
void reset_exit_dispatch_state() noexcept;
std::uint32_t& exit_dispatch_initialized() noexcept;
std::uint32_t& exit_dispatch_started() noexcept;
std::uint8_t& exit_dispatch_shutdown_mode() noexcept;
std::uintptr_t& exit_dispatch_dynamic_begin() noexcept;
std::uintptr_t& exit_dispatch_dynamic_end() noexcept;
std::array<std::uintptr_t, 1>& exit_dispatch_first_callbacks() noexcept;
std::array<std::uintptr_t, 2>& exit_dispatch_second_callbacks() noexcept;

ExitDispatchDependencies& exit_dispatch_dependencies() noexcept;
void reset_exit_dispatch_dependencies() noexcept;

// Invoke every nonzero callback in the native half-open range. The range
// comparison and advancement are unsigned, and callback results are ignored.
void __cdecl call_exit_callback_range(
    const std::uintptr_t* begin, const std::uintptr_t* end) noexcept;

// Set the shutdown flags, optionally invoke dynamic and registered shutdown
// callbacks in native order, and request process exit with the supplied code.
// Termination and process exit are replaceable at their imported boundaries.
void __cdecl exit_process_dispatch(
    std::uint32_t code, std::uint32_t second, std::uint32_t third) noexcept;

}  // namespace caocao::native
