#pragma once

#include <cstdint>

namespace caocao::native {

using ActionCandidateIndexedStoreEntry = void (*)(
    void* object, std::uint32_t index, std::uint32_t value) noexcept;
using ActionCandidateStatusResetEntry = void (__cdecl*)() noexcept;
using ActionCandidateRecordEntry = std::uint8_t* (*)(
    std::uint8_t* state, std::uint32_t index) noexcept;

struct ActionCandidateStateDependencies {
  ActionCandidateIndexedStoreEntry store_indexed_dword;
  ActionCandidateStatusResetEntry reset_status_objects;
  ActionCandidateRecordEntry resolve_record;
};

ActionCandidateStateDependencies&
action_candidate_state_dependencies() noexcept;
void reset_action_candidate_state_dependencies() noexcept;

// Native function 0x00412230. Clear 0x100 indexed command dwords on the
// supplied object, reset the status objects, mark all 0x73 nested records at
// fixed state 0x00492F90 with identity 0xFFFF and field +8 clear, then copy the
// fixed 0x0048B350 candidate indices into their matching records until the
// 0xFFFF terminator. Return one.
std::uint32_t __cdecl initialize_action_candidate_state(
    void* object) noexcept;

}  // namespace caocao::native
