#include <caocao/native/koeicda_dll_main_crt_startup.hpp>

#include <caocao/native/koeicda_cd_audio.hpp>
#include <caocao/native/koeicda_crt_init.hpp>
#include <caocao/native/native_module_addresses.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

namespace caocao::native {
namespace {

KoeicdaDllMainCallback registered_callback = nullptr;
constexpr std::uintptr_t kNativeRegisteredCallbackPreferredAddress =
    0x10009138U;

KoeicdaDllMainCallback* resolved_registered_callback(
    KoeicdaDllMainCallback* configured) noexcept {
  if (configured == &registered_callback && native_image_is_mapped()) {
    return reinterpret_cast<KoeicdaDllMainCallback*>(
        koeicda_native_address(kNativeRegisteredCallbackPreferredAddress));
  }
  return configured;
}

int __stdcall run_fixed_dll_main(
    void* instance, std::uint32_t reason, void* reserved) noexcept {
  return static_cast<int>(run_koeicda_dll_main(instance, reason, reserved));
}

KoeicdaDllMainCrtStartupDependencies make_default_dependencies() noexcept {
  return {
      koeicda_crt_init_dependencies().state.startup_reference_count,
      &registered_callback,
      &run_fixed_dll_main,
      &initialize_crt_runtime,
  };
}

KoeicdaDllMainCrtStartupDependencies dependencies =
    make_default_dependencies();

}  // namespace

KoeicdaDllMainCrtStartupDependencies&
koeicda_dll_main_crt_startup_dependencies() noexcept {
  return dependencies;
}

void reset_koeicda_dll_main_crt_startup_dependencies() noexcept {
  if (!native_image_is_mapped()) registered_callback = nullptr;
  dependencies = make_default_dependencies();
}

int __stdcall run_dll_main_crt_startup(
    void* instance, std::uint32_t reason, void* reserved) noexcept {
  int result = 1;
  const auto* callback = resolved_registered_callback(
      dependencies.registered_callback);

  if (reason == 0U &&
      resolve_koeicda_crt_startup_reference_count(
          dependencies.startup_reference_count) == 0) {
    return 0;
  }

  if (reason == 1U || reason == 2U) {
    if (*callback != nullptr) {
      result = (*callback)(instance, reason, reserved);
    }
    if (result == 0) return 0;
    result = dependencies.initialize_runtime(instance, reason, reserved);
    if (result == 0) return 0;
  }

  result = dependencies.fixed_callback(instance, reason, reserved);
  if (reason == 1U && result == 0) {
    (void)dependencies.initialize_runtime(instance, 0U, reserved);
  }

  if (reason == 0U || reason == 3U) {
    if (dependencies.initialize_runtime(instance, reason, reserved) == 0) {
      result = 0;
    }
    if (result != 0 && *callback != nullptr) {
      result = (*callback)(instance, reason, reserved);
    }
  }

  return result;
}

}  // namespace caocao::native
