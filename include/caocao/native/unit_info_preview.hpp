#pragma once

#include <caocao/native/window_client_rectangle.hpp>

#include <cstdint>

namespace caocao::native {

using UnitInfoGetDlgItemEntry = void* (__stdcall*)(
    void* dialog, std::int32_t identifier) noexcept;
using UnitInfoSetWindowTextEntry = std::int32_t (__stdcall*)(
    void* window, const char* text) noexcept;
using UnitInfoSetDlgItemTextEntry = std::int32_t (__stdcall*)(
    void* dialog, std::int32_t identifier, const char* text) noexcept;
using UnitInfoSetDlgItemIntEntry = std::int32_t (__stdcall*)(
    void* dialog, std::int32_t identifier, std::uint32_t value,
    std::int32_t signed_value) noexcept;
using UnitInfoRecordNameEntry = const char* (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitInfoAttachControlEntry = void (__fastcall*)(
    void* tracker, void* unused_edx, void* control) noexcept;
using UnitInfoRecordByteEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitInfoReadU32Entry = std::uint32_t (__fastcall*)(
    const void* source, void* unused_edx) noexcept;
using UnitInfoMoveToEntry = void (__fastcall*)(
    void* rectangle, void* unused_edx, std::int32_t x,
    std::int32_t y) noexcept;
using UnitInfoFixedTextEntry = const char* (__cdecl*)() noexcept;
using UnitInfoClassNameEntry = const char* (__fastcall*)(
    std::uint8_t index, void* unused_edx) noexcept;
using UnitInfoFormatNameEntry = void (__cdecl*)(
    char* output, std::uint32_t index) noexcept;
using UnitInfoResetResourceEntry = void* (__fastcall*)(
    void* resource) noexcept;
using UnitInfoOpenResourceEntry = bool (__fastcall*)(
    void* resource, void* unused_edx, const char* path) noexcept;
using UnitInfoDecodeResourceEntry = std::uint32_t (__fastcall*)(
    void* resource, void* unused_edx, std::int32_t index,
    std::uint8_t* output) noexcept;
using UnitInfoCloseResourceEntry = std::uint32_t (__fastcall*)(
    void* resource, void* unused_edx) noexcept;
using UnitInfoShowWindowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t command) noexcept;
using UnitInfoSelectSurfaceEntry = void (__cdecl*)(
    std::int32_t surface) noexcept;
using UnitInfoSurfaceModeEntry = void (__cdecl*)(
    std::uint32_t mode) noexcept;
using UnitInfoConfigureSurfaceEntry = void (__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using UnitInfoDrawBitmapEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using UnitInfoGlobalU32Entry = std::uint32_t (__cdecl*)(
    std::uintptr_t address) noexcept;
using UnitInfoPreviewWindowEntry = void* (__cdecl*)() noexcept;
using UnitInfoClientRectangleEntry = std::int32_t (__cdecl*)(
    void* window, NativeClientRectangle* rectangle) noexcept;
using UnitInfoSetParentEntry = void* (__stdcall*)(
    void* child, void* parent) noexcept;
using UnitInfoSetWindowPositionEntry = std::int32_t (__stdcall*)(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept;
using UnitInfoMoveWindowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept;

struct UnitInfoPreviewDependencies {
  UnitInfoGetDlgItemEntry get_dlg_item;
  UnitInfoSetWindowTextEntry set_window_text;
  UnitInfoSetDlgItemTextEntry set_dlg_item_text;
  UnitInfoSetDlgItemIntEntry set_dlg_item_int;
  UnitInfoRecordNameEntry record_name;
  UnitInfoAttachControlEntry attach_control;
  UnitInfoRecordByteEntry hit_area_index;
  UnitInfoRecordByteEntry effect_area_index;
  UnitInfoRecordByteEntry movement_value;
  UnitInfoRecordByteEntry class_index;
  UnitInfoRecordByteEntry tracker_y;
  UnitInfoReadU32Entry image_list;
  UnitInfoMoveToEntry move_to;
  UnitInfoFixedTextEntry fixed_text;
  UnitInfoClassNameEntry class_name;
  UnitInfoFormatNameEntry format_name;
  UnitInfoResetResourceEntry reset_resource;
  UnitInfoOpenResourceEntry open_resource;
  UnitInfoDecodeResourceEntry decode_resource;
  UnitInfoCloseResourceEntry close_resource;
  UnitInfoCloseResourceEntry destroy_resource;
  UnitInfoShowWindowEntry show_window;
  UnitInfoSelectSurfaceEntry select_surface;
  UnitInfoSurfaceModeEntry set_surface_mode;
  UnitInfoConfigureSurfaceEntry configure_surface;
  UnitInfoDrawBitmapEntry draw_bitmap;
  UnitInfoGlobalU32Entry global_u32;
  UnitInfoPreviewWindowEntry hit_area_window;
  UnitInfoPreviewWindowEntry effect_area_window;
  UnitInfoClientRectangleEntry client_rectangle_in_parent;
  UnitInfoSetParentEntry set_parent;
  UnitInfoSetWindowPositionEntry set_window_position;
  UnitInfoMoveWindowEntry move_window;
};

UnitInfoPreviewDependencies& unit_info_preview_dependencies() noexcept;
void reset_unit_info_preview_dependencies() noexcept;

// Native function 0x0046FA85. Refresh the selected 0x46-byte unit record in
// the editor panel, attach control 0x526, update the tracker and fixed text
// controls, then refresh both area previews and their geometry in native order.
void __fastcall refresh_unit_info_preview_46fa85(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0046FC40. Decode HITAREA_E5 with the selected hit-area
// index, map 0xFF to 0x10, hide and repaint the first preview on surface 0x0B,
// then destroy the temporary resource object and restore surface zero.
void __fastcall refresh_hit_area_preview_46fc40(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0046FD6F. Decode EFFAREA_E5 with the selected effect-area
// index, map 0xFF to one, hide and repaint the second preview on surface 0x0C,
// then destroy the temporary resource object and restore surface zero.
void __fastcall refresh_effect_area_preview_46fd6f(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0046FE96. Center controls 0x527 and 0x528 over their
// parent client rectangles using signed 32-bit wrapping arithmetic, reparent
// and move both companion windows, then show them in the native order.
void __fastcall layout_unit_info_previews_46fe96(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
