#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

// Native candidate-index table at 0x0048B350. The original treats the first
// 0xFFFF entry as the terminator.
std::array<std::uint32_t, 0x100>& sequence_candidate_indices_48b350() noexcept;

// Native 0x200-entry action-record table at 0x004A1B68. This routine reads the
// byte at record offset 0x2C through verified native function 0x004065D0.
std::array<std::uint8_t, 0x200 * 0x48>& sequence_action_records_4a1b68() noexcept;

// Native function 0x0041885A. Read the candidate count, collect offset 0x2C
// from each indexed record, sort descending, discard one quarter from each end,
// and return the unsigned mean of the remaining bytes.
std::uint32_t __fastcall calculate_trimmed_participant_stat_41885a(
    void* unused_receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
