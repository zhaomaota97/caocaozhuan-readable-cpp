#include <caocao/native/autodll_hook_worker.hpp>
#include <caocao/native/autodll_autosave_configuration.hpp>
#include <caocao/native/autodll_process_notification.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/native_object_lifecycle.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

AutoDllHookWorkerState default_state{};

constexpr std::uintptr_t kNativeFastKeyPreferredAddress = 0x10009030U;
constexpr std::uintptr_t kNativeDelayTimePreferredAddress = 0x10009034U;
constexpr std::uintptr_t kNativeHookEnabledPreferredAddress = 0x10009039U;
constexpr std::uintptr_t kNativeModuleHandlePreferredAddress = 0x10009940U;
constexpr std::uintptr_t kNativeHookHandlePreferredAddress = 0x10009944U;
constexpr std::uintptr_t kNativeFastKeyActivePreferredAddress = 0x10009948U;
constexpr std::uintptr_t kNativeShutdownRequestedPreferredAddress = 0x10009949U;
bool uses_native_state(const AutoDllHookWorkerState* state) noexcept {
  return state == &default_state && native_image_is_mapped();
}

template <typename T>
T& state_value(AutoDllHookWorkerState* state, T AutoDllHookWorkerState::*field,
               std::uintptr_t native_address) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<T*>(native_address)
             : state->*field;
}

std::uint8_t& hook_enabled_value(AutoDllHookWorkerState* state) noexcept {
  if (uses_native_state(state)) {
    return *reinterpret_cast<std::uint8_t*>(
        autodll_native_address(kNativeHookEnabledPreferredAddress));
  }
  if (state == &default_state) {
    return reinterpret_cast<std::uint8_t&>(
        autodll_autosave_enable_fast_key_fallback());
  }
  return state->hook_enabled;
}

std::uint32_t& module_handle_value(AutoDllHookWorkerState* state) noexcept {
  if (uses_native_state(state)) {
    return *reinterpret_cast<std::uint32_t*>(
        autodll_native_address(kNativeModuleHandlePreferredAddress));
  }
  if (state == &default_state) {
    return autodll_process_module_handle_fallback();
  }
  return state->module_handle;
}

std::uint32_t& hook_handle_value(AutoDllHookWorkerState* state) noexcept {
  if (uses_native_state(state)) {
    return *reinterpret_cast<std::uint32_t*>(
        autodll_native_address(kNativeHookHandlePreferredAddress));
  }
  if (state == &default_state) {
    return autodll_process_hook_handle_fallback();
  }
  return state->hook_handle;
}

std::uint32_t& fast_key_value(AutoDllHookWorkerState* state) noexcept {
  if (uses_native_state(state)) {
    return *reinterpret_cast<std::uint32_t*>(
        autodll_native_address(kNativeFastKeyPreferredAddress));
  }
  if (state == &default_state) {
    return autodll_autosave_hot_key_fallback();
  }
  return state->fast_key;
}

std::uint32_t& delay_time_value(AutoDllHookWorkerState* state) noexcept {
  if (uses_native_state(state)) {
    return *reinterpret_cast<std::uint32_t*>(
        autodll_native_address(kNativeDelayTimePreferredAddress));
  }
  if (state == &default_state) {
    return autodll_autosave_delay_time_fallback();
  }
  return state->delay_time;
}

std::uint8_t& fast_key_active_value(AutoDllHookWorkerState* state) noexcept {
  return state_value(state, &AutoDllHookWorkerState::fast_key_active,
                     autodll_native_address(kNativeFastKeyActivePreferredAddress));
}

std::uint8_t& shutdown_requested_value(
    AutoDllHookWorkerState* state) noexcept {
  if (uses_native_state(state)) {
    return *reinterpret_cast<std::uint8_t*>(
        autodll_native_address(kNativeShutdownRequestedPreferredAddress));
  }
  if (state == &default_state) {
    return autodll_process_shutdown_started_fallback();
  }
  return state->shutdown_requested;
}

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
  if (!native_image_is_mapped()) {
    default_state = AutoDllHookWorkerState{};
  }
  dependencies = kDefaultDependencies;
}

std::intptr_t __stdcall run_autodll_cbt_hook(
    std::int32_t hook_code, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;
  if (hook_code >= 0 && w_param == fast_key_value(&state) && l_param >= 0) {
    auto& active = fast_key_active_value(&state);
    active = active == 0U ? 1U : 0U;
    return 1;
  }
  return hooks.call_next_hook(hook_handle_value(&state), hook_code, w_param,
                              l_param);
}

void __stdcall run_autodll_hook_worker() noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;
  if (shutdown_requested_value(&state) != 0U) {
    hooks.exit_thread(0);
    return;
  }

  for (;;) {
    hooks.sleep(delay_time_value(&state));
    if (fast_key_active_value(&state) != 0U) {
      const auto window = hooks.find_window(kGameWindowClassName, nullptr);
      if (window != 0U) {
        hooks.post_message(window, WM_LBUTTONDOWN, 1U, 1);
        hooks.sleep(10U);
        hooks.post_message(window, WM_LBUTTONUP, 1U, 1);
      }
    }
    if (shutdown_requested_value(&state) != 0U) {
      hooks.exit_thread(0);
      return;
    }
  }
}

void __cdecl install_autodll_cbt_hook_and_worker() noexcept {
  auto& state = *dependencies.state;
  if (hook_enabled_value(&state) == 0) return;

  const auto thread_id = dependencies.get_current_thread_id();
  const auto hook = dependencies.set_hook(
      2, dependencies.hook_callback, module_handle_value(&state), thread_id);
  hook_handle_value(&state) = static_cast<std::uint32_t>(hook);
  if (hook == 0) return;

  const auto thread = dependencies.create_thread(
      nullptr, 0, dependencies.thread_callback, nullptr, 0, nullptr);
  if (thread == 0) return;
  dependencies.close_handle(static_cast<std::uint32_t>(thread));
}

}  // namespace caocao::native
