#pragma once

#include <cstdint>

namespace caocao::native {

void and_pixels_47f677(
    std::int32_t width, std::int32_t height,
    std::int32_t destination_stride, std::int32_t source_stride,
    const std::uint8_t* source, std::uint8_t* destination) noexcept;
void or_pixels_47f6b7(
    std::int32_t width, std::int32_t height,
    std::int32_t destination_stride, std::int32_t source_stride,
    const std::uint8_t* source, std::uint8_t* destination) noexcept;
void xor_pixels_47f6f7(
    std::int32_t width, std::int32_t height,
    std::int32_t destination_stride, std::int32_t source_stride,
    const std::uint8_t* source, std::uint8_t* destination,
    std::int32_t mode) noexcept;
void copy_nonzero_pixels_47f740(
    std::int32_t width, std::int32_t height,
    std::int32_t destination_stride, std::int32_t source_stride,
    const std::uint8_t* source, std::uint8_t* destination,
    std::int32_t mode) noexcept;
void expand_bits_pair_47f7c2(
    std::uint32_t width, std::int32_t height,
    std::int32_t destination_stride,
    std::uint8_t set_value, std::uint8_t clear_value,
    const std::uint8_t* source, std::uint8_t* destination) noexcept;
void expand_bits_single_47f83b(
    std::uint32_t width, std::int32_t height,
    std::int32_t destination_stride, std::uint8_t set_value,
    std::uint32_t ignored, const std::uint8_t* source,
    std::uint8_t* destination) noexcept;
void pack_nibbles_47f8ac(
    std::uint32_t width, std::int32_t height,
    const std::uint8_t* source, std::uint8_t* destination) noexcept;
void stretch_palette_bytes_480788(
    std::uint8_t* bytes, std::int32_t packed_mode) noexcept;
void expand_bitmap_scanlines_40f941(
    std::uint8_t* bytes, std::int32_t scanline_count) noexcept;

}  // namespace caocao::native
