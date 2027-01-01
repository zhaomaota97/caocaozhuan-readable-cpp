#pragma once

#include <cstdint>

namespace caocao::native {

struct AutoDllProcessNotificationState {
  std::uint8_t hook_enabled;
  std::uint32_t module_handle;
  std::uint32_t hook_handle;
  std::uint8_t shutdown_started;
};

struct AutoDllProcessNotificationDependencies {
  AutoDllProcessNotificationState* state;
  void(__cdecl* initialize_module)() noexcept;
  void(__cdecl* install_hook_worker)() noexcept;
  void(__cdecl* request_worker_shutdown)() noexcept;
  std::uint32_t(__stdcall* unhook)(std::uint32_t hook_handle) noexcept;
};

AutoDllProcessNotificationDependencies&
autodll_process_notification_dependencies() noexcept;
void reset_autodll_process_notification_dependencies() noexcept;
std::uint32_t& autodll_process_module_handle_fallback() noexcept;
std::uint32_t& autodll_process_hook_handle_fallback() noexcept;
std::uint8_t& autodll_process_shutdown_started_fallback() noexcept;

// Native entry 0x10001250: process attach initializes the module, caches the
// instance and installs the hook worker. Process detach marks the worker and
// releases a cached hook only when hook support is enabled. Every reason
// returns one through the stdcall three-argument boundary.
std::uint32_t __stdcall run_autodll_process_notification(
    void* instance, std::uint32_t reason, void* reserved) noexcept;

}  // namespace caocao::native
