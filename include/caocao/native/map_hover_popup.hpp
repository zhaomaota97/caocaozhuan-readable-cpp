#pragma once

#include <cstdint>

namespace caocao::native {

struct MapHoverPopupRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

using MapHoverRecordLookupEntry = void* (__cdecl*)(std::uint16_t);
using MapHoverReadWordEntry = std::uint32_t (__fastcall*)(void*, void*);
using MapHoverTransformEntry = void (__cdecl*)(
    std::uint16_t*, std::uint16_t*, std::uint32_t);
using MapHoverClientRectangleEntry = std::int32_t (__stdcall*)(
    void*, MapHoverPopupRectangle*);
using MapHoverTextLengthEntry = std::int32_t (__stdcall*)(const void*);
using MapHoverActionPhaseEntry = std::uint16_t (__fastcall*)(void*, void*);
using MapHoverPopupEntry = void (__fastcall*)(void*, void*);
using MapHoverBodyEntry = std::int32_t (__fastcall*)(
    void*, void*, const std::uint8_t*, std::int32_t);
using MapHoverInteractionEntry = std::uint32_t (__fastcall*)(void*, void*);
using MapHoverCompareEntry = std::int32_t (__cdecl*)(
    const std::uint8_t*, const std::uint8_t*);
using MapHoverMapWidthEntry = std::uint32_t (__fastcall*)(void*, void*);
using MapHoverCopyTextEntry = std::uint8_t* (__cdecl*)(
    std::uint8_t*, const std::uint8_t*);
using MapHoverMoveWindowEntry = std::int32_t (__stdcall*)(
    void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t,
    std::int32_t);
using MapHoverShowWindowEntry = std::int32_t (__stdcall*)(
    void*, std::int32_t);
using MapHoverUpdateWindowEntry = std::int32_t (__stdcall*)(void*);
using MapHoverHandleEntry = void* (__cdecl*)();
using MapHoverPopupHeightEntry = std::int32_t (__cdecl*)();

struct MapHoverPopupDependencies {
  MapHoverRecordLookupEntry look_up_record;
  MapHoverReadWordEntry read_record_field_04;
  MapHoverReadWordEntry read_record_field_06;
  MapHoverReadWordEntry read_record_field_08;
  MapHoverTransformEntry transform_coordinates;
  MapHoverClientRectangleEntry game_client_rectangle;
  MapHoverTextLengthEntry text_length;
  MapHoverActionPhaseEntry action_phase;
  MapHoverPopupEntry hide_popup;
  MapHoverPopupEntry draw_popup_frame;
  MapHoverBodyEntry draw_popup_body;
  MapHoverInteractionEntry popup_interaction;
  MapHoverCompareEntry compare_text;
  MapHoverMapWidthEntry map_width;
  MapHoverCopyTextEntry copy_text;
  MapHoverMoveWindowEntry move_window;
  MapHoverShowWindowEntry show_window;
  MapHoverUpdateWindowEntry update_window;
  MapHoverHandleEntry read_game_window;
  MapHoverHandleEntry read_popup_window;
  void* action_state_object;
  void* interaction_object;
  void* map_object;
  MapHoverPopupHeightEntry popup_height;
};

MapHoverPopupDependencies& map_hover_popup_dependencies() noexcept;
void reset_map_hover_popup_dependencies() noexcept;

// Position or hide the native map hover popup for one map record. The object
// stores its accepted x/y anchor at +0x00/+0x04, a hidden marker at +0x08 and
// the visible byte string at +0x0C. An unchanged anchor and text still redraw
// the popup frame and body before returning.
void __fastcall update_map_hover_popup(
    void* object, void*, const std::uint8_t* text,
    std::uint16_t record_index) noexcept;

}  // namespace caocao::native
