#include <caocao/native/autodll_dll_entry.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_crt_startup.hpp>
#include <caocao/native/autodll_process_notification.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

namespace caocao::native {
namespace {

AutoDllDllMainCallback default_registered_callback = nullptr;

constexpr std::uintptr_t kNativeStartupReferenceCountPreferredAddress = 0x1000A120U;
constexpr std::uintptr_t kNativeRegisteredCallbackPreferredAddress = 0x1000A958U;
std::int32_t* startup_reference_count_value(
    std::int32_t* configured) noexcept {
  auto* const fallback =
      autodll_crt_startup_dependencies().state.startup_reference_count;
  return configured == fallback && native_image_is_mapped()
             ? reinterpret_cast<std::int32_t*>(autodll_native_address(kNativeStartupReferenceCountPreferredAddress))
             : configured;
}

AutoDllDllMainCallback* registered_callback_value(
    AutoDllDllMainCallback* configured) noexcept {
  return configured == &default_registered_callback &&
                 native_image_is_mapped()
             ? reinterpret_cast<AutoDllDllMainCallback*>(
                   autodll_native_address(kNativeRegisteredCallbackPreferredAddress))
             : configured;
}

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
  if (!native_image_is_mapped()) default_registered_callback = nullptr;
  dependencies = make_default_dependencies();
}

std::int32_t __stdcall run_autodll_dll_entry(
    void* instance, std::uint32_t reason, void* reserved) noexcept {
  auto& hooks = dependencies;
  auto* const startup_reference_count =
      startup_reference_count_value(hooks.startup_reference_count);
  auto* const callback = registered_callback_value(hooks.registered_callback);
  if (reason == 0U && *startup_reference_count == 0) return 0;

  auto result = 1;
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
