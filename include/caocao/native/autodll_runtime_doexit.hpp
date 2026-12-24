#pragma once

#include <cstdint>

namespace caocao::native {

using AutoDllExitHandlerEntry = void(__cdecl*)() noexcept;

struct AutoDllExitState {
  AutoDllExitHandlerEntry* handler_cursor;
  AutoDllExitHandlerEntry* handler_begin;
  std::int32_t already_exiting;
  std::int32_t process_termination_started;
  std::uint8_t retain_caller;
};

using AutoDllTerminateCurrentProcessEntry = void(__cdecl*)(std::int32_t) noexcept;
using AutoDllExitLockEntry = void(__cdecl*)(std::int32_t) noexcept;
using AutoDllExitTableEntry = std::uint32_t(__cdecl*)(
    AutoDllExitHandlerEntry* begin,
    AutoDllExitHandlerEntry* end) noexcept;
using AutoDllExitUnlockEntry = void(__cdecl*)(std::int32_t) noexcept;
using AutoDllExitProcessEntry = void(__cdecl*)(std::uint32_t) noexcept;

struct AutoDllRuntimeDoexitDependencies {
  AutoDllExitState* state;
  AutoDllExitLockEntry lock;
  AutoDllTerminateCurrentProcessEntry terminate_current_process;
  AutoDllExitTableEntry run_callback_table;
  AutoDllExitUnlockEntry unlock;
  AutoDllExitProcessEntry exit_process;
  AutoDllExitHandlerEntry* first_table_begin;
  AutoDllExitHandlerEntry* first_table_end;
  AutoDllExitHandlerEntry* second_table_begin;
  AutoDllExitHandlerEntry* second_table_end;
};

AutoDllRuntimeDoexitDependencies&
autodll_runtime_doexit_dependencies() noexcept;
void reset_autodll_runtime_doexit_dependencies() noexcept;

// Native entry 0x100016A7: terminate immediately on reentry, publish the
// process/retain state, run the reverse atexit table unless quick termination is
// requested, invoke both initializer-finalizer tables, release lock 8, and then
// invoke process exit unless the caller requested retention.
void __cdecl do_exit_autodll_runtime(
    std::int32_t code, std::int32_t terminate_quickly,
    std::int32_t retain_caller) noexcept;

}  // namespace caocao::native
