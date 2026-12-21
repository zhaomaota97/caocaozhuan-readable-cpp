#pragma once

#include <cstdint>

namespace caocao::native {

using SequenceVirtualMethod = std::uint32_t (__fastcall*)(void*, void*) noexcept;
using SequenceDdeAvailability = std::uint32_t (__cdecl*)() noexcept;
using SequenceDdeSend = void (__cdecl*)(const char*) noexcept;
using SequenceAreaCounter = std::uint8_t (__cdecl*)(
    std::uint32_t selector, std::uint32_t filter,
    std::uint32_t x_begin, std::uint32_t y_begin,
    std::uint32_t x_end, std::uint32_t y_end) noexcept;

struct SequenceRuntimeDependencies {
  void (__cdecl* free_block)(std::uint32_t) noexcept;
  SequenceVirtualMethod invoke_virtual_8;
  SequenceVirtualMethod invoke_virtual_10;
  SequenceVirtualMethod invoke_virtual_c;
  SequenceAreaCounter count_area;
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

// Native function 0x004105A8. Advance one sequence frame, consult the nested
// state machine and retain its delayed-entry marker at offset 0x14.
std::uint32_t __fastcall advance_sequence_frame_4105a8(
    void* object, void*, std::int32_t entry_index) noexcept;

// Native function 0x0041084E. Consume the next packed word or forward into the
// frame decoder while preserving the delayed-entry clear contract.
std::uint32_t __fastcall read_sequence_state_41084e(
    void* object, void*, std::uint32_t terminal_scan,
    std::int32_t entry_index) noexcept;

// Native function 0x00411652. Parse a selector word and a signed comparison
// dword, then compare it with global condition byte 0x004B3D0A plus one.
std::uint32_t __cdecl compare_sequence_dword_411652(
    void* packed_command) noexcept;

// Native function 0x004112E9. Resolve a unit or action index and compare one
// selected action attribute against the requested dword with unsigned modes.
std::uint32_t __cdecl compare_sequence_unit_attribute_4112e9(
    void* packed_command) noexcept;

// Native function 0x0044C8E6. Count configured units in the selected area or
// across the fixed unit table that satisfy the requested class predicate.
std::uint8_t __fastcall count_sequence_area_44c8e6(
    void* sender, void*, std::uint32_t selector, std::uint32_t filter,
    std::uint32_t x_begin, std::uint32_t y_begin,
    std::uint32_t x_end, std::uint32_t y_end) noexcept;

// Native function 0x0044C38B. Search players 0 through 14 first, then use the
// original fallback order controlled by the caller argument: 35 through 114
// followed by 15 through 34 for zero, or the reverse pair otherwise. The first
// configured record (byte 0x0C equal to two) supplies the two-byte name at +6.
std::uint16_t* __fastcall select_configured_unit_name_44c38b(
    void* unused_this, void* unused_edx, std::uint16_t* output,
    std::uint32_t zero_uses_third_team_first) noexcept;

// Native function 0x0041149D. Parse the area and comparison operands, count
// matching units and compare the count using the selected unsigned mode.
std::uint32_t __cdecl compare_sequence_area_count_41149d(
    void* packed_command) noexcept;

// The original process keeps its DDE conversation in global 0x00492F88.
void set_sequence_dde_conversation(void* conversation) noexcept;
void* sequence_dde_conversation() noexcept;

}  // namespace caocao::native
