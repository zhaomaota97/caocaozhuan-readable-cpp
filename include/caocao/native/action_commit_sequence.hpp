#pragma once

#include <cstdint>

namespace caocao::native {

using ActionCommitFieldEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionCommitRecordByteEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionCommitActionEntry = void(__cdecl*)(std::uint32_t action_index) noexcept;
using ActionCommitSwitchEntry = std::uint8_t(__cdecl*)(std::uint32_t value) noexcept;
using ActionCommitConfigureEntry = void(__fastcall*)(
    void* map, void* unused_edx, std::uint8_t x, std::uint8_t y) noexcept;
using ActionCommitAlignEntry = void(__fastcall*)(
    void* map, void* unused_edx, std::uint32_t unit_index,
    std::uint32_t selection) noexcept;
using ActionCommitSoundEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept;
using ActionCommitFormEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint8_t mode) noexcept;
using ActionCommitNoArgsEntry = void(__fastcall*)(void* object, void* unused_edx) noexcept;
using ActionCommitCursorEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using ActionCommitSaturatingEntry = std::uint32_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second, std::uint32_t limit) noexcept;
using ActionCommitStoreByteEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value) noexcept;
using ActionCommitUnitClassEntry = std::uint8_t(__fastcall*)(
    const void* unit, void* unused_edx) noexcept;
using ActionCommitUnitStatusEntry = std::uint8_t(__fastcall*)(
    const void* unit, void* unused_edx) noexcept;

struct ActionCommitDependencies {
  ActionCommitFieldEntry field_20;
  ActionCommitFieldEntry state_zero;
  ActionCommitActionEntry restore_disabled_action;
  ActionCommitFieldEntry action_index;
  ActionCommitConfigureEntry configure_map;
  ActionCommitAlignEntry align_map;
  ActionCommitSoundEntry play_sound;
  ActionCommitFormEntry set_action_form;
  ActionCommitCursorEntry refresh_map_reset_action_state;
  ActionCommitCursorEntry refresh_action_map;
  ActionCommitSwitchEntry action_record_is_clear;
  ActionCommitRecordByteEntry record_byte_29;
  ActionCommitSaturatingEntry saturating_sum_action_commit_dependencies;
  ActionCommitStoreByteEntry store_record_byte_29;
  ActionCommitStoreByteEntry store_record_byte_0c;
  ActionCommitNoArgsEntry initialize_map_action_commit_dependencies;
  ActionCommitActionEntry toggle_action;
  ActionCommitStoreByteEntry refresh_action_image;
  ActionCommitUnitClassEntry unit_class_action_commit_dependencies;
  ActionCommitUnitStatusEntry unit_status;
  ActionCommitStoreByteEntry store_unit_class;
  ActionCommitStoreByteEntry store_unit_status;
};

ActionCommitDependencies& action_commit_dependencies() noexcept;
void reset_action_commit_dependencies() noexcept;

// Native function 0x00441744. Commit or clear the selected action-panel form,
// update the unit/map image state, restore the resident map, and scan all 0x73
// units in ascending order for records matching the selected class whose status
// is zero or whose second status read is four.
void __fastcall reset_action_state(
    void* receiver, void* unused_edx, std::uint32_t first,
    std::uint32_t second) noexcept;

}  // namespace caocao::native
