#pragma once

#include <cstdint>

namespace caocao::native {

struct StyledTextRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

using StyledTextGetSysColorEntry = std::uint32_t (__stdcall*)(
    std::int32_t index) noexcept;
using StyledTextCreateSolidBrushEntry = void* (__stdcall*)(
    std::uint32_t color) noexcept;
using StyledTextFillRectEntry = std::int32_t (__stdcall*)(
    void* device_context, const StyledTextRectangle* rectangle,
    void* brush) noexcept;
using StyledTextDeleteObjectEntry = std::int32_t (__stdcall*)(
    void* object) noexcept;
using StyledTextCreateRectRgnEntry = void* (__stdcall*)(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom) noexcept;
using StyledTextSelectClipRgnEntry = std::int32_t (__stdcall*)(
    void* device_context, void* region) noexcept;
using StyledTextSetRectRgnEntry = std::int32_t (__stdcall*)(
    void* region, std::int32_t left, std::int32_t top,
    std::int32_t right, std::int32_t bottom) noexcept;
using StyledTextSetBkModeEntry = std::int32_t (__stdcall*)(
    void* device_context, std::int32_t mode) noexcept;
using StyledTextGetDeviceCapsEntry = std::int32_t (__stdcall*)(
    void* device_context, std::int32_t index) noexcept;
using StyledTextMulDivEntry = std::int32_t (__stdcall*)(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept;
using StyledTextCreateFontEntry = void* (__stdcall*)(
    std::int32_t height, std::int32_t width, std::int32_t escapement,
    std::int32_t orientation, std::int32_t weight, std::uint32_t italic,
    std::uint32_t underline, std::uint32_t strike_out,
    std::uint32_t character_set, std::uint32_t output_precision,
    std::uint32_t clip_precision, std::uint32_t quality,
    std::uint32_t pitch_and_family, const char* face_name) noexcept;
using StyledTextSelectObjectEntry = void* (__stdcall*)(
    void* device_context, void* object) noexcept;
using StyledTextSetTextColorEntry = std::uint32_t (__stdcall*)(
    void* device_context, std::uint32_t color) noexcept;
using StyledTextDrawTextEntry = std::int32_t (__stdcall*)(
    void* device_context, const char* text, std::int32_t length,
    StyledTextRectangle* rectangle, std::uint32_t flags) noexcept;
using StyledTextFormatEntry = void (__cdecl*)(
    char* output, const char* format, ...) noexcept;
using StyledTextStringLengthEntry = std::uint32_t (__cdecl*)(
    const char* text) noexcept;
using StyledTextResolveImageEntry = std::uint32_t (__cdecl*)(
    void* container, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using StyledTextInitializeSurfaceEntry = std::int32_t (__cdecl*)(
    void* surface, const void* source, std::uint32_t width,
    std::uint32_t height) noexcept;
using StyledTextRenderSurfaceEntry = std::int32_t (__cdecl*)(
    void* surface, void* device_context, std::int32_t x,
    std::int32_t y, std::int32_t width, std::int32_t height) noexcept;
using StyledTextClearSurfaceEntry = void* (__cdecl*)(void* surface) noexcept;
using StyledTextDestroySurfaceEntry = void (__fastcall*)(
    void* surface, void* unused_edx) noexcept;

struct StyledTextDependencies {
  StyledTextGetSysColorEntry get_sys_color;
  StyledTextCreateSolidBrushEntry create_solid_brush;
  StyledTextFillRectEntry fill_rect;
  StyledTextDeleteObjectEntry delete_object;
  StyledTextCreateRectRgnEntry create_rectangle_region;
  StyledTextSelectClipRgnEntry select_clip_region;
  StyledTextSetRectRgnEntry set_rectangle_region;
  StyledTextSetBkModeEntry set_background_mode;
  StyledTextGetDeviceCapsEntry get_device_caps;
  StyledTextMulDivEntry mul_div;
  StyledTextCreateFontEntry create_font;
  StyledTextSelectObjectEntry select_object;
  StyledTextSetTextColorEntry set_text_color;
  StyledTextDrawTextEntry draw_text;
  StyledTextFormatEntry format_text;
  StyledTextStringLengthEntry string_length;
  StyledTextResolveImageEntry resolve_image;
  StyledTextInitializeSurfaceEntry initialize_surface;
  StyledTextRenderSurfaceEntry render_surface;
  StyledTextClearSurfaceEntry clear_surface;
  StyledTextDestroySurfaceEntry destroy_surface;
};

StyledTextDependencies& styled_text_dependencies() noexcept;
void reset_styled_text_dependencies() noexcept;

// Native function 0x0046146F. Fill the supplied rectangle, draw up to two
// eight-by-eight texture strips, and paint the same text through three clipped
// colour bands using the native nine-point GB2312 font and caller draw flags.
// Modes one through nine select the shipped colour and texture presets; other
// mode values use the render-block fields verbatim.
void __fastcall render_styled_text_46146f(
    void* render_block, void* unused_edx, void* device_context,
    StyledTextRectangle* rectangle, const char* text,
    std::uint32_t mode) noexcept;

}  // namespace caocao::native
