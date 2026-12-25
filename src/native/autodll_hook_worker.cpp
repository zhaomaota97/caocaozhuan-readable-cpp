#include <caocao/native/autodll_hook_worker.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

AutoDllHookWorkerState default_state{};

// Original AutoDLL.dll stores the ANSI game window class as CP936 bytes and
// passes it as FindWindowA's class-name argument with a null window name.
constexpr char kGameWindowClassName[] =
    "\xC8\xFD\xB9\xFA\xD6\xBE\xB2\xDC\xB2\xD9\xB4\xAB";

std::uint32_t __stdcall default_get_current_thread_id() noexcept {
  return ::GetCurrentThreadId();
}

std::uintptr_t __stdcall default_set_hook(
    std::int32_t hook_type, AutoDllCbtHookCallback callback,
    std::uintptr_t module, std::uint32_t thread_id) noexcept {
  return reinterpret_cast<std::uintptr_t>(::SetWindowsHookExA(
      hook_type, reinterpret_cast<HOOKPROC>(callback),
      reinterpret_cast<HINSTANCE>(module), thread_id));
}

std::uintptr_t __stdcall default_create_thread(
    void* attributes, std::uintptr_t stack_size,
    AutoDllWorkerThreadCallback start_address, void* parameter,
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

std::intptr_t __stdcall default_call_next_hook(
    std::uintptr_t hook, std::int32_t hook_code, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept {
  return ::CallNextHookEx(reinterpret_cast<HHOOK>(hook), hook_code, w_param,
                          l_param);
}

void __stdcall default_sleep(std::uint32_t milliseconds) noexcept {
  ::Sleep(milliseconds);
}

std::uintptr_t __stdcall default_find_window(
    const char* class_name, const char* window_name) noexcept {
  return reinterpret_cast<std::uintptr_t>(
      ::FindWindowA(class_name, window_name));
}

std::uint32_t __stdcall default_post_message(
    std::uintptr_t window, std::uint32_t message, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept {
  return ::PostMessageA(reinterpret_cast<HWND>(window), message, w_param,
                        l_param);
}

void __stdcall default_exit_thread(std::uint32_t exit_code) noexcept {
  ::ExitThread(exit_code);
}

const AutoDllHookWorkerDependencies kDefaultDependencies = {
    &default_state,
    &run_autodll_cbt_hook,
    &run_autodll_hook_worker,
    &default_get_current_thread_id,
    &default_set_hook,
    &default_create_thread,
    &default_close_handle,
    &default_call_next_hook,
    &default_sleep,
    &default_find_window,
    &default_post_message,
    &default_exit_thread,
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

std::intptr_t __stdcall run_autodll_cbt_hook(
    std::int32_t hook_code, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;
  if (hook_code >= 0 && w_param == state.fast_key && l_param >= 0) {
    state.fast_key_active = state.fast_key_active == 0U ? 1U : 0U;
    return 1;
  }
  return hooks.call_next_hook(state.hook_handle, hook_code, w_param, l_param);
}

void __stdcall run_autodll_hook_worker() noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;
  if (state.shutdown_requested != 0U) {
    hooks.exit_thread(0);
    return;
  }

  for (;;) {
    hooks.sleep(state.delay_time);
    if (state.fast_key_active != 0U) {
      const auto window = hooks.find_window(kGameWindowClassName, nullptr);
      if (window != 0U) {
        hooks.post_message(window, WM_LBUTTONDOWN, 1U, 1);
        hooks.sleep(10U);
        hooks.post_message(window, WM_LBUTTONUP, 1U, 1);
      }
    }
    if (state.shutdown_requested != 0U) {
      hooks.exit_thread(0);
      return;
    }
  }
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
