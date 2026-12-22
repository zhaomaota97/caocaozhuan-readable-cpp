#pragma once

#include <cstdint>

namespace caocao::native {

using CandidateTableWordEntry = std::uint32_t (__fastcall*)(
    const void*, void*, std::uint32_t) noexcept;
using CandidateCollectionEntry = bool (__fastcall*)(void*, void*) noexcept;

struct SequenceCandidateTableDependencies {
  CandidateTableWordEntry read_command_word;
  CandidateCollectionEntry collect_candidates;
};

using SequenceCandidateStatusEntry = void (__fastcall*)(
    void* windows, void* unused_edx) noexcept;
using SequenceCandidateStatusInitializeEntry = void (__fastcall*)(
    void* windows, void* unused_edx, std::int32_t wait_after_each) noexcept;

struct SequenceCandidatePreferenceDependencies {
  CandidateTableWordEntry read_command_word;
  SequenceCandidateStatusEntry close_status_windows;
  SequenceCandidateStatusInitializeEntry initialize_status_windows;
};

SequenceCandidateTableDependencies&
sequence_candidate_table_dependencies() noexcept;
void reset_sequence_candidate_table_dependencies() noexcept;
SequenceCandidatePreferenceDependencies&
sequence_candidate_preference_dependencies() noexcept;
void reset_sequence_candidate_preference_dependencies() noexcept;

// Native function 0x00415B45. Gate on selector 0x2E and return five for its
// low-word 0x8000 sentinel. Read selector 0x04 as the candidate limit and
// return five for the dword 0x80000000 sentinel. Load five selector-0x38
// preferred values and five selector-0x39 excluded values, replace a zero
// limit with one, store the low limit byte, then close or initialize the fixed
// 0x00496F38 status windows according to whether the gate low word is zero.
std::uint32_t __cdecl load_sequence_candidate_preferences(
    void* command_stream) noexcept;

// Native function 0x00415D92. Gate on selector 0x04 and return five for its
// dword sentinel 0x80000000. Otherwise read five selector-0x38 words into the
// preferred table, five selector-0x39 words into the excluded table, run the
// verified candidate collector and return one.
std::uint32_t __cdecl load_sequence_candidate_tables(
    void* command_stream) noexcept;

}  // namespace caocao::native
