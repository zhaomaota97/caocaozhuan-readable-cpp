#pragma once

#include <cstdint>

namespace caocao::native {

using TimingTickEntry = std::uint32_t (__cdecl*)() noexcept;
using TimingPumpEntry = void (__cdecl*)() noexcept;

std::uint32_t timing_deadline_4b1b18() noexcept;
void set_timing_deadline_4b1b18(std::uint32_t value) noexcept;
TimingTickEntry get_timing_tick_entry() noexcept;
void set_timing_tick_entry(TimingTickEntry entry) noexcept;
TimingPumpEntry get_timing_pump_entry() noexcept;
void set_timing_pump_entry(TimingPumpEntry entry) noexcept;
void reset_timing_wait_dependencies() noexcept;

// Native function 0x0042C45F. Set a deadline to the current 50-tick clock plus
// the supplied amount.
void __fastcall set_timing_deadline_42c45f(
    void* timing, void*, std::uint32_t amount) noexcept;

// Native function 0x00403340. Forward the thiscall deadline setter.
void __fastcall set_timing_deadline_403340(
    void* timing, void*, std::uint32_t amount) noexcept;

// Native function 0x0042C479. Return the unsigned distance to the deadline,
// preserving the native second tick sample and signed comparison.
std::uint32_t __fastcall remaining_timing_ticks_42c479(
    const void* timing, void*) noexcept;

// Native function 0x0042F7F0. Return one exactly when the remaining tick count
// is zero.
bool __fastcall wait_timing_ready_42f7f0(
    const void* timing, void*) noexcept;

// Native function 0x0042C4E0. Pump one window message until the deadline is
// reached.
void wait_for_timing_42c4e0() noexcept;

}  // namespace caocao::native
