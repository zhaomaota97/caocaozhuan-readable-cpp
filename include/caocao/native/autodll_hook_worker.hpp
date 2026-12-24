#pragma once

#include <cstdint>

namespace caocao::native {

using AutoDllCbtHookEntry = std::uintptr_t(__stdcall*)(
    std::int32_t hook_type, std::uintptr_t callback,
    std::uintptr_t module, std::uint32_t thread_id) noexcept;
using AutoDllCreateThreadEntry = std::uintptr_t(__stdcall*)(
    void* attributes, std::uintptr_t stack_size,
    std::uintptr_t start_address, void* parameter,
    std::uint32_t flags, std::uint32_t* thread_id) noexcept;

struct AutoDllHookWorkerState {
  std::uint8_t hook_enabled;
  std::uint32_t module_handle;
  std::uint32_t hook_handle;
};

struct AutoDllHookWorkerDependencies {
  AutoDllHookWorkerState* state;
  std::uintptr_t hook_callback;
  std::uintptr_t thread_callback;
  std::uint32_t(__stdcall* get_current_thread_id)() noexcept;
  AutoDllCbtHookEntry set_hook;
  AutoDllCreateThreadEntry create_thread;
  std::uint32_t(__stdcall* close_handle)(std::uint32_t handle) noexcept;
};

AutoDllHookWorkerDependencies& autodll_hook_worker_dependencies() noexcept;
void reset_autodll_hook_worker_dependencies() noexcept;

// Native entry 0x10001200: when enabled, install the module CBT hook for the
// current thread and, only if installation succeeds, create and close the
// zero-argument worker thread.
void __cdecl install_autodll_cbt_hook_and_worker() noexcept;

}  // namespace caocao::native
