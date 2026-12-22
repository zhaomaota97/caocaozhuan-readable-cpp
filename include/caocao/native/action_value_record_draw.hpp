#pragma once

#include <cstdint>

namespace caocao::native {

using ActionValueRecordDwordEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionValueRecordTripleEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx, std::uint32_t index) noexcept;
using ActionValueRecordByteEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionValueRecordCoordinatesEntry = std::uintptr_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionValueRecordClampEntry = std::uint16_t*(__cdecl*)(
    std::uint16_t* output, std::uint32_t packed_coordinate,
    std::uint32_t width, std::uint8_t height,
    std::uint8_t selected_record) noexcept;
using ActionValueRecordNameEntry = std::uint8_t*(__fastcall*)(
    const std::uint32_t* selector, void* unused_edx) noexcept;
using ActionValueRecordClassTextEntry = const void*(__cdecl*)(
    std::uint32_t index) noexcept;
using ActionValueRecordSetterEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value) noexcept;
using ActionValueRecordMoveEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept;
using ActionValueRecordTextEntry = void(__cdecl*)(
    const void* ignored, const std::uint8_t* format, ...) noexcept;
using ActionValueRecordFrameEntry = void(__cdecl*)() noexcept;
using ActionValueRecordDeadlineEntry = void(__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept;
using ActionValueRecordVoidEntry = void(__cdecl*)() noexcept;
using ActionValueRecordMapRegionEntry = void(__fastcall*)(
    void* map, void* unused_edx, std::uint32_t x,
    std::uint32_t y, std::uint32_t width,
    std::uint32_t height) noexcept;
using ActionValueRecordCursorEntry = void(__fastcall*)(
    void* map, void* unused_edx, const std::uint8_t* coordinates) noexcept;
using ActionValueRecordMapEntry = void(__fastcall*)(
    void* map, void* unused_edx) noexcept;
using ActionValueRecordGaugeEntry = void(__cdecl*)(
    std::uint32_t mode, std::uint32_t x, std::int32_t y,
    const void* action_record, std::uint32_t value) noexcept;
using ActionValueRecordLookupEntry = std::uint32_t(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using ActionValueRecordCaptureEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept;
using ActionValueRecordDrawEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using ActionValueRecordMapDrawEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t surface_state) noexcept;

struct ActionValueRecordDrawDependencies {
  ActionValueRecordDwordEntry record_class;
  ActionValueRecordCoordinatesEntry coordinates_render_campaign_transition_second_page;
  ActionValueRecordClampEntry clamp_coordinates;
  ActionValueRecordTripleEntry value_draw_action_value_record_slot_1;
  ActionValueRecordTripleEntry value_draw_action_value_record_slot_2;
  ActionValueRecordByteEntry record_byte_2d;
  ActionValueRecordByteEntry record_byte_2c;
  ActionValueRecordNameEntry action_name;
  ActionValueRecordByteEntry action_class_action_unit_card_draw_dependencies;
  ActionValueRecordClassTextEntry class_text;
  ActionValueRecordDwordEntry camera_x_action_panel_main_render_dependencies;
  ActionValueRecordDwordEntry camera_y_action_panel_main_render_dependencies;
  ActionValueRecordDwordEntry attack_value;
  ActionValueRecordDwordEntry movement_value;
  ActionValueRecordSetterEntry set_text_state;
  ActionValueRecordSetterEntry set_shadow_enabled;
  ActionValueRecordSetterEntry set_color;
  ActionValueRecordSetterEntry set_shadow_index;
  ActionValueRecordMoveEntry move_text;
  ActionValueRecordTextEntry draw_text_draw_action_value_record;
  ActionValueRecordFrameEntry retain_frame;
  ActionValueRecordFrameEntry release_frame;
  ActionValueRecordDeadlineEntry set_deadline;
  ActionValueRecordVoidEntry wait_animate_action_unit_frames;
  ActionValueRecordMapRegionEntry configure_map_region;
  ActionValueRecordSetterEntry store_map_state;
  ActionValueRecordCursorEntry resolve_map_cursor;
  ActionValueRecordMapEntry prepare_map;
  ActionValueRecordMapEntry refresh_map_action_unit_card_draw_dependencies;
  ActionValueRecordGaugeEntry render_gauge;
  ActionValueRecordLookupEntry lookup_draw_action_value_record;
  ActionValueRecordCaptureEntry capture_bitmap;
  ActionValueRecordDrawEntry draw_bitmap_draw_map_viewport_border;
  ActionValueRecordMapDrawEntry draw_map_bitmap;
};

ActionValueRecordDrawDependencies&
action_value_record_draw_dependencies() noexcept;
void reset_action_value_record_draw_dependencies() noexcept;

// Native function 0x00450036. Render the complete multi-row unit value card,
// including class/name text, attack or movement gauges, optional secondary
// values and the three native animation phases.
void __cdecl draw_action_value_record(
    std::uint32_t unit_index, std::uint8_t mode,
    std::int32_t attack_delta, std::int32_t movement_delta,
    std::uint32_t secondary_delta, std::uint32_t first_extra,
    std::uint32_t second_extra, std::int32_t delayed) noexcept;

}  // namespace caocao::native
