#pragma once

#include <cstdint>

namespace caocao::native {

using BuildGlyphBitmapEntry = void(__cdecl*)(
    std::uint32_t character, void* output) noexcept;

void set_build_glyph_bitmap_entry(BuildGlyphBitmapEntry entry) noexcept;
BuildGlyphBitmapEntry get_build_glyph_bitmap_entry() noexcept;

void dispatch_double_byte_glyph_47e698(
    std::uint32_t character, void* output) noexcept;

}  // namespace caocao::native
