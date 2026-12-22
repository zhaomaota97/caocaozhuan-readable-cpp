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
  ActionUnitCardZeroEntry record_byte_5_is_zero_43ff54;
  ActionUnitCardClassEntry class_id_45f670;
  ActionUnitCardCoordinatesEntry coordinates_403360;
  ActionUnitCardStateEntry record_state_43fc1a;
  ActionUnitCardClampEntry clamp_coordinates_44fc4b;
  ActionUnitCardCameraEntry camera_x_451a4f;
  ActionUnitCardCameraEntry camera_y_451a60;
  ActionUnitCardFieldEntry attack_value_472c90;
  ActionUnitCardFieldEntry movement_value_472840;
  ActionUnitCardSetterEntry set_text_state_40ed36;
  ActionUnitCardSetterEntry set_shadow_enabled_40ed0a;
  ActionUnitCardSetterEntry set_tail_color_40ecbc;
  ActionUnitCardSetterEntry set_color_40ec84;
  ActionUnitCardSetterEntry set_shadow_index_40ecf4;
  ActionUnitCardMoveEntry move_text_40ebd7;
  ActionUnitCardNameEntry action_name_4430e0;
  ActionUnitCardByteEntry action_byte_2c_4065d0;
  ActionUnitCardByteEntry action_class_41df70;
  ActionUnitCardClassTextEntry class_text_48bea8;
  ActionUnitCardTextEntry draw_text_40faa0;
  ActionUnitCardVoidEntry retain_frame_41e5db;
  ActionUnitCardVoidEntry release_frame_41e5f6;
  ActionUnitCardDeadlineEntry set_deadline_403340;
  ActionUnitCardVoidEntry wait_42c4e0;
  ActionUnitCardMapRegionEntry configure_map_region_453c17;
  ActionUnitCardSetterEntry store_map_state_453e81;
  ActionUnitCardCursorEntry resolve_map_cursor_4544d3;
  ActionUnitCardMapEntry prepare_map_45461c;
  ActionUnitCardMapEntry refresh_map_453e32;
  ActionUnitCardLookupEntry lookup_47fa40;
  ActionUnitCardCaptureEntry capture_bitmap_47e251;
  ActionUnitCardBitmapEntry draw_bitmap_47e09b;
  ActionUnitCardOffsetBitmapEntry draw_map_bitmap_451913;
  ActionUnitCardGaugeEntry render_gauge_45119f;
  ActionUnitCardSpecialEntry draw_special_450036;
};

ActionUnitCardDrawDependencies&
action_unit_card_draw_dependencies() noexcept;
void reset_action_unit_card_draw_dependencies() noexcept;

// Native function 0x00450984. Route byte-five-special records through the
// verified 0x00450036 card, otherwise draw the compact name/action/class card,
// two gauges and their five-frame quarter-step attack/movement animation.
void __cdecl draw_action_unit_card_450984(
    std::uint32_t unit_index, std::uint32_t mode,
    std::int32_t attack_delta, std::int32_t movement_delta,
    std::uint32_t secondary_delta, std::uint32_t first_extra,
    std::uint32_t second_extra, std::int32_t delayed) noexcept;

}  // namespace caocao::native
