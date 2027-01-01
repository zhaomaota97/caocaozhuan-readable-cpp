#pragma once

#include <cstdint>

namespace caocao::native {

using KoeicdaExitLockEntry = void(__cdecl*)(int lock_number) noexcept;
using KoeicdaExitTerminator = void(__cdecl*)() noexcept;
using KoeicdaExitProcessHandleEntry = void*(__stdcall*)() noexcept;
using KoeicdaExitTerminateEntry = int(__stdcall*)(
    void* process, std::uint32_t exit_code) noexcept;
using KoeicdaExitProcessEntry = void(__cdecl*)(int code) noexcept;

struct KoeicdaExitState {
  std::uint32_t* termination_mode;
  std::uint32_t* termination_started;
  std::uint8_t* retain_lock_flag;
  KoeicdaExitTerminator* handler_begin;
  KoeicdaExitTerminator* handler_cursor;
  KoeicdaExitTerminator* early_begin;
  KoeicdaExitTerminator* early_end;
  KoeicdaExitTerminator* late_begin;
  KoeicdaExitTerminator* late_end;
};

struct KoeicdaExitDependencies {
  KoeicdaExitLockEntry lock;
  KoeicdaExitLockEntry unlock;
  KoeicdaExitProcessHandleEntry get_current_process;
  KoeicdaExitTerminateEntry terminate_process;
  void(__cdecl* call_terminators)(
      KoeicdaExitTerminator* begin, KoeicdaExitTerminator* end) noexcept;
  KoeicdaExitProcessEntry exit_process;
  KoeicdaExitState state;
};

KoeicdaExitDependencies& koeicda_exit_dependencies() noexcept;
void reset_koeicda_exit_dependencies() noexcept;
std::uint32_t& koeicda_exit_termination_started_fallback() noexcept;

// Native entry 0x100014E2. Acquire the file-I/O lock, honor the immediate
// process-termination mode, run the registered handlers in reverse order when
// requested, invoke both CRT terminator ranges, and either release the lock on
// the retained-lock return path or mark termination complete and hand the
// status to the runtime exit path.
void __cdecl perform_runtime_exit(
    std::uint32_t code, int skip_handlers, int retain_lock) noexcept;

}  // namespace caocao::native
