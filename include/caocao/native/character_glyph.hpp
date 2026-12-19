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
using TextOutEntry = std::int32_t(__stdcall*)(
    void* device_context, std::int32_t x, std::int32_t y,
    const char* text, std::int32_t count) noexcept;
using GetDIBitsEntry = std::int32_t(__stdcall*)(
    void* device_context, void* bitmap, std::uint32_t start,
    std::uint32_t lines, void* bits, void* bitmap_info,
    std::uint32_t usage) noexcept;

void set_build_glyph_bitmap_entry(BuildGlyphBitmapEntry entry) noexcept;
BuildGlyphBitmapEntry get_build_glyph_bitmap_entry() noexcept;
void set_pat_blt_entry(PatBltEntry entry) noexcept;
PatBltEntry get_pat_blt_entry() noexcept;
void set_set_bk_mode_entry(SetBkModeEntry entry) noexcept;
SetBkModeEntry get_set_bk_mode_entry() noexcept;
void set_set_text_color_entry(SetTextColorEntry entry) noexcept;
SetTextColorEntry get_set_text_color_entry() noexcept;
void set_text_out_entry(TextOutEntry entry) noexcept;
TextOutEntry get_text_out_entry() noexcept;
void set_get_di_bits_entry(GetDIBitsEntry entry) noexcept;
GetDIBitsEntry get_get_di_bits_entry() noexcept;

void dispatch_double_byte_glyph_47e698(
    std::uint32_t character, void* output) noexcept;
void build_double_byte_glyph_47e6b9(
    std::uint32_t character, void* output) noexcept;
void build_single_byte_glyph_47e79b(
    std::uint32_t character, void* output) noexcept;

}  // namespace caocao::native
