#include <caocao/native/autodll_process_notification.hpp>

#include <caocao/native/autodll_autosave_configuration.hpp>
#include <caocao/native/autodll_hook_worker.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

AutoDllProcessNotificationState default_state{};

void __cdecl default_initialize_module() noexcept {
  load_autodll_autosave_configuration();
  default_state.hook_enabled =
      autodll_autosave_configuration_dependencies()
              .state->configuration.enable_fast_key
          ? std::uint8_t{1}
          : std::uint8_t{0};
}

void __cdecl default_install_hook_worker() noexcept {
  auto& configuration =
      autodll_autosave_configuration_dependencies().state->configuration;
  auto& worker = autodll_hook_worker_dependencies();
  worker.state->module_handle = default_state.module_handle;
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
    state.module_handle = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(instance));
    dependencies.install_hook_worker();
  } else if (reason == 0U && state.hook_enabled != 0) {
    state.shutdown_started = 1;
    dependencies.request_worker_shutdown();
    if (state.hook_handle != 0U) dependencies.unhook(state.hook_handle);
  }
  return 1U;
}

}  // namespace caocao::native
