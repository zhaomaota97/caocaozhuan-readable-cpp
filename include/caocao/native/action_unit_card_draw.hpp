#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitCardZeroEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitCardClassEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitCardCoordinatesEntry = std::uintptr_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitCardStateEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitCardClampEntry = std::uint16_t*(__cdecl*)(
    std::uint16_t* output, std::uint32_t packed_coordinate,
    std::uint32_t width, std::uint8_t height,
    std::uint8_t selected_record) noexcept;
using ActionUnitCardCameraEntry = std::uint32_t(__fastcall*)(
    const void* camera, void* unused_edx) noexcept;
using ActionUnitCardFieldEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitCardSetterEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value) noexcept;
using ActionUnitCardMoveEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept;
using ActionUnitCardNameEntry = std::uint8_t*(__fastcall*)(
    const std::uint32_t* record, void* unused_edx) noexcept;
using ActionUnitCardByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitCardTextEntry = void(__cdecl*)(
    const void* ignored, const std::uint8_t* format, ...) noexcept;
using ActionUnitCardVoidEntry = void(__cdecl*)() noexcept;
using ActionUnitCardDeadlineEntry = void(__fastcall*)(
    void* timer, void* unused_edx, std::uint32_t amount) noexcept;
using ActionUnitCardMapRegionEntry = void(__fastcall*)(
    void* map, void* unused_edx, std::uint32_t x,
    std::uint32_t y, std::uint32_t width,
    std::uint32_t height) noexcept;
using ActionUnitCardCursorEntry = void(__fastcall*)(
    void* map, void* unused_edx, const std::uint8_t* coordinates) noexcept;
using ActionUnitCardMapEntry = void(__fastcall*)(
    void* map, void* unused_edx) noexcept;
using ActionUnitCardLookupEntry = std::uint32_t(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using ActionUnitCardCaptureEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept;
using ActionUnitCardBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using ActionUnitCardOffsetBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t surface_state) noexcept;
using ActionUnitCardGaugeEntry = void(__cdecl*)(
    std::uint32_t mode, std::uint32_t x, std::int32_t y,
    const void* action_record, std::uint32_t value) noexcept;
using ActionUnitCardSpecialEntry = void(__cdecl*)(
    std::uint32_t unit, std::uint8_t mode, std::int32_t attack_delta,
    std::int32_t movement_delta, std::uint32_t secondary_delta,
    std::uint32_t first_extra, std::uint32_t second_extra,
    std::int32_t delayed) noexcept;
using ActionUnitCardClassTextEntry = const void*(__cdecl*)(
    std::uint32_t index) noexcept;

struct ActionUnitCardDrawDependencies {
  ActionUnitCardZeroEntry record_byte_5_is_zero;
  ActionUnitCardClassEntry class_id;
  ActionUnitCardCoordinatesEntry coordinates_render_campaign_transition_second_page;
  ActionUnitCardStateEntry record_state_action_unit_card_draw_dependencies;
  ActionUnitCardClampEntry clamp_coordinates;
  ActionUnitCardCameraEntry camera_x_action_panel_main_render_dependencies;
  ActionUnitCardCameraEntry camera_y_action_panel_main_render_dependencies;
  ActionUnitCardFieldEntry attack_value;
  ActionUnitCardFieldEntry movement_value;
  ActionUnitCardSetterEntry set_text_state;
  ActionUnitCardSetterEntry set_shadow_enabled;
  ActionUnitCardSetterEntry set_tail_color;
  ActionUnitCardSetterEntry set_color;
  ActionUnitCardSetterEntry set_shadow_index;
  ActionUnitCardMoveEntry move_text;
  ActionUnitCardNameEntry action_name;
  ActionUnitCardByteEntry action_byte_2c;
  ActionUnitCardByteEntry action_class_action_unit_card_draw_dependencies;
  ActionUnitCardClassTextEntry class_text;
  ActionUnitCardTextEntry draw_text_draw_action_value_record;
  ActionUnitCardVoidEntry retain_frame;
  ActionUnitCardVoidEntry release_frame;
  ActionUnitCardDeadlineEntry set_deadline;
  ActionUnitCardVoidEntry wait_animate_action_unit_frames;
  ActionUnitCardMapRegionEntry configure_map_region;
  ActionUnitCardSetterEntry store_map_state;
  ActionUnitCardCursorEntry resolve_map_cursor;
  ActionUnitCardMapEntry prepare_map;
  ActionUnitCardMapEntry refresh_map_action_unit_card_draw_dependencies;
  ActionUnitCardLookupEntry lookup_draw_action_value_record;
  ActionUnitCardCaptureEntry capture_bitmap;
  ActionUnitCardBitmapEntry draw_bitmap_draw_map_viewport_border;
  ActionUnitCardOffsetBitmapEntry draw_map_bitmap;
  ActionUnitCardGaugeEntry render_gauge;
  ActionUnitCardSpecialEntry draw_special;
};

ActionUnitCardDrawDependencies&
action_unit_card_draw_dependencies() noexcept;
void reset_action_unit_card_draw_dependencies() noexcept;

// Native function 0x00450984. Route byte-five-special records through the
// verified 0x00450036 card, otherwise draw the compact name/action/class card,
// two gauges and their five-frame quarter-step attack/movement animation.
void __cdecl draw_action_unit_card(
    std::uint32_t unit_index, std::uint32_t mode,
    std::int32_t attack_delta, std::int32_t movement_delta,
    std::uint32_t secondary_delta, std::uint32_t first_extra,
    std::uint32_t second_extra, std::int32_t delayed) noexcept;

}  // namespace caocao::native
