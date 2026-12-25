#include <caocao/native/autodll_process_notification.hpp>

#include <caocao/native/autodll_autosave_configuration.hpp>
#include <caocao/native/autodll_hook_worker.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

AutoDllProcessNotificationState default_state{};

constexpr std::uintptr_t kNativeHookEnabled = 0x10009039U;
constexpr std::uintptr_t kNativeModuleHandle = 0x10009940U;
constexpr std::uintptr_t kNativeHookHandle = 0x10009944U;
constexpr std::uintptr_t kNativeShutdownStarted = 0x10009949U;

bool uses_native_state(AutoDllProcessNotificationState* state) noexcept {
  return state == &default_state && native_image_is_mapped();
}

std::uint8_t& hook_enabled_value(
    AutoDllProcessNotificationState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<std::uint8_t*>(kNativeHookEnabled)
             : state->hook_enabled;
}

std::uint32_t& module_handle_value(
    AutoDllProcessNotificationState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<std::uint32_t*>(kNativeModuleHandle)
             : state->module_handle;
}

std::uint32_t& hook_handle_value(
    AutoDllProcessNotificationState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<std::uint32_t*>(kNativeHookHandle)
             : state->hook_handle;
}

std::uint8_t& shutdown_started_value(
    AutoDllProcessNotificationState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<std::uint8_t*>(kNativeShutdownStarted)
             : state->shutdown_started;
}

void __cdecl default_initialize_module() noexcept {
  load_autodll_autosave_configuration();
  hook_enabled_value(&default_state) =
      autodll_autosave_configuration_dependencies()
              .state->configuration.enable_fast_key
          ? std::uint8_t{1}
          : std::uint8_t{0};
}

void __cdecl default_install_hook_worker() noexcept {
  auto& configuration =
      autodll_autosave_configuration_dependencies().state->configuration;
  auto& worker = autodll_hook_worker_dependencies();
  worker.state->module_handle = module_handle_value(&default_state);
  worker.state->fast_key = configuration.hot_key;
  worker.state->delay_time = configuration.delay_time;
  worker.state->hook_enabled =
      configuration.enable_fast_key ? std::uint8_t{1} : std::uint8_t{0};
  install_autodll_cbt_hook_and_worker();
}

void __cdecl default_request_worker_shutdown() noexcept {
  autodll_hook_worker_dependencies().state->shutdown_requested = 1U;
}

std::uint32_t __stdcall default_unhook(std::uint32_t hook) noexcept {
  return ::UnhookWindowsHookEx(reinterpret_cast<HHOOK>(hook));
}

const AutoDllProcessNotificationDependencies kDefaultDependencies = {
    &default_state,
    &default_initialize_module,
    &default_install_hook_worker,
    &default_request_worker_shutdown,
    &default_unhook,
};

AutoDllProcessNotificationDependencies dependencies = kDefaultDependencies;

}  // namespace

AutoDllProcessNotificationDependencies&
autodll_process_notification_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_process_notification_dependencies() noexcept {
  default_state = AutoDllProcessNotificationState{};
  dependencies = kDefaultDependencies;
}

std::uint32_t __stdcall run_autodll_process_notification(
    void* instance, std::uint32_t reason, void*) noexcept {
  auto& state = *dependencies.state;
  if (reason == 1U) {
    dependencies.initialize_module();
    module_handle_value(&state) = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(instance));
    dependencies.install_hook_worker();
  } else if (reason == 0U && hook_enabled_value(&state) != 0) {
    shutdown_started_value(&state) = 1;
    dependencies.request_worker_shutdown();
    const auto hook = hook_handle_value(&state);
    if (hook != 0U) dependencies.unhook(hook);
  }
  return 1U;
}

}  // namespace caocao::native
