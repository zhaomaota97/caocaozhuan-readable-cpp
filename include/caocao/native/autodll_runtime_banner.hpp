#pragma once

#include <cstdint>

namespace caocao::native {

struct AutoDllRuntimeBannerState {
  std::uint32_t shutdown_mode;
  std::uint32_t diagnostic_mode;
  std::uintptr_t diagnostic_callback;
};

using AutoDllRuntimeBannerMessageEntry =
    void(__cdecl*)(std::uint32_t identifier) noexcept;
using AutoDllRuntimeBannerCallback =
    void(__cdecl*)() noexcept;

struct AutoDllRuntimeBannerDependencies {
  AutoDllRuntimeBannerState* state;
  AutoDllRuntimeBannerMessageEntry write_message;
};

AutoDllRuntimeBannerDependencies&
autodll_runtime_banner_dependencies() noexcept;
void reset_autodll_runtime_banner_dependencies() noexcept;

// Native entry 0x10002808: emit the two banner identifiers and optional
// callback only when shutdown mode is one, or shutdown mode is zero and the
// diagnostic mode is one.
void __cdecl display_autodll_runtime_banner() noexcept;

}  // namespace caocao::native
