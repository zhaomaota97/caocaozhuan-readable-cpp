#pragma once

#include <cstdint>

namespace caocao::native {

using SequenceControlTransitionEntry = std::uint32_t (__cdecl*)() noexcept;
using SequenceControlMethodEntry = std::uint32_t (__fastcall*)(
    void* object, void* unused_edx) noexcept;
using SequenceControlReadEntry = std::uint32_t (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t terminal_scan,
    std::int32_t entry_index) noexcept;
using SequenceControlStateEntry = std::uint32_t (*)(const void* object) noexcept;
using SequenceControlWordReadEntry = std::uint16_t (*)(const void* object) noexcept;
using SequenceControlIncrementEntry = void (*)(void* object) noexcept;
using SequenceControlVirtualEntry = void (*)(void* object) noexcept;

struct SequenceControlFlowDependencies {
  SequenceControlMethodEntry reload_4100a1;
  SequenceControlReadEntry read_41084e;
  SequenceControlStateEntry state_410950;
  SequenceControlWordReadEntry marker_418e50;
  SequenceControlWordReadEntry record_state_418e70;
  SequenceControlTransitionEntry refresh_transition_417ed2;
  SequenceControlIncrementEntry increment_418e30;
  SequenceControlVirtualEntry virtual_reset_0;
  SequenceControlMethodEntry begin_frame_417966;
  SequenceControlMethodEntry commit_frame_417980;
};

SequenceControlFlowDependencies&
sequence_control_flow_dependencies() noexcept;
void reset_sequence_control_flow_dependencies() noexcept;

// Native function 0x004180C1. Reopen the sequence, advance it through the
// native state reader, and when the reader reports state four, increment the
// transition byte and run the transition refresh, virtual reset and the two
// frame callbacks in their original order.
std::uint32_t __fastcall process_sequence_control_4180c1(
    void* object, void* unused_edx) noexcept;

// Native function 0x004182A4. Scan all 128 fixed 0x40-byte status records for
// a marked record in state zero, one or two. If found, return six without
// running the sequence state machine; otherwise use the same processing and
// last-result contract as 0x004180C1.
std::uint32_t __fastcall process_sequence_status_4182a4(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
