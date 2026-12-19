#include <caocao/native/palette_blend.hpp>

#include <cstddef>

namespace caocao::native {
namespace {

PaletteBlendState state{};

std::uint8_t map_rgb(
    const std::uint8_t* palette, std::uint8_t color,
    const std::array<std::uint8_t, 0x1000>& lookup) noexcept {
  const auto offset = static_cast<std::size_t>(color) * 3U;
  const auto index =
      static_cast<std::uint32_t>(palette[offset]) * 0x100U +
      static_cast<std::uint32_t>(palette[offset + 1U]) * 0x10U +
      palette[offset + 2U];
  return lookup[index & 0xfffU];
}

}  // namespace

PaletteBlendState& palette_blend_state() noexcept { return state; }

void reset_palette_blend_state() noexcept { state = {}; }

void blend_indexed_bitmap_42fd5a(
    std::int32_t width, std::int32_t height, const std::uint8_t* mask,
    const std::uint8_t* source, std::uint8_t* destination,
    std::uint8_t blend_amount, std::int32_t mode,
    const std::uint8_t* optional_palette, std::uint8_t factor) noexcept {
  const auto count = static_cast<std::uint32_t>(width) *
                     static_cast<std::uint32_t>(height);
  const auto* const mask_palette =
      optional_palette != nullptr ? optional_palette : state.palette_497770.data();

  if (blend_amount == 0U) {
    for (std::uint32_t index = 0; index < count; ++index) {
      destination[index] = mask[index] == 0U
                               ? source[index]
                               : map_rgb(mask_palette, mask[index],
                                         state.lookup_4b1b28);
    }
    return;
  }

  if (factor == 0U && blend_amount == 0x10U) {
    for (std::uint32_t index = 0; index < count; ++index) {
      destination[index] = source[index];
    }
    return;
  }

  for (std::uint32_t index = 0; index < count; ++index) {
    if (mask[index] == 0U) {
      destination[index] = source[index];
      continue;
    }

    const auto mask_offset = static_cast<std::size_t>(mask[index]) * 3U;
    const auto red = static_cast<std::uint32_t>(mask_palette[mask_offset]);
    const auto green =
        static_cast<std::uint32_t>(mask_palette[mask_offset + 1U]);
    const auto blue =
        static_cast<std::uint32_t>(mask_palette[mask_offset + 2U]);
    std::int32_t brightness = 0;
    if (mode == 0) {
      brightness = static_cast<std::int32_t>((red + green + blue) / 3U);
    } else {
      const auto inverted = 0x2dU - (red + green + blue);
      brightness = static_cast<std::int32_t>(inverted) / 3 + 1;
    }

    const auto blended_weight =
        (static_cast<std::uint32_t>(blend_amount) *
         (0x100U - static_cast<std::uint32_t>(brightness) *
                       static_cast<std::uint32_t>(factor))) >> 4U;
    if (blended_weight == 0U) {
      destination[index] =
          map_rgb(mask_palette, mask[index], state.lookup_4b1b28);
      continue;
    }

    const auto source_weight =
        0x100U - ((blended_weight *
                   (0x10U - static_cast<std::uint32_t>(factor))) >> 4U);
    std::array<std::uint8_t, 3> rgb{};
    const auto source_offset = static_cast<std::size_t>(source[index]) * 3U;
    for (std::size_t channel = 0; channel < rgb.size(); ++channel) {
      const auto mixed =
          (static_cast<std::uint32_t>(state.palette_497770[
               source_offset + channel]) * blended_weight +
           static_cast<std::uint32_t>(mask_palette[mask_offset + channel]) *
               source_weight) >> 8U;
      // The native store narrows EAX to AL before comparing it with 0x0F.
      // Saturating the full 32-bit intermediate gives different pixels when
      // the low byte happens to be in range.
      const auto narrowed = static_cast<std::uint8_t>(mixed);
      rgb[channel] = narrowed > 0x0fU ? 0x0fU : narrowed;
    }
    const auto lookup_index =
        static_cast<std::uint32_t>(rgb[0]) * 0x100U +
        static_cast<std::uint32_t>(rgb[1]) * 0x10U + rgb[2];
    destination[index] = state.lookup_4b1b28[lookup_index & 0xfffU];
  }
}

}  // namespace caocao::native
