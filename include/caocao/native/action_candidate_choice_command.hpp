#pragma once

#include <cstdint>

namespace caocao::native {

using ActionCandidateChoicePackedValueEntry = std::uint32_t(__fastcall*)(
    void* command, void* unused_edx, std::uint32_t selector) noexcept;
using ActionCandidateChoiceConfigurationEntry = std::uint32_t(__cdecl*)() noexcept;
using ActionCandidateChoiceByteEntry = std::uint8_t(__fastcall*)(
    const std::uint8_t* record, void* unused_edx) noexcept;
using ActionCandidateChoiceNestedValueEntry = const std::uint32_t*(__fastcall*)(
    std::uint8_t* record, void* unused_edx, std::uint32_t index) noexcept;
using ActionCandidateChoiceCommitEntry = std::int32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t candidate,
    std::uint8_t second, std::uint8_t third,
    std::uint8_t payload) noexcept;

struct ActionCandidateChoiceCommandDependencies {
  ActionCandidateChoicePackedValueEntry select_value;
  ActionCandidateChoiceConfigurationEntry configuration_is_three;
  ActionCandidateChoiceByteEntry configuration_byte;
  ActionCandidateChoiceNestedValueEntry nested_value;
  ActionCandidateChoiceCommitEntry commit_candidate;
};

ActionCandidateChoiceCommandDependencies&
action_candidate_choice_command_dependencies() noexcept;
void reset_action_candidate_choice_command_dependencies() noexcept;

// Read selectors 0x40, 2, three selector-four values and 0x2B in native order.
// Word sentinels 0x8000 and dword sentinels 0x80000000 return five. A 0xFFFF
// mode becomes zero and a 0xFFFF payload becomes two. Only mode three can
// commit: mode one below fifteen resolves a type-three nested candidate, while
// mode zero uses the selector-two identity. Missing candidates still return one.
std::uint32_t __cdecl dispatch_action_candidate_choice_command(
    void* command) noexcept;

}  // namespace caocao::native
