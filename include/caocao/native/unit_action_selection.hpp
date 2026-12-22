#pragma once

#include <cstdint>

namespace caocao::native {

using UnitActionInitializeEntry = std::uintptr_t(__fastcall*)(void*) noexcept;
using UnitActionUnitByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitActionCoordinateEntry = const std::uint8_t*(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitActionCopyEntry = std::uint8_t*(__fastcall*)(
    std::uint8_t* destination, void* unused_edx,
    const std::uint8_t* source) noexcept;
using UnitActionContainerEntry = std::uint8_t*(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t byte_offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using UnitActionFillEntry = void(__cdecl*)(
    std::uint8_t* output, std::uint32_t count, std::uint32_t value) noexcept;
using UnitActionExpandEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, const std::uint8_t* coordinates,
    std::uint32_t mode, std::uint8_t flags, std::uint8_t blocked) noexcept;
using UnitActionOutlineEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::uint32_t packed_position,
    std::uint32_t pattern, std::uint32_t include_center) noexcept;
using UnitActionReceiverEntry = void(__fastcall*)(void*, void*) noexcept;
using UnitActionNoArgEntry = void(__cdecl*)() noexcept;
using UnitActionMessageEntry = void(__cdecl*)() noexcept;
using UnitActionTitleActionEntry = std::uint32_t(__cdecl*)(
    std::uint32_t mode, const std::uint32_t* argument) noexcept;
using UnitActionSelectionEntry = const std::uint8_t*(__fastcall*)(
    void* object, void* unused_edx, std::uint8_t mode,
    std::uint8_t selected_index) noexcept;
using UnitActionOccupantEntry = std::uint8_t(__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using UnitActionSoundEntry = void(__fastcall*)(
    void* state, std::int32_t sound, std::int32_t restart) noexcept;
using UnitActionGlobalByteEntry = std::uint8_t(__cdecl*)() noexcept;
using UnitActionCursorEntry = void(__cdecl*)(std::int32_t cursor) noexcept;

struct UnitActionSelectionDependencies {
  UnitActionInitializeEntry initialize_select_unit_action;
  UnitActionUnitByteEntry unit_status;
  UnitActionGlobalByteEntry global_flags;
  UnitActionGlobalByteEntry default_result;
  UnitActionCoordinateEntry coordinate_action_restore_unit_dependencies;
  UnitActionCopyEntry copy_coordinates;
  UnitActionContainerEntry lookup_container_render_map_region;
  UnitActionFillEntry fill_bytes_unit_action_selection_dependencies;
  UnitActionExpandEntry expand_range;
  UnitActionOutlineEntry set_outline;
  UnitActionReceiverEntry prepare_camera;
  UnitActionReceiverEntry refresh_map_select_unit_action;
  UnitActionTitleActionEntry run_title_action;
  UnitActionUnitByteEntry special_class_unit_action_selection_dependencies;
  UnitActionUnitByteEntry class_record_byte;
  UnitActionSelectionEntry select_interaction;
  UnitActionMessageEntry pump_message;
  UnitActionOccupantEntry occupant;
  UnitActionSoundEntry play_sound;
  UnitActionUnitByteEntry identity_group;
  UnitActionNoArgEntry wait_for_interaction_end;
  UnitActionCursorEntry update_cursor_write_state_stream;
};

UnitActionSelectionDependencies&
unit_action_selection_dependencies() noexcept;
void reset_unit_action_selection_dependencies() noexcept;

// Native function 0x0045533D. Validate the selected unit and global override,
// expand and outline its native action range, choose the mode-specific action
// byte at object +0x61, then run the modal map-selection loop. Invalid cells,
// invalid target records and caller-dependent identity-group mismatches keep
// the loop active after their exact feedback sound and prompt. A completed
// selection clears the mode byte, object dword +0x1B78 and game cursor state.
std::uint8_t __fastcall select_unit_action(
    void* object, void* unused_edx, std::uint8_t unit_index,
    std::uint8_t range_mode, std::uint8_t interaction_mode,
    std::uint8_t class_index) noexcept;

}  // namespace caocao::native
