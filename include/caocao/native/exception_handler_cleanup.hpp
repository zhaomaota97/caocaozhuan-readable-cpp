#pragma once

#include <cstdint>

namespace caocao::native {

struct ExceptionHandlerGlobals {
  void* exception_record;
  void* catch_type;
};

ExceptionHandlerGlobals exception_handler_globals_snapshot() noexcept;
void reset_exception_handler_globals() noexcept;

// Recover 0x004822E0. Publish the exception record and catch type, install the
// recovered one-shot exception handler around CallSettingFrame using all five
// remaining arguments, then execute the compiler cleanup funclet 0x004823CA:
// restore frame[-1], both globals and propagate the call result. If the record
// is an uncaught C++ exception and the call result is nonzero, destroy the
// exception object through the recovered native path.
std::uint32_t __cdecl run_exception_handler_cleanup(
    void* exception_record, void* frame_object, void* catch_type,
    void* handler_data, void* callback, std::uint32_t state_seed,
    std::int32_t call_type);

}  // namespace caocao::native
