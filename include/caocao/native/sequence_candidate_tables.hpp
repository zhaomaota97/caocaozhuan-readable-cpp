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

SequenceCandidateTableDependencies&
sequence_candidate_table_dependencies() noexcept;
void reset_sequence_candidate_table_dependencies() noexcept;

// Native function 0x00415D92. Gate on selector 0x04 and return five for its
// dword sentinel 0x80000000. Otherwise read five selector-0x38 words into the
// preferred table, five selector-0x39 words into the excluded table, run the
// verified candidate collector and return one.
std::uint32_t __cdecl load_sequence_candidate_tables(
    void* command_stream) noexcept;

}  // namespace caocao::native
