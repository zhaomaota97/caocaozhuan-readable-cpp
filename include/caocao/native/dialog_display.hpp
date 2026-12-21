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
  DialogRecordLookupEntry lookup_record_40be60;
  DialogFastcallValueEntry camera_width_455e44;
  DialogFastcallValueEntry camera_height_455e6b;
  DialogFastcallValueEntry camera_origin_x_451a93;
  DialogFastcallValueEntry camera_origin_y_451aa4;
  DialogFastcallValueEntry viewport_x_451a4f;
  DialogFastcallValueEntry viewport_y_451a60;
  DialogUnitIdentityEntry unit_index_477adc;
  DialogFastcallByteEntry record_state_418c90;
  DialogFastcallPointerEntry record_coordinates_403360;
  DialogStatusMetadataEntry status_coordinates_4289f8;
  DialogStatusClassEntry status_class_428a69;
  DialogGlobalModeEntry global_mode_is_three_40b922;
  DialogObjectPredicateEntry fixed_state_is_zero_41a0a4;
  DialogActionModeEntry action_mode_41c330;
  DialogStatusWordEntry action_flags_42a910;
  DialogNoArgEntry drain_messages_42c557;
  DialogNoArgEntry retain_frame_41e5db;
  DialogNoArgEntry release_frame_41e5f6;
  DialogColorEntry set_text_state_40ed36;
  DialogColorEntry set_text_tail_40ecbc;
  DialogColorEntry set_text_color_40ec84;
  DialogMoveTextEntry move_text_40ebd7;
  DialogDialogWindowEntry draw_dialog_4735bb;
  DialogBackgroundEntry draw_background_473202;
  DialogPopupEntry draw_top_layer_473623;
  DialogFillRectangleEntry fill_rectangle_41e6a3;
  DialogConfigureSurfaceEntry configure_surface_47d1f1;
  DialogLookupContainerEntry lookup_container_47fa40;
  DialogCopyEntry copy_bytes_47fcfd;
  DialogReverseVerticalEntry reverse_vertical_41ed5c;
  DialogReverseRowsEntry reverse_rows_41ee53;
  DialogBlitEntry blit_47e09b;
  DialogCaptureEntry capture_47e251;
  DialogRecordWidthEntry record_width_4075a7;
  DialogCachedNameEntry cached_name_41e8e1;
  DialogNamePointerEntry nondigit_name_407757;
  DialogFormattedTextEntry draw_formatted_text_40faa0;
  DialogTextLineEntry render_text_42c8b0;
  DialogPumpEntry pump_tracker_426066;
  DialogDelayEntry delay_42c646;
  DialogNoArgEntry hover_wait_42c733;
  DialogSendEntry send_message;
};

struct DialogDisplayGlobalState {
  std::uintptr_t previous_special_record_4b1b20{0};
  std::uint32_t special_flip_48c818{0};
  std::uintptr_t previous_record_4b1b24{0};
  std::uint32_t record_flip_48c81c{0};
};

DialogDisplayDependencies& dialog_display_dependencies() noexcept;
void reset_dialog_display_dependencies() noexcept;
DialogDisplayGlobalState& dialog_display_global_state() noexcept;
void reset_dialog_display_global_state() noexcept;

// Native function 0x0042CB6D. Display a map-positioned unit dialog, choosing
// the native four-way arrow and clamped rectangle from the unit coordinate and
// camera origin. The routine leaves the selected portrait backing store intact
// around the completed text loop.
std::uint32_t __cdecl display_map_dialog_42cb6d(
    const std::uint8_t* text, std::uint32_t action_index,
    std::uint32_t flags) noexcept;

// Native function 0x0042D5F1. Display a normal narrator or unit dialog. When
// global mode 3 is active and the action index is below 0x200, delegate to the
// map-positioned 0x0042CB6D path; otherwise run the width-dependent dialog
// layout and paginate the text in four or three-line groups.
std::uint32_t __cdecl display_dialog_text_42d5f1(
    const std::uint8_t* text, std::uint32_t action_index,
    std::uint32_t flags) noexcept;

}  // namespace caocao::native
