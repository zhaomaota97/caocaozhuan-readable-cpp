#pragma once

#include <cstdint>

namespace caocao::native {

struct AutoDllRuntimeErrorState {
  std::uint32_t shutdown_mode;
  std::uint32_t diagnostic_mode;
};

struct AutoDllRuntimeErrorDependencies {
  AutoDllRuntimeErrorState* state;
  void(__cdecl* display_banner)() noexcept;
  void(__stdcall* write_message)(std::uint32_t message) noexcept;
  void(__cdecl* exit_process)(std::uint32_t code) noexcept;
};

AutoDllRuntimeErrorDependencies& autodll_runtime_error_dependencies() noexcept;
void reset_autodll_runtime_error_dependencies() noexcept;

// Native entry 0x100015B0: show the runtime banner in the two enabled
// diagnostic mode combinations, write the caller message and exit with 0xFF.
void __cdecl terminate_autodll_with_runtime_error(
    std::uint32_t message) noexcept;

}  // namespace caocao::native
