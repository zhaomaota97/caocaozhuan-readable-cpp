#pragma once

#include <cstdint>

namespace caocao::native {

using StatusSequenceWriteEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t mode,
    const std::uint32_t* arguments, std::uint32_t byte_count) noexcept;
using StatusTransitionRefreshEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t argument) noexcept;

struct StatusFlagHelperDependencies {
  StatusSequenceWriteEntry write_sequence_410077;
  StatusTransitionRefreshEntry refresh_transition_4180c1;
};

StatusFlagHelperDependencies& status_flag_helper_dependencies() noexcept;
void reset_status_flag_helper_dependencies() noexcept;

// Native function 0x00418194. Clear low state bit 0x20, write 0xFFFF through
// sequence mode one as a four-byte value, and return zero.
std::uint32_t __fastcall clear_status_flag_and_write_418194(
    void* sequence, void* unused_edx) noexcept;

// Native function 0x004181DD. Set low state bit 0x20, write the caller's
// four-byte value through sequence mode one, refresh the fixed scene, restore
// the original 16-bit state word, and return zero.
std::uint32_t __fastcall set_status_flag_write_and_restore_4181dd(
    void* sequence, void* unused_edx, std::uint32_t value) noexcept;

// Native function 0x00418238. OR a 32-bit mask into the state word, refresh
// the fixed scene with 0xFFFF, then clear the same mask using 32-bit
// complement/AND semantics before returning zero. The first stack argument is
// intentionally ignored by the recovered function; the mask is the second.
std::uint32_t __fastcall pulse_status_mask_418238(
    void* unused_receiver, void* unused_edx, std::uint32_t unused_argument,
    std::uint32_t mask) noexcept;

}  // namespace caocao::native
