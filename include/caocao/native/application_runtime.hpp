#pragma once

#include <cstdint>

namespace caocao::native {

using ApplicationWindowEntry = std::uint32_t(__stdcall*)(
    void* instance, std::uint32_t show_command) noexcept;
using ApplicationExitHandler = void(__cdecl*)() noexcept;
using ApplicationExitHandlerEntry = ApplicationExitHandler(__cdecl*)(
    ApplicationExitHandler handler) noexcept;
using ApplicationStartupEntry = void(__cdecl*)() noexcept;
using ApplicationCursorCleanupEntry = std::uint32_t(__fastcall*)(
    void* receiver) noexcept;

struct ApplicationRuntimeDependencies {
  ApplicationWindowEntry create_main_window;
  ApplicationExitHandlerEntry install_exit_handler;
  ApplicationStartupEntry run_startup_scene;
  ApplicationCursorCleanupEntry destroy_startup_cursors;
};

ApplicationRuntimeDependencies& application_runtime_dependencies() noexcept;
void reset_application_runtime_dependencies() noexcept;

// The shipped entry point consumes only its first two arguments, but returns
// with ret 0x10 and therefore has four stdcall stack parameters. It returns
// zero when main-window creation fails. On success it registers the fixed exit
// handler, runs the startup scene and destroys the fixed cursor table. The
// native success path returns an uninitialized stack dword; this readable
// implementation returns one as a deterministic stand-in for that non-contract
// value. Callers must not treat a nonzero result as a stable native value.
std::uint32_t __stdcall run_game_application(
    void* instance, std::uint32_t show_command,
    std::uint32_t command_line_argument,
    std::uint32_t startup_information_argument) noexcept;

}  // namespace caocao::native
