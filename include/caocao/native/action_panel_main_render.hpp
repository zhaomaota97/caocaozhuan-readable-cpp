#pragma once

#include <cstdint>

namespace caocao::native {

using ActionPanelMainRecordEntry = const void*(__fastcall*)(
    const void* receiver, void* unused_edx) noexcept;
using ActionPanelMainUnitRecordEntry = const void*(__cdecl*)(
    std::uint32_t unit_index) noexcept;
using ActionPanelMainCameraEntry = void*(__cdecl*)() noexcept;
using ActionPanelMainClampEntry = std::uint16_t*(__cdecl*)(
    std::uint16_t* output, std::uint32_t packed_coordinate,
    std::uint32_t width, std::uint8_t height,
    std::uint8_t selected_record) noexcept;
using ActionPanelMainMapRegionEntry = void(__fastcall*)(
    void* camera, void* unused_edx, std::uint32_t x,
    std::uint32_t y, std::uint32_t width, std::uint32_t height) noexcept;
using ActionPanelMainSurfaceEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using ActionPanelMainCameraFieldEntry = std::uint32_t(__fastcall*)(
    const void* camera, void* unused_edx) noexcept;
using ActionPanelMainMoveEntry = void(__fastcall*)(
    void* surface, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept;
using ActionPanelMainStatusEntry = void(__fastcall*)(
    const void* receiver, void* unused_edx,
    std::uint32_t highlighted) noexcept;
using ActionPanelMainSetterEntry = void(__fastcall*)(
    void* surface, void* unused_edx, std::uint32_t value) noexcept;
using ActionPanelMainByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionPanelMainClassCodeEntry = std::uint8_t(__fastcall*)(
    const void* receiver, void* unused_edx) noexcept;
using ActionPanelMainTextEntry = const void*(__cdecl*)(
    std::uint32_t index) noexcept;
using ActionPanelMainDrawTextEntry = void(__cdecl*)(
    const void* ignored, const std::uint8_t* format, ...) noexcept;
using ActionPanelMainGaugeEntry = void(__cdecl*)(
    std::uint32_t mode, std::uint32_t x, std::int32_t y,
    const void* record, std::uint32_t first_value,
    std::uint32_t second_value, std::uint32_t label_mode) noexcept;
using ActionPanelMainSingleGaugeEntry = void(__cdecl*)(
    std::uint32_t mode, std::uint32_t x, std::int32_t y,
    const void* record, std::uint32_t value) noexcept;
using ActionPanelMainLookupEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using ActionPanelMainBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t surface_state) noexcept;
using ActionPanelMainPredicateEntry = std::uint32_t(__cdecl*)(
    std::uint32_t value) noexcept;
using ActionPanelMainCombatScoreEntry = std::uint32_t(__fastcall*)(
    const void* source_record, void* unused_edx,
    const void* target_record, std::int32_t probability_enabled,
    std::int32_t reduce_score) noexcept;
using ActionPanelMainRelationEntry = std::uint32_t(__fastcall*)(
    const void* acting_record, void* unused_edx,
    std::int32_t swapped, const void* enemy_record,
    std::uint8_t action) noexcept;
using ActionPanelMainPriorityEntry = std::uint32_t(__fastcall*)(
    const void* acting_record, void* unused_edx,
    const void* target_record, const void* target_action_record,
    std::uint8_t action, std::int32_t deterministic) noexcept;
using ActionPanelMainActionScoreEntry = std::uint32_t(__fastcall*)(
    const void* acting_record, void* unused_edx,
    std::int32_t swapped, const void* enemy_record,
    std::uint8_t action) noexcept;
using ActionPanelMainActionValueEntry = std::uint32_t(__fastcall*)(
    void* unit_record, void* unused_edx, std::uint8_t action_code,
    std::uint32_t unit_index, std::int32_t final_adjustment) noexcept;
using ActionPanelMainSecondaryTextEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t display_value,
    std::uint32_t result_value, std::uint32_t mode,
    std::uint32_t item_or_class) noexcept;
using ActionPanelMainDisplayDeltaEntry = std::uint32_t(__fastcall*)(
    const void* receiver, void* unused_edx,
    std::uint32_t item_index) noexcept;
using ActionPanelMainAvailabilityEntry = std::uint32_t(__cdecl*)(
    std::uint32_t item_index, std::uint32_t unit_index,
    int suppress_errors) noexcept;
