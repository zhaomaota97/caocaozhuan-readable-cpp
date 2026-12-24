#pragma once

#include <caocao/native/character_glyph.hpp>

#include <cstdint>

namespace caocao::native {

using ActionClassRowResolveEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::int32_t action_index) noexcept;
using ActionClassRowPrepareEntry = void(__fastcall*)(
    void* object, void* unused_edx, void* row) noexcept;
using ActionClassRowSendMessageEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using ActionClassRowFormatNameEntry = int(__cdecl*)(
    char* output, const char* format, const char* name) noexcept;
using ActionClassRowNameEntry = const char*(__cdecl*)(
    std::uint32_t identity) noexcept;
using ActionClassRowMarkerPredicateEntry = std::uint32_t(__cdecl*)(
    std::uint32_t identity) noexcept;
using ActionClassRowByteFieldEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionClassRowPointerFieldEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionClassRowImageListDrawEntry = std::int32_t(__stdcall*)(
    void* image_list, std::int32_t index, void* device_context,
    std::int32_t x, std::int32_t y, std::uint32_t flags) noexcept;
using ActionClassRowColumnTextEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, char* output,
    std::uint8_t table_value, std::uint8_t identity) noexcept;
using ActionClassRowSetTextColorEntry = std::uint32_t(__stdcall*)(
    void* device_context, std::uint32_t color) noexcept;
using ActionClassRowGetDeviceCapsEntry = std::int32_t(__stdcall*)(
    void* device_context, std::int32_t index) noexcept;
using ActionClassRowMulDivEntry = std::int32_t(__stdcall*)(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept;
using ActionClassRowCreateFontEntry = void*(__stdcall*)(
    std::int32_t height, std::int32_t width, std::int32_t escapement,
    std::int32_t orientation, std::int32_t weight, std::uint32_t italic,
    std::uint32_t underline, std::uint32_t strike_out,
    std::uint32_t character_set, std::uint32_t output_precision,
    std::uint32_t clip_precision, std::uint32_t quality,
    std::uint32_t pitch_and_family, const char* face_name) noexcept;
using ActionClassRowSelectObjectEntry = void*(__stdcall*)(
    void* device_context, void* object) noexcept;
using ActionClassRowDeleteObjectEntry = std::int32_t(__stdcall*)(
    void* object) noexcept;
using ActionClassRowDrawTextEntry = void(__fastcall*)(
    void* object, void* unused_edx, void* row, char* text,
    NativeTextRectangle* rectangle, std::uint32_t flags) noexcept;

struct ActionDialogClassRowRenderDependencies {
  ActionClassRowResolveEntry resolve_identity;
  ActionClassRowPrepareEntry prepare_row;
  ActionClassRowSendMessageEntry send_message;
  ActionClassRowFormatNameEntry format_name;
  ActionClassRowNameEntry name_from_identity;
  ActionClassRowMarkerPredicateEntry first_marker;
  ActionClassRowMarkerPredicateEntry editable_marker;
  ActionClassRowMarkerPredicateEntry selection_marker;
  ActionClassRowMarkerPredicateEntry second_marker;
  ActionClassRowByteFieldEntry marker_image_index;
  ActionClassRowPointerFieldEntry marker_image_list;
  ActionClassRowImageListDrawEntry image_list_draw;
  ActionClassRowColumnTextEntry column_text;
  ActionClassRowSetTextColorEntry set_text_color;
  ActionClassRowGetDeviceCapsEntry get_device_caps;
  ActionClassRowMulDivEntry mul_div;
  ActionClassRowCreateFontEntry create_font;
  ActionClassRowSelectObjectEntry select_object;
  ActionClassRowDeleteObjectEntry delete_object;
  ActionClassRowDrawTextEntry draw_text;
};

ActionDialogClassRowRenderDependencies&
action_dialog_class_row_render_dependencies() noexcept;
void reset_action_dialog_class_row_render_dependencies() noexcept;

// Render one class row in the action dialog. The first column draws the
// identity image, four conditional state markers and the fixed identity name.
// Later columns obtain text through vtable slot +0x58, apply its colour and a
// nine-point bold native charset font, then draw through draw_action_text.
void __fastcall render_action_dialog_class_row(
    void* object, void* unused_edx, void* row) noexcept;

}  // namespace caocao::native
