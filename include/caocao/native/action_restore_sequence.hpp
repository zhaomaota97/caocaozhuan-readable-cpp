#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRestoreLoadEntry = void(__cdecl*)(
    void* destination, std::uint32_t record_index) noexcept;
using ActionRestoreEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t argument,
    std::uint32_t mode) noexcept;
using ActionRestoreRecordDwordEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionRestoreRecordByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionRestoreCoordinateEntry = std::uintptr_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionRestoreOriginEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint8_t x,
    std::uint8_t y) noexcept;
using ActionRestoreMaskEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx, std::uint32_t mask) noexcept;
using ActionRestoreBitsEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t mask) noexcept;
using ActionRestoreRefreshEntry = void(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionRestoreWaitEntry = void(__cdecl*)() noexcept;
using ActionRestoreDisplayEntry = std::uint32_t(__cdecl*)(
    const std::uint8_t* text, std::uint32_t action_index,
    std::uint32_t mode) noexcept;

struct ActionRestoreSequenceDependencies {
  ActionRestoreLoadEntry load_record_action_restore_sequence_dependencies;
  ActionRestoreEntry restore;
};

struct ActionRestoreUnitDependencies {
  ActionRestoreRecordDwordEntry action_index;
  ActionRestoreRecordByteEntry state_action_restore_unit_dependencies;
  ActionRestoreCoordinateEntry coordinate_action_restore_unit_dependencies;
  ActionRestoreOriginEntry set_map_origin;
  ActionRestoreMaskEntry mask;
  ActionRestoreBitsEntry clear_bits;
  ActionRestoreRefreshEntry refresh_map_select_unit_action;
  ActionRestoreWaitEntry wait_apply_restored_unit_action;
  ActionRestoreDisplayEntry display_text;
  ActionRestoreBitsEntry set_bits_action_restore_unit_dependencies;
  ActionRestoreRefreshEntry refresh_action_map;
};

ActionRestoreSequenceDependencies&
action_restore_sequence_dependencies() noexcept;
void reset_action_restore_sequence_dependencies() noexcept;
ActionRestoreUnitDependencies&
action_restore_unit_dependencies() noexcept;
void reset_action_restore_unit_dependencies() noexcept;

// Native function 0x0044197B. For action indices below 0x1A, load unit-space
// record 0x28A + index into the 0xCC-byte native stack buffer and forward that
// buffer plus the index to the fixed receiver 0x004B5DF0 through 0x0045965D.
void __cdecl restore_disabled_action(
    std::uint32_t action_index) noexcept;

// Native function 0x0045965D. Find the first of the 0x73 unit records whose
// identity equals the requested action, and when its state is two, center the
// map on its coordinate. Records carrying both mask bits two and four clear
// bit six around the text display and refresh the action map afterwards.
void __cdecl apply_restored_unit_action(
    const std::uint8_t* text, std::uint32_t action_index) noexcept;

}  // namespace caocao::native
