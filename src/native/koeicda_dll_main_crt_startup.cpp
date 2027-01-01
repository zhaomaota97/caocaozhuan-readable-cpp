#include <caocao/native/koeicda_dll_main_crt_startup.hpp>

#include <caocao/native/koeicda_cd_audio.hpp>
#include <caocao/native/koeicda_crt_init.hpp>

namespace caocao::native {
namespace {

KoeicdaDllMainCallback registered_callback = nullptr;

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
  registered_callback = nullptr;
  dependencies = make_default_dependencies();
}

int __stdcall run_dll_main_crt_startup(
    void* instance, std::uint32_t reason, void* reserved) noexcept {
  int result = 1;
  const auto* callback = dependencies.registered_callback;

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
