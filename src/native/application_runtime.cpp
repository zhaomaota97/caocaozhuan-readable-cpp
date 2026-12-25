#include <caocao/native/application_runtime.hpp>

#include <caocao/native/cursor_lifecycle.hpp>
#include <caocao/native/fixed_dialog.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/main_window_creation.hpp>
#include <caocao/native/startup_resource_helpers.hpp>

#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

ApplicationExitHandler __cdecl write_exit_handler(
    ApplicationExitHandler handler) noexcept {
  write_global_main_slot_1(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(handler)));
  return handler;
}

constexpr ApplicationRuntimeDependencies kDefaultDependencies = {
    &create_main_window,
    &write_exit_handler,
    &dispatch_startup_scene,
    &destroy_cursor_array,
};

ApplicationRuntimeDependencies dependencies = kDefaultDependencies;

}  // namespace

ApplicationRuntimeDependencies& application_runtime_dependencies() noexcept {
  return dependencies;
}

void reset_application_runtime_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __stdcall run_game_application(
    void* instance, std::uint32_t show_command,
    std::uint32_t command_line_argument,
    std::uint32_t startup_information_argument) noexcept {
  (void)command_line_argument;
  (void)startup_information_argument;

  auto& hooks = application_runtime_dependencies();
  const auto window_result = hooks.create_main_window(instance, show_command);
  std::fprintf(stderr, "readable-application create-window=%lu\n",
               static_cast<unsigned long>(window_result));
  std::fflush(stderr);
  if (window_result == 0U) return 0U;

  (void)hooks.install_exit_handler(&request_program_exit);
  std::fprintf(stderr, "readable-application startup-scene\n");
  std::fflush(stderr);
  hooks.run_startup_scene();
  (void)hooks.destroy_startup_cursors(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x00497FB0U)));

  // The native instruction at 0x004755EB reloads EBP-0x14 even though the
  // prologue never initializes that slot. No stable native return exists.
  return 1U;
}

}  // namespace caocao::native
