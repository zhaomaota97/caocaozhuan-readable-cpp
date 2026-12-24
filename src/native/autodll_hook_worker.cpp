#include <caocao/native/autodll_hook_worker.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

AutoDllHookWorkerState default_state{};

std::uint32_t __stdcall default_get_current_thread_id() noexcept {
  return ::GetCurrentThreadId();
}

std::uintptr_t __stdcall default_set_hook(
    std::int32_t hook_type, std::uintptr_t callback,
    std::uintptr_t module, std::uint32_t thread_id) noexcept {
  return reinterpret_cast<std::uintptr_t>(::SetWindowsHookExA(
      hook_type, reinterpret_cast<HOOKPROC>(callback),
      reinterpret_cast<HINSTANCE>(module), thread_id));
}

std::uintptr_t __stdcall default_create_thread(
    void* attributes, std::uintptr_t stack_size,
    std::uintptr_t start_address, void* parameter,
    std::uint32_t flags, std::uint32_t* thread_id) noexcept {
  return reinterpret_cast<std::uintptr_t>(::CreateThread(
      static_cast<LPSECURITY_ATTRIBUTES>(attributes),
      static_cast<SIZE_T>(stack_size),
      reinterpret_cast<LPTHREAD_START_ROUTINE>(start_address),
      parameter, flags, reinterpret_cast<LPDWORD>(thread_id)));
}

std::uint32_t __stdcall default_close_handle(std::uint32_t handle) noexcept {
  return ::CloseHandle(reinterpret_cast<HANDLE>(handle));
}

const AutoDllHookWorkerDependencies kDefaultDependencies = {
    &default_state,
    0x10001130U,
    0x10001180U,
    &default_get_current_thread_id,
    &default_set_hook,
    &default_create_thread,
    &default_close_handle,
};

AutoDllHookWorkerDependencies dependencies = kDefaultDependencies;

}  // namespace

AutoDllHookWorkerDependencies& autodll_hook_worker_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_hook_worker_dependencies() noexcept {
  default_state = AutoDllHookWorkerState{};
  dependencies = kDefaultDependencies;
}

void __cdecl install_autodll_cbt_hook_and_worker() noexcept {
  auto& state = *dependencies.state;
  if (state.hook_enabled == 0) return;

  const auto thread_id = dependencies.get_current_thread_id();
  const auto hook = dependencies.set_hook(
      2, dependencies.hook_callback, state.module_handle, thread_id);
  state.hook_handle = static_cast<std::uint32_t>(hook);
  if (hook == 0) return;

  const auto thread = dependencies.create_thread(
      nullptr, 0, dependencies.thread_callback, nullptr, 0, nullptr);
  if (thread == 0) return;
  dependencies.close_handle(static_cast<std::uint32_t>(thread));
}

}  // namespace caocao::native
