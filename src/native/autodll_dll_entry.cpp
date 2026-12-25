#include <caocao/native/autodll_dll_entry.hpp>

#include <caocao/native/autodll_crt_startup.hpp>
#include <caocao/native/autodll_process_notification.hpp>

namespace caocao::native {
namespace {

AutoDllDllMainCallback default_registered_callback = nullptr;

std::int32_t __stdcall default_process_notification(
    void* instance, std::uint32_t reason, void* reserved) noexcept {
  return static_cast<std::int32_t>(
      run_autodll_process_notification(instance, reason, reserved));
}

AutoDllDllEntryDependencies make_default_dependencies() noexcept {
  return {
      autodll_crt_startup_dependencies().state.startup_reference_count,
      &default_registered_callback,
      &default_process_notification,
      &run_autodll_crt_startup,
  };
}

AutoDllDllEntryDependencies dependencies = make_default_dependencies();

}  // namespace

AutoDllDllEntryDependencies& autodll_dll_entry_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_dll_entry_dependencies() noexcept {
  default_registered_callback = nullptr;
  dependencies = make_default_dependencies();
}

std::int32_t __stdcall run_autodll_dll_entry(
    void* instance, std::uint32_t reason, void* reserved) noexcept {
  auto& hooks = dependencies;
  if (reason == 0U && *hooks.startup_reference_count == 0) return 0;

  auto result = 1;
  auto* const callback = hooks.registered_callback;
  if (reason == 1U || reason == 2U) {
    if (*callback != nullptr) {
      result = (*callback)(instance, reason, reserved);
    }
    if (result == 0) return 0;
    result = hooks.initialize_runtime(instance, reason, reserved);
    if (result == 0) return 0;
  }

  result = hooks.process_notification(instance, reason, reserved);
  if (reason == 1U && result == 0) {
    (void)hooks.initialize_runtime(instance, 0U, reserved);
  }

  if (reason == 0U || reason == 3U) {
    if (hooks.initialize_runtime(instance, reason, reserved) == 0) result = 0;
    if (result != 0 && *callback != nullptr) {
      result = (*callback)(instance, reason, reserved);
    }
  }
  return result;
}

}  // namespace caocao::native
