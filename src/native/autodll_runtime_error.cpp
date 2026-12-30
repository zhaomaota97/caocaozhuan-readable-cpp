#include <caocao/native/autodll_runtime_error.hpp>
#include <caocao/native/autodll_runtime_banner.hpp>
#include <caocao/native/autodll_runtime_diagnostics.hpp>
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
bool uses_native_state(const AutoDllRuntimeErrorState* state) noexcept {
  return state == &default_state && native_image_is_mapped();
}

std::uint32_t& shutdown_mode_value(
    AutoDllRuntimeErrorState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<std::uint32_t*>(autodll_native_address(kNativeShutdownModePreferredAddress))
             : state->shutdown_mode;
}

std::uint32_t& diagnostic_mode_value(
    AutoDllRuntimeErrorState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<std::uint32_t*>(autodll_native_address(kNativeDiagnosticModePreferredAddress))
             : state->diagnostic_mode;
}

void __cdecl default_exit_process(std::uint32_t code) noexcept {
  ::ExitProcess(code);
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
