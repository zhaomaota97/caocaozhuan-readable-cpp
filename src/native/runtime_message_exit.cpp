#include <caocao/native/runtime_message_exit.hpp>

#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/runtime_error_report.hpp>
#include <caocao/native/runtime_exit_notice.hpp>

#include <cstdlib>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kNativeShutdownMode = 0x004BCCA0U;

std::uint32_t shutdown_mode_storage = 0U;

std::uint32_t& shutdown_mode_value(
    std::uint32_t* configured) noexcept {
  if (configured == &shutdown_mode_storage &&
      native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeShutdownMode);
  }
  return *configured;
}

void __cdecl default_shutdown() noexcept {
  publish_runtime_exit_notices();
}

void __cdecl default_report_message(std::uint32_t message) noexcept {
  report_runtime_error(message);
}

void __cdecl default_exit_process(std::uint32_t code) noexcept {
  std::_Exit(static_cast<int>(code));
}

void __stdcall default_system_exit_process(std::uint32_t code) noexcept {
  ::ExitProcess(code);
}

const RuntimeMessageExitDependencies kDefaultDependencies = {
    &shutdown_mode_storage,
    &default_shutdown,
    &default_report_message,
    &default_exit_process,
};

RuntimeMessageExitDependencies dependencies = kDefaultDependencies;

const RuntimeSystemMessageExitDependencies kDefaultSystemDependencies = {
    &shutdown_mode_storage,
    &default_shutdown,
    &default_report_message,
    &default_system_exit_process,
};

RuntimeSystemMessageExitDependencies system_dependencies =
    kDefaultSystemDependencies;

}  // namespace

RuntimeMessageExitDependencies& runtime_message_exit_dependencies() noexcept {
  return dependencies;
}

void reset_runtime_message_exit_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

RuntimeSystemMessageExitDependencies&
runtime_system_message_exit_dependencies() noexcept {
  return system_dependencies;
}

void reset_runtime_system_message_exit_dependencies() noexcept {
  system_dependencies = kDefaultSystemDependencies;
}

void __cdecl terminate_with_runtime_message(
    std::uint32_t message) noexcept {
  auto& hooks = runtime_message_exit_dependencies();
  if (shutdown_mode_value(hooks.shutdown_mode) == 1U) hooks.shutdown();
  hooks.report_message(message);
  hooks.exit_process(0xFFU);
}

void __cdecl terminate_with_system_message(
    std::uint32_t message) noexcept {
  auto& hooks = runtime_system_message_exit_dependencies();
  if (shutdown_mode_value(hooks.shutdown_mode) == 1U) hooks.shutdown();
  hooks.report_message(message);
  hooks.exit_process(0xFFU);
}

}  // namespace caocao::native
