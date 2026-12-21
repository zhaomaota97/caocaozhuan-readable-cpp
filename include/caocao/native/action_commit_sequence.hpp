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
  ActionCommitFieldEntry field_20_472f30;
  ActionCommitFieldEntry state_zero_43ff54;
  ActionCommitActionEntry restore_disabled_action_44197b;
  ActionCommitFieldEntry action_index_45f670;
  ActionCommitConfigureEntry configure_map_45503f;
  ActionCommitAlignEntry align_map_454f10;
  ActionCommitSoundEntry play_sound_47467a;
  ActionCommitFormEntry set_action_form_4419b6;
  ActionCommitCursorEntry refresh_map_442ae4;
  ActionCommitCursorEntry refresh_action_map_43fcc9;
  ActionCommitSwitchEntry action_record_is_clear_41a190;
  ActionCommitRecordByteEntry record_byte_29_4327c0;
  ActionCommitSaturatingEntry saturating_sum_47fab5;
  ActionCommitStoreByteEntry store_record_byte_29_443100;
  ActionCommitStoreByteEntry store_record_byte_0c_443120;
  ActionCommitNoArgsEntry initialize_map_44a888;
  ActionCommitActionEntry toggle_action_479a01;
  ActionCommitStoreByteEntry refresh_action_image_43fd34;
  ActionCommitUnitClassEntry unit_class_41c310;
  ActionCommitUnitStatusEntry unit_status_425ad0;
  ActionCommitStoreByteEntry store_unit_class_443140;
  ActionCommitStoreByteEntry store_unit_status_442669;
};

ActionCommitDependencies& action_commit_dependencies() noexcept;
void reset_action_commit_dependencies() noexcept;

// Native function 0x00441744. Commit or clear the selected action-panel form,
// update the unit/map image state, restore the resident map, and scan all 0x73
// units in ascending order for records matching the selected class whose status
// is zero or whose second status read is four.
void __fastcall reset_action_state_441744(
    void* receiver, void* unused_edx, std::uint32_t first,
    std::uint32_t second) noexcept;

}  // namespace caocao::native
