#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitMapEntryPackedValueEntry = std::uint32_t(__fastcall*)(
    void* command, void* unused_edx, std::uint32_t selector) noexcept;
using ActionUnitMapEntryConfigurationEntry = std::uint32_t(__cdecl*)() noexcept;
using ActionUnitMapEntryIdentityPlacementEntry = std::int32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t identity,
    std::uint32_t first, std::uint32_t second) noexcept;
using ActionUnitMapEntryTypeEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitMapEntryLookupEntry = std::uint8_t*(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t index) noexcept;
using ActionUnitMapEntryPositionEntry = std::uint32_t(__fastcall*)(
    void* record, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint32_t image_flags, std::uint32_t skip_state_update) noexcept;
using ActionUnitMapEntrySoundEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept;
using ActionUnitMapEntryOriginEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::uint8_t x,
    std::uint8_t y) noexcept;
using ActionUnitMapEntryRecordEntry = void(__fastcall*)(
    void* record, void* unused_edx) noexcept;
using ActionUnitMapEntryDeadlineEntry = void(__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept;
using ActionUnitMapEntryWaitEntry = void(__cdecl*)() noexcept;

struct ActionUnitMapEntryCommandDependencies {
  ActionUnitMapEntryPackedValueEntry select_value;
  ActionUnitMapEntryConfigurationEntry configuration_is_three;
  ActionUnitMapEntryIdentityPlacementEntry place_selected_identity;
  ActionUnitMapEntryTypeEntry configuration_type;
  ActionUnitMapEntryLookupEntry lookup_map_entry;
  ActionUnitMapEntryPositionEntry apply_map_position;
  ActionUnitMapEntrySoundEntry play_sound_reset;
  ActionUnitMapEntryOriginEntry set_map_origin;
  ActionUnitMapEntryRecordEntry refresh_action_map;
  ActionUnitMapEntryRecordEntry initialize_map;
  ActionUnitMapEntryDeadlineEntry set_timing_deadline;
  ActionUnitMapEntryWaitEntry wait_for_timing;
};

ActionUnitMapEntryCommandDependencies&
action_unit_map_entry_command_dependencies() noexcept;
void reset_action_unit_map_entry_command_dependencies() noexcept;

// Read selectors 0x40, 2 and 4 as two words followed by one complete dword,
// short-circuiting every 0x8000/0x80000000 sentinel with five. Normalize the
// selector-0x40 word 0xFFFF to zero and return zero unless the game's mode-three
// predicate succeeds. Mode zero places the low selector-two identity through
// the fixed holder. Mode one below fifteen requires configuration type one,
// resolves the matching packed map-entry record, applies its coordinate pair
// and bit-three image flag, plays direct sound 0xF with restart one, centers the
// map, refreshes the configuration record and initializes the map before a
// four-tick deadline and timing pump. Every post-predicate path returns one.
std::uint32_t __cdecl dispatch_action_unit_map_entry_command(
    void* command) noexcept;

}  // namespace caocao::native
