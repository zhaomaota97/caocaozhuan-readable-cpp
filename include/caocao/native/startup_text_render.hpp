#pragma once

#include <cstdint>

namespace caocao::native {

struct StartupTextSize {
  std::int32_t width;
  std::int32_t height;
};

using StartupTextLengthEntry = std::uint32_t(__cdecl*)(
    const char* text) noexcept;
using StartupTextGetDeviceContextEntry = void*(__stdcall*)(void* window) noexcept;
using StartupTextCreateCompatibleDeviceContextEntry =
    void*(__stdcall*)(void* device_context) noexcept;
using StartupTextCreateFontEntry = void*(__stdcall*)(
    std::int32_t height, std::int32_t width, std::int32_t escapement,
    std::int32_t orientation, std::int32_t weight, std::uint32_t italic,
    std::uint32_t underline, std::uint32_t strike_out,
    std::uint32_t character_set, std::uint32_t output_precision,
    std::uint32_t clip_precision, std::uint32_t quality,
    std::uint32_t pitch_and_family, const char* face_name) noexcept;
using StartupTextSelectObjectEntry = void*(__stdcall*)(
    void* device_context, void* object) noexcept;
using StartupTextExtentEntry = std::int32_t(__stdcall*)(
    void* device_context, const char* text, std::int32_t count,
    StartupTextSize* size) noexcept;
using StartupTextHeapSwapEntry = std::uint32_t(__cdecl*)(
    std::uint32_t value) noexcept;
using StartupTextAllocateEntry = void*(__cdecl*)(
    std::uint32_t size) noexcept;
using StartupTextFreeEntry = void(__cdecl*)(void* block) noexcept;
using StartupTextCreateDibEntry = void*(__stdcall*)(
    void* device_context, const void* bitmap_info, std::uint32_t usage,
    void** bits, void* section, std::uint32_t offset) noexcept;
using StartupTextSetBkColorEntry = std::uint32_t(__stdcall*)(
    void* device_context, std::uint32_t color) noexcept;
using StartupTextSetTextColorEntry = std::uint32_t(__stdcall*)(
    void* device_context, std::uint32_t color) noexcept;
using StartupTextOutEntry = std::int32_t(__stdcall*)(
    void* device_context, std::int32_t x, std::int32_t y,
    const char* text, std::int32_t count) noexcept;
using StartupTextReverseRowsEntry = void(__cdecl*)(
    std::uint8_t* bytes, std::uint32_t width,
    std::uint32_t rows) noexcept;
using StartupTextDrawMaskedEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using StartupTextDeleteObjectEntry = std::int32_t(__stdcall*)(
    void* object) noexcept;
using StartupTextDeleteDeviceContextEntry = std::int32_t(__stdcall*)(
    void* device_context) noexcept;
using StartupTextReleaseDeviceContextEntry = std::int32_t(__stdcall*)(
    void* window, void* device_context) noexcept;
using StartupTextErrorEntry = void(__cdecl*)(const char* format) noexcept;

struct StartupTextRenderDependencies {
  StartupTextLengthEntry string_length;
  StartupTextGetDeviceContextEntry get_device_context;
  StartupTextCreateCompatibleDeviceContextEntry create_compatible_dc;
  StartupTextCreateFontEntry create_font;
  StartupTextSelectObjectEntry select_object;
  StartupTextExtentEntry get_text_extent;
  StartupTextHeapSwapEntry swap_heap_retry;
  StartupTextAllocateEntry allocate;
  StartupTextFreeEntry free;
  StartupTextCreateDibEntry create_dib;
  StartupTextSetBkColorEntry set_bk_color;
  StartupTextSetTextColorEntry set_text_color;
  StartupTextOutEntry text_out;
  StartupTextReverseRowsEntry reverse_rows;
  StartupTextDrawMaskedEntry draw_masked;
  StartupTextDeleteObjectEntry delete_object;
  StartupTextDeleteDeviceContextEntry delete_dc;
  StartupTextReleaseDeviceContextEntry release_device_context;
  StartupTextErrorEntry allocation_error;
};

StartupTextRenderDependencies& startup_text_render_dependencies() noexcept;
void reset_startup_text_render_dependencies() noexcept;

// Native function 0x0041E9B4. Create a one-bit GDI text surface with the fixed
// GB2312 font, reverse its DIB rows and draw it at the native top-left or
// centered position selected by the last two arguments.
void __cdecl draw_splash_text_41e9b4(
    const std::int32_t* rectangle, std::int32_t half_width,
    std::int32_t height, const char* text, std::uint32_t center_horizontal,
    std::uint32_t top_left, std::uint32_t length) noexcept;

}  // namespace caocao::native
