#include "support/autodll_process_notification_fixture.hpp"

#include <array>
#include <caocao/native/autodll_autosave_configuration.hpp>
#include <caocao/native/autodll_hook_worker.hpp>
#include <caocao/native/native_module_addresses.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <cstring>
#include <iostream>
#include <string>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {

constexpr std::uintptr_t kMappedStateBase = 0x10000000U;
constexpr std::uintptr_t kMappedStateSize = 0x20000U;
constexpr std::uintptr_t kNativeHookEnabled = 0x10009039U;
constexpr std::uintptr_t kNativeModuleHandle = 0x10009940U;
constexpr std::uintptr_t kNativeHookHandle = 0x10009944U;
constexpr std::uintptr_t kNativeShutdownStarted = 0x10009949U;

std::uint32_t mapped_unhook_handle = 0;

std::uint32_t __stdcall mapped_unhook(std::uint32_t handle) noexcept {
  mapped_unhook_handle = handle;
  return 1U;
}

template <typename T>
void write_mapped_value(std::uintptr_t address, T value) noexcept {
  std::memcpy(reinterpret_cast<void*>(address), &value, sizeof(value));
}

template <typename T>
T read_mapped_value(std::uintptr_t address) noexcept {
  T value{};
  std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(value));
  return value;
}

std::uint32_t __stdcall test_thread_id() noexcept { return 0x1234U; }

std::uintptr_t __stdcall reject_hook(
    std::int32_t, caocao::native::AutoDllCbtHookCallback,
    std::uintptr_t, std::uint32_t) noexcept {
  return 0;
}

std::uintptr_t __stdcall reject_thread(
    void*, std::uintptr_t, caocao::native::AutoDllWorkerThreadCallback,
    void*, std::uint32_t, std::uint32_t*) noexcept {
  return 0;
}

std::uint32_t __stdcall ignore_close(std::uint32_t) noexcept { return 0U; }

bool production_attach_initializes_configuration() {
  using namespace caocao::native;

  reset_autodll_autosave_configuration_dependencies();
  reset_autodll_hook_worker_dependencies();
  reset_autodll_process_notification_dependencies();
  auto& worker = autodll_hook_worker_dependencies();
  worker.get_current_thread_id = &test_thread_id;
  worker.set_hook = &reject_hook;
  worker.create_thread = &reject_thread;
  worker.close_handle = &ignore_close;
  const auto result = run_autodll_process_notification(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x12345678U)),
      1U, nullptr);
  auto& process = autodll_process_notification_dependencies();
  auto& configuration_dependencies =
      autodll_autosave_configuration_dependencies();
  const auto* path = configuration_dependencies.state->module_path.data();
  const auto configuration = current_autodll_autosave_configuration();
  const bool defaults_loaded =
      configuration.enable_fast_key &&
      configuration.hot_key == 0x20U &&
      configuration.delay_time == 10U &&
      configuration.enable_auto_save &&
      configuration.auto_save_slot == 8;
  const bool worker_configured =
      worker.state->hook_enabled == 1U &&
      worker.state->module_handle == 0x12345678U &&
      worker.state->fast_key == 0x20U &&
      worker.state->delay_time == 10U;

  (void)run_autodll_process_notification(nullptr, 0U, nullptr);
  const bool worker_stopped = worker.state->shutdown_requested == 1U;

  const bool wired = result == 1U &&
      process.state->module_handle == 0x12345678U && path[0] != 0 &&
      defaults_loaded && worker_configured && worker_stopped;
  reset_autodll_autosave_configuration_dependencies();
  reset_autodll_hook_worker_dependencies();
  reset_autodll_process_notification_dependencies();
  return wired;
}

