#pragma once

#include <cstdint>

namespace caocao::native {

using ActionReadyGlobalEntry = std::uint32_t(__cdecl*)() noexcept;
using ActionReadyRatioEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionReadyRandomEntry = std::uint8_t(__cdecl*)(
    std::uint32_t threshold) noexcept;

struct ActionReadyCheckDependencies {
  ActionReadyGlobalEntry global_gate_492e04;
  ActionReadyRatioEntry condition_ratio_405ce6;
  ActionReadyRandomEntry random_less_than_47fb32;
};

ActionReadyCheckDependencies& action_ready_check_dependencies() noexcept;
void reset_action_ready_check_dependencies() noexcept;

// Native function 0x00406181. Restore receiver+1 from the list head, require a
// zero global gate and zero receiver byte +0x608, then return one only when the
// low byte of the native condition ratio is greater than the PRNG percentage.
// Receiver dword +0x604 is cleared on every path.
std::uint32_t __fastcall check_action_ready_406181(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
