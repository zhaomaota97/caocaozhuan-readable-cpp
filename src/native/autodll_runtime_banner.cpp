#include <caocao/native/autodll_runtime_banner.hpp>

#include <caocao/native/autodll_runtime_diagnostics.hpp>

namespace caocao::native {
namespace {

AutoDllRuntimeBannerState banner_state{};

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
  banner_state = {};
  banner_dependencies.state = &banner_state;
  banner_dependencies.write_message = &default_write_message;
}

void __cdecl display_autodll_runtime_banner() noexcept {
  auto& hooks = autodll_runtime_banner_dependencies();
  const auto& state = *hooks.state;
  if (state.shutdown_mode != 1U &&
      !(state.shutdown_mode == 0U && state.diagnostic_mode == 1U)) {
    return;
  }
  hooks.write_message(0xFCU);
  const auto callback = reinterpret_cast<AutoDllRuntimeBannerCallback>(
      state.diagnostic_callback);
  if (callback != nullptr) callback();
  hooks.write_message(0xFFU);
}

}  // namespace caocao::native
