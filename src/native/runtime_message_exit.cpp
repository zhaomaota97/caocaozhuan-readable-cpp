#include <caocao/native/runtime_message_exit.hpp>

#include <cstdlib>

namespace caocao::native {
namespace {

std::uint32_t shutdown_mode_storage = 0U;

void __cdecl default_shutdown() noexcept {}

void __cdecl default_report_message(std::uint32_t) noexcept {}

void __cdecl default_exit_process(std::uint32_t code) noexcept {
  std::_Exit(static_cast<int>(code));
}

const RuntimeMessageExitDependencies kDefaultDependencies = {
    &shutdown_mode_storage,
    &default_shutdown,
    &default_report_message,
    &default_exit_process,
};

RuntimeMessageExitDependencies dependencies = kDefaultDependencies;

}  // namespace

RuntimeMessageExitDependencies& runtime_message_exit_dependencies() noexcept {
  return dependencies;
}

void reset_runtime_message_exit_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl terminate_with_runtime_message(
    std::uint32_t message) noexcept {
  auto& hooks = runtime_message_exit_dependencies();
  if (*hooks.shutdown_mode == 1U) hooks.shutdown();
  hooks.report_message(message);
  hooks.exit_process(0xFFU);
}

}  // namespace caocao::native
