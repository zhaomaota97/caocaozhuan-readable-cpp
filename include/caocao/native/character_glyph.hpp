#pragma once

#include <cstdint>

namespace caocao::native {

using BuildGlyphBitmapEntry = void(__cdecl*)(
    std::uint32_t character, void* output) noexcept;
using PatBltEntry = std::int32_t(__stdcall*)(
    void* device_context, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t operation) noexcept;
using SetBkModeEntry = std::int32_t(__stdcall*)(
    void* device_context, std::int32_t mode) noexcept;
using SetTextColorEntry = std::uint32_t(__stdcall*)(
    void* device_context, std::uint32_t color) noexcept;
using GetTextColorEntry = std::uint32_t(__stdcall*)(void* device_context) noexcept;
using TextOutEntry = std::int32_t(__stdcall*)(
    void* device_context, std::int32_t x, std::int32_t y,
    const char* text, std::int32_t count) noexcept;
using GetDIBitsEntry = std::int32_t(__stdcall*)(
    void* device_context, void* bitmap, std::uint32_t start,
    std::uint32_t lines, void* bits, void* bitmap_info,
    std::uint32_t usage) noexcept;
struct NativeTextRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};
using DrawTextExEntry = std::int32_t(__stdcall*)(
    void* device_context, const char* text, std::int32_t count,
    NativeTextRectangle* rectangle, std::uint32_t flags,
    void* parameters) noexcept;
using CharacterGlyphDispatchEntry = void(__cdecl*)(
    std::uint32_t character, void* output) noexcept;
using CharacterGlyphConfigureEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using CharacterGlyphMaskedDrawEntry = void(__stdcall*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;

struct CharacterGlyphDrawDependencies {
  CharacterGlyphDispatchEntry dispatch_double_byte;
  CharacterGlyphConfigureEntry configure_surface;
  CharacterGlyphMaskedDrawEntry draw_masked;
};

struct CharacterGlyphSurfaceParameters {
  std::uint32_t state;
  std::uint32_t color;
  std::uint32_t tail_color;
};

void set_build_glyph_bitmap_entry(BuildGlyphBitmapEntry entry) noexcept;
BuildGlyphBitmapEntry get_build_glyph_bitmap_entry() noexcept;
void set_pat_blt_entry(PatBltEntry entry) noexcept;
PatBltEntry get_pat_blt_entry() noexcept;
void set_set_bk_mode_entry(SetBkModeEntry entry) noexcept;
SetBkModeEntry get_set_bk_mode_entry() noexcept;
void set_set_text_color_entry(SetTextColorEntry entry) noexcept;
SetTextColorEntry get_set_text_color_entry() noexcept;
void set_get_text_color_entry(GetTextColorEntry entry) noexcept;
GetTextColorEntry get_get_text_color_entry() noexcept;
void set_text_out_entry(TextOutEntry entry) noexcept;
TextOutEntry get_text_out_entry() noexcept;
void set_get_di_bits_entry(GetDIBitsEntry entry) noexcept;
GetDIBitsEntry get_get_di_bits_entry() noexcept;
void set_draw_text_ex_entry(DrawTextExEntry entry) noexcept;
DrawTextExEntry get_draw_text_ex_entry() noexcept;
CharacterGlyphDrawDependencies& character_glyph_draw_dependencies() noexcept;
void reset_character_glyph_draw_dependencies() noexcept;
CharacterGlyphSurfaceParameters character_glyph_surface_parameters() noexcept;
void set_character_glyph_surface_parameters(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
std::uint32_t character_glyph_masked_draw_enabled() noexcept;
void set_character_glyph_masked_draw_enabled(std::uint32_t enabled) noexcept;

// Set transparent background mode, preserve the
// current text color, draw an optional one-pixel shadow by offsetting all four
// rectangle edges, then draw the foreground and restore the original color.
void draw_native_text(
    void* device_context, const char* text, std::int32_t count,
    NativeTextRectangle* rectangle, std::uint32_t flags,
    std::uint32_t text_color, std::uint32_t shadow_color,
    void* parameters) noexcept;

void dispatch_double_byte_glyph(
    std::uint32_t character, void* output) noexcept;
void build_double_byte_glyph(
    std::uint32_t character, void* output) noexcept;
void build_single_byte_glyph(
    std::uint32_t character, void* output) noexcept;

// Select the original fixed-width ASCII glyph or build and expand a double-byte
// glyph, configure the secondary drawing surface from the three native globals
// at 0x0048ECE8/0x0048ECEC/0x0048ECF0, then issue the masked 16-pixel-high draw.
// The third stack argument doubles as the native in/out width.
void __fastcall draw_character_glyph(
    void* receiver, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint32_t character) noexcept;

}  // namespace caocao::native
