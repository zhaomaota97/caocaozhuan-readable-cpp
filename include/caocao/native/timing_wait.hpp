#pragma once

#include <cstdint>

namespace caocao::native {

using TimingTickEntry = std::uint32_t (__cdecl*)() noexcept;
using TimingPumpEntry = void (__cdecl*)() noexcept;

std::uint32_t timing_deadline() noexcept;
void set_timing_deadline_start_global_timing_delay(std::uint32_t value) noexcept;
void* timing_deadline_object() noexcept;
std::uint32_t timing_epoch() noexcept;
void set_timing_epoch(std::uint32_t value) noexcept;
TimingTickEntry get_timing_tick_entry() noexcept;
void set_timing_tick_entry(TimingTickEntry entry) noexcept;
TimingPumpEntry get_timing_pump_entry() noexcept;
void set_timing_pump_entry(TimingPumpEntry entry) noexcept;
void reset_timing_wait_dependencies() noexcept;

// Native function 0x0042C4AC. Record the current 50-tick clock as the global
// elapsed-time epoch.
void capture_timing_epoch() noexcept;

// Native function 0x0042C4BB. Return the unsigned elapsed 50-tick units since
// the recorded epoch, preserving native DWORD wraparound.
std::uint32_t elapsed_timing_ticks() noexcept;

// Native function 0x0042C45F. Set a deadline to the current 50-tick clock plus
// the supplied amount.
void __fastcall set_timing_deadline_timing_wait(
    void* timing, void*, std::uint32_t amount) noexcept;

// Native function 0x00403340. Forward the thiscall deadline setter.
void __fastcall set_timing_deadline_default_set_deadline(
    void* timing, void*, std::uint32_t amount) noexcept;

// Native function 0x0042C479. Return the unsigned distance to the deadline,
// preserving the native second tick sample and signed comparison.
std::uint32_t __fastcall remaining_timing_ticks(
    const void* timing, void*) noexcept;

// Native function 0x0042F7F0. Return one exactly when the remaining tick count
// is zero.
bool __fastcall wait_timing_ready(
    const void* timing, void*) noexcept;

// Native function 0x0042C4E0. Pump one window message until the deadline is
// reached.
void wait_for_timing() noexcept;

}  // namespace caocao::native
