#pragma once

#include <cstdint>

namespace caocao::native {

using DialogRecordLookupEntry = const std::uint8_t*(__cdecl*)(
    std::uint32_t action_index) noexcept;
using DialogFastcallValueEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using DialogFastcallByteEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using DialogFastcallPointerEntry = const std::uint8_t*(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using DialogUnitIdentityEntry = std::uint8_t(__fastcall*)(
    const std::uint16_t* identifier, void* unused_edx) noexcept;
using DialogStatusMetadataEntry = const std::uint32_t*(__cdecl*)(
    const void* identifier) noexcept;
using DialogStatusClassEntry = std::uint32_t(__cdecl*)(
    const void* identifier) noexcept;
using DialogStatusWordEntry = std::uint16_t(__cdecl*)(
    const void* object) noexcept;
using DialogGlobalModeEntry = bool(__cdecl*)() noexcept;
using DialogObjectPredicateEntry = bool(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using DialogActionModeEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using DialogNoArgEntry = void(__cdecl*)() noexcept;
using DialogColorEntry = void(__cdecl*)(std::uint32_t color) noexcept;
using DialogMoveTextEntry = void(__cdecl*)(
    std::uint32_t x, std::int32_t y) noexcept;
using DialogDialogWindowEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height,
    std::uint32_t style) noexcept;
using DialogBackgroundEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height, std::uint32_t style,
    std::uint32_t mode) noexcept;
using DialogPopupEntry = void(__fastcall*)(void* object, void* unused_edx) noexcept;
using DialogFillRectangleEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t mode,
    std::uint32_t color) noexcept;
using DialogConfigureSurfaceEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using DialogLookupContainerEntry = const std::uint8_t*(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using DialogCopyEntry = void(__cdecl*)(
    const void* source, void* destination, std::uint32_t count) noexcept;
using DialogReverseVerticalEntry = void(__cdecl*)(
    std::uint8_t* pixels, std::uint32_t width, std::uint32_t height) noexcept;
using DialogReverseRowsEntry = void(__cdecl*)(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) noexcept;
using DialogBlitEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* pixels) noexcept;
using DialogCaptureEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* pixels) noexcept;
using DialogRecordWidthEntry = std::int32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using DialogCachedNameEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t index) noexcept;
using DialogNamePointerEntry = std::uint8_t*(__fastcall*)(
    void* record, void* unused_edx) noexcept;
using DialogFormattedTextEntry = void(__cdecl*)(
    const void* ignored, const void* format, const std::uint8_t* value) noexcept;
using DialogTextLineEntry = std::int32_t(__cdecl*)(
    std::uint32_t x, std::int32_t y, const std::uint8_t* text,
    std::int32_t interactive) noexcept;
using DialogPumpEntry = void(__fastcall*)(void* object, void* unused_edx) noexcept;
using DialogDelayEntry = void(__cdecl*)(std::int32_t amount) noexcept;
using DialogSendEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;

struct DialogDisplayDependencies {
  DialogRecordLookupEntry lookup_record;
  DialogFastcallValueEntry camera_width;
  DialogFastcallValueEntry camera_height;
  DialogFastcallValueEntry camera_origin_x;
  DialogFastcallValueEntry camera_origin_y;
  DialogFastcallValueEntry viewport_x;
  DialogFastcallValueEntry viewport_y;
  DialogUnitIdentityEntry unit_index;
  DialogFastcallByteEntry record_state_battle_phase_process_dependencies;
  DialogFastcallPointerEntry record_coordinates;
  DialogStatusMetadataEntry status_coordinates;
  DialogStatusClassEntry status_class;
  DialogGlobalModeEntry global_mode_is_three;
  DialogObjectPredicateEntry fixed_state_is_zero;
  DialogActionModeEntry action_mode;
  DialogStatusWordEntry action_flags;
  DialogNoArgEntry drain_messages;
  DialogNoArgEntry retain_frame;
  DialogNoArgEntry release_frame;
  DialogColorEntry set_text_state;
  DialogColorEntry set_text_tail;
  DialogColorEntry set_text_color;
  DialogMoveTextEntry move_text;
  DialogDialogWindowEntry draw_dialog;
  DialogBackgroundEntry draw_background;
  DialogPopupEntry draw_top_layer;
  DialogFillRectangleEntry fill_rectangle;
  DialogConfigureSurfaceEntry configure_surface_render_title_list_row;
  DialogLookupContainerEntry lookup_container_render_map_region;
  DialogCopyEntry copy_bytes;
  DialogReverseVerticalEntry reverse_vertical;
  DialogReverseRowsEntry reverse_rows_render_unit_image;
  DialogBlitEntry blit;
  DialogCaptureEntry capture_dialog_display_dependencies;
  DialogRecordWidthEntry record_width;
  DialogCachedNameEntry cached_name;
  DialogNamePointerEntry nondigit_name;
  DialogFormattedTextEntry draw_formatted_text;
  DialogTextLineEntry render_text_dialog_display_dependencies;
  DialogPumpEntry pump_tracker;
  DialogDelayEntry delay;
  DialogNoArgEntry hover_wait;
  DialogSendEntry send_message;
};

struct DialogDisplayGlobalState {
  std::uintptr_t previous_special_record{0};
  std::uint32_t special_flip{0};
  std::uintptr_t previous_record{0};
  std::uint32_t record_flip{0};
};

DialogDisplayDependencies& dialog_display_dependencies() noexcept;
void reset_dialog_display_dependencies() noexcept;
DialogDisplayGlobalState& dialog_display_global_state() noexcept;
void reset_dialog_display_global_state() noexcept;

// Native function 0x0042CB6D. Display a map-positioned unit dialog, choosing
// the native four-way arrow and clamped rectangle from the unit coordinate and
// camera origin. The routine leaves the selected portrait backing store intact
// around the completed text loop.
std::uint32_t __cdecl display_map_dialog(
    const std::uint8_t* text, std::uint32_t action_index,
    std::uint32_t flags) noexcept;

// Native function 0x0042D5F1. Display a normal narrator or unit dialog. When
// global mode 3 is active and the action index is below 0x200, delegate to the
// map-positioned 0x0042CB6D path; otherwise run the width-dependent dialog
// layout and paginate the text in four or three-line groups.
std::uint32_t __cdecl display_dialog_text(
    const std::uint8_t* text, std::uint32_t action_index,
    std::uint32_t flags) noexcept;

}  // namespace caocao::native
