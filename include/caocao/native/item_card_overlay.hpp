#pragma once

#include <cstdint>

namespace caocao::native {

struct ItemCardRectangle {
  std::int32_t left{0};
  std::int32_t top{0};
  std::int32_t right{0};
  std::int32_t bottom{0};
};

using ItemCardResourceEntry = void* (__fastcall*)(void*, void*) noexcept;
using ItemCardDestroyEntry = std::uint32_t (__fastcall*)(
    std::uint32_t*, void*) noexcept;
using ItemCardMethodEntry = void (__fastcall*)(void*, void*) noexcept;
using ItemCardNoArgEntry = void (__cdecl*)() noexcept;
using ItemCardValueEntry = void (__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using ItemCardOffsetTextEntry = void (__cdecl*)(
    std::int32_t, std::int32_t, std::int32_t, std::int32_t,
    std::int32_t, std::uint32_t, std::uint32_t, const char*,
    std::uint32_t) noexcept;
using ItemCardConfigureEntry = void (__cdecl*)(
    std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using ItemCardDrawTextEntry = void (__cdecl*)(
    const std::int32_t*, std::int32_t, std::int32_t, const char*,
    std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using ItemCardLookupEntry = void* (__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using ItemCardDrawBitmapEntry = void (__cdecl*)(
    std::int32_t, std::int32_t, std::uint32_t, std::int32_t,
    const std::uint8_t*) noexcept;
using ItemCardDrawLineEntry = void (__cdecl*)(
    std::int32_t, std::int32_t, std::int32_t, std::int32_t,
    std::uint32_t) noexcept;
using ItemCardClipEntry = void (__cdecl*)(
    std::int32_t, std::int32_t, std::int32_t, std::int32_t) noexcept;
using ItemCardOpenResourceEntry = bool (__fastcall*)(
    void*, void*, const char*) noexcept;
using ItemCardDecodeResourceEntry = std::uint32_t (__fastcall*)(
    void*, void*, std::int32_t, void*) noexcept;
using ItemCardCloseResourceEntry = std::uint32_t (__fastcall*)(
    std::uint32_t*) noexcept;
using ItemCardMaskedBitmapEntry = void (__cdecl*)(
    std::int32_t, std::int32_t, std::uint32_t, std::int32_t,
    const std::uint8_t*, std::uint32_t) noexcept;
using ItemCardTextSetterEntry = void (__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using ItemCardMoveTextEntry = void (__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t) noexcept;
using ItemCardPointerEntry = std::uintptr_t (__fastcall*)(
    const void*, void*) noexcept;
using ItemCardFormattedTextEntry = void (__cdecl*)(
    const void*, const std::uint8_t*, ...) noexcept;
using ItemCardDelayEntry = void (__cdecl*)(std::int32_t) noexcept;
using ItemCardDialogBitmapEntry = void (__fastcall*)(
    void*, void*, const void*, std::uint32_t) noexcept;
using ItemCardRecordSurfaceEntry = void (__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t) noexcept;
using ItemCardPredicateEntry = std::uint32_t (__fastcall*)(
    const void*, void*) noexcept;
using ItemCardByteValueEntry = std::uint8_t (__fastcall*)(
    const void*, void*) noexcept;
using ItemCardWordValueEntry = std::uint16_t (__fastcall*)(
    const void*, void*) noexcept;
using ItemCardSubtractEntry = std::uint32_t (__cdecl*)(
    std::uint32_t, std::uint32_t) noexcept;
using ItemCardCopyEntry = void (__cdecl*)(
    const void*, void*, std::uint32_t) noexcept;
using ItemCardGrayscaleEntry = void (__cdecl*)(
    std::uint8_t*, std::int32_t, std::int32_t) noexcept;

struct ItemCardOverlayDependencies {
  ItemCardResourceEntry construct_resource;
  ItemCardDestroyEntry destroy_resource;
  ItemCardMethodEntry refresh_map_select_unit_action;
  ItemCardNoArgEntry retain_frame;
  ItemCardOffsetTextEntry offset_text;
  ItemCardConfigureEntry configure_secondary_surface;
  ItemCardDrawTextEntry draw_text_render_campaign_transition;
  ItemCardNoArgEntry release_frame;
  ItemCardValueEntry set_deadline;
  ItemCardNoArgEntry wait_animate_action_unit_frames;
  ItemCardLookupEntry lookup_container_render_map_region;
  ItemCardDrawBitmapEntry draw_bitmap_draw_map_viewport_border;
  ItemCardConfigureEntry configure_primary_surface;
  ItemCardDrawLineEntry draw_line;
  ItemCardOpenResourceEntry open_resource;
  ItemCardDecodeResourceEntry decode_resource_initialize_status_record_slot;
  ItemCardCloseResourceEntry close_resource;
  ItemCardMaskedBitmapEntry draw_offset_bitmap;
  ItemCardTextSetterEntry set_text_state;
  ItemCardTextSetterEntry set_text_shadow;
  ItemCardTextSetterEntry set_text_color;
  ItemCardTextSetterEntry set_text_tail;
  ItemCardMoveTextEntry move_text;
  ItemCardPointerEntry pointer_self;
  ItemCardFormattedTextEntry draw_formatted_text;
  ItemCardDelayEntry delay;
  ItemCardDialogBitmapEntry draw_dialog_bitmap;
  ItemCardRecordSurfaceEntry draw_dialog_record_surface;
  ItemCardPredicateEntry record_state_is_zero;
  ItemCardByteValueEntry record_compact_value;
  ItemCardWordValueEntry record_palette_word;
  ItemCardSubtractEntry saturating_subtract;
  ItemCardCopyEntry copy_bytes;
  ItemCardGrayscaleEntry grayscale_bitmap;
};

using ItemCardFieldEntry = std::uint32_t (__fastcall*)(const void*, void*) noexcept;

struct ItemCardOffsetBitmapDependencies {
  ItemCardFieldEntry mode;
  ItemCardFieldEntry width_campaign_transition_dependencies;
  ItemCardFieldEntry height_campaign_transition_dependencies;
  ItemCardClipEntry set_clip;
  ItemCardConfigureEntry configure_surface_render_title_list_row;
  ItemCardDrawBitmapEntry draw_bitmap_draw_map_viewport_border;
};

ItemCardOverlayDependencies& item_card_overlay_dependencies() noexcept;
void reset_item_card_overlay_dependencies() noexcept;
ItemCardOffsetBitmapDependencies&
item_card_offset_bitmap_dependencies() noexcept;
void reset_item_card_offset_bitmap_dependencies() noexcept;

// Native function 0x00451913. Select the native 0x38 or 0x28 top inset from
// camera mode zero/nonzero, clip to the camera extent, draw the state-flagged
// bitmap, then restore primary-surface state zero.
void __cdecl draw_map_offset_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t surface_state) noexcept;

// Native function 0x0044B046. Draw the fixed GBK stage banner, then up to
// three native item cards whose slots are selected by three bytes and where
// 0xFF means absent. The rectangle is mutated with the original signed
// wrapping arithmetic and restored dependencies are released in native order.
void __fastcall render_item_card_overlay(
    void* unused_ecx, void*, ItemCardRectangle* rectangle,
    std::int32_t width, const std::uint8_t* slot_ids) noexcept;

// Native function 0x00443653. Derive the centered 0xF0-by-0x60 pause label
// rectangle with unsigned midpoint arithmetic, draw its three shadowed passes,
// configure the fixed secondary surface, and draw the label.
void __fastcall draw_centered_pause_text(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x00448FF5. Restore the 0x270-by-0x180 pause backdrop,
// redraw both dialog records, draw the centered pause label, redraw the dialog
// records, and preserve the native 0x14/0x14/10 tick waits.
void __fastcall restore_pause_screen(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x004490DA. Draw the selected dialog record with its
// recursive grayscale pass and the shared pause backdrop, then update the
// signed pause rows, restore the saved pixels and compute the native comparison
// width from the two compact record values.
void __fastcall draw_pause_record_transition(
    void* receiver, void* unused_edx,
    std::uint32_t front_record_requested) noexcept;

}  // namespace caocao::native
