#include <caocao/native/autodll_runtime_error.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

AutoDllRuntimeErrorState default_state{};

void __cdecl default_exit_process(std::uint32_t code) noexcept {
  ::ExitProcess(code);
}

const AutoDllRuntimeErrorDependencies kDefaultDependencies = {
    &default_state,
    nullptr,
    nullptr,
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
  const auto& state = *dependencies.state;
  if (state.shutdown_mode == 1U ||
      (state.shutdown_mode == 0U && state.diagnostic_mode == 1U)) {
    dependencies.display_banner();
  }
  dependencies.write_message(message);
  dependencies.exit_process(0xFFU);
}

}  // namespace caocao::native
