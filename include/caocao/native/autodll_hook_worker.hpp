#pragma once

#include <cstdint>

namespace caocao::native {

using AutoDllCbtHookCallback = std::intptr_t(__stdcall*)(
    std::int32_t hook_code, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept;
using AutoDllWorkerThreadCallback = void(__stdcall*)() noexcept;
using AutoDllCbtHookEntry = std::uintptr_t(__stdcall*)(
    std::int32_t hook_type, AutoDllCbtHookCallback callback,
    std::uintptr_t module, std::uint32_t thread_id) noexcept;
using AutoDllCreateThreadEntry = std::uintptr_t(__stdcall*)(
    void* attributes, std::uintptr_t stack_size,
    AutoDllWorkerThreadCallback start_address, void* parameter,
    std::uint32_t flags, std::uint32_t* thread_id) noexcept;
using AutoDllCallNextHookEntry = std::intptr_t(__stdcall*)(
    std::uintptr_t hook, std::int32_t hook_code, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept;
using AutoDllSleepEntry = void(__stdcall*)(std::uint32_t milliseconds) noexcept;
using AutoDllFindWindowEntry = std::uintptr_t(__stdcall*)(
    const char* class_name, const char* window_name) noexcept;
using AutoDllPostMessageEntry = std::uint32_t(__stdcall*)(
    std::uintptr_t window, std::uint32_t message, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept;
using AutoDllExitThreadEntry = void(__stdcall*)(
    std::uint32_t exit_code) noexcept;

struct AutoDllHookWorkerState {
  std::uint8_t hook_enabled;
  std::uint32_t module_handle;
  std::uint32_t hook_handle;
  std::uint32_t fast_key;
  std::uint32_t delay_time;
  std::uint8_t fast_key_active;
  std::uint8_t shutdown_requested;
};

struct AutoDllHookWorkerDependencies {
  AutoDllHookWorkerState* state;
  AutoDllCbtHookCallback hook_callback;
  AutoDllWorkerThreadCallback thread_callback;
  std::uint32_t(__stdcall* get_current_thread_id)() noexcept;
  AutoDllCbtHookEntry set_hook;
  AutoDllCreateThreadEntry create_thread;
  std::uint32_t(__stdcall* close_handle)(std::uint32_t handle) noexcept;
  AutoDllCallNextHookEntry call_next_hook;
  AutoDllSleepEntry sleep;
  AutoDllFindWindowEntry find_window;
  AutoDllPostMessageEntry post_message;
  AutoDllExitThreadEntry exit_thread;
};

AutoDllHookWorkerDependencies& autodll_hook_worker_dependencies() noexcept;
void reset_autodll_hook_worker_dependencies() noexcept;

// The recovered CBT callback toggles the fast-key byte for a nonnegative
// configured key event and otherwise forwards the event to the previous hook.
std::intptr_t __stdcall run_autodll_cbt_hook(
    std::int32_t hook_code, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept;

// The recovered worker waits for the configured delay, clicks the game window
// while the fast key is active, and exits as soon as shutdown is requested.
void __stdcall run_autodll_hook_worker() noexcept;

// Native entry 0x10001200: when enabled, install the recovered CBT callback
// for the current thread and, only if installation succeeds, create and close
// the recovered zero-argument worker thread.
void __cdecl install_autodll_cbt_hook_and_worker() noexcept;

}  // namespace caocao::native
