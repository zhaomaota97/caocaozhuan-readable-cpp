#pragma once

#include <cstdint>

namespace caocao::native {

using RuntimeShutdownEntry = void(__cdecl*)() noexcept;
using RuntimeMessageEntry = void(__cdecl*)(std::uint32_t message) noexcept;
using RuntimeExitEntry = void(__cdecl*)(std::uint32_t code) noexcept;

struct RuntimeMessageExitDependencies {
  std::uint32_t* shutdown_mode;
  RuntimeShutdownEntry shutdown;
  RuntimeMessageEntry report_message;
  RuntimeExitEntry exit_process;
};

RuntimeMessageExitDependencies& runtime_message_exit_dependencies() noexcept;
void reset_runtime_message_exit_dependencies() noexcept;

// When the shutdown mode is exactly one, invoke the shutdown hook first. Pass
// the argument unchanged to the runtime message hook, then request exit code
// 0xFF through the cdecl process-entry dependency.
void __cdecl terminate_with_runtime_message(std::uint32_t message) noexcept;

}  // namespace caocao::native
