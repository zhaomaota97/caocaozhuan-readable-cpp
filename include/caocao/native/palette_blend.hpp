#pragma once

#include <caocao/native/native_object_lifecycle.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

template <std::size_t Size, std::uintptr_t NativeAddress>
class PaletteByteArray {
 public:
  PaletteByteArray() = default;

  std::uint8_t* data() noexcept {
    if (native_image_is_mapped()) {
      return reinterpret_cast<std::uint8_t*>(NativeAddress);
    }
    return fallback_.data();
  }

  const std::uint8_t* data() const noexcept {
    if (native_image_is_mapped()) {
      return reinterpret_cast<const std::uint8_t*>(NativeAddress);
    }
    return fallback_.data();
  }

  constexpr std::size_t size() const noexcept { return Size; }

  std::uint8_t& operator[](std::size_t index) noexcept {
    return data()[index];
  }

  const std::uint8_t& operator[](std::size_t index) const noexcept {
    return data()[index];
  }

  std::uint8_t* begin() noexcept { return data(); }
  std::uint8_t* end() noexcept { return data() + Size; }
  const std::uint8_t* begin() const noexcept { return data(); }
  const std::uint8_t* end() const noexcept { return data() + Size; }

  void fill(std::uint8_t value) noexcept {
    std::fill_n(data(), Size, value);
  }

  PaletteByteArray& operator=(const std::array<std::uint8_t, Size>& value) {
    std::copy(value.begin(), value.end(), data());
    return *this;
  }

 private:
  std::array<std::uint8_t, Size> fallback_{};
};

struct PaletteBlendState {
  // Runtime palette loaded into the native fixed block at 0x00497770.
  PaletteByteArray<0x300, 0x00497770U> palette_run;
  // Reverse RGB-to-palette lookup generated into 0x004B1B28.
  PaletteByteArray<0x1000, 0x004B1B28U> lookup_blend_indexed_bitmap;
};

PaletteBlendState& palette_blend_state() noexcept;
void reset_palette_blend_state() noexcept;

// Finds the closest palette entry in the native
// inclusive 10..245 search band, requiring the same dominant source channel.
std::uint8_t nearest_palette_index(
    const std::uint8_t* rgb, const std::uint8_t* palette) noexcept;

// Rebuilds the complete 16x16x16 reverse lookup
// table at 0x004B1B28 for every RGB nibble triplet.
void rebuild_reverse_palette(const std::uint8_t* palette) noexcept;

// The optional palette affects mask-index
// translation; blended source colours always use the fixed 0x00497770 table,
// exactly as the original function does.
void blend_indexed_bitmap(
    std::int32_t width, std::int32_t height, const std::uint8_t* mask,
    const std::uint8_t* source, std::uint8_t* destination,
    std::uint8_t blend_amount, std::int32_t mode,
    const std::uint8_t* optional_palette, std::uint8_t factor) noexcept;

}  // namespace caocao::native