using ActionPanelMainCoordinateEntry = std::uint8_t(__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using ActionPanelMainReceiverPredicateEntry = std::uint32_t(__fastcall*)(
    const void* receiver, void* unused_edx) noexcept;
using ActionPanelMainUnitValueEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionPanelMainStoreEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value) noexcept;
using ActionPanelMainRetainEntry = void(__cdecl*)() noexcept;
using ActionPanelMainReleaseEntry = void(__cdecl*)() noexcept;

struct ActionPanelMainRenderDependencies {
  ActionPanelMainRecordEntry select_action_record;
  ActionPanelMainUnitRecordEntry unit_record;
  ActionPanelMainCameraEntry camera;
  ActionPanelMainClampEntry clamp_selection;
  ActionPanelMainRetainEntry retain_frame;
  ActionPanelMainMapRegionEntry configure_map_region;
  ActionPanelMainSurfaceEntry configure_surface_render_title_list_row;
  ActionPanelMainCameraFieldEntry camera_x_action_panel_main_render_dependencies;
  ActionPanelMainCameraFieldEntry camera_y_action_panel_main_render_dependencies;
  ActionPanelMainMoveEntry move_text;
  ActionPanelMainStatusEntry render_status_action_panel_main_render_dependencies;
  ActionPanelMainSetterEntry set_surface_state;
  ActionPanelMainSetterEntry set_shadow_enabled;
  ActionPanelMainSetterEntry set_color;
  ActionPanelMainSetterEntry set_tail_color;
  ActionPanelMainClassCodeEntry class_code;
  ActionPanelMainTextEntry class_text;
  ActionPanelMainDrawTextEntry draw_formatted_text;
  ActionPanelMainByteEntry record_byte_2c;
  ActionPanelMainGaugeEntry render_dual_gauge;
  ActionPanelMainSingleGaugeEntry render_single_gauge;
  ActionPanelMainLookupEntry lookup_container_render_map_region;
  ActionPanelMainBitmapEntry draw_bitmap_render_map_region;
  ActionPanelMainCombatScoreEntry combat_score;
  ActionPanelMainRelationEntry relation_probability;
  ActionPanelMainPredicateEntry predicate_action_panel_main_render_dependencies_slot_1;
  ActionPanelMainPredicateEntry predicate_action_panel_main_render_dependencies_slot_2;
  ActionPanelMainPredicateEntry predicate_action_panel_main_render_dependencies_slot_3;
  ActionPanelMainPredicateEntry predicate_action_panel_main_render_dependencies_slot_4;
  ActionPanelMainByteEntry receiver_unit;
  ActionPanelMainPriorityEntry action_priority;
  ActionPanelMainActionScoreEntry action_score_default_action_score;
  ActionPanelMainActionValueEntry action_value_action_panel_main_render_dependencies;
  ActionPanelMainByteEntry item_condition;
  ActionPanelMainDisplayDeltaEntry display_delta;
  ActionPanelMainByteEntry item_value_action_display_delta_dependencies;
  ActionPanelMainAvailabilityEntry upgrade_availability;
  ActionPanelMainCoordinateEntry action_code;
  ActionPanelMainReceiverPredicateEntry receiver_state_is_zero;
  ActionPanelMainByteEntry record_byte_2d;
  ActionPanelMainReceiverPredicateEntry receiver_byte_04_below_23;
  ActionPanelMainTextEntry terrain_text;
  ActionPanelMainUnitValueEntry unit_chance;
  ActionPanelMainSecondaryTextEntry secondary_text;
  ActionPanelMainStoreEntry store_camera_state;
  ActionPanelMainReleaseEntry release_frame;
};

ActionPanelMainRenderDependencies&
action_panel_main_render_dependencies() noexcept;
void reset_action_panel_main_render_dependencies() noexcept;

// Native function 0x004404BD. Render the complete selected-action panel:
// clamp and tint the selected map region, draw the action status and class,
// render the mode-specific pair of gauges and icons, render mode-zero terrain
// and chance text or the secondary combat/action text, then clear the native
// camera highlight state and release the outer frame.
void __fastcall render_action_panel_default_render_slot_1(
    void* receiver, void* unused_edx, std::uint8_t mode,
    std::uint8_t unit_index, std::uint8_t selected_index) noexcept;

}  // namespace caocao::native
