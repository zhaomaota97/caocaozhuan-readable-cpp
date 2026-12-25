#include <caocao/native/palette_blend.hpp>

#include <cstddef>

namespace caocao::native {
namespace {

PaletteBlendState state{};

std::uint8_t map_rgb(
    const std::uint8_t* palette, std::uint8_t color,
    const std::uint8_t* lookup) noexcept {
  const auto offset = static_cast<std::size_t>(color) * 3U;
  const auto index =
      static_cast<std::uint32_t>(palette[offset]) * 0x100U +
      static_cast<std::uint32_t>(palette[offset + 1U]) * 0x10U +
      palette[offset + 2U];
  return lookup[index & 0xfffU];
}

}  // namespace

PaletteBlendState& palette_blend_state() noexcept { return state; }

void reset_palette_blend_state() noexcept {
  state.palette_run.fill(0);
  state.lookup_blend_indexed_bitmap.fill(0);
}

std::uint8_t nearest_palette_index(
    const std::uint8_t* rgb, const std::uint8_t* palette) noexcept {
  std::uint8_t source_level = 0;
  std::size_t source_dominant = 0;
  for (std::size_t channel = 0; channel < 3U; ++channel) {
    if (source_level < rgb[channel]) {
      source_dominant = channel;
      source_level = rgb[channel];
    }
  }

  std::uint32_t best_maximum_difference = 0xffffU;
  std::uint32_t best_total_difference = 0xffffU;
  std::uint8_t best_index = 0;
  for (std::uint32_t index = 10U; index <= 0xf5U; ++index) {
    std::uint32_t maximum_difference = 0;
    std::uint32_t total_difference = 0;
    std::uint8_t palette_level = 0;
    std::size_t palette_dominant = 0;
    const auto palette_offset = static_cast<std::size_t>(index) * 3U;
    for (std::size_t channel = 0; channel < 3U; ++channel) {
      const auto palette_value = palette[palette_offset + channel];
      const auto source_value = static_cast<std::uint32_t>(rgb[channel]);
      const auto candidate_value =
          static_cast<std::uint32_t>(palette_value);
      const auto difference = source_value >= candidate_value
                                  ? source_value - candidate_value
                                  : candidate_value - source_value;
      if (maximum_difference < difference) maximum_difference = difference;
      total_difference += difference;
      if (palette_level < palette_value) {
        palette_dominant = channel;
        palette_level = palette_value;
      }
    }
    if (maximum_difference <= best_maximum_difference &&
        total_difference <= best_total_difference &&
        source_dominant == palette_dominant) {
      best_index = static_cast<std::uint8_t>(index);
      best_maximum_difference = maximum_difference;
      best_total_difference = total_difference;
    }
  }
  return best_index;
}

void rebuild_reverse_palette(const std::uint8_t* palette) noexcept {
  for (std::uint32_t red = 0; red < 0x10U; ++red) {
    for (std::uint32_t green = 0; green < 0x10U; ++green) {
      for (std::uint32_t blue = 0; blue < 0x10U; ++blue) {
        const std::array<std::uint8_t, 3> rgb{
            static_cast<std::uint8_t>(red),
            static_cast<std::uint8_t>(green),
            static_cast<std::uint8_t>(blue)};
        const auto lookup_index = red * 0x100U + green * 0x10U + blue;
        state.lookup_blend_indexed_bitmap[lookup_index] =
            nearest_palette_index(rgb.data(), palette);
      }
    }
  }
}

void blend_indexed_bitmap(
    std::int32_t width, std::int32_t height, const std::uint8_t* mask,
    const std::uint8_t* source, std::uint8_t* destination,
    std::uint8_t blend_amount, std::int32_t mode,
    const std::uint8_t* optional_palette, std::uint8_t factor) noexcept {
  const auto count = static_cast<std::uint32_t>(width) *
                     static_cast<std::uint32_t>(height);
  const auto* const mask_palette =
      optional_palette != nullptr ? optional_palette : state.palette_run.data();

  if (blend_amount == 0U) {
    for (std::uint32_t index = 0; index < count; ++index) {
      destination[index] = mask[index] == 0U
                               ? source[index]
                               : map_rgb(mask_palette, mask[index],
                                         state.lookup_blend_indexed_bitmap.data());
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
          map_rgb(mask_palette, mask[index],
                  state.lookup_blend_indexed_bitmap.data());
      continue;
    }

    const auto source_weight =
        0x100U - ((blended_weight *
                   (0x10U - static_cast<std::uint32_t>(factor))) >> 4U);
    std::array<std::uint8_t, 3> rgb{};
    const auto source_offset = static_cast<std::size_t>(source[index]) * 3U;
    for (std::size_t channel = 0; channel < rgb.size(); ++channel) {
      const auto mixed =
          (static_cast<std::uint32_t>(state.palette_run[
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
    destination[index] = state.lookup_blend_indexed_bitmap[lookup_index & 0xfffU];
  }
}

}  // namespace caocao::native
