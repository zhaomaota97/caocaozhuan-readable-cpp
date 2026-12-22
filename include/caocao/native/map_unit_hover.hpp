#pragma once

#include <cstdint>

namespace caocao::native {

struct TextLayoutCursor;

using MapHoverUnitEntry = std::uint8_t(__cdecl*)(const std::uint8_t*) noexcept;
using MapHoverReceiverEntry = void(__fastcall*)(void*, void*) noexcept;
using MapHoverRegionEntry = void(__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept;
using MapHoverProbeEntry = void*(__fastcall*)(void*, void*) noexcept;
using MapHoverCaptureEntry = void(__cdecl*)(
    std::int32_t, std::int32_t, std::uint32_t, std::int32_t,
    std::uint8_t*) noexcept;
using MapHoverCursorEntry = void(__fastcall*)(
    void*, void*, const std::uint8_t*) noexcept;
using MapHoverNoArgEntry = void(__cdecl*)() noexcept;
using MapHoverBitmapEntry = void(__cdecl*)(
    std::int32_t, std::int32_t, std::uint32_t, std::int32_t,
    const std::uint8_t*, std::uint32_t) noexcept;
using MapHoverTextSetterEntry = void(__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using MapHoverTextMoveEntry = void(__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t) noexcept;
using MapHoverTextEntry = void(__cdecl*)(
    const void*, const std::uint8_t*, ...) noexcept;
using MapHoverPredicateEntry = std::uint32_t(__cdecl*)(
    std::uint32_t) noexcept;
using MapHoverContainerEntry = std::uint8_t*(__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept;
using MapHoverCopyEntry = void(__cdecl*)(
    const void*, void*, std::uint32_t) noexcept;
using MapHoverGrayscaleEntry = void(__cdecl*)(
    std::uint8_t*, std::int32_t, std::int32_t) noexcept;
using MapHoverStoreEntry = void(__fastcall*)(
    void*, void*, std::uint32_t) noexcept;

struct MapUnitHoverDependencies {
  MapHoverUnitEntry action_code_435991;
  MapHoverReceiverEntry prepare_camera;
  MapHoverRegionEntry render_region_45218f;
  MapHoverProbeEntry probe_image_40e090;
  MapHoverCaptureEntry capture_47e251;
  MapHoverCursorEntry resolve_cursor;
  MapHoverNoArgEntry retain_frame_41e5db;
  MapHoverRegionEntry configure_region;
  MapHoverBitmapEntry draw_bitmap_451913;
  MapHoverTextSetterEntry set_text_state_40ed36;
  MapHoverTextSetterEntry set_text_color_40ec84;
  MapHoverTextSetterEntry set_text_tail;
  MapHoverTextMoveEntry move_text_40ebd7;
  MapHoverTextEntry draw_text_40faa0;
  MapHoverPredicateEntry type_range_435182;
  MapHoverPredicateEntry command_type_455c3a;
  MapHoverPredicateEntry first_icon_range;
  MapHoverPredicateEntry editable_key;
  MapHoverPredicateEntry selection_key;
  MapHoverPredicateEntry fourth_icon_range;
  MapHoverContainerEntry lookup_container_47fa40;
  MapHoverCopyEntry copy_47fcfd;
  MapHoverGrayscaleEntry grayscale_43087a;
  MapHoverNoArgEntry pump_interaction;
  MapHoverReceiverEntry scroll_cursor;
  MapHoverStoreEntry store_camera_state;
  MapHoverReceiverEntry refresh_camera_state;
  MapHoverNoArgEntry release_frame_41e5f6;
  void* image_container;
  void* texture_container;
  TextLayoutCursor* text_cursor_492f38;
  const std::uint32_t* unit_names_48bdb0;
  const std::uint8_t* record_format_48e360;
  const std::uint8_t* player_type_format;
  const std::uint8_t* command_type_format;
};

MapUnitHoverDependencies& map_unit_hover_dependencies() noexcept;
void reset_map_unit_hover_dependencies() noexcept;

// Native function 0x0045576D. Convert the camera-relative hover position to a
// map cell, render the hover cell and unit panel, draw the four status icons,
// then optionally enter the native edge-scroll interaction. The alternate
// format path selected by the unit action code is preserved exactly.
void __fastcall render_map_unit_hover(
    void* object, void*, const std::uint8_t* position,
    std::int32_t scroll_interaction) noexcept;

}  // namespace caocao::native
