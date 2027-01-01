#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

using SignalExitEntry = std::uint32_t(__cdecl*)(std::uint32_t) noexcept;

struct SignalDispatchState {
  std::uint32_t active_signal = 0;
  std::uint32_t signal_context = 0;
  std::uint32_t handler_record_first = 0;
  std::uint32_t handler_record_count = 0;
  std::array<std::uintptr_t, 4> fixed_handlers{};
};

struct SignalDispatchDependencies {
  SignalExitEntry exit_process;
};

SignalDispatchState& signal_dispatch_state() noexcept;
void reset_signal_dispatch_state() noexcept;
std::uint32_t& signal_dispatch_active_signal() noexcept;
std::uint32_t& signal_dispatch_signal_context() noexcept;
std::uint32_t& signal_dispatch_record_first() noexcept;
std::uint32_t& signal_dispatch_record_count() noexcept;
std::array<std::uintptr_t, 4>& signal_dispatch_fixed_handlers() noexcept;

SignalDispatchDependencies& signal_dispatch_dependencies() noexcept;
void reset_signal_dispatch_dependencies() noexcept;

// Dispatch signal through the native handler table. Signals 4, 8 and 11 use the
// secondary value of the registered lookup table; the other supported signals
// use the corresponding fixed handler slot. Handler value one ignores the
// signal. A one-argument callback receives the signal except for signal 8,
// whose two-argument callback receives the temporary context value 0x8C.
std::uint32_t __cdecl dispatch_signal_handler(
    std::uint32_t signal) noexcept;

}  // namespace caocao::native
