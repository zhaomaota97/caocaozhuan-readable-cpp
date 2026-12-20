#pragma once

#include <cstdint>

namespace caocao::native {

using SequenceVirtualMethod = std::uint32_t (__fastcall*)(void*, void*) noexcept;
using SequenceDdeAvailability = std::uint32_t (__cdecl*)() noexcept;
using SequenceDdeSend = void (__cdecl*)(const char*) noexcept;

struct SequenceRuntimeDependencies {
  void (__cdecl* free_block)(std::uint32_t) noexcept;
  SequenceVirtualMethod invoke_virtual_8;
  SequenceVirtualMethod invoke_virtual_c;
  SequenceDdeAvailability dde_available;
  SequenceDdeSend dde_send;
};

SequenceRuntimeDependencies& sequence_runtime_dependencies() noexcept;
void reset_sequence_runtime_dependencies() noexcept;

// Native function 0x004100A1. Reopen a sequence, walk every indexed entry and
// advance through the object's virtual state machine before copying the first
// valid five-word result back into the sequence object.
std::uint32_t __fastcall reload_sequence_entries_4100a1(
    void* object, void*) noexcept;

// Native function 0x00410273. Validate the EEX record header, release the old
// backing store, dispatch embedded notification records and install the new
// sequence cursor state.
std::uint32_t __fastcall load_sequence_record_410273(
    void* object, void*, const std::uint8_t* record) noexcept;

// The original process keeps its DDE conversation in global 0x00492F88.
void set_sequence_dde_conversation(void* conversation) noexcept;
void* sequence_dde_conversation() noexcept;

}  // namespace caocao::native
