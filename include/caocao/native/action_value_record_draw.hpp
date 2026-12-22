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
  ActionValueRecordDwordEntry record_class_45f670;
  ActionValueRecordCoordinatesEntry coordinates_403360;
  ActionValueRecordClampEntry clamp_coordinates_44fc4b;
  ActionValueRecordTripleEntry value_4065f0;
  ActionValueRecordTripleEntry value_409680;
  ActionValueRecordByteEntry record_byte_2d_406650;
  ActionValueRecordByteEntry record_byte_2c_4065d0;
  ActionValueRecordNameEntry action_name_4430e0;
  ActionValueRecordByteEntry action_class_41df70;
  ActionValueRecordClassTextEntry class_text_48bea8;
  ActionValueRecordDwordEntry camera_x_451a4f;
  ActionValueRecordDwordEntry camera_y_451a60;
  ActionValueRecordDwordEntry attack_value_472c90;
  ActionValueRecordDwordEntry movement_value_472840;
  ActionValueRecordSetterEntry set_text_state_40ed36;
  ActionValueRecordSetterEntry set_shadow_enabled_40ed0a;
  ActionValueRecordSetterEntry set_color_40ec84;
  ActionValueRecordSetterEntry set_shadow_index_40ecf4;
  ActionValueRecordMoveEntry move_text_40ebd7;
  ActionValueRecordTextEntry draw_text_40faa0;
  ActionValueRecordFrameEntry retain_frame_41e5db;
  ActionValueRecordFrameEntry release_frame_41e5f6;
  ActionValueRecordDeadlineEntry set_deadline_403340;
  ActionValueRecordVoidEntry wait_42c4e0;
  ActionValueRecordMapRegionEntry configure_map_region_453c17;
  ActionValueRecordSetterEntry store_map_state_453e81;
  ActionValueRecordCursorEntry resolve_map_cursor_4544d3;
  ActionValueRecordMapEntry prepare_map_45461c;
  ActionValueRecordMapEntry refresh_map_453e32;
  ActionValueRecordGaugeEntry render_gauge_45119f;
  ActionValueRecordLookupEntry lookup_47fa40;
  ActionValueRecordCaptureEntry capture_bitmap_47e251;
  ActionValueRecordDrawEntry draw_bitmap_47e09b;
  ActionValueRecordMapDrawEntry draw_map_bitmap_451913;
};

ActionValueRecordDrawDependencies&
action_value_record_draw_dependencies() noexcept;
void reset_action_value_record_draw_dependencies() noexcept;

// Native function 0x00450036. Render the complete multi-row unit value card,
// including class/name text, attack or movement gauges, optional secondary
// values and the three native animation phases.
void __cdecl draw_action_value_record_450036(
    std::uint32_t unit_index, std::uint8_t mode,
    std::int32_t attack_delta, std::int32_t movement_delta,
    std::uint32_t secondary_delta, std::uint32_t first_extra,
    std::uint32_t second_extra, std::int32_t delayed) noexcept;

}  // namespace caocao::native
