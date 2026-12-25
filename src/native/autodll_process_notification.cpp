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
}

void __cdecl default_install_hook_worker() noexcept {
  install_autodll_cbt_hook_and_worker();
}

std::uint32_t __stdcall default_unhook(std::uint32_t hook) noexcept {
  return ::UnhookWindowsHookEx(reinterpret_cast<HHOOK>(hook));
}

const AutoDllProcessNotificationDependencies kDefaultDependencies = {
    &default_state,
    &default_initialize_module,
    &default_install_hook_worker,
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
    if (state.hook_handle != 0U) dependencies.unhook(state.hook_handle);
  }
  return 1U;
}

}  // namespace caocao::native
