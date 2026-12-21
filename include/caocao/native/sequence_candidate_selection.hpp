#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

constexpr std::size_t kSequenceCandidateListCapacity = 0x202;

using SequenceCandidatePredicateEntry = std::uint32_t (__cdecl*)(
    std::uint32_t index) noexcept;
using SequenceCandidateIdEntry = std::uint16_t (*)(
    const std::uint8_t* record) noexcept;
using SequenceCandidateOrderEntry = void* (__cdecl*)(
    void* records, std::uint32_t active_count,
    std::int32_t previous_limit) noexcept;

struct SequenceCandidateSelectionDependencies {
  SequenceCandidatePredicateEntry record_is_clear;
  SequenceCandidateIdEntry record_id;
  SequenceCandidateOrderEntry choose_order;
};

SequenceCandidateSelectionDependencies&
sequence_candidate_selection_dependencies() noexcept;
void reset_sequence_candidate_selection_dependencies() noexcept;

// Native globals used by the sequence participant selector.
std::array<std::uint32_t, 5>& sequence_excluded_candidates_4b0a04() noexcept;
std::array<std::uint32_t, 5>& sequence_preferred_candidates_4b09f0() noexcept;
std::array<std::uint8_t*, kSequenceCandidateListCapacity>&
sequence_candidate_records_4b5ee0() noexcept;
std::uint8_t& sequence_candidate_limit_4b09ec() noexcept;

// Native function 0x0041856A. Build the action-record candidate set from the
// preferred entries, optionally fill it to the historical capacity through the
// native selection dialog, then publish the first 12 record bits to 0x0048B350.
bool __fastcall collect_sequence_candidates_41856a(
    void* unused_receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
