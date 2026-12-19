#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

inline constexpr std::size_t kMapGridRows = 0x32;
inline constexpr std::size_t kMapGridColumns = 0x50;
inline constexpr std::size_t kMapGridRowStride = 0xC8;
inline constexpr std::size_t kMapGridWords = kMapGridRows * kMapGridColumns;

using MapGridSnapshot = std::array<std::uint16_t, kMapGridWords>;

// Native function 0x004276F3. The native code loads the current
// DAT_0049CEA4 pointer and writes 80 sequential words every 200 words.
void initialize_map_grid_4276f3() noexcept;

// Native function 0x00427789. All five arguments are consumed as low words.
// The hard-coded native destination is the word array at 0x0049F1C0.
void or_map_grid_rectangle_427789(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t value) noexcept;

MapGridSnapshot map_grid_snapshot() noexcept;
MapGridSnapshot map_grid_flags_snapshot() noexcept;

void set_differential_map_grid_pointer_offset(std::size_t word_offset) noexcept;
void set_differential_map_grid_word(std::size_t index, std::uint16_t value) noexcept;
void set_differential_map_grid_flag_word(
    std::size_t index, std::uint16_t value) noexcept;

}  // namespace caocao::native
