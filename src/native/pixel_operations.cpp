#include <caocao/native/pixel_operations.hpp>

#include <caocao/native/game_globals.hpp>

namespace caocao::native {

namespace {

enum class CombineOperation {
  and_pixels,
  or_pixels,
  xor_pixels,
};

void combine_rows(
    std::int32_t width, std::int32_t height,
    std::int32_t destination_stride, std::int32_t source_stride,
    const std::uint8_t* source, std::uint8_t* destination,
    CombineOperation operation, std::int32_t mode) noexcept {
  if (height <= 0) return;
  const auto destination_gap = destination_stride - width;
  const auto source_gap = source_stride - width;
  for (std::int32_t row = 0; row < height; ++row) {
    for (std::int32_t column = 0; column < width; ++column) {
      if (operation == CombineOperation::or_pixels) {
        *destination |= *source;
      } else if (operation == CombineOperation::xor_pixels) {
        if (mode != 7) *destination &= 0x0f;
        *destination ^= *source;
      } else {
        *destination &= *source;
      }
      ++source;
      ++destination;
    }
    source += source_gap;
    destination += destination_gap;
  }
}

}  // namespace

void and_pixels_47f677(
    std::int32_t width, std::int32_t height,
    std::int32_t destination_stride, std::int32_t source_stride,
    const std::uint8_t* source, std::uint8_t* destination) noexcept {
  combine_rows(width, height, destination_stride, source_stride,
               source, destination, CombineOperation::and_pixels, 0);
}

void or_pixels_47f6b7(
    std::int32_t width, std::int32_t height,
    std::int32_t destination_stride, std::int32_t source_stride,
    const std::uint8_t* source, std::uint8_t* destination) noexcept {
  combine_rows(width, height, destination_stride, source_stride,
               source, destination, CombineOperation::or_pixels, 0);
}

void xor_pixels_47f6f7(
    std::int32_t width, std::int32_t height,
    std::int32_t destination_stride, std::int32_t source_stride,
    const std::uint8_t* source, std::uint8_t* destination,
    std::int32_t mode) noexcept {
  combine_rows(width, height, destination_stride, source_stride,
               source, destination, CombineOperation::xor_pixels, mode);
}

void copy_nonzero_pixels_47f740(
    std::int32_t width, std::int32_t height,
    std::int32_t destination_stride, std::int32_t source_stride,
    const std::uint8_t* source, std::uint8_t* destination,
    std::int32_t mode) noexcept {
  if (height <= 0) return;
  const auto destination_gap = destination_stride - width;
  const auto source_gap = source_stride - width;
  for (std::int32_t row = 0; row < height; ++row) {
    for (std::int32_t column = 0; column < width; ++column) {
      const auto value = *source++;
      const auto selected = mode == 7 ? value : value & 0x0f;
      if (selected != 0) *destination = value;
      ++destination;
    }
    source += source_gap;
    destination += destination_gap;
  }
}

void expand_bits_pair_47f7c2(
    std::uint32_t width, std::int32_t height,
    std::int32_t destination_stride,
    std::uint8_t set_value, std::uint8_t clear_value,
    const std::uint8_t* source, std::uint8_t* destination) noexcept {
  if (height <= 0) return;
  const auto whole_bytes = static_cast<std::int32_t>(width) >> 3;
  for (std::int32_t row = 0; row < height; ++row) {
    auto* row_output = destination;
    for (std::int32_t byte = 0; byte < whole_bytes; ++byte) {
      auto bits = *source++;
      for (int bit = 0; bit < 8; ++bit) {
        *row_output++ = (bits & 0x80U) != 0 ? set_value : clear_value;
        bits = static_cast<std::uint8_t>(bits << 1U);
      }
    }
    auto remaining = width & 7U;
    if (remaining != 0) {
      auto bits = *source++;
      while (remaining-- != 0) {
        *row_output++ = (bits & 0x80U) != 0 ? set_value : clear_value;
        bits = static_cast<std::uint8_t>(bits << 1U);
      }
    }
    destination += destination_stride;
  }
}

void expand_bits_single_47f83b(
    std::uint32_t width, std::int32_t height,
    std::int32_t destination_stride, std::uint8_t set_value,
    std::uint32_t, const std::uint8_t* source,
    std::uint8_t* destination) noexcept {
  if (height <= 0) return;
  const auto whole_bytes = static_cast<std::int32_t>(width) >> 3;
  for (std::int32_t row = 0; row < height; ++row) {
    auto* row_output = destination;
    for (std::int32_t byte = 0; byte < whole_bytes; ++byte) {
      auto bits = *source++;
      for (int bit = 0; bit < 8; ++bit) {
        if ((bits & 0x80U) != 0) *row_output = set_value;
        ++row_output;
        bits = static_cast<std::uint8_t>(bits << 1U);
      }
    }
    auto remaining = width & 7U;
    if (remaining != 0) {
      auto bits = *source++;
      while (remaining-- != 0) {
        if ((bits & 0x80U) != 0) *row_output = set_value;
        ++row_output;
        bits = static_cast<std::uint8_t>(bits << 1U);
      }
    }
    destination += destination_stride;
  }
}

void pack_nibbles_47f8ac(
    std::uint32_t width, std::int32_t height,
    const std::uint8_t* source, std::uint8_t* destination) noexcept {
  if (height <= 0) return;
  const auto odd = width & 1U;
  const auto pairs = static_cast<std::int32_t>(width) >> 1;
  for (std::int32_t row = 0; row < height; ++row) {
    for (std::int32_t pair = 0; pair < pairs; ++pair) {
      *destination++ = static_cast<std::uint8_t>(
          ((static_cast<std::uint32_t>(source[0]) & 0x0fU) << 4U) |
          (source[1] & 0x0fU));
      source += 2;
    }
    if (odd != 0) {
      *destination++ = static_cast<std::uint8_t>(
          (static_cast<std::uint32_t>(source[0]) & 0x0fU) << 4U);
      ++source;
    }
  }
}

void stretch_palette_bytes_480788(
    std::uint8_t* bytes, std::int32_t packed_mode) noexcept {
  if (global_palette_stretch_enabled_4bcc3c() != 1U) return;
  if (packed_mode == 0) {
    for (int pair = 0; pair < 16; ++pair) {
      const auto high = bytes[0];
      const auto low = bytes[1];
      const auto doubled = static_cast<std::uint16_t>(
          (static_cast<std::uint32_t>(high) << 9U) |
          (static_cast<std::uint32_t>(low) << 1U));
      bytes[0] = static_cast<std::uint8_t>(high | (doubled >> 8U));
      bytes[1] = static_cast<std::uint8_t>(low | doubled);
      bytes += 2;
    }
    return;
  }
  for (int index = 0; index < 16; ++index) {
    const auto value = bytes[index];
    bytes[index] = static_cast<std::uint8_t>(
        value | static_cast<std::uint8_t>(value << 1U));
  }
}

void expand_bitmap_scanlines_40f941(
    std::uint8_t* bytes, std::int32_t scanline_count) noexcept {
  if (scanline_count == 1) return;
  const std::int32_t byte_count = scanline_count * 16;
  for (std::int32_t index = 0; index < byte_count; ++index) {
    bytes[index] = static_cast<std::uint8_t>(
        bytes[index] | static_cast<std::uint8_t>(bytes[index] << 1U));
    if (scanline_count != 1 && (index & 1) == 0 &&
        (bytes[index + 1] & 0x80U) != 0) {
      bytes[index] = static_cast<std::uint8_t>(bytes[index] | 1U);
    }
  }
}

}  // namespace caocao::native
