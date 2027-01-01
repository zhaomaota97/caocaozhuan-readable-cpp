#include <caocao/native/autodll_runtime_error.hpp>
#include <caocao/native/autodll_runtime_banner.hpp>
#include <caocao/native/autodll_runtime_diagnostics.hpp>
#include <caocao/native/autodll_runtime_doexit.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/native_object_lifecycle.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

AutoDllRuntimeErrorState default_state{};

constexpr std::uintptr_t kNativeShutdownModePreferredAddress = 0x1000A12CU;
constexpr std::uintptr_t kNativeDiagnosticModePreferredAddress = 0x1000A130U;

std::uint32_t& shutdown_mode_value(
    AutoDllRuntimeErrorState* state) noexcept {
  if (state == &default_state) {
    if (native_image_is_mapped()) {
      return *reinterpret_cast<std::uint32_t*>(
          autodll_native_address(kNativeShutdownModePreferredAddress));
    }
    return autodll_shutdown_mode_fallback();
  }
  return state->shutdown_mode;
}

std::uint32_t& diagnostic_mode_value(
    AutoDllRuntimeErrorState* state) noexcept {
  if (state == &default_state) {
    if (native_image_is_mapped()) {
      return *reinterpret_cast<std::uint32_t*>(
          autodll_native_address(kNativeDiagnosticModePreferredAddress));
    }
    return autodll_diagnostic_mode_fallback();
  }
  return state->diagnostic_mode;
}

void __cdecl default_exit_process(std::uint32_t code) noexcept {
  do_exit_autodll_runtime(static_cast<std::int32_t>(code), 1, 0);
}

const AutoDllRuntimeErrorDependencies kDefaultDependencies = {
    &default_state,
    &display_autodll_runtime_banner,
    &write_autodll_runtime_message,
    &default_exit_process,
};

AutoDllRuntimeErrorDependencies dependencies = kDefaultDependencies;

}  // namespace

AutoDllRuntimeErrorDependencies& autodll_runtime_error_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_runtime_error_dependencies() noexcept {
  default_state = AutoDllRuntimeErrorState{};
  dependencies = kDefaultDependencies;
}

void __cdecl terminate_autodll_with_runtime_error(
    std::uint32_t message) noexcept {
  auto& state = *dependencies.state;
  if (shutdown_mode_value(&state) == 1U ||
      (shutdown_mode_value(&state) == 0U &&
       diagnostic_mode_value(&state) == 1U)) {
    dependencies.display_banner();
  }
  dependencies.write_message(message);
  dependencies.exit_process(0xFFU);
}

}  // namespace caocao::native
