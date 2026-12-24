#include <caocao/native/autodll_runtime_doexit.hpp>

#include <caocao/native/autodll_locks.hpp>
#include <caocao/native/autodll_runtime_dispatch.hpp>
#include <caocao/native/autodll_runtime_exit.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

AutoDllExitState state{};

void __cdecl default_terminate_current_process(std::int32_t code) noexcept {
  ::TerminateProcess(::GetCurrentProcess(), static_cast<UINT>(code));
}

void __cdecl default_lock(std::int32_t index) noexcept {
  acquire_autodll_lock(static_cast<std::uint32_t>(index));
}

std::uint32_t __cdecl default_run_callback_table(
    AutoDllExitHandlerEntry* begin,
    AutoDllExitHandlerEntry* end) noexcept {
  return invoke_autodll_callback_range(
      reinterpret_cast<AutoDllCallback*>(begin),
      reinterpret_cast<AutoDllCallback*>(end));
}

void __cdecl default_unlock(std::int32_t index) noexcept {
  release_autodll_lock(static_cast<std::uint32_t>(index));
}

AutoDllExitHandlerEntry* address_handler(std::uintptr_t address) noexcept {
  return reinterpret_cast<AutoDllExitHandlerEntry*>(address);
}

AutoDllRuntimeDoexitDependencies make_default_dependencies() noexcept {
  return {
      &state,
      &default_lock,
      &default_terminate_current_process,
      &default_run_callback_table,
      &default_unlock,
      &exit_autodll_process_through_runtime,
      address_handler(0x1000901C),
      address_handler(0x10009020),
      address_handler(0x10009024),
      address_handler(0x10009028),
  };
}

AutoDllRuntimeDoexitDependencies dependencies = make_default_dependencies();

}  // namespace

AutoDllRuntimeDoexitDependencies&
autodll_runtime_doexit_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_runtime_doexit_dependencies() noexcept {
  state = {};
  dependencies = make_default_dependencies();
}

void __cdecl do_exit_autodll_runtime(
    std::int32_t code, std::int32_t terminate_quickly,
    std::int32_t retain_caller) noexcept {
  auto& hooks = dependencies;
  auto& exit_state = *hooks.state;
  hooks.lock(8);
  if (exit_state.already_exiting == 1) {
    hooks.terminate_current_process(code);
  }

  exit_state.process_termination_started = 1;
  exit_state.retain_caller = static_cast<std::uint8_t>(retain_caller);
  if (terminate_quickly == 0) {
    auto* cursor = exit_state.handler_cursor;
    auto* begin = exit_state.handler_begin;
    while (true) {
      --cursor;
      exit_state.handler_cursor = cursor;
      if (cursor < begin) break;
      if (*cursor != nullptr) (*cursor)();
    }
    hooks.run_callback_table(hooks.first_table_begin, hooks.first_table_end);
  }

  hooks.run_callback_table(hooks.second_table_begin, hooks.second_table_end);

  if (retain_caller != 0) {
    hooks.unlock(8);
  } else {
    exit_state.already_exiting = 1;
    hooks.exit_process(static_cast<std::uint32_t>(code));
  }
}

}  // namespace caocao::native
