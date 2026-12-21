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
  ActionPanelMainRetainEntry retain_frame_41e5db;
  ActionPanelMainMapRegionEntry configure_map_region_453c17;
  ActionPanelMainSurfaceEntry configure_surface_47d1f1;
  ActionPanelMainCameraFieldEntry camera_x_451a4f;
  ActionPanelMainCameraFieldEntry camera_y_451a60;
  ActionPanelMainMoveEntry move_text_40ebd7;
  ActionPanelMainStatusEntry render_status_4403aa;
  ActionPanelMainSetterEntry set_surface_state_40ed36;
  ActionPanelMainSetterEntry set_shadow_enabled_40ed0a;
  ActionPanelMainSetterEntry set_color_40ec84;
  ActionPanelMainSetterEntry set_tail_color_40ecbc;
  ActionPanelMainClassCodeEntry class_code_41df70;
  ActionPanelMainTextEntry class_text_48bea8;
  ActionPanelMainDrawTextEntry draw_formatted_text_40faa0;
  ActionPanelMainByteEntry record_byte_2c;
  ActionPanelMainGaugeEntry render_dual_gauge_450ed5;
  ActionPanelMainSingleGaugeEntry render_single_gauge_45119f;
  ActionPanelMainLookupEntry lookup_container_47fa40;
  ActionPanelMainBitmapEntry draw_bitmap_451913;
  ActionPanelMainCombatScoreEntry combat_score_43bc4b;
  ActionPanelMainRelationEntry relation_probability_43b50d;
  ActionPanelMainPredicateEntry predicate_449bac;
  ActionPanelMainPredicateEntry predicate_449c36;
  ActionPanelMainPredicateEntry predicate_449c55;
  ActionPanelMainPredicateEntry predicate_449c7a;
  ActionPanelMainByteEntry receiver_unit_41c2b0;
  ActionPanelMainPriorityEntry action_priority_43bfaa;
  ActionPanelMainActionScoreEntry action_score_43b73f;
  ActionPanelMainActionValueEntry action_value_43c548;
  ActionPanelMainByteEntry item_condition_409540;
  ActionPanelMainDisplayDeltaEntry display_delta_43c42e;
  ActionPanelMainByteEntry item_value_41dd70;
  ActionPanelMainAvailabilityEntry upgrade_availability_41c4e9;
  ActionPanelMainCoordinateEntry action_code_435991;
  ActionPanelMainReceiverPredicateEntry receiver_state_is_zero_43ff54;
  ActionPanelMainByteEntry record_byte_2d;
  ActionPanelMainReceiverPredicateEntry receiver_byte_04_below_23_406710;
  ActionPanelMainTextEntry terrain_text_48bdb0;
  ActionPanelMainUnitValueEntry unit_chance_43f84d;
  ActionPanelMainSecondaryTextEntry secondary_text_440e89;
  ActionPanelMainStoreEntry store_camera_state_453e81;
  ActionPanelMainReleaseEntry release_frame_41e5f6;
};

ActionPanelMainRenderDependencies&
action_panel_main_render_dependencies() noexcept;
void reset_action_panel_main_render_dependencies() noexcept;

// Native function 0x004404BD. Render the complete selected-action panel:
// clamp and tint the selected map region, draw the action status and class,
// render the mode-specific pair of gauges and icons, render mode-zero terrain
// and chance text or the secondary combat/action text, then clear the native
// camera highlight state and release the outer frame.
void __fastcall render_action_panel_4404bd(
    void* receiver, void* unused_edx, std::uint8_t mode,
    std::uint8_t unit_index, std::uint8_t selected_index) noexcept;

}  // namespace caocao::native