bool mapped_process_notification_is_wired() {
  using namespace caocao::native;
  auto* const memory = ::VirtualAlloc(
      reinterpret_cast<void*>(kMappedStateBase), kMappedStateSize,
      MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
  if (memory != reinterpret_cast<void*>(kMappedStateBase)) {
    if (memory != nullptr) ::VirtualFree(memory, 0, MEM_RELEASE);
    return false;
  }
  std::memset(memory, 0xA5, kMappedStateSize);
  write_mapped_value<std::uint8_t>(kNativeHookEnabled, 0U);
  write_mapped_value<std::uint32_t>(kNativeModuleHandle, 0U);
  write_mapped_value<std::uint32_t>(kNativeHookHandle, 0U);
  write_mapped_value<std::uint8_t>(kNativeShutdownStarted, 0U);
  const auto direct_path_length = ::GetModuleFileNameA(
      nullptr, reinterpret_cast<char*>(0x10009950U), 0x7D0U);

  set_native_image_mapped(true);
  reset_autodll_autosave_configuration_dependencies();
  reset_autodll_hook_worker_dependencies();
  reset_autodll_process_notification_dependencies();
  auto& worker = autodll_hook_worker_dependencies();
  worker.get_current_thread_id = &test_thread_id;
  worker.set_hook = &reject_hook;
  worker.create_thread = &reject_thread;
  worker.close_handle = &ignore_close;
  auto& process = autodll_process_notification_dependencies();
  process.unhook = &mapped_unhook;

  const auto attach = run_autodll_process_notification(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x12345678U)),
      1U, nullptr);
  const auto configuration = current_autodll_autosave_configuration();
  bool matched =
      attach == 1U &&
      read_mapped_value<std::uint8_t>(kNativeHookEnabled) == 1U &&
      read_mapped_value<std::uint32_t>(kNativeModuleHandle) == 0x12345678U &&
      read_mapped_value<std::uint8_t>(kNativeShutdownStarted) == 0U &&
      worker.state->hook_enabled == 1U &&
      worker.state->module_handle == 0x12345678U &&
      worker.state->fast_key == 0x20U && worker.state->delay_time == 10U;

  write_mapped_value<std::uint32_t>(kNativeHookHandle, 0xCAFEU);
  mapped_unhook_handle = 0U;
  const auto detach = run_autodll_process_notification(nullptr, 0U, nullptr);
  matched = matched && detach == 1U &&
      read_mapped_value<std::uint8_t>(kNativeShutdownStarted) == 1U &&
      worker.state->shutdown_requested == 1U &&
      mapped_unhook_handle == 0xCAFEU;

  if (!matched) {
    const char module_name[] = {'A', 'u', 't', 'o', 'D', 'L', 'L', '.', 'd',
                                'l', 'l', 0};
    std::cerr << attach << ' ' << detach << ' '
              << direct_path_length << ' '
              << caocao::native::autodll_native_address(0x10009039U) << ' '
              << reinterpret_cast<std::uintptr_t>(
                     ::GetModuleHandleA(module_name)) << ' '
              << configuration.enable_fast_key << ' '
              << configuration.hot_key << ' '
              << configuration.delay_time << ' '
              << static_cast<unsigned>(read_mapped_value<std::uint8_t>(
                     kNativeHookEnabled)) << ' '
              << read_mapped_value<std::uint32_t>(kNativeModuleHandle) << ' '
              << static_cast<unsigned>(read_mapped_value<std::uint8_t>(
                     kNativeShutdownStarted)) << ' '
              << worker.state->hook_enabled << ' '
              << worker.state->module_handle << ' '
              << worker.state->fast_key << ' '
              << worker.state->delay_time << ' '
              << worker.state->shutdown_requested << ' '
              << mapped_unhook_handle << '\n';
  }

  reset_autodll_autosave_configuration_dependencies();
  reset_autodll_hook_worker_dependencies();
  reset_autodll_process_notification_dependencies();
  set_native_image_mapped(false);
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return matched;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_process_notification_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 5U) return 3;
  const std::array<std::string, 5> expected = {
      "name=attach result=1 trace=initialize;install; module=305419896 shutdown=0",
      "name=detach-disabled result=1 trace= module=0 shutdown=0",
      "name=detach-enabled-no-hook result=1 trace= module=0 shutdown=1",
      "name=detach-enabled-hook result=1 trace=unhook:17476; module=0 shutdown=1",
      "name=other-reason result=1 trace= module=0 shutdown=0",
  };
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto actual = run(vectors[index]);
    if (actual != expected[index]) {
      std::cerr << "vector " << vectors[index].name << "\nexpected: "
                << expected[index] << "\nactual:   " << actual << '\n';
      return 4;
    }
  }
  if (!production_attach_initializes_configuration()) return 5;
  if (!mapped_process_notification_is_wired()) return 6;
  return 0;
}
