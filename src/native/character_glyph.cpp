#include <caocao/native/character_glyph.hpp>

namespace caocao::native {

namespace {

BuildGlyphBitmapEntry build_glyph_bitmap_entry = nullptr;

}  // namespace

void set_build_glyph_bitmap_entry(BuildGlyphBitmapEntry entry) noexcept {
  build_glyph_bitmap_entry = entry;
}

BuildGlyphBitmapEntry get_build_glyph_bitmap_entry() noexcept {
  return build_glyph_bitmap_entry;
}

void dispatch_double_byte_glyph_47e698(
    std::uint32_t character, void* output) noexcept {
  const auto reordered = ((character >> 8U) & 0xffU) * 0x100U +
                         (character & 0xffU);
  build_glyph_bitmap_entry(reordered, output);
}

}  // namespace caocao::native
