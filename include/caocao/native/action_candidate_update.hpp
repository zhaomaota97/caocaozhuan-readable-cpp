#pragma once

#include <cstdint>

namespace caocao::native {

using ActionCandidateUpdateSelectorEntry = std::uint32_t (__fastcall*)(
    void* command_stream, void* unused_edx, std::uint32_t selector) noexcept;
using ActionCandidateUpdateRecordEntry = std::uint8_t* (*)(
    std::uint8_t* state, std::uint32_t index) noexcept;
using ActionCandidateUpdateKindEntry = std::uint32_t (__cdecl*)(
    std::uint8_t kind) noexcept;

struct ActionCandidateUpdateDependencies {
  ActionCandidateUpdateSelectorEntry read_selector;
  ActionCandidateUpdateRecordEntry resolve_record;
  ActionCandidateUpdateKindEntry kind_flag;
};

ActionCandidateUpdateDependencies&
action_candidate_update_dependencies() noexcept;
void reset_action_candidate_update_dependencies() noexcept;

// Native function 0x00415E31. Read record identity, byte +4 and byte +5 with
// selector 4, then kind and candidate state with selectors 0x2B and 0x26.
// Reject each distinct sentinel with five. For a record whose identity is not
// 0xFFFF and whose low flag bits are clear, store the two low selector bytes and
// replace state +8 with bit 2 for a non-0xFFFF candidate plus the recovered
// kind flag. Return one after every valid selector sequence.
std::uint32_t __cdecl update_action_candidate_record(
    void* command_stream) noexcept;

}  // namespace caocao::native
