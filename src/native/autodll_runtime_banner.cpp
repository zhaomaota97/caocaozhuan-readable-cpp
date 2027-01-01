#include <caocao/native/autodll_runtime_banner.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_runtime_diagnostics.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

namespace caocao::native {
namespace {

AutoDllRuntimeBannerState banner_state{};

constexpr std::uintptr_t kNativeShutdownModePreferredAddress = 0x1000A12CU;
constexpr std::uintptr_t kNativeDiagnosticModePreferredAddress = 0x1000A130U;
constexpr std::uintptr_t kNativeDiagnosticCallbackPreferredAddress = 0x1000A29CU;
bool uses_native_state(const AutoDllRuntimeBannerState* state) noexcept {
  return state == &banner_state && native_image_is_mapped();
}

template <typename T>
T& state_value(AutoDllRuntimeBannerState* state,
               T AutoDllRuntimeBannerState::*member,
               std::uintptr_t native_address) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<T*>(native_address)
             : state->*member;
}

std::uint32_t& shutdown_mode_value(
    AutoDllRuntimeBannerState* state) noexcept {
  if (state == &banner_state) {
    if (native_image_is_mapped()) {
      return *reinterpret_cast<std::uint32_t*>(
          autodll_native_address(kNativeShutdownModePreferredAddress));
    }
    return autodll_shutdown_mode_fallback();
  }
  return state->shutdown_mode;
}

std::uint32_t& diagnostic_mode_value(
    AutoDllRuntimeBannerState* state) noexcept {
  if (state == &banner_state) {
    if (native_image_is_mapped()) {
      return *reinterpret_cast<std::uint32_t*>(
          autodll_native_address(kNativeDiagnosticModePreferredAddress));
    }
    return autodll_diagnostic_mode_fallback();
  }
  return state->diagnostic_mode;
}

std::uintptr_t& diagnostic_callback_value(
    AutoDllRuntimeBannerState* state) noexcept {
  return state_value(state, &AutoDllRuntimeBannerState::diagnostic_callback,
                     autodll_native_address(kNativeDiagnosticCallbackPreferredAddress));
}

void __cdecl default_write_message(std::uint32_t identifier) noexcept {
  write_autodll_runtime_message(identifier);
}

AutoDllRuntimeBannerDependencies banner_dependencies{
    &banner_state, &default_write_message};

}  // namespace

AutoDllRuntimeBannerDependencies&
autodll_runtime_banner_dependencies() noexcept {
  return banner_dependencies;
}

void reset_autodll_runtime_banner_dependencies() noexcept {
  if (!native_image_is_mapped()) banner_state = {};
  banner_dependencies.state = &banner_state;
  banner_dependencies.write_message = &default_write_message;
}

void __cdecl display_autodll_runtime_banner() noexcept {
  auto& hooks = autodll_runtime_banner_dependencies();
  auto* const state = hooks.state;
  const auto shutdown_mode = shutdown_mode_value(state);
  if (shutdown_mode != 1U &&
      !(shutdown_mode == 0U && diagnostic_mode_value(state) == 1U)) {
    return;
  }
  hooks.write_message(0xFCU);
  const auto callback = reinterpret_cast<AutoDllRuntimeBannerCallback>(
      diagnostic_callback_value(state));
  if (callback != nullptr) callback();
  hooks.write_message(0xFFU);
}

}  // namespace caocao::native
