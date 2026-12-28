#pragma once

#include <cstdint>

namespace caocao::native {

using SelectedActionMethodEntry = void(__fastcall*)(void*, void*) noexcept;
using SelectedActionByteRecordEntry = std::uint8_t(__fastcall*)(
    const void*, void*) noexcept;
using SelectedActionU32RecordEntry = std::uint32_t(__fastcall*)(
    const void*, void*) noexcept;
using SelectedActionMaskEntry = std::uint32_t(__fastcall*)(
    const void*, void*, std::uint32_t) noexcept;
using SelectedActionValueEntry = void(__fastcall*)(
    void*, void*, std::uint32_t) noexcept;

using SelectedActionVisibilityEntry = std::int32_t(__stdcall*)(void*) noexcept;
using SelectedActionIdentityEntry = void(__cdecl*)(std::uint32_t) noexcept;
using SelectedActionTargetEntry = std::uint32_t(__fastcall*)(void*, void*) noexcept;
using SelectedActionUiPositionEntry = void(__fastcall*)(
    void*, void*, std::uint8_t, std::uint8_t) noexcept;
using SelectedActionRangeValidationEntry = std::uint8_t(__cdecl*)(
    std::uint32_t unit_index, std::uint8_t mode,
    std::uint8_t flags) noexcept;
using SelectedActionMarkerPresenceEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx,
    std::int32_t marker) noexcept;
using SelectedActionCoordinateCopyEntry = std::uint8_t*(__fastcall*)(
    std::uint8_t* destination, void* unused_edx,
    const std::uint8_t* source) noexcept;
using SelectedActionNeighborEntry = const std::uint8_t*(__cdecl*)(
    const std::uint8_t* coordinates, std::uint32_t direction) noexcept;
using SelectedActionOccupantEntry = std::uint8_t(__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using SelectedActionMarkerValueEntry = std::uint8_t(__cdecl*)(
    std::uint32_t marker_index, std::uint8_t class_index) noexcept;
using SelectedActionLimitEntry = std::uint8_t(__cdecl*)(
    std::uint32_t action_index) noexcept;
using SelectedActionLoyaltyEntry = std::uint32_t(__cdecl*)(void*) noexcept;
using SelectedActionInputEntry = std::uint8_t(__cdecl*)() noexcept;
using SelectedActionMessageEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using SelectedActionCoordinateDispatchEntry = void(__fastcall*)(
    void*, void*, const std::uint8_t*, std::uint32_t,
    std::uint32_t) noexcept;

struct SelectedActionDependencies {
  SelectedActionMethodEntry refresh_map_state;
  SelectedActionVisibilityEntry is_window_visible;
  SelectedActionU32RecordEntry read_unit_action_index;
  SelectedActionIdentityEntry select_action_identity;
  SelectedActionTargetEntry select_action_target;
  SelectedActionValueEntry store_selected_identity;
  SelectedActionMethodEntry initialize_map_render;
  SelectedActionUiPositionEntry initialize_action_ui;
  SelectedActionByteRecordEntry read_action_class;
  SelectedActionByteRecordEntry read_action_variant;
  SelectedActionRangeValidationEntry validate_range;
  SelectedActionValueEntry set_range_available;
  SelectedActionMarkerPresenceEntry has_action_marker;
  SelectedActionCoordinateCopyEntry copy_coordinates;
  SelectedActionNeighborEntry neighbor_coordinates;
  SelectedActionOccupantEntry tile_occupant;
  SelectedActionMarkerValueEntry marker_value;
  SelectedActionLimitEntry action_limit;
  SelectedActionValueEntry set_selected_action_available;
  SelectedActionLoyaltyEntry loyalty_is_active;
  SelectedActionValueEntry set_action_ready;
  SelectedActionValueEntry set_action_command_available;
  SelectedActionMaskEntry completion_mask_is_set;
  SelectedActionInputEntry pump_input;
  SelectedActionMessageEntry post_left_button;
  SelectedActionMethodEntry run_special_action;
  SelectedActionMethodEntry run_field_action;
  SelectedActionMethodEntry run_text_dialog_action;
  SelectedActionValueEntry set_action_complete;
  SelectedActionValueEntry clear_completion_bits;
  SelectedActionCoordinateDispatchEntry dispatch_coordinates;
  SelectedActionValueEntry refresh_action_image;
  SelectedActionMethodEntry refresh_action_map;
};

SelectedActionDependencies& selected_action_dependencies() noexcept;
void reset_selected_action_dependencies() noexcept;

// Run the complete native flow after a unit has been selected for action:
// preserve its coordinate and facing, prepare the map and action UI, select and
// apply movement, scan the first four neighbours and the unit's own action
// marker, then dispatch special, field or text-dialog actions until completion
// or cancellation. Cancellation restores the saved tile and facing before the
// final image and map refresh.
std::uint32_t __fastcall execute_selected_unit_action(
    void* unit_record, void* unused_edx) noexcept;

}  // namespace caocao::native
