#pragma once

#include <cstdint>

namespace caocao::native {

using ActionTerrainEditPackedValueEntry = std::uint32_t(__fastcall*)(
    void* command, void* unused_edx, std::uint32_t selector) noexcept;
using ActionTerrainEditAddEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t first,
    std::uint32_t second,
    std::uint32_t terrain, std::uint32_t mode,
    std::uint32_t added_value, std::uint32_t removed_value) noexcept;
using ActionTerrainEditRemoveEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t first,
    std::uint32_t second,
    std::uint32_t mode, std::uint32_t added_value) noexcept;

struct ActionTerrainEditCommandDependencies {
  ActionTerrainEditPackedValueEntry select_value;
  ActionTerrainEditAddEntry add_terrain;
  ActionTerrainEditRemoveEntry remove_terrain;
};

ActionTerrainEditCommandDependencies&
action_terrain_edit_command_dependencies() noexcept;
void reset_action_terrain_edit_command_dependencies() noexcept;

// Read selectors 0x42, 0x43, 0x44, two selector-four dwords and two 0x26
// words. Word and dword sentinels return five. Normalize each 0xFFFF selector
// to zero, dispatch add when selector 0x43's low word is zero and remove
// otherwise, and always return one after a successful commit.
std::uint32_t __cdecl dispatch_action_terrain_edit_command(
    void* command) noexcept;

}  // namespace caocao::native
