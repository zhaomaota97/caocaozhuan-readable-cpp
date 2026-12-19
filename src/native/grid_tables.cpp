#include <caocao/native/grid_tables.hpp>

#include <algorithm>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kDefaultMapGridPointerOffset = 0x13c4;
constexpr std::size_t kMapGridStorageWords = 0x4E28;

// The native DAT_0049CEA4 pointer initially targets 0x13C4 words into the
// 0x9C50-byte tile allocation at DAT_004AEB38.
std::array<std::uint16_t, kMapGridStorageWords> map_grid_storage_4aeb38{};
std::array<std::uint16_t, kMapGridWords> map_grid_flags_49f1c0{};
std::size_t map_grid_pointer_offset_49cea4 =
    kDefaultMapGridPointerOffset;

std::uint16_t* current_map_grid() noexcept {
  return map_grid_storage_4aeb38.data() + map_grid_pointer_offset_49cea4;
}

const std::uint16_t* current_map_grid_const() noexcept {
  return map_grid_storage_4aeb38.data() + map_grid_pointer_offset_49cea4;
}

}  // namespace

void initialize_map_grid_4276f3() noexcept {
  auto* grid = current_map_grid();
  std::uint16_t value = 0;
  for (std::uint16_t row = 0; row < kMapGridRows; ++row) {
    auto* cursor = grid + static_cast<std::size_t>(row) * kMapGridRowStride;
    for (std::uint16_t column = 0; column < kMapGridColumns; ++column) {
      *cursor++ = value++;
    }
  }
}

void or_map_grid_rectangle_427789(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t value) noexcept {
  const auto start_x = static_cast<std::uint16_t>(x);
  const auto start_y = static_cast<std::uint16_t>(y);
  const auto rectangle_width = static_cast<std::uint16_t>(width);
  const auto rectangle_height = static_cast<std::uint16_t>(height);
  const auto word_value = static_cast<std::uint16_t>(value);
  for (std::uint16_t row = 0; row < rectangle_height; ++row) {
    const auto start = static_cast<std::size_t>(
        (static_cast<std::uint32_t>(start_y) + row) * kMapGridColumns +
        start_x);
    for (std::uint16_t column = 0; column < rectangle_width; ++column) {
      map_grid_flags_49f1c0[start + column] |= word_value;
    }
  }
}

MapGridSnapshot map_grid_snapshot() noexcept {
  MapGridSnapshot snapshot{};
  std::memcpy(snapshot.data(), current_map_grid_const(),
              sizeof(snapshot));
  return snapshot;
}

MapGridSnapshot map_grid_flags_snapshot() noexcept {
  return map_grid_flags_49f1c0;
}

void set_differential_map_grid_pointer_offset(
    std::size_t word_offset) noexcept {
  if (word_offset > map_grid_storage_4aeb38.size() - kMapGridWords) {
    return;
  }
  map_grid_pointer_offset_49cea4 = word_offset;
}

void set_differential_map_grid_word(
    std::size_t index, std::uint16_t value) noexcept {
  if (index < kMapGridWords) current_map_grid()[index] = value;
}

void set_differential_map_grid_flag_word(
    std::size_t index, std::uint16_t value) noexcept {
  if (index < kMapGridWords) map_grid_flags_49f1c0[index] = value;
}

}  // namespace caocao::native
