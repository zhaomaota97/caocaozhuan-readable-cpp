#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

struct PaletteBlendState {
  // Runtime palette loaded into the native fixed block at 0x00497770.
  std::array<std::uint8_t, 0x300> palette_497770{};
  // Reverse RGB-to-palette lookup generated into 0x004B1B28.
  std::array<std::uint8_t, 0x1000> lookup_4b1b28{};
};

PaletteBlendState& palette_blend_state() noexcept;
void reset_palette_blend_state() noexcept;

// Native function 0x0042FB10. Finds the closest palette entry in the native
// inclusive 10..245 search band, requiring the same dominant source channel.
std::uint8_t nearest_palette_index_42fb10(
    const std::uint8_t* rgb, const std::uint8_t* palette) noexcept;

// Native function 0x0042FCC6. Rebuilds the complete 16x16x16 reverse lookup
// table at 0x004B1B28 for every RGB nibble triplet.
void rebuild_reverse_palette_42fcc6(const std::uint8_t* palette) noexcept;

// Native function 0x0042FD5A. The optional palette affects mask-index
// translation; blended source colours always use the fixed 0x00497770 table,
// exactly as the original function does.
void blend_indexed_bitmap_42fd5a(
    std::int32_t width, std::int32_t height, const std::uint8_t* mask,
    const std::uint8_t* source, std::uint8_t* destination,
    std::uint8_t blend_amount, std::int32_t mode,
    const std::uint8_t* optional_palette, std::uint8_t factor) noexcept;

}  // namespace caocao::native
