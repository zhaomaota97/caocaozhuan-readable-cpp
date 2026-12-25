#include "support/autodll_process_notification_fixture.hpp"

#include <array>
#include <caocao/native/autodll_autosave_configuration.hpp>
#include <caocao/native/autodll_hook_worker.hpp>
#include <iostream>
#include <string>

namespace {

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
  auto& configuration = autodll_autosave_configuration_dependencies();
  const auto* path = configuration.state->module_path.data();
  const bool defaults_loaded =
      configuration.state->configuration.enable_fast_key &&
      configuration.state->configuration.hot_key == 0x20U &&
      configuration.state->configuration.delay_time == 10U &&
      configuration.state->configuration.enable_auto_save &&
      configuration.state->configuration.auto_save_slot == 8;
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
  return 0;
}
